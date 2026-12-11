#!/usr/bin/env python3

from datetime import datetime
from glob import glob
import hashlib
import itertools
import json
import os
from pathlib import Path
import queue
import re
import subprocess
import sys
import threading
from string import StringFileConverter
from make import ChangeFileLine
import platform

on_wsl = "microsoft" in platform.uname()[3].lower()

if sys.platform.startswith('win'):
    PathVar = os.environ.get('Path')
    Paths = PathVar.split(';')
    PATH = ''
    for candidatePath in Paths:
        if 'devkitARM' in candidatePath:
            PATH = candidatePath
            break
    if PATH == '':
        print('DevKit does not exist in your Path variable.\nChecking default location.')
        PATH = 'C://devkitPro//devkitARM//bin'
        if os.path.isdir(PATH) is False:
            print('...\nDevkit not found.')
            sys.exit(1)
        else:
            print('Devkit found.')

    PREFIX = '/arm-none-eabi-'
    AS = PATH + PREFIX + 'as'
    CC = PATH + PREFIX + 'gcc'
    LD = PATH + PREFIX + 'ld'
    GR = 'deps/grit.exe'
    WAV2AGB = 'deps/wav2agb.exe'
    MID2AGB = 'deps/mid2agb.exe'
    OBJCOPY = PATH + PREFIX + 'objcopy'

else:  # Linux, OSX, etc.
    PREFIX = 'arm-none-eabi-'
    AS = PREFIX + 'as'
    CC = PREFIX + 'gcc'
    LD = PREFIX + 'ld'
    if on_wsl:
        WAV2AGB = 'deps/wav2agb.exe'
        MID2AGB = 'deps/mid2agb.exe'
        GR = "deps/grit.exe"
    else:
        WAV2AGB = 'wav2agb'
        localMid2Agb = Path(__file__).resolve().parent.parent / 'deps' / 'mid2agb'
        MID2AGB = str(localMid2Agb) if localMid2Agb.is_file() else 'mid2agb'
        GR = "grit"

    OBJCOPY = PREFIX + 'objcopy'

SRC = './src'
GRAPHICS = './graphics'
ASSEMBLY = './assembly'
STRINGS = './strings'
AUDIO = './audio'
BUILD = './build'
IMAGES = './Images'
FOLLOWER_MON_SPRITES = './follower_mon_sprites'
MON_OW_OFFSET = 0x900000  # ROM file offset for follower-mon overworld graphics
ASFLAGS = ['-mthumb', '-I', ASSEMBLY]
LDFLAGS = ['BPRE.ld', '-T', 'linker.ld']
CFLAGS = ['-mthumb', '-mno-thumb-interwork', '-mcpu=arm7tdmi', '-mtune=arm7tdmi',
          '-mno-long-calls', '-march=armv4t', '-Wall', '-Wextra', '-Os', '-fira-loop-pressure', '-fipa-pta',
          '-pipe']  # -pipe: pass data between compiler stages in memory instead of temp files (same output, less I/O)

# Speed options (inspired by pokeemerald-expansion's `make -j` + header dependency scanning)
# Number of parallel jobs. Override with the CFRU_JOBS environment variable or `-j N` on the command line.
# Defaults to the number of CPU cores.
# Track which headers each C file includes so that editing a header only recompiles the files that use it.
TRACK_HEADER_DEPENDENCIES = True

# The build runs one type of file at a time: all cores work on every file of the first group, then all
# of the second group, and so on. Reorder or regroup these as you like. The final link order does not
# depend on this, so the resulting rom is the same.
BUILD_PHASES = [
    ['**/*.s'],                    # Assembly
    ['**/*.c'],                    # C
    ['**/*.json'],                 # Flag tables (converted to C)
    ['**/*.string'],               # Strings
    ['**/*.png', '**/*.bmp'],      # Images
    ['**/*.wav', '**/*.mid'],      # Audio and music
]

TRAINER_DATA_SOURCE = os.path.normpath(os.path.join(SRC, 'Tables', 'trainer_data.c'))
TRAINER_DATA_DEPENDENCIES = [
    os.path.normpath(os.path.join(SRC, 'Tables', 'trainers.party')),
    os.path.normpath(os.path.join('scripts', 'trainer_party.py')),
]
BATTLE_TEXTBOX_GRAPHICS = os.path.normpath(os.path.join(GRAPHICS, 'Battle_UI', 'Textbox'))
BATTLE_TEXTBOX_SOURCE = os.path.normpath(os.path.join(SRC, 'battle_textbox_ui.c'))
BATTLE_TEXTBOX_DEPENDENCIES = [
    os.path.normpath(os.path.join(SRC, 'battle_textbox_data.h')),
]


