#!/usr/bin/env python3
"""
Battle UI editor: browse, view and edit EVERY image in graphics/Battle_UI
(Textbox, Mega/Tera triggers, Team_Preview, Raid_Battle, Type_Highlighting, PSS_Icons ...).

  python useful_scripts/battle_ui_editor.py        (run from the project root)

* Pencil / fill / colour-replace / eyedropper, zoom, pixel + 8x8 tile grid, undo/redo.
* Indexed PNGs (grit art) keep their palette order: you pick palette entries, you can
  recolour an entry, and files are saved back as indexed PNGs.
* Textbox images are validated with the REAL build rules (same code as battle_textbox.py):
  bad pixels get a yellow outline, with Snap / Add-to-palette buttons and an Auto-build button that rebuilds Palettes.png from the images.
* "Replace image..." swaps in a new PNG of the same size. Originals are kept once as *.png.bak.
* "Build check" runs the real textbox generator on the saved files.
Needs only Python + tkinter. Must sit next to palette_fixer.py.
"""
import base64
import struct
import sys
import tempfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import palette_fixer as pf  # also locates scripts/battle_textbox.py

bt = pf.bt
UI = bt.ROOT / "graphics" / "Battle_UI"


def hexc(c):
    return "#%02X%02X%02X" % tuple(c[:3])


def parse_hex(s):
    s = s.strip().lstrip("#")
    if len(s) != 6:
        raise ValueError("use 6 hex digits, like B6A89F")
    return tuple(int(s[i:i + 2], 16) for i in (0, 2, 4)) + (255,)


def write_indexed(path, w, h, pal, px):
    def chunk(k, d):
        c = struct.pack(">I", len(d)) + k + d
        return c + struct.pack(">I", zlib.crc32(k + d) & 0xFFFFFFFF)
    plte = b"".join(bytes(c[:3]) for c in pal)
    alphas = [c[3] if len(c) > 3 else 255 for c in pal]
    while alphas and alphas[-1] == 255:
        alphas.pop()
    raw = b"".join(b"\0" + bytes(row) for row in px)
    data = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 3, 0, 0, 0))
    data += chunk(b"PLTE", plte)
    if alphas:
        data += chunk(b"tRNS", bytes(alphas))
    data += chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b"")
    Path(path).write_bytes(data)


class Doc:
    """One image. Indexed docs hold palette indexes; RGB docs hold (r,g,b,a) tuples."""

    def __init__(self, path, grid=None, tied=False):
        self.path = Path(path)
        self.name = self.path.name
        self.tied = tied  # tied = shares its pixel grid with palette_fixer.Project
        png = bt.Png(self.path)
        self.w, self.h = png.width, png.height
        self.indexed = png.ctype == 3
        self.pal = None
        if self.indexed:
            base = png.palette or [(i, i, i) for i in range(256)]
            trns = png.trns or b""
            self.pal = [tuple(c) + (trns[i] if i < len(trns) else 255,) for i, c in enumerate(base)]
            self.px = [list(r) for r in png.rows]
        elif grid is not None:
            self.px = grid
        else:
            self.px = [[tuple(png.colour(x, y)) for x in range(png.width)] for y in range(png.height)]

    def rgba(self, v):
        return self.pal[v] if self.indexed else v

    def get(self, x, y):
        return self.px[y][x]

    def put(self, x, y, v):
        old = self.px[y][x]
        self.px[y][x] = v
        return old

    def grid_rgba(self):
        return [[self.rgba(v) for v in row] for row in self.px]

    def fill_ops(self, x, y, new):
        old = self.px[y][x]
        if old == new:
            return []
        ops, stack, seen = [], [(x, y)], set()
        while stack:
            cx, cy = stack.pop()
            if (cx, cy) in seen or not (0 <= cx < self.w and 0 <= cy < self.h) or self.px[cy][cx] != old:
                continue
            seen.add((cx, cy))
            ops.append(("px", cx, cy, old, new))
            stack += [(cx + 1, cy), (cx - 1, cy), (cx, cy + 1), (cx, cy - 1)]
        return ops

    def replace_ops(self, old, new):
        if old == new:
            return []
        return [("px", x, y, old, new) for y in range(self.h) for x in range(self.w) if self.px[y][x] == old]

    def apply(self, op, undo=False):
        if op[0] == "px":
            _, x, y, old, new = op
            self.px[y][x] = old if undo else new
        else:  # ("pal", index, old, new)
            _, i, old, new = op
            self.pal[i] = old if undo else new

    def write(self):
        bak = self.path.with_suffix(".png.bak")
        if not bak.exists():
            bak.write_bytes(self.path.read_bytes())
        if self.indexed:
            write_indexed(self.path, self.w, self.h, self.pal, self.px)
        else:
            pf.write_png(self.path, self.w, self.h, self.px)

    def preview_bytes(self):
        tmp = Path(tempfile.gettempdir()) / "_bui_preview.png"
        return pf.write_png(tmp, self.w, self.h, self.grid_rgba())


