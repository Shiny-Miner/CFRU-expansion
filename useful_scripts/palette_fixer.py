#!/usr/bin/env python3
"""
Battle textbox palette fixer.

Rebuilds Palettes.png from your images. Auto-fix gives every colour the images use a slot
in the palette row that needs it, keeping existing colours in their slots, never touching
slots the game or Cursor.png reads by index (GAME_SLOTS), rows 1 and 6, or slot 0. Button tiles
are rebalanced between the four button palettes (within the 144 unique tile limit). Only when
there is truly no room are the closest colours merged, and every merge is reported.
Snap / Add-to-palette remain available for manual fixes.

GUI:   python scripts/palette_fixer.py
CLI:   python scripts/palette_fixer.py --auto [--threshold 12] [--dry-run]
       python scripts/palette_fixer.py --fix-indexed
Can live in scripts/ or useful_scripts/ (needs scripts/battle_textbox.py). Needs only Python (tkinter for the GUI). Originals are saved once as <name>.png.bak
"""
import base64
import struct
import sys
import zlib
from collections import Counter
from pathlib import Path

_here = Path(__file__).resolve().parent
# works from scripts/ or from any sibling folder (e.g. useful_scripts/) at the project root
for _d in (_here, _here.parent / "scripts", Path.cwd() / "scripts"):
    if (_d / "battle_textbox.py").is_file():
        sys.path.insert(0, str(_d))
        break
else:
    sys.exit("Could not find scripts/battle_textbox.py. Run this from the project root.")
import battle_textbox as bt  # same rules as the real build

GFX = bt.GFX
BUTTON_ROWS = (2, 3, 4, 5)
EDIT_ROWS = (0,) + BUTTON_ROWS
GAME_SLOTS = {0: (0, 1, 6, 14, 15)}
# palette slots that must never be overwritten (slot 0 = transparent, 12-15 differ per bank)
def protected(row, i):
    return i == 0 or (row in BUTTON_ROWS and i >= 12) or (row == 0 and i == 15)


def files_to_check():
    out = []
    for n in bt.ACTION_STATES:
        out.append((f"Action_{n}.png", "action"))
    for n in bt.SAFARI_STATES:
        out.append((f"Safari_Action_{n}.png", "action"))
    out += [("Message.png", "msg"), ("Moves.png", "msg"), ("Safari_Counter.png", "counter")]
    return out


def word_of(c):
    r, g, b, a = c
    return bt.TRANSPARENT if a < 128 else (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10)


def write_png(path, w, h, pix):
    alpha = any(p[3] != 255 for row in pix for p in row)
    n = 4 if alpha else 3
    raw = b"".join(b"\0" + bytes(v for p in row for v in p[:n]) for row in pix)
    def chunk(k, d):
        c = struct.pack(">I", len(d)) + k + d
        return c + struct.pack(">I", zlib.crc32(k + d) & 0xFFFFFFFF)
    data = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6 if alpha else 2, 0, 0, 0))
    data += chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
    Path(path).write_bytes(data)
    return data