# Several files are built at the same time, so everything that prints goes through this lock.
PrintLock = threading.Lock()


def Log(message: str, stream=None):
    """Print a whole message without it being interleaved with output from other threads."""
    with PrintLock:
        print(message, file=stream if stream is not None else sys.stdout)
        (stream if stream is not None else sys.stdout).flush()


class Master:
    @staticmethod
    def init():
        Master.printedCompilingAudio = False
        Master.printedCompilingMusic = False

    @staticmethod
    def printCompilingImage(sourceFile: str, objectFile: str):
        # One line per image, in the style of pokefirered's make output (tool, input, output)
        Log('Compiling image %s -> %s' % (sourceFile, objectFile))

    @staticmethod
    def printCompilingAudio(*_):
        with PrintLock:
            if not Master.printedCompilingAudio:
                # Used to tell the script whether or not the string 'Compiling Audio' has been printed
                Master.printedCompilingAudio = True
                print('Compiling Audio')

    @staticmethod
    def printCompilingMusic(*_):
        with PrintLock:
            if not Master.printedCompilingMusic:
                # Used to tell the script whether or not the string 'Compiling Music' has been printed
                Master.printedCompilingMusic = True
                print('Compiling Music')


def GetJobCount() -> int:
    """Number of files to build in parallel."""
    jobs = os.environ.get('CFRU_JOBS')
    args = sys.argv[1:]
    for i, arg in enumerate(args):
        if arg == '-j' and i + 1 < len(args):
            jobs = args[i + 1]
        elif arg.startswith('-j') and arg[2:].isdigit():
            jobs = arg[2:]
    try:
        return max(1, int(jobs))
    except (TypeError, ValueError):
        return os.cpu_count() or 1


def RunCommand(cmd: [str]):
    """Runs the command line command.

    Output is captured so that the messages of files which are built in parallel never get mixed up.
    As before, stdout is only shown if the command fails; stderr (compiler warnings) is always shown."""
    process = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    out, err = process.communicate()
    out = out.decode(errors='replace')
    err = err.decode(errors='replace')

    if process.returncode != 0:
        with PrintLock:
            if out:
                print(out, file=sys.stderr)
            if err:
                print(err, file=sys.stderr)
        sys.exit(1)
    elif err:
        with PrintLock:
            print(err, file=sys.stderr, end='' if err.endswith('\n') else '\n')


def CreateOutputFile(fileName: str, newFileName: str) -> [str, bool]:
    """Helper function to produce object file output."""
    if not os.path.isfile(fileName):
        return [newFileName, False]

    fileExists = os.path.isfile(newFileName)

    # If the object file was created after the file was last modified
    if fileExists and os.path.getmtime(newFileName) > os.path.getmtime(fileName):
        return [newFileName, False]

    return [newFileName, True]


def MakeGeneralOutputFile(fileName: str) -> [str, bool]:
    """Return hash of filename to use as object filename."""
    m = hashlib.md5()
    m.update(fileName.encode())
    newFileName = os.path.join(BUILD, m.hexdigest()[:8] + '.o')

    return CreateOutputFile(fileName, newFileName)


def MakeOutputImageFile(assemblyFile: str) -> [str, bool]:
    """Return 'IMG_' + hash of filename to use as object filename."""
    m = hashlib.md5()
    m.update(assemblyFile.encode())
    objectFile = os.path.join(BUILD, 'IMG_' + m.hexdigest()[:8] + '.o')

    return CreateOutputFile(assemblyFile, objectFile)


def MakeOutputAudioFile(assemblyFile: str) -> [str, bool]:
    """Return "SND_" + hash of filename to use as object filename."""
    objectFile = os.path.join(BUILD, 'SND_' + assemblyFile.split("Wav_")[1].split(".s")[0] + '.o')
    return CreateOutputFile(assemblyFile, objectFile)


