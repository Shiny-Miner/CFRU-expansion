# Music Expansion

Adds songs **without replacing any vanilla music**. The song table is moved to a bigger one
(`src/Tables/song_table_expanded.c`) and the five places in the m4a code that load it are repointed
(`repointall`). Songs come in *packs* that can be switched on and off in `src/config.h`.

| Pack   | Switch              | IDs        | Songs | Source |
|--------|---------------------|------------|-------|--------|
| BW     | `MUSIC_PACK_BW`     | 347-602    | 190   | `useful_scripts/bw_songs.zip` (voicegroups 274-280 in `assembly/`) |
| HGSS   | `MUSIC_PACK_HGSS`   | 603-858    | 176   | CyanSMP64 NDS music branch |
| DPPT   | `MUSIC_PACK_DPPT`   | 859-1114   | 188   | same (Diamond/Pearl + Platinum) |
| RSE    | `MUSIC_PACK_RSE`    | 1115-1370  | 133   | same branch's Emerald BGMs, renamed `mus_rse_*` |
| CUSTOM | `MUSIC_PACK_CUSTOM` | 1371-1626  | yours | `audio/music_packs/CUSTOM/` |

IDs are fixed. Turning a pack on/off never changes another pack's IDs. Full lists: `audio/music_packs/<PACK>/ids.txt`
and `include/constants/music_packs.h` (e.g. `BGM_BW_NUVEMA`).

## Switches (src/config.h)
`MUSIC_EXPANSION` must be on for any pack. `MUSIC_EXPANSION_SONGS` is the table size (max ID = size-1).
A disabled pack is not built at all (its songs, voicegroups and samples stay out of the ROM).
Approx. size when enabled: HGSS 1.4 MB, DPPT 1.7 MB, RSE 1.1 MB (BW's voice data is always built).

## Where things live
- `audio/music_packs/<PACK>/<song>.mid` + `<song>_flags.txt` -> converted by `build.py` (mid2agb). The song label is the file name.
- `assembly/music_packs/<PACK>/<pack>_voices.s` -> that pack's voicegroups, key split tables and samples.
  Everything is prefixed (`hgss_voicegroup229`, `rse_voicegroup011` ...) so packs never clash. Samples are `samples/*.pcm`
  (8-bit signed, header words are in the .s). Shared macros: `assembly/music_voice_macros.inc`.
- `songs` -> `<id> <song label>` lines (inside `#ifdef MUSIC_PACK_x`). `insert.py` writes the table pointer for each.
- `-G hgss_voicegroup229` in a flags file picks the voicegroup (a name or a number both work).

## Adding your own song
1. Put `my_song.mid` and `my_song_flags.txt` (e.g. `-E -R50 -G hgss_voicegroup229 -V080`) in `audio/music_packs/CUSTOM/`
   (any enabled pack's voicegroups can be used; BW groups are `voicegroup274`-`280`).
2. In `songs`, inside the `MUSIC_PACK_CUSTOM` block add `1371 my_song`.
3. Enable `MUSIC_PACK_CUSTOM`, rebuild, and use `playbgm 1371 0` or `m4aSongNumStart(1371)`.

## Testing in game
Debug menu (R + START in the overworld) -> Sound -> Music. The number is typed in **decimal** (the hex value is shown
next to it). Every ID up to `MUSIC_EXPANSION_SONGS - 1` is accepted.

## Notes
- The 347 vanilla table entries in `song_table_expanded.c` were copied from a clean FireRed (BPRE) ROM.
- RSE songs use Emerald voicegroups; some Emerald loops/samples may sound slightly different from the real game.