class Project:
    def __init__(self, folder=GFX):
        self.folder = Path(folder)
        self.dirty = set()
        self.load()

    def load(self):
        p = bt.Png(self.folder / "Palettes.png")
        self.pal = [[p.colour(x, y)[:3] + (255,) for x in range(16)] for y in range(7)]
        self.imgs = {}
        self.kind = {}
        for name, kind in files_to_check():
            path = self.folder / name
            if not path.is_file():
                continue
            png = bt.Png(path)
            self.imgs[name] = [[png.colour(x, y) for x in range(png.width)] for y in range(png.height)]
            self.kind[name] = kind
        self.dirty = set()

    # ---- palette helpers ----
    def row_words(self, r):
        return [word_of(c) for c in self.pal[r]]

    def lut(self, r):
        lut = {}
        for i, w in enumerate(self.row_words(r)):
            lut.setdefault(w, i)
        lut[bt.TRANSPARENT] = 0
        return lut

    def candidate_rows(self, name, tx, ty):
        if self.kind[name] == "msg" or self.kind[name] == "counter" or tx < 14:
            return [0], 0
        first = 12 + (1 if tx >= 22 else 0) + (2 if ty >= 3 else 0)
        banks = []
        for b in (first, 12, 13, 14, 15):
            if b not in banks:
                banks.append(b)
        return [b - 10 for b in banks], first - 10

    # ---- analysis ----
    def issues(self, only=None):
        luts = {r: self.lut(r) for r in range(6)}
        found = {}  # (name, word) -> dict
        for name, img in self.imgs.items():
            if only and name not in only:
                continue
            h, w = len(img), len(img[0])
            for ty in range(h // 8):
                for tx in range(w // 8):
                    rows, pref = self.candidate_rows(name, tx, ty)
                    px = [(tx * 8 + x, ty * 8 + y) for y in range(8) for x in range(8)]
                    words = {xy: word_of(img[xy[1]][xy[0]]) for xy in px}
                    if any(all(wd in luts[r] for wd in words.values()) for r in rows):
                        continue
                    for xy, wd in words.items():
                        if wd in luts[pref]:
                            continue
                        e = found.setdefault((name, wd), {"name": name, "word": wd, "pixels": [], "rows": set(), "rgb": Counter()})
                        e["pixels"].append((xy, pref))
                        e["rows"].add(pref)
                        e["rgb"][img[xy[1]][xy[0]][:3]] += 1
        out = list(found.values())
        for e in out:
            e["rgb"] = e["rgb"].most_common(1)[0][0]
            e["nearest"], e["dist"] = self.nearest(e["rgb"], min(e["rows"]))
        out.sort(key=lambda e: (e["name"], -len(e["pixels"])))
        return out

    def nearest(self, rgb, row):
        best, bd = None, 1e9
        for i, c in enumerate(self.pal[row]):
            if i == 0 or word_of(c) == 0x7C1F:
                continue
            d = sum((a - b) ** 2 for a, b in zip(rgb, c[:3])) ** 0.5
            if d < bd:
                best, bd = c[:3], d
        return best, bd

    def cursor_slots(self):
        try:
            png = bt.Png(self.folder / "Cursor.png")
            if not png.indexed:
                return set()
            return {png.index(x, y) for y in range(png.height) for x in range(png.width)}
        except Exception:
            return set()

    def fixed_slots(self, r):
        fixed = {0}
        fixed.update(GAME_SLOTS.get(r, ()))
        if r == 0:
            fixed.update(self.cursor_slots())
        return fixed

    def collect_tiles(self):
        tiles = []
        for name, img in self.imgs.items():
            for ty in range(len(img) // 8):
                for tx in range(len(img[0]) // 8):
                    _, pref = self.candidate_rows(name, tx, ty)
                    counts = Counter()
                    sig = []
                    for y in range(ty * 8, ty * 8 + 8):
                        for x in range(tx * 8, tx * 8 + 8):
                            wd = word_of(img[y][x])
                            sig.append(-1 if wd in (bt.TRANSPARENT, bt.KEEP) else wd)
                            if wd != bt.TRANSPARENT:
                                counts[wd] += 1
                    group = "safari" if name.startswith("Safari_Action_") else "action"
                    tiles.append({"name": name, "tx": tx, "ty": ty, "pref": pref, "row": pref,
                                  "counts": counts, "sig": tuple(sig), "group": group})
        return tiles

    def word_colours(self, tiles):
        seen = {}
        for t in tiles:
            img = self.imgs[t["name"]]
            for y in range(t["ty"] * 8, t["ty"] * 8 + 8):
                for x in range(t["tx"] * 8, t["tx"] * 8 + 8):
                    c = img[y][x]
                    wd = word_of(c)
                    if wd != bt.TRANSPARENT:
                        seen.setdefault(wd, Counter())[c[:3]] += 1
        out = {}
        for r in EDIT_ROWS:
            for i, c in enumerate(self.pal[r]):
                out.setdefault(word_of(c), c[:3])
        for wd, counter in seen.items():
            out[wd] = counter.most_common(1)[0][0]
        return out

    def rebalance(self, tiles, present, cap, log):
        use = {r: Counter() for r in EDIT_ROWS}
        for t in tiles:
            for wd in t["counts"]:
                use[t["row"]][wd] += 1

        def needed(r):
            return sum(1 for wd, c in use[r].items() if c > 0 and wd not in present[r])

        def over(r):
            return max(0, needed(r) - cap[r])

        uniq = {"action": Counter(), "safari": Counter()}
        for t in tiles:
            if t["pref"] != 0:
                uniq[t["group"]][(t["row"], t["sig"])] += 1
        total_unique = {g: sum(1 for v in c.values() if v > 0) for g, c in uniq.items()}

        moved = 0
        for _ in range(600):
            if sum(over(r) for r in BUTTON_ROWS) == 0:
                break
            best = None
            need = {r: needed(r) for r in BUTTON_ROWS}
            for t in tiles:
                src = t["row"]
                if t["pref"] == 0 or need[src] <= cap[src]:
                    continue
                freed = sum(1 for wd in t["counts"] if use[src][wd] == 1 and wd not in present[src])
                if freed == 0:
                    continue
                for dst in BUTTON_ROWS:
                    if dst == src:
                        continue
                    added = sum(1 for wd in t["counts"] if use[dst][wd] == 0 and wd not in present[dst])
                    before = max(0, need[src] - cap[src]) + max(0, need[dst] - cap[dst])
                    after = max(0, need[src] - freed - cap[src]) + max(0, need[dst] + added - cap[dst])
                    if after >= before:
                        continue
                    group = t["group"]
                    unique_after = (total_unique[group]
                                    - (1 if uniq[group][(src, t["sig"])] == 1 else 0)
                                    + (1 if uniq[group][(dst, t["sig"])] == 0 else 0))
                    if unique_after > bt.MAX_BUTTON_TILES and unique_after > total_unique[group]:
                        continue
                    score = (after - before, unique_after - total_unique[group], added, dst != t["pref"])
                    if best is None or score < best[0]:
                        best = (score, t, dst)
            if best is None:
                break
            _, t, dst = best
            src = t["row"]
            group = t["group"]
            uniq[group][(src, t["sig"])] -= 1
            if uniq[group][(src, t["sig"])] == 0:
                total_unique[group] -= 1
            if uniq[group][(dst, t["sig"])] == 0:
                total_unique[group] += 1
            uniq[group][(dst, t["sig"])] += 1
            for wd in t["counts"]:
                use[src][wd] -= 1
                use[dst][wd] += 1
            t["row"] = dst
            moved += 1
        if moved:
            log.append(f"rebalanced {moved} button tile(s) between the four button palettes")

    def merge_colours(self, r, tiles, present, cap, rgb_of, log):
        mine = [t for t in tiles if t["row"] == r]
        while True:
            counts = Counter()
            for t in mine:
                counts.update(t["counts"])
            required = [wd for wd in counts if wd not in present[r]]
            if len(required) <= cap[r]:
                return
            targets = (set(counts) | present[r]) - {bt.KEEP, bt.TRANSPARENT}
            best = None
            for a in required:
                for b in targets:
                    if a == b:
                        continue
                    d = sum((x - y) ** 2 for x, y in zip(rgb_of[a], rgb_of[b]))
                    cost = counts[a] * d
                    if best is None or cost < best[0]:
                        best = (cost, a, b)
            _, a, b = best
            changed = 0
            for t in mine:
                if a not in t["counts"]:
                    continue
                img = self.imgs[t["name"]]
                for y in range(t["ty"] * 8, t["ty"] * 8 + 8):
                    for x in range(t["tx"] * 8, t["tx"] * 8 + 8):
                        if word_of(img[y][x]) == a:
                            img[y][x] = rgb_of[b] + (img[y][x][3],)
                            changed += 1
                t["counts"][b] += t["counts"].pop(a)
                self.dirty.add(t["name"])
            log.append(f"row {r}: no room for {hexc(rgb_of[a])}, merged into {hexc(rgb_of[b])} ({changed}px)")

    def assign_slots(self, r, tiles, present, rgb_of, log):
        counts = Counter()
        for t in tiles:
            if t["row"] == r:
                counts.update(t["counts"])
        words = self.row_words(r)
        fixed = self.fixed_slots(r)
        kept = {}
        free = []
        for i in range(1, 16):
            if i in fixed:
                continue
            wd = words[i]
            if wd in counts and wd not in present[r] and wd not in kept:
                kept[wd] = i
            else:
                free.append(i)
        todo = sorted((wd for wd in counts if wd not in present[r] and wd not in kept), key=lambda wd: (-counts[wd], wd))
        free.sort(key=lambda i: (0 if (words[i] in words[:i] or words[i] in present[r] or words[i] in kept) else 1, i))
        for wd, slot in zip(todo, free):
            old = self.pal[r][slot]
            self.pal[r][slot] = rgb_of[wd] + (255,)
            self.dirty.add("Palettes.png")
            log.append(f"palette row {r} slot {slot}: {hexc(old)} -> {hexc(rgb_of[wd])}")

    def verify_build(self):
        import shutil
        import tempfile
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "Textbox"
            shutil.copytree(self.folder, folder)
            write_png(folder / "Palettes.png", 16, 7, self.pal)
            for name, img in self.imgs.items():
                write_png(folder / name, len(img[0]), len(img), img)
            saved = bt.GFX
            bt.GFX = folder
            try:
                bt.generate()
                return None
            except bt.BuildError as e:
                return str(e)
            finally:
                bt.GFX = saved

    def rebuild_palettes(self):
        log = []
        tiles = self.collect_tiles()
        rgb_of = self.word_colours(tiles)
        fixed = {r: self.fixed_slots(r) for r in EDIT_ROWS}
        present = {r: {word_of(self.pal[r][i]) for i in fixed[r]} for r in EDIT_ROWS}
        cap = {r: sum(1 for i in range(1, 16) if i not in fixed[r]) for r in EDIT_ROWS}
        self.rebalance(tiles, present, cap, log)
        for r in EDIT_ROWS:
            self.merge_colours(r, tiles, present, cap, rgb_of, log)
        for r in EDIT_ROWS:
            self.assign_slots(r, tiles, present, rgb_of, log)
        left = self.issues()
        for e in left:
            log.append(f"UNRESOLVED {e['name']} {hexc(e['rgb'])} x{len(e['pixels'])}")
        if log:
            problem = self.verify_build()
            if problem:
                log.append(f"BUILD CHECK WOULD FAIL: {problem}")
        return log

    # ---- fixes ----
    def snap(self, e):
        img = self.imgs[e["name"]]
        for (x, y), row in e["pixels"]:
            near, _ = self.nearest(img[y][x][:3], row)
            img[y][x] = near + (255,)
        self.dirty.add(e["name"])

    def add_to_palette(self, e):
        rows = list(BUTTON_ROWS) if min(e["rows"]) in BUTTON_ROWS else [0]
        # one slot index that is a harmless duplicate in every target row
        for i in range(1, 16):
            ok = True
            for r in rows:
                ws = self.row_words(r)
                if protected(r, i) or ws[i] not in ws[:i]:
                    ok = False
            if ok:
                for r in rows:
                    self.pal[r][i] = e["rgb"] + (255,)
                self.dirty.add("Palettes.png")
                return f"slot {i} of palette row(s) {rows}"
        return None

    def save(self):
        saved = []
        for name in sorted(self.dirty):
            path = self.folder / name
            bak = path.with_suffix(".png.bak")
            if not bak.exists():
                bak.write_bytes(path.read_bytes())
            if name == "Palettes.png":
                write_png(path, 16, 7, self.pal)
            else:
                img = self.imgs[name]
                write_png(path, len(img[0]), len(img), img)
            saved.append(name)
        self.dirty = set()
        return saved

    def auto(self, threshold=12, only=None):
        log = self.rebuild_palettes()
        if not any(line.startswith("UNRESOLVED") for line in log):
            return log
        return log + self.auto_snap(threshold, only)

    def auto_snap(self, threshold=12, only=None):
        log = []
        for _ in range(500):
            # biggest colours first, so real colours get added before strays are snapped onto them
            iss = sorted(self.issues(only), key=lambda e: -len(e["pixels"]))
            if not iss:
                break
            progress = False
            for e in iss:
                if e["dist"] <= threshold or (len(e["pixels"]) <= 6 and e["dist"] <= 2 * threshold + 8):
                    self.snap(e)
                    log.append(f"{e['name']}: snapped {len(e['pixels'])}px #{e['rgb'][0]:02X}{e['rgb'][1]:02X}{e['rgb'][2]:02X} (dist {e['dist']:.0f})")
                    progress = True
                else:
                    where = self.add_to_palette(e)
                    if where:
                        log.append(f"{e['name']}: added #{e['rgb'][0]:02X}{e['rgb'][1]:02X}{e['rgb'][2]:02X} to {where}")
                        progress = True
                if progress:
                    break  # re-analyse after each change
            if not progress:
                break
        return log


def hexc(c):
    return "#%02X%02X%02X" % tuple(c[:3])


INDEXED_SHEETS = {"Cursor.png": 0, "Ring.png": 1}


def write_indexed_png(path, w, h, palette, rows):
    import struct
    import zlib

    def chunk(kind, data):
        body = kind + data
        return struct.pack(">I", len(data)) + body + struct.pack(">I", zlib.crc32(body) & 0xFFFFFFFF)

    raw = b"".join(b"\0" + bytes(row) for row in rows)
    data = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 3, 0, 0, 0))
    data += chunk(b"PLTE", b"".join(bytes(c[:3]) for c in palette))
    data += chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
    Path(path).write_bytes(data)


def repair_indexed(folder=None):
    folder = Path(folder) if folder else GFX
    palettes = bt.Png(folder / "Palettes.png")
    log = []
    for name, row in INDEXED_SHEETS.items():
        path = folder / name
        if not path.exists():
            log.append(f"{name}: missing")
            continue
        png = bt.Png(path)
        if png.indexed:
            log.append(f"{name}: already indexed, nothing to do")
            continue
        slots = [tuple(palettes.colour(x, row)[:3]) for x in range(16)]
        words = [palettes.word(x, row) for x in range(16)]
        rows = []
        approximate = Counter()
        for y in range(png.height):
            out = []
            for x in range(png.width):
                c = png.colour(x, y)
                wd = word_of(c)
                if c[3] < 128 or wd in (bt.TRANSPARENT, bt.KEEP):
                    out.append(0)
                elif wd in words[1:]:
                    out.append(words.index(wd, 1))
                else:
                    best = min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(slots[i], c[:3])))
                    approximate[hexc(c)] += 1
                    out.append(best)
            rows.append(out)
        backup = path.with_suffix(".png.bak")
        if not backup.exists():
            backup.write_bytes(path.read_bytes())
        write_indexed_png(path, png.width, png.height, slots, rows)
        log.append(f"{name}: converted to indexed using Palettes.png row {row}")
        for colour, count in approximate.most_common():
            log.append(f"  {colour} is not in that palette row, used the closest colour ({count}px)")
    return log