def MakeOutputMusicFile(assemblyFile: str) -> [str, bool]:
    """Return "MUS_" + hash of filename to use as object filename."""
    if sys.platform.startswith('win'):  # Windows
        objectFile = os.path.join(BUILD, 'MUS_'
                                  + assemblyFile.split('\\')[len(assemblyFile.split('\\')) - 1].split(".s")[0] + '.o')
    else:  # Linux, OSX, etc.
        objectFile = os.path.join(BUILD, 'MUS_'
                                  + assemblyFile.split('/')[len(assemblyFile.split('/')) - 1].split(".s")[0] + '.o')

    return CreateOutputFile(assemblyFile, objectFile)


def DoMiddleManAssembly(originalFile: str, assemblyFile: str, flagFile: str, flags: [str],
                        cmd: [str], func, printingFunc, isMusic: bool) -> str:
    """Process assembly files generated by things like grit, wav2agb, or mid2agb."""
    objectFile = func(assemblyFile)[0]
    fileExists = os.path.isfile(objectFile)

    if fileExists \
            and os.path.getmtime(objectFile) > os.path.getmtime(originalFile) \
            and os.path.getmtime(objectFile) > os.path.getmtime(__file__) \
            and (flagFile == "" or os.path.getmtime(objectFile) > os.path.getmtime(flagFile)):
        # If the .o file was created after the original and flag file were last modified
        return objectFile
    else:  # The original file or the flag file were modified recently
        printingFunc(originalFile, objectFile)
        RunCommand(cmd)

    if isMusic:  # Try to update the voicegroup manually
        counter = 0
        lineToChange = ''
        with open(assemblyFile, 'r') as file:
            for line in file:
                counter += 1
                if '_grp,' in line:
                    lineToChange = line.split('voicegroup')[0]
                    break

        if flags != [] and lineToChange != '' and '-G' in flags:
            ChangeFileLine(assemblyFile, counter, lineToChange + flags[flags.index('-G') + 1] + '\n')

    regenerateObjectFile = func(assemblyFile)[1]
    if regenerateObjectFile is False:
        os.remove(assemblyFile)
        return objectFile  # No point in recompiling file

    cmd = [AS] + ASFLAGS + ['-c', assemblyFile, '-o', objectFile]
    RunCommand(cmd)
    os.remove(assemblyFile)
    return objectFile


def ProcessAssembly(assemblyFile: str) -> str:
    """Assemble."""
    objectFile, regenerateObjectFile = MakeGeneralOutputFile(assemblyFile)
    if regenerateObjectFile is False:
        return objectFile  # No point in recompiling file

    try:
        Log('Assembling %s' % assemblyFile)
        cmd = [AS] + ASFLAGS + ['-c', assemblyFile, '-o', objectFile]
        RunCommand(cmd)

    except FileNotFoundError:
        print('Error! The assembler could not be located.\n'
              + 'Are you sure you set up your path to devkitPro/devkitARM/bin correctly?')
        sys.exit(1)

    return objectFile


def ProcessC(cFile: str) -> str:
    """Compile C."""
    objectFile, regenerateObjectFile = MakeGeneralOutputFile(cFile)

    # trainer_data.c includes headers generated from trainers.party. Treat the
    # source party file and its generator as build dependencies so an
    # incremental build cannot reuse stale trainer data.
    if not regenerateObjectFile and os.path.normpath(cFile) == TRAINER_DATA_SOURCE:
        objectMtime = os.path.getmtime(objectFile)
        regenerateObjectFile = any(
            objectMtime <= os.path.getmtime(dependency)
            for dependency in TRAINER_DATA_DEPENDENCIES
        )

    if not regenerateObjectFile and os.path.normpath(cFile) == BATTLE_TEXTBOX_SOURCE:
        objectMtime = os.path.getmtime(objectFile)
        regenerateObjectFile = any(
            objectMtime <= os.path.getmtime(dependency)
            for dependency in BATTLE_TEXTBOX_DEPENDENCIES
        )

    # Recompile if any header the file included last time has changed since (see TRACK_HEADER_DEPENDENCIES)
    if not regenerateObjectFile and TRACK_HEADER_DEPENDENCIES:
        regenerateObjectFile = HeadersChanged(objectFile)

    if regenerateObjectFile is False:
        return objectFile  # No point in recompiling file
    return ProcessCToObjectFile(cFile, objectFile, TRACK_HEADER_DEPENDENCIES)


def DependencyFile(objectFile: str) -> str:
    return os.path.splitext(objectFile)[0] + '.d'