def run_gui():
    import tkinter as tk
    from tkinter import ttk, messagebox, filedialog

    pr = pf.Project()
    root = tk.Tk()
    root.title("Battle UI editor")
    root.geometry("1180x720")
    S = {"doc": None, "zoom": 4, "tool": tk.StringVar(value="pencil"), "cur": None,
         "undo": [], "redo": [], "stroke": [], "photo": None, "dirty": set(), "swmap": [], "iss": [], "docs": {}}

    # ---------- layout ----------
    left = ttk.Frame(root); left.pack(side="left", fill="y", padx=(8, 4), pady=8)
    mid = ttk.Frame(root); mid.pack(side="left", fill="both", expand=True, pady=8)
    right = ttk.Frame(root); right.pack(side="left", fill="y", padx=(4, 8), pady=8)

    tree = ttk.Treeview(left, show="tree", selectmode="browse", height=30)
    tree.pack(side="left", fill="y")
    sb = ttk.Scrollbar(left, command=tree.yview); sb.pack(side="left", fill="y")
    tree.config(yscrollcommand=sb.set)

    tools = ttk.Frame(mid); tools.pack(fill="x")
    for text, val in (("Pencil", "pencil"), ("Fill", "fill"), ("Replace colour", "replace"), ("Eyedropper", "pick")):
        ttk.Radiobutton(tools, text=text, value=val, variable=S["tool"]).pack(side="left", padx=2)
    ttk.Label(tools, text="Zoom").pack(side="left", padx=(12, 2))
    zoom_var = tk.IntVar(value=4)
    ttk.Spinbox(tools, from_=1, to=16, width=3, textvariable=zoom_var, command=lambda: set_zoom()).pack(side="left")
    grid_px = tk.BooleanVar(value=False); grid_tile = tk.BooleanVar(value=True)
    ttk.Checkbutton(tools, text="Pixel grid", variable=grid_px, command=lambda: redraw()).pack(side="left", padx=6)
    ttk.Checkbutton(tools, text="8x8 tiles", variable=grid_tile, command=lambda: redraw()).pack(side="left")

    cf = ttk.Frame(mid); cf.pack(fill="both", expand=True, pady=4)
    canvas = tk.Canvas(cf, bg="#555", highlightthickness=0)
    hs = ttk.Scrollbar(cf, orient="horizontal", command=canvas.xview)
    vs = ttk.Scrollbar(cf, orient="vertical", command=canvas.yview)
    canvas.config(xscrollcommand=hs.set, yscrollcommand=vs.set)
    hs.pack(side="bottom", fill="x"); vs.pack(side="right", fill="y"); canvas.pack(side="left", fill="both", expand=True)

    status = tk.StringVar(value="Pick an image on the left.")
    ttk.Label(mid, textvariable=status, wraplength=700).pack(fill="x")
    bar = ttk.Frame(mid); bar.pack(fill="x", pady=4)

    # right panel: colours
    ttk.Label(right, text="Colours (click to select)").pack(anchor="w")
    sw = tk.Canvas(right, width=272, height=300, bg="#222", highlightthickness=0)
    sw.pack()
    cur_lbl = tk.StringVar(value="")
    ttk.Label(right, textvariable=cur_lbl).pack(anchor="w", pady=(4, 0))
    hexv = tk.StringVar()
    hrow = ttk.Frame(right); hrow.pack(fill="x")
    ttk.Entry(hrow, textvariable=hexv, width=9).pack(side="left")
    hex_btn = ttk.Button(hrow, text="Apply", command=lambda: apply_hex()); hex_btn.pack(side="left", padx=4)

    # right panel: textbox issues
    ttk.Separator(right).pack(fill="x", pady=6)
    ttk.Label(right, text="Build problems (Textbox images)").pack(anchor="w")
    itree = ttk.Treeview(right, columns=("c", "n", "d"), show="headings", height=6, selectmode="browse")
    for c, t, w in (("c", "colour", 80), ("n", "px", 40), ("d", "nearest dist", 90)):
        itree.heading(c, text=t); itree.column(c, width=w)
    itree.pack(fill="x")
    irow = ttk.Frame(right); irow.pack(fill="x", pady=2)
    ttk.Button(irow, text="Snap", command=lambda: fix("snap")).pack(side="left")
    ttk.Button(irow, text="Add to palette", command=lambda: fix("add")).pack(side="left", padx=3)
    ttk.Button(irow, text="Auto-build palettes", command=lambda: fix("auto")).pack(side="left")
    ttk.Button(right, text="Check ALL textbox images", command=lambda: check_all()).pack(fill="x", pady=2)
    ttk.Button(right, text="Auto-build Palettes.png from images", command=lambda: fix("autoall")).pack(fill="x")

    # ---------- helpers ----------
    def dirty_names():
        return S["dirty"] | {n for n in pr.dirty}

    def set_dirty(doc):
        if doc.tied:
            pr.dirty.add(doc.name)
        else:
            S["dirty"].add(doc.name)

    def tied_grid(path):
        if path.parent.resolve() != pr.folder.resolve():
            return None
        if path.name == "Palettes.png":
            return pr.pal
        return pr.imgs.get(path.name)

    def open_doc(path):
        g = tied_grid(path)
        d = S["docs"].get(path)
        if d is None:
            try:
                d = Doc(path, grid=g, tied=g is not None)
            except Exception as e:
                messagebox.showerror("Cannot open", f"{path.name}: {e}")
                return
            S["docs"][path] = d
        S.update(doc=d, undo=[], redo=[], stroke=[])
        S["cur"] = 1 if d.indexed and len(d.pal) > 1 else (0 if d.indexed else None)
        if not d.indexed:
            cols = image_colours(d)
            S["cur"] = cols[0] if cols else (0, 0, 0, 255)
        zoom_var.set(max(1, min(12, 720 // max(d.w, 1))))
        set_zoom()

    def image_colours(d):
        from collections import Counter
        return [c for c, _ in Counter(c for row in d.px for c in row).most_common()]

    def set_zoom():
        try:
            S["zoom"] = max(1, min(16, int(zoom_var.get())))
        except Exception:
            S["zoom"] = 4
        redraw()

    def refresh_issues():
        itree.delete(*itree.get_children())
        S["iss"] = []
        d = S["doc"]
        if d and d.name in pr.imgs and d.name != "Palettes.png":
            S["iss"] = pr.issues({d.name})
            for i, e in enumerate(S["iss"]):
                itree.insert("", "end", iid=str(i), values=(hexc(e["rgb"]), len(e["pixels"]), f"{hexc(e['nearest'])} / {e['dist']:.0f}"))

    def redraw():
        d = S["doc"]
        canvas.delete("all")
        if not d:
            return
        z = S["zoom"]
        refresh_issues()
        S["photo"] = tk.PhotoImage(data=base64.b64encode(d.preview_bytes())).zoom(z)
        canvas.create_image(0, 0, image=S["photo"], anchor="nw")
        canvas.config(scrollregion=(0, 0, d.w * z, d.h * z))
        if grid_px.get() and z >= 6:
            for x in range(d.w + 1):
                canvas.create_line(x * z, 0, x * z, d.h * z, fill="#777")
            for y in range(d.h + 1):
                canvas.create_line(0, y * z, d.w * z, y * z, fill="#777")
        if grid_tile.get():
            for x in range(0, d.w + 1, 8):
                canvas.create_line(x * z, 0, x * z, d.h * z, fill="#0cf", dash=(2, 4))
            for y in range(0, d.h + 1, 8):
                canvas.create_line(0, y * z, d.w * z, y * z, fill="#0cf", dash=(2, 4))
        if d.name.startswith(("Action_", "Safari_Action_")):
            canvas.create_line(112 * z, 0, 112 * z, d.h * z, fill="#f0f", width=2)  # message | buttons
        for e in S["iss"]:
            for (x, y), _ in e["pixels"]:
                canvas.create_rectangle(x * z, y * z, x * z + z, y * z + z, outline="#ff0")
        draw_swatches()
        n = len(S["iss"])
        flag = " (UNSAVED)" if d.name in dirty_names() else ""
        status.set(f"{d.path.relative_to(UI) if UI in d.path.parents else d.name}  {d.w}x{d.h}  {'indexed' if d.indexed else 'RGB'}{flag}"
                   + (f"   |   {n} build problem colour(s)" if n else ""))

    def draw_swatches():
        d = S["doc"]
        sw.delete("all"); S["swmap"] = []
        if not d:
            return
        y = 4
        def section(title, colours, vals, cols=16, size=16):
            nonlocal y
            sw.create_text(2, y, text=title, anchor="nw", fill="#ccc"); y += 16
            for i, (c, v) in enumerate(zip(colours, vals)):
                x0, y0 = (i % cols) * size + 2, y + (i // cols) * size
                sw.create_rectangle(x0, y0, x0 + size - 1, y0 + size - 1, fill=hexc(c), outline="#000")
                S["swmap"].append((x0, y0, x0 + size - 1, y0 + size - 1, v))
                if v == S["cur"]:
                    sw.create_rectangle(x0 - 1, y0 - 1, x0 + size, y0 + size, outline="#fff", width=2)
            y += ((len(colours) + cols - 1) // cols) * size + 6
        if d.indexed:
            section("Palette (slot = index)", d.pal, list(range(len(d.pal))))
        else:
            if d.name in pr.imgs and d.name != "Palettes.png":
                flat = [c for r in range(6) for c in pr.pal[r]]
                section("Palettes.png rows 0-5", flat, flat)
            cols = image_colours(d)[:96]
            section("Colours used in this image", cols, cols)
        sw.config(scrollregion=(0, 0, 272, y))
        cv = S["cur"]
        if cv is None:
            cur_lbl.set("")
        else:
            c = d.rgba(cv)
            cur_lbl.set(f"Selected: {'slot %d  ' % cv if d.indexed else ''}{hexc(c)}")
            hexv.set(hexc(c)[1:])
        hex_btn.config(text="Recolour slot" if d.indexed else "Use colour")

    def sw_click(ev):
        for x0, y0, x1, y1, v in S["swmap"]:
            if x0 <= ev.x <= x1 and y0 <= sw.canvasy(ev.y) <= y1:
                S["cur"] = v; draw_swatches(); return
    sw.bind("<Button-1>", sw_click)

    def apply_hex():
        d = S["doc"]
        if not d:
            return
        try:
            c = parse_hex(hexv.get())
        except ValueError as e:
            messagebox.showerror("Colour", str(e)); return
        if d.indexed:
            i = S["cur"]
            op = ("pal", i, d.pal[i], c[:3] + (d.pal[i][3],))
            d.apply(op); S["undo"].append([op]); S["redo"].clear(); set_dirty(d)
        else:
            S["cur"] = c
        redraw()

    def pix(ev):
        d = S["doc"]
        z = S["zoom"]
        x, y = int(canvas.canvasx(ev.x) // z), int(canvas.canvasy(ev.y) // z)
        return (x, y) if d and 0 <= x < d.w and 0 <= y < d.h else None

    def commit(ops):
        d = S["doc"]
        if ops:
            S["undo"].append(ops); S["redo"].clear(); set_dirty(d)
        redraw()

    def paint(ev):
        d, p = S["doc"], pix(ev)
        if not d or not p or S["cur"] is None:
            return
        x, y = p
        old = d.get(x, y)
        if old != S["cur"]:
            d.put(x, y, S["cur"])
            S["stroke"].append(("px", x, y, old, S["cur"]))
            z = S["zoom"]
            canvas.create_rectangle(x * z, y * z, x * z + z, y * z + z, fill=hexc(d.rgba(S["cur"])), outline="")

    def press(ev):
        d, p = S["doc"], pix(ev)
        if not d or not p:
            return
        t = S["tool"].get()
        S["stroke"] = []
        if t == "pencil":
            paint(ev)
        elif t == "fill" and S["cur"] is not None:
            ops = d.fill_ops(p[0], p[1], S["cur"])
            for o in ops: d.apply(o)
            commit(ops)
        elif t == "replace" and S["cur"] is not None:
            ops = d.replace_ops(d.get(*p), S["cur"])
            for o in ops: d.apply(o)
            commit(ops)
        elif t == "pick":
            S["cur"] = d.get(*p); draw_swatches()

    def release(ev):
        if S["stroke"]:
            ops, S["stroke"] = S["stroke"], []
            commit(ops)

    def pick_right(ev):
        d, p = S["doc"], pix(ev)
        if d and p:
            S["cur"] = d.get(*p); draw_swatches()

    canvas.bind("<Button-1>", press)
    canvas.bind("<B1-Motion>", lambda e: S["tool"].get() == "pencil" and paint(e))
    canvas.bind("<ButtonRelease-1>", release)
    canvas.bind("<Button-3>", pick_right); canvas.bind("<Button-2>", pick_right)

    def undo(redo=False):
        d = S["doc"]
        src, dst = (S["redo"], S["undo"]) if redo else (S["undo"], S["redo"])
        if not d or not src:
            return
        ops = src.pop()
        for o in (ops if redo else reversed(ops)):
            d.apply(o, undo=not redo)
        dst.append(ops); set_dirty(d); redraw()
    root.bind("<Control-z>", lambda e: undo()); root.bind("<Control-y>", lambda e: undo(True))
    root.bind("<Control-s>", lambda e: save())

    # ---------- textbox fixing ----------
    def clear_history():
        S["undo"].clear(); S["redo"].clear()

    def show_fix_result(log):
        if not log:
            messagebox.showinfo("Auto-build palettes", "Palettes.png already matches your images. Nothing to change.")
            return
        text = "\n".join(log[:40]) + (f"\n... and {len(log) - 40} more" if len(log) > 40 else "")
        text += "\n\nNot saved yet. Press Save (Ctrl+S) to write the files."
        failed = any(line.startswith(("UNRESOLVED", "BUILD CHECK")) for line in log)
        (messagebox.showwarning if failed else messagebox.showinfo)("Auto-build palettes", text)

    def fix(mode):
        d = S["doc"]
        if mode in ("autoall", "auto"):
            log = pr.auto(12)
            clear_history(); redraw()
            show_fix_result(log)
            return
        if not d or d.name not in pr.imgs:
            return
        sel = itree.selection()
        if not sel:
            messagebox.showinfo("Select one", "Select a problem colour in the list first."); return
        e = S["iss"][int(sel[0])]
        if mode == "snap":
            pr.snap(e)
        elif pr.add_to_palette(e) is None:
            messagebox.showwarning("Palette full", "No spare duplicate slot. Snap instead, or free a slot in Palettes.png by hand.")
        clear_history(); redraw()

    def check_all():
        iss = pr.issues()
        per = {}
        for e in iss:
            per[e["name"]] = per.get(e["name"], 0) + 1
        messagebox.showinfo("Textbox check", "\n".join(f"{n}: {c} problem colour(s)" for n, c in sorted(per.items())) or "All textbox images fit Palettes.png")

    # ---------- file ops ----------
    def save():
        names = []
        for n in sorted(pr.dirty):
            names.append(n)
        pr.save()
        d = S["doc"]
        for p, dd in list(S["docs"].items()):
            if dd.name in S["dirty"] and not dd.tied:
                dd.write()
                names.append(dd.name)
        S["dirty"].clear()
        redraw()
        messagebox.showinfo("Saved", ("Saved: " + ", ".join(names) + "\nBackups: *.png.bak (first save only)") if names else "Nothing to save")

    def reload_file():
        d = S["doc"]
        if not d:
            return
        if d.tied:
            pr.load()
            S["docs"] = {k: v for k, v in S["docs"].items() if not v.tied}
        S["docs"].pop(d.path, None)
        S["dirty"].discard(d.name)
        open_doc(d.path)

    def replace_image():
        d = S["doc"]
        if not d:
            return
        f = filedialog.askopenfilename(title="Choose replacement PNG", filetypes=[("PNG", "*.png")])
        if not f:
            return
        try:
            n = Doc(f)
        except Exception as e:
            messagebox.showerror("Cannot read", str(e)); return
        if (n.w, n.h) != (d.w, d.h):
            messagebox.showerror("Wrong size", f"Need {d.w}x{d.h}, picked image is {n.w}x{n.h}."); return
        if n.indexed != d.indexed:
            messagebox.showerror("Wrong type", f"This file is {'indexed' if d.indexed else 'RGB'}, picked image is {'indexed' if n.indexed else 'RGB'}."); return
        if d.indexed:
            d.pal, d.px = n.pal, n.px
        else:
            for y in range(d.h):
                d.px[y][:] = n.px[y]
        clear_history(); set_dirty(d); redraw()

    def run_build_check():
        if dirty_names() and not messagebox.askyesno("Unsaved changes", "The build check reads files from disk. Continue without saving?"):
            return
        try:
            bt.generate()
            messagebox.showinfo("Build check", "Textbox build check passed.")
        except bt.BuildError as e:
            messagebox.showerror("Build check failed", str(e))

    ttk.Button(bar, text="Save (Ctrl+S)", command=save).pack(side="left")
    ttk.Button(bar, text="Undo", command=undo).pack(side="left", padx=4)
    ttk.Button(bar, text="Redo", command=lambda: undo(True)).pack(side="left")
    ttk.Button(bar, text="Replace image...", command=replace_image).pack(side="left", padx=12)
    ttk.Button(bar, text="Reload from disk", command=reload_file).pack(side="left")
    ttk.Button(bar, text="Textbox build check", command=run_build_check).pack(side="right")

    # ---------- file tree ----------
    all_files = sorted(UI.rglob("*.png"))
    nodes = {}
    for p in all_files:
        parent = ""
        for part in p.relative_to(UI).parts[:-1]:
            key = (parent, part)
            if key not in nodes:
                nodes[key] = tree.insert(parent, "end", text=part, open=(part == "Textbox"))
            parent = nodes[key]
        tree.insert(parent, "end", iid=str(p), text=p.name)

    def on_tree(_):
        s = tree.selection()
        if s and Path(s[0]).suffix == ".png":
            open_doc(Path(s[0]))
    tree.bind("<<TreeviewSelect>>", on_tree)
    root.mainloop()


if __name__ == "__main__":
    try:
        import tkinter  # noqa: F401
    except ImportError:
        sys.exit("tkinter is not installed. On Windows, reinstall Python with 'tcl/tk and IDLE' ticked.")
    run_gui()