def run_cli(args):
    if "--fix-indexed" in args:
        for line in repair_indexed():
            print(line)
        return
    thr = 12
    if "--threshold" in args:
        thr = float(args[args.index("--threshold") + 1])
    pr = Project()
    log = pr.auto(thr)
    for line in log:
        print(line)
    if not log:
        print("Palettes.png already matches the images, nothing to change")
    left = pr.issues()
    for e in left:
        print(f"UNFIXED {e['name']} {hexc(e['rgb'])} x{len(e['pixels'])}")
    if "--dry-run" in args:
        print("dry run, nothing written")
    else:
        print("saved:", ", ".join(pr.save()) or "nothing to change")


def run_gui():
    import tkinter as tk
    from tkinter import ttk, messagebox

    pr = Project()
    root = tk.Tk()
    root.title("Battle textbox palette fixer")
    ZOOM = 3
    top = ttk.Frame(root); top.pack(fill="both", expand=True, padx=8, pady=8)
    cols = ("file", "colour", "px", "rows", "nearest", "dist")
    tree = ttk.Treeview(top, columns=cols, show="headings", height=12, selectmode="browse")
    for c, w in zip(cols, (180, 80, 50, 70, 80, 50)):
        tree.heading(c, text=c); tree.column(c, width=w, anchor="w")
    tree.grid(row=0, column=0, sticky="nsew")
    canvas = tk.Canvas(top, width=240 * ZOOM, height=48 * ZOOM, bg="#444", highlightthickness=0)
    canvas.grid(row=0, column=1, padx=8, sticky="n")
    pal_canvas = tk.Canvas(top, width=16 * 16, height=7 * 16, highlightthickness=0)
    pal_canvas.grid(row=1, column=1, pady=6, sticky="w")
    status = tk.StringVar(value="")
    ttk.Label(top, textvariable=status, wraplength=480).grid(row=1, column=0, sticky="w")
    top.columnconfigure(0, weight=1)
    state = {"iss": [], "img": None}

    def draw_pal():
        pal_canvas.delete("all")
        for y in range(7):
            for x in range(16):
                pal_canvas.create_rectangle(x * 16, y * 16, x * 16 + 15, y * 16 + 15, fill=hexc(pr.pal[y][x]), outline="#222")

    def draw_image(e=None):
        canvas.delete("all")
        name = e["name"] if e else (next(iter(pr.imgs), None))
        if not name:
            return
        img = pr.imgs[name]
        data = write_png("/dev/null" if False else _tmp(), len(img[0]), len(img), img)
        state["img"] = tk.PhotoImage(data=base64.b64encode(data)).zoom(ZOOM)
        canvas.config(width=len(img[0]) * ZOOM, height=len(img) * ZOOM)
        canvas.create_image(0, 0, image=state["img"], anchor="nw")
        if e:
            for (x, y), _ in e["pixels"]:
                canvas.create_rectangle(x * ZOOM - 1, y * ZOOM - 1, x * ZOOM + ZOOM, y * ZOOM + ZOOM, outline="#ff0", width=1)

    def _tmp():
        import tempfile, os
        return os.path.join(tempfile.gettempdir(), "_pf_preview.png")

    def refresh():
        state["iss"] = pr.issues()
        tree.delete(*tree.get_children())
        for i, e in enumerate(state["iss"]):
            rows = "0" if min(e["rows"]) == 0 else "2-5"
            tree.insert("", "end", iid=str(i), values=(e["name"], hexc(e["rgb"]), len(e["pixels"]), rows, hexc(e["nearest"]), f"{e['dist']:.0f}"))
        draw_pal()
        status.set(f"{len(state['iss'])} problem colour(s). Unsaved: {', '.join(sorted(pr.dirty)) or 'none'}" if state["iss"] else "No problems found. Save if you have unsaved changes: " + (", ".join(sorted(pr.dirty)) or "none"))
        draw_image(None if not state["iss"] else state["iss"][0])

    def selected():
        s = tree.selection()
        return state["iss"][int(s[0])] if s else None

    def on_select(_):
        e = selected()
        if e:
            draw_image(e)
    tree.bind("<<TreeviewSelect>>", on_select)

    def do_snap():
        e = selected()
        if e: pr.snap(e); refresh()

    def do_add():
        e = selected()
        if not e: return
        if pr.add_to_palette(e) is None:
            messagebox.showwarning("Palette full", "No spare duplicate slot in the target palette row(s). Snap instead, or free a slot by hand.")
        refresh()

    def do_auto():
        log = pr.auto(float(thr.get()))
        refresh()
        messagebox.showinfo("Auto-fix", "\n".join(log) or "Nothing to fix")

    def do_save():
        names = pr.save()
        refresh()
        messagebox.showinfo("Saved", ("Saved: " + ", ".join(names) + "\nBackups: *.png.bak") if names else "Nothing to save")

    def do_reload():
        pr.load(); refresh()

    bar = ttk.Frame(root); bar.pack(fill="x", padx=8, pady=(0, 8))
    ttk.Button(bar, text="Snap pixels to nearest", command=do_snap).pack(side="left")
    ttk.Button(bar, text="Add colour to palette", command=do_add).pack(side="left", padx=4)
    ttk.Label(bar, text="Auto threshold:").pack(side="left", padx=(12, 2))
    thr = tk.StringVar(value="12"); ttk.Entry(bar, textvariable=thr, width=4).pack(side="left")
    ttk.Button(bar, text="Auto-fix all", command=do_auto).pack(side="left", padx=4)
    ttk.Button(bar, text="Reload", command=do_reload).pack(side="right")
    ttk.Button(bar, text="Save", command=do_save).pack(side="right", padx=4)
    refresh()
    root.mainloop()


if __name__ == "__main__":
    if len(sys.argv) > 1 and sys.argv[1] in ("--auto", "--dry-run", "--fix-indexed"):
        run_cli(sys.argv[1:])
    else:
        try:
            run_gui()
        except ImportError:
            print("tkinter not available. Use: python scripts/palette_fixer.py --auto")