def ReadDependencies(depFile: str):
    """Parse a make-style dependency file written by the compiler. Returns None if it can't be used."""
    try:
        with open(depFile, 'r') as file:
            text = file.read()
    except OSError:
        return None

    text = re.sub(r'\\\r?\n', ' ', text)
    colon = text.find(': ')
    if colon == -1:
        return None
    return [dep.replace('\\ ', ' ') for dep in re.split(r'(?<!\\)\s+', text[colon + 2:].strip()) if dep]


def HeadersChanged(objectFile: str) -> bool:
    """True if a header used by the object file was modified after the object file was built."""
    dependencies = ReadDependencies(DependencyFile(objectFile))
    if dependencies is None:
        return True  # Built without dependency info (or an older build); compile once to get it

    objectMtime = os.path.getmtime(objectFile)
    for dependency in dependencies:
        try:
            if os.path.getmtime(dependency) >= objectMtime:
                return True
        except OSError:  # Header was removed or moved
            return True
    return False


def ProcessCToObjectFile(cFile: str, objectFile: str, trackHeaders: bool = False) -> str:
    try:
        Log('Compiling %s' % cFile)
        cmd = [CC] + CFLAGS + ['-c', cFile, '-o', objectFile]
        if trackHeaders:
            # -MMD: also write which (non system) headers were included, to <object>.d
            cmd += ['-MMD', '-MF', DependencyFile(objectFile)]
        RunCommand(cmd)

    except FileNotFoundError:
        print('Error! The C compiler could not be located.\n'
              + 'Are you sure you set up your path to devkitPro/devkitARM/bin correctly?')
        sys.exit(1)

    return objectFile


def ProcessSpecialFlagFile(flagFile: str) -> str:
    objectFile, regenerateObjectFile = MakeGeneralOutputFile(flagFile)
    if regenerateObjectFile is False:
        return objectFile  # No point in recreating and recompiling file

    # The flag files are predetermined
    cFile = flagFile.split('.json')[0] + '.c'
    if "move_tables" in cFile:
        includes = '#include "../../include/constants/moves.h"\n#include "../../include/new/move_tables.h"\n\n'
        tableHeader = "const struct SpecialMoveFlags gSpecialMoveFlags[MOVES_COUNT] =\n{\n"
    elif "species_tables" in cFile:
        includes = '#include "../../include/constants/species.h"\n#include "../../include/new/species_tables.h"\n\n'
        tableHeader = "const struct SpecialSpeciesFlags gSpecialSpeciesFlags[NUM_SPECIES] =\n{\n"
    elif "ability_tables" in cFile:
        includes = '#include "../../include/constants/abilities.h"\n#include "../../include/new/ability_tables.h"\n\n'
        tableHeader = "const struct SpecialAbilityFlags gSpecialAbilityFlags[ABILITIES_COUNT] =\n{\n"
    else:
        print("Error! Can't compile JSON file \"{}\"".format(flagFile))
        sys.exit(1)

    # Create a dict of entries with their corresponding flags
    with open(flagFile, "r") as file:
        flags = dict()
        tables = json.load(file)
        for table in tables:
            for move in tables[table]:
                if move in flags:
                    flags[move].append(table)
                else:
                    flags[move] = [table]

    # Convert the flag list to a C file
    with open(cFile, "w") as output:
        outputString = '#include "../../src/defines.h"\n'
        outputString += includes
        outputString += tableHeader

        for move in flags:
            if not move[0].isdigit():
                outputString += "#ifdef {}\n".format(move)  # Allows adding defines that may not currently be in the engine
            outputString += "\t[{}] =\n".format(move)
            outputString += "\t{\n"
            for flag in flags[move]:
                outputString += "\t\t.{} = TRUE,\n".format(flag)
            outputString += "\t},\n"
            if not move[0].isdigit():
                outputString += "#endif\n"
        outputString += "};\n"
        output.write(outputString)

    objectFile = ProcessCToObjectFile(cFile, objectFile)
    os.remove(cFile)  # Remove the generated C file
    return objectFile


def ProcessString(stringFile: str) -> str:
    """Build and assemble strings."""
    assemblyFile = stringFile.split('.string')[0] + '.s'
    objectFile = MakeGeneralOutputFile(assemblyFile)[0]
    fileExists = os.path.isfile(objectFile)

    if fileExists and os.path.getmtime(objectFile) > os.path.getmtime(stringFile):
        # If the .o file was created after the string file was last modified
        return objectFile

    Log('Building Strings %s' % stringFile)
    StringFileConverter(stringFile)

    cmd = [AS] + ASFLAGS + ['-c', assemblyFile, '-o', objectFile]
    RunCommand(cmd)
    os.remove(assemblyFile)
    return objectFile


def ProcessImage(imageFile: str) -> str:
    """Compile image."""
    if '.bmp' in imageFile:
        assemblyFile = imageFile.split('.bmp')[0] + '.s'
    else:
        assemblyFile = imageFile.split('.png')[0] + '.s'

    if sys.platform.startswith('win'):
        nameList = imageFile.split('\\')  # Get path of grit flags
        nameList.pop(len(nameList) - 1)
        flagFile = ''.join(str(i) + '\\' for i in nameList)
    else:  # Linux, OSX, etc.
        nameList = imageFile.split('/')  # Get path of grit flags
        nameList.pop(len(nameList) - 1)
        flagFile = ''.join(str(i) + '//' for i in nameList)

    flagFile += 'gritflags.txt'

    try:
        with open(flagFile, 'r') as file:
            line = file.readline()  # Only needs the first line
            flags = line.strip().split()
            cmd = [GR, imageFile] + flags + ['-o', assemblyFile]

    except FileNotFoundError:
        print('Error: No gritflags.txt found in directory with ' + imageFile + '.')
        sys.exit(1)

    return DoMiddleManAssembly(imageFile, assemblyFile, flagFile, flags, cmd,
                               MakeOutputImageFile, Master.printCompilingImage, False)


def ProcessAudio(audioFile: str) -> str:
    """Compile audio."""
    assemblyFile = audioFile.split('.wav')[0] + '.s'

    flags = []
    flagFile = audioFile.split('.wav')[0] + '_flags.txt'

    try:
        with open(flagFile, 'r') as file:
            line = file.readline()  # Only needs the first line
            flags = line.strip().split()
    except FileNotFoundError:
        flagFile = ""

    cmd = [WAV2AGB, audioFile, assemblyFile] + flags

    return DoMiddleManAssembly(audioFile, assemblyFile, flagFile, flags, cmd,
                               MakeOutputAudioFile, Master.printCompilingAudio, False)


def ProcessMusic(midiFile: str) -> str:
    """Compile audio."""
    assemblyFile = midiFile.split('.mid')[0] + '.s'

    flags = []
    flagFile = midiFile.split('.mid')[0] + '_flags.txt'

    try:
        with open(flagFile, 'r') as file:
            line = file.readline()  # Only needs the first line
            flags = line.strip().split()
    except FileNotFoundError:
        flagFile = ""

    # Accept both Nintendo-style -G274 and separated -G voicegroup274.
    flags = [part for flag in flags
             for part in (['-G', flag[2:]] if flag.startswith('-G') and len(flag) > 2 else [flag])]
    converterFlags = flags.copy()
    if '-G' in flags:
        index = flags.index('-G') + 1
        if index == len(flags):
            raise ValueError('Missing voicegroup after -G in ' + flagFile)
        group = flags[index]
        if group in {str(n) for n in range(274, 281)}:
            group = 'voicegroup' + group
        flags[index] = group
        if group.startswith('voicegroup') and group[len('voicegroup'):].isdigit():
            converterFlags[index] = group[len('voicegroup'):]
        elif not group[:1].isdigit():
            converterFlags[index] = '0'  # Named voicegroup (e.g. hgss_voicegroup229): the converter only needs a number
        # The converter takes a numeric group; DoMiddleManAssembly replaces
        # its generated reference with the requested symbol or ROM address.

    cmd = [MID2AGB, midiFile, assemblyFile] + converterFlags

    return DoMiddleManAssembly(midiFile, assemblyFile, flagFile, flags, cmd,
                               MakeOutputMusicFile, Master.printCompilingMusic, True)


def LinkObjects(objects: itertools.chain) -> str:
    """Link objects into one binary."""
    linked = os.path.join(BUILD, 'linked.o')
    responseFile = os.path.join(BUILD, 'link_objects.rsp')

    # Passing every object directly on the command line can exceed Windows'
    # 32K command-line limit when the project contains many image assets.
    # GNU ld accepts the same arguments from a response file instead.
    with open(responseFile, 'w', encoding='utf-8', newline='\n') as file:
        for objectFile in objects:
            normalizedPath = os.path.normpath(objectFile).replace('\\', '/')
            escapedPath = normalizedPath.replace('"', '\\"')
            file.write('"{}"\n'.format(escapedPath))

    cmd = [LD] + LDFLAGS + ['-o', linked, '@' + responseFile]
    RunCommand(cmd)
    return linked


def Objcopy(binary: str):
    """Run the objcopy."""
    cmd = [OBJCOPY, '-O', 'binary', binary, 'build/output.bin']
    RunCommand(cmd)


def BuildFollowerMonSprites() -> str:
    """Pack follower-mon PNGs and provide their fixed-address linker symbols."""
    binary = os.path.join(BUILD, 'follower_mon_sprites.bin')
    assembly = os.path.join(BUILD, 'follower_mon_sprites.s')
    objectFile = os.path.join(BUILD, 'follower_mon_sprites.o')
    offsetFile = os.path.join(BUILD, 'follower_mon_sprites.offset')
    helper = os.path.join('scripts', 'follower_mon_sprites.py')
    manifest = os.path.join(FOLLOWER_MON_SPRITES, 'manifest.txt')
    images = glob(os.path.join(FOLLOWER_MON_SPRITES, '*.png'))
    padding = glob(os.path.join(FOLLOWER_MON_SPRITES, '*.padding.bin'))
    inputs = [__file__, helper, manifest] + images + padding

    rebuild = not os.path.isfile(objectFile) or not os.path.isfile(binary) or any(
        os.path.getmtime(objectFile) <= os.path.getmtime(path) for path in inputs
    )
    if rebuild:
        Log('Compiling follower-mon overworld sprites')
        if subprocess.call([sys.executable, helper, 'build', binary, assembly, hex(MON_OW_OFFSET)]) != 0:
            sys.exit(1)
        RunCommand([AS] + ASFLAGS + ['-c', assembly, '-o', objectFile])
    with open(offsetFile, 'w') as file:
        file.write(hex(MON_OW_OFFSET) + '\n')
    return objectFile


def _GatherFilesUnfiltered(globString: str) -> list:
    """Glob recursively and return the files to process (in a stable order)."""
    if globString == '**/*.png' or globString == '**/*.bmp':  # Search the GRAPHICS location
        directory = GRAPHICS
    elif globString == '**/*.s' or globString == '**/*.json':
        directory = ASSEMBLY
    elif globString == '**/*.string':
        directory = STRINGS
    elif globString == '**/*.wav' or globString == '**/*.mid':
        directory = AUDIO
    else:
        directory = SRC

    if sys.version_info > (3, 4):
        try:
            files = glob(os.path.join(directory, globString), recursive=True)
            return [f for f in files if os.path.normpath(os.path.dirname(f)) != BATTLE_TEXTBOX_GRAPHICS]

        except TypeError:
            print('Error compiling. Please make sure Python has been updated to the latest version.')
            sys.exit(1)
    else:
        files = [str(f) for f in Path(directory).glob(globString)]
        return [f for f in files if os.path.normpath(os.path.dirname(f)) != BATTLE_TEXTBOX_GRAPHICS]


def _ConfigDefines() -> set:
    """Names defined (uncommented) in src/config.h."""
    names = set()
    try:
        with open(os.path.join(SRC, 'config.h'), 'r') as file:
            for line in file:
                match = re.match(r'\s*#define\s+(\w+)', line)
                if match:
                    names.add(match.group(1))
    except OSError:
        pass
    return names


def _MusicPackEnabled(path: str, defines: set) -> bool:
    """Files in <audio|assembly>/music_packs/<PACK>/ are only built when MUSIC_EXPANSION and MUSIC_PACK_<PACK> are defined in config.h."""
    parts = os.path.normpath(path).split(os.sep)
    if 'music_packs' in parts:
        index = parts.index('music_packs')
        if index + 2 < len(parts):
            return 'MUSIC_EXPANSION' in defines and ('MUSIC_PACK_' + parts[index + 1].upper()) in defines
    return True


def GatherFiles(globString: str) -> list:
    """Glob recursively and return the files to process (music packs only when enabled in config.h)."""
    files = _GatherFilesUnfiltered(globString)
    if globString in ('**/*.s', '**/*.wav', '**/*.mid'):
        defines = _ConfigDefines()
        files = [f for f in files if _MusicPackEnabled(f, defines)]
    return files


def RunGlob(globString: str, fn) -> map:
    """Glob recursively and run the processor function on each file in result."""
    return map(fn, GatherFiles(globString))


def RunParallel(tasks: list) -> list:
    """Run the tasks (functions without arguments) on several threads and return their results in task order.

    The order matters: the object files get linked in the same order as they were found, so the output
    is identical to a build with one job. The threads mostly wait for the compiler/assembler/grit processes,
    so this scales with the number of cores."""
    jobs = GetJobCount()
    if jobs <= 1 or len(tasks) <= 1:
        return [task() for task in tasks]

    # Note: concurrent.futures can't be used here. It imports the standard 'string' module,
    # which scripts/string.py shadows, so a small worker pool is built from threading + queue.
    results = [None] * len(tasks)
    errors = []
    pending = queue.Queue()
    for index in range(len(tasks)):
        pending.put(index)
    stop = threading.Event()

    def worker():
        while not stop.is_set():
            try:
                index = pending.get_nowait()
            except queue.Empty:
                return
            try:
                results[index] = tasks[index]()
            except BaseException as e:  # Includes SystemExit from RunCommand
                errors.append((index, e))
                stop.set()  # Don't start any more files
                return

    threads = [threading.Thread(target=worker, daemon=True) for _ in range(min(jobs, len(tasks)))]
    for thread in threads:
        thread.start()
    try:
        for thread in threads:
            while thread.is_alive():
                thread.join(0.2)  # Short waits so Ctrl+C is handled promptly
    except KeyboardInterrupt:
        stop.set()
        for thread in threads:
            thread.join()
        raise

    if errors:
        raise sorted(errors, key=lambda error: error[0])[0][1]  # Report the first failing file in build order
    return results


def MakeTask(processFile, file: str, lock):
    def task():
        with lock:
            return processFile(file)
    return task


def main():
    Master.init()
    startTime = datetime.now()
    # Convert Showdown-style trainer overrides and the battle textbox before compiling C sources.
    # They don't depend on each other, so they run side by side.
    RunParallel([
        lambda: RunCommand([sys.executable, 'scripts/trainer_party.py', 'build']),
        lambda: RunCommand([sys.executable, 'scripts/battle_textbox.py', 'build']),
    ])
    globs = {
            '**/*.s': ProcessAssembly,
            '**/*.c': ProcessC,
            '**/*.json': ProcessSpecialFlagFile,
            '**/*.string': ProcessString,
            '**/*.png': ProcessImage,
            '**/*.bmp': ProcessImage,
            '**/*.wav': ProcessAudio,
            '**/*.mid': ProcessMusic,
    }

   # if sys.version_info.major >= 3 and sys.version_info.minor >= 8:
   #    print("Warning! Python 3.8 may not be able to build this engine.\nPlease downgrade to Python 3.7.4")

    # Create output directory
    try:
        os.makedirs(BUILD)
    except FileExistsError:
        pass

    try:
        # Process one type of file at a time, each on all cores (see BUILD_PHASES)
        objects = RunParallel([BuildFollowerMonSprites])
        stemLocks = {}  # Files that would write the same intermediate file (e.g. a.png and a.bmp) must not run at once
        for phase in BUILD_PHASES:
            tasks = []
            for globString in phase:
                for file in GatherFiles(globString):
                    stem = os.path.normcase(os.path.splitext(os.path.abspath(file))[0])
                    tasks.append(MakeTask(globs[globString], file, stemLocks.setdefault(stem, threading.Lock())))
            objects += RunParallel(tasks)

        # Link and extract raw binary
        linked = LinkObjects(objects)
        Objcopy(linked)

    except Exception as e:
        print("There was an error compiling the engine: {}".format(e))
        sys.exit(1)

    # Build special_inserts.asm
    if os.path.isfile('special_inserts.asm'):
        if not os.path.isfile('build/special_inserts.bin') \
                or os.path.getmtime('build/special_inserts.bin') < os.path.getmtime('special_inserts.asm'):
            print('Assembling special_inserts.asm')
            cmd = [AS] + ASFLAGS + ['-c', 'special_inserts.asm', '-o', 'build/special_inserts.o']
            RunCommand(cmd)

            cmd = [OBJCOPY, '-O', 'binary', 'build/special_inserts.o', 'build/special_inserts.bin']
            RunCommand(cmd)

    print('Built in ' + str(datetime.now() - startTime) + '.')


if __name__ == '__main__':
    main()
