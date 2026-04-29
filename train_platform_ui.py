"""
Train Platform Scheduling System - Tkinter Frontend
Connects to the C++ backend via subprocess calls.
The C++ executable is expected at: ./train_system (Linux/macOS) or ./train_system.exe (Windows)
Files used: trains.txt, allocation.txt (same directory as the executable)
"""

import tkinter as tk
from tkinter import ttk, messagebox, simpledialog
import subprocess
import os
import sys
import platform
import threading
from datetime import datetime

# ─────────────────────────────────────────────
# CONFIG
# ─────────────────────────────────────────────
BASE_DIR   = os.path.dirname(os.path.abspath(__file__))
_system    = platform.system()
EXE_NAME   = os.path.join(BASE_DIR, "train_system.exe" if _system == "Windows" else "train_system")
TRAINS_TXT = os.path.join(BASE_DIR, "trains.txt")
ALLOC_TXT  = os.path.join(BASE_DIR, "allocation.txt")

# ─────────────────────────────────────────────
# PALETTE  (dark industrial / railway-board)
# ─────────────────────────────────────────────
BG          = "#0F1117"
PANEL       = "#181C27"
CARD        = "#1E2335"
BORDER      = "#2B3050"
ACCENT      = "#F5A623"   # amber signal
ACCENT2     = "#4ECDC4"   # teal
RED         = "#FF5555"
GREEN       = "#50FA7B"
TEXT        = "#E8EAF0"
MUTED       = "#6B7280"
HEADER_BG   = "#141828"

_MONO_FONT  = "Courier New" if _system == "Windows" else ("Courier" if _system == "Darwin" else "DejaVu Sans Mono")
FONT_TITLE  = (_MONO_FONT, 22, "bold")
FONT_MONO   = (_MONO_FONT, 11)
FONT_MONO_S = (_MONO_FONT, 10)
FONT_LABEL  = (_MONO_FONT, 10, "bold")
FONT_BTN    = (_MONO_FONT, 10, "bold")
FONT_STATUS = (_MONO_FONT, 9)

# ─────────────────────────────────────────────
# FILE HELPERS  (direct file reading)
# ─────────────────────────────────────────────

def read_trains_txt():
    """Returns list of dicts from trains.txt"""
    trains = []
    try:
        with open(TRAINS_TXT) as f:
            lines = [l.strip() for l in f if l.strip()]
        if not lines:
            return trains
        count = int(lines[0])
        for i in range(1, count + 1):
            if i < len(lines):
                parts = lines[i].split()
                if len(parts) >= 3:
                    trains.append({"id": parts[0], "arrival": parts[1], "departure": parts[2]})
    except Exception:
        pass
    return trains


def read_alloc_txt():
    """Returns (min_platforms, list of dicts) from allocation.txt"""
    trains = []
    min_p  = 0
    try:
        with open(ALLOC_TXT) as f:
            lines = [l.strip() for l in f if l.strip() and not l.startswith("#")]
        i = 0
        while i < len(lines):
            if lines[i].startswith("MIN_PLATFORMS"):
                min_p = int(lines[i].split()[1])
                i += 1
                continue
            try:
                count = int(lines[i])
                i += 1
                for _ in range(count):
                    if i < len(lines):
                        parts = lines[i].split()
                        if len(parts) >= 4:
                            trains.append({
                                "id": parts[0],
                                "arrival": parts[1],
                                "departure": parts[2],
                                "platform": parts[3]
                            })
                        i += 1
                break
            except ValueError:
                i += 1
    except Exception:
        pass
    return min_p, trains


def write_trains_txt(trains):
    """Write list of dicts to trains.txt"""
    with open(TRAINS_TXT, "w") as f:
        f.write(f"{len(trains)}\n")
        for t in trains:
            f.write(f"{t['id']} {t['arrival']} {t['departure']}\n")


def write_alloc_txt(min_p, trains):
    """Write allocation data to allocation.txt"""
    with open(ALLOC_TXT, "w") as f:
        f.write("# TrainID  Arrival  Departure  Platform\n")
        f.write(f"MIN_PLATFORMS {min_p}\n")
        f.write(f"{len(trains)}\n")
        for t in trains:
            f.write(f"{t['id']} {t['arrival']} {t['departure']} {t['platform']}\n")


def time_to_min(hhmm):
    h, m = map(int, hhmm.split(":"))
    return h * 60 + m


def min_to_time(mins):
    return f"{mins // 60:02d}:{mins % 60:02d}"


def validate_time(s):
    try:
        if len(s) != 5 or s[2] != ":":
            return False
        h, m = int(s[:2]), int(s[3:])
        return 0 <= h <= 23 and 0 <= m <= 59
    except Exception:
        return False


def validate_train_entry(tid, arr, dep):
    if not tid.strip():
        return "Train ID cannot be empty."
    if not validate_time(arr):
        return f"Invalid arrival time '{arr}'. Use HH:MM (e.g. 09:30)."
    if not validate_time(dep):
        return f"Invalid departure time '{dep}'. Use HH:MM (e.g. 11:00)."
    if time_to_min(dep) <= time_to_min(arr):
        return "Departure must be strictly after arrival."
    return None


# ─────────────────────────────────────────────
# Python mirror logic removed in favor of C++ backend
# ─────────────────────────────────────────────
# ─────────────────────────────────────────────
# MAIN APPLICATION
# ─────────────────────────────────────────────

class TrainApp(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Train Platform Scheduling System")
        self.geometry("1200x750")
        self.minsize(900, 600)
        self.configure(bg=BG)

        self._setup_styles()
        self._build_ui()
        self.refresh_all()

    # ──────────────────────────────────────────
    # STYLES
    # ──────────────────────────────────────────
    def _setup_styles(self):
        s = ttk.Style(self)
        s.theme_use("clam")

        s.configure("TFrame", background=BG)
        s.configure("Card.TFrame", background=CARD)
        s.configure("Panel.TFrame", background=PANEL)
        s.configure("Header.TFrame", background=HEADER_BG)

        s.configure("TLabel", background=BG, foreground=TEXT, font=FONT_MONO_S)
        s.configure("Header.TLabel", background=HEADER_BG, foreground=ACCENT, font=FONT_TITLE)
        s.configure("Card.TLabel", background=CARD, foreground=TEXT, font=FONT_MONO_S)
        s.configure("Muted.TLabel", background=CARD, foreground=MUTED, font=FONT_STATUS)
        s.configure("Accent.TLabel", background=CARD, foreground=ACCENT, font=FONT_LABEL)
        s.configure("Green.TLabel", background=CARD, foreground=GREEN, font=FONT_LABEL)
        s.configure("Red.TLabel", background=CARD, foreground=RED, font=FONT_LABEL)

        s.configure("Treeview",
            background=PANEL,
            foreground=TEXT,
            fieldbackground=PANEL,
            borderwidth=0,
            rowheight=26,
            font=FONT_MONO_S)
        s.configure("Treeview.Heading",
            background=HEADER_BG,
            foreground=ACCENT,
            font=FONT_LABEL,
            relief="flat")
        s.map("Treeview",
            background=[("selected", BORDER)],
            foreground=[("selected", ACCENT)])

        s.configure("TEntry",
            fieldbackground=BORDER,
            foreground=TEXT,
            insertcolor=ACCENT,
            relief="flat",
            font=FONT_MONO)
        s.map("TEntry", fieldbackground=[("focus", "#343858")])

        s.configure("TButton",
            background=BORDER,
            foreground=TEXT,
            relief="flat",
            font=FONT_BTN,
            borderwidth=0,
            padding=(8, 5))
        s.map("TButton",
            background=[("active", ACCENT), ("pressed", "#c48200")],
            foreground=[("active", "#000")])

        s.configure("Accent.TButton",
            background=ACCENT,
            foreground="#000",
            font=FONT_BTN,
            borderwidth=0,
            padding=(10, 6))
        s.map("Accent.TButton",
            background=[("active", "#ffc055"), ("pressed", "#c48200")])

        s.configure("Danger.TButton",
            background="#4a1c1c",
            foreground=RED,
            font=FONT_BTN,
            borderwidth=0,
            padding=(8, 5))
        s.map("Danger.TButton",
            background=[("active", RED)],
            foreground=[("active", "#000")])

        s.configure("TNotebook", background=BG, borderwidth=0)
        s.configure("TNotebook.Tab",
            background=PANEL,
            foreground=MUTED,
            font=FONT_LABEL,
            padding=(14, 7))
        s.map("TNotebook.Tab",
            background=[("selected", CARD)],
            foreground=[("selected", ACCENT)])

        s.configure("Horizontal.TProgressbar",
            troughcolor=BORDER,
            background=ACCENT,
            thickness=4)

    # ──────────────────────────────────────────
    # BUILD UI SKELETON
    # ──────────────────────────────────────────
    def _build_ui(self):
        # Header
        hdr = ttk.Frame(self, style="Header.TFrame", height=58)
        hdr.pack(fill="x")
        hdr.pack_propagate(False)

        tk.Label(hdr, text="🚆 TRAIN PLATFORM SCHEDULING SYSTEM",
                 bg=HEADER_BG, fg=ACCENT,
                 font=(_MONO_FONT, 15, "bold")).pack(side="left", padx=20, pady=10)

        self.clock_lbl = tk.Label(hdr, text="", bg=HEADER_BG, fg=MUTED,
                                  font=(_MONO_FONT, 10))
        self.clock_lbl.pack(side="right", padx=20)
        self._tick_clock()

        # Status bar
        self.status_var = tk.StringVar(value="Ready.")
        sb = tk.Frame(self, bg=HEADER_BG, height=22)
        sb.pack(fill="x", side="bottom")
        tk.Label(sb, textvariable=self.status_var,
                 bg=HEADER_BG, fg=MUTED,
                 font=FONT_STATUS).pack(side="left", padx=12)

        # Main layout
        main = ttk.Frame(self, style="TFrame")
        main.pack(fill="both", expand=True)

        # Left sidebar
        sidebar = tk.Frame(main, bg=PANEL, width=220)
        sidebar.pack(side="left", fill="y", padx=0, pady=0)
        sidebar.pack_propagate(False)
        self._build_sidebar(sidebar)

        # Right content
        content = ttk.Frame(main, style="TFrame")
        content.pack(side="left", fill="both", expand=True, padx=6, pady=6)

        self.nb = ttk.Notebook(content)
        self.nb.pack(fill="both", expand=True)

        self._build_tab_trains()
        self._build_tab_schedule()
        self._build_tab_query()
        self._build_tab_delay()
        self._build_tab_add_train()

    # ──────────────────────────────────────────
    # SIDEBAR
    # ──────────────────────────────────────────
    def _build_sidebar(self, parent):
        tk.Label(parent, text="QUICK ACTIONS",
                 bg=PANEL, fg=MUTED,
                 font=(_MONO_FONT, 8, "bold")).pack(pady=(16, 4), padx=16, anchor="w")

        actions = [
            ("➕  Add Trains",       self._quick_add_trains),
            ("⚙️  Run Allocation",   self._quick_allocate),
            ("🔄  Refresh All",      self.refresh_all),
            ("📋  View Schedule",    lambda: self.nb.select(1)),
            ("🔍  Query Time",       lambda: self.nb.select(2)),
            ("⏱  Apply Delay",      lambda: self.nb.select(3)),
            ("🚉  Add New Train",    lambda: self.nb.select(4)),
        ]

        for label, cmd in actions:
            btn = tk.Button(parent, text=label,
                            bg=CARD, fg=TEXT,
                            activebackground=ACCENT, activeforeground="#000",
                            relief="flat", anchor="w",
                            font=(_MONO_FONT, 10),
                            padx=16, pady=7,
                            cursor="hand2",
                            command=cmd)
            btn.pack(fill="x", pady=1, padx=6)

        # Stats card
        tk.Label(parent, text="STATISTICS",
                 bg=PANEL, fg=MUTED,
                 font=(_MONO_FONT, 8, "bold")).pack(pady=(20, 4), padx=16, anchor="w")

        stats_frame = tk.Frame(parent, bg=CARD, relief="flat")
        stats_frame.pack(fill="x", padx=6, pady=2)

        self.stat_trains = self._stat_row(stats_frame, "Trains", "0")
        self.stat_platforms = self._stat_row(stats_frame, "Platforms", "0")
        self.stat_busy = self._stat_row(stats_frame, "Busy Now", "—")

    def _stat_row(self, parent, label, value):
        row = tk.Frame(parent, bg=CARD)
        row.pack(fill="x", padx=10, pady=3)
        tk.Label(row, text=label, bg=CARD, fg=MUTED,
                 font=(_MONO_FONT, 9)).pack(side="left")
        val_lbl = tk.Label(row, text=value, bg=CARD, fg=ACCENT,
                           font=(_MONO_FONT, 10, "bold"))
        val_lbl.pack(side="right")
        return val_lbl

    # ──────────────────────────────────────────
    # TAB 1 – TRAINS INPUT
    # ──────────────────────────────────────────
    def _build_tab_trains(self):
        tab = ttk.Frame(self.nb, style="TFrame")
        self.nb.add(tab, text=" 1. Enter Trains ")

        top = ttk.Frame(tab, style="Card.TFrame")
        top.pack(fill="x", padx=8, pady=8)

        ttk.Label(top, text="ADD TRAIN", style="Accent.TLabel").pack(anchor="w", padx=12, pady=(8, 0))
        ttk.Label(top, text="Enter details below. Times must be in HH:MM format (24-hr).",
                  style="Muted.TLabel").pack(anchor="w", padx=12, pady=(0, 8))

        form = ttk.Frame(top, style="Card.TFrame")
        form.pack(fill="x", padx=12, pady=4)

        fields = [("Train ID", "e.g. T1 or Express_101"),
                  ("Arrival Time", "HH:MM  e.g. 09:00"),
                  ("Departure Time", "HH:MM  e.g. 11:30")]

        self.train_entries = []
        for i, (lbl, ph) in enumerate(fields):
            ttk.Label(form, text=lbl, style="Card.TLabel",
                      font=FONT_LABEL).grid(row=0, column=i * 2, padx=(0, 4), pady=6, sticky="w")
            e = ttk.Entry(form, width=18)
            e.insert(0, ph)
            e.config(foreground=MUTED)
            self._placeholder(e, ph)
            e.grid(row=0, column=i * 2 + 1, padx=(0, 16), pady=6)
            self.train_entries.append(e)

        ttk.Button(form, text="ADD TRAIN →", style="Accent.TButton",
                   command=self._add_train_to_list).grid(row=0, column=6, padx=4)

        # Table
        tbl_frame = ttk.Frame(tab, style="TFrame")
        tbl_frame.pack(fill="both", expand=True, padx=8, pady=(0, 8))

        cols = ("Train ID", "Arrival", "Departure")
        self.trains_tree = self._make_tree(tbl_frame, cols, tag_col=None)

        # Bottom buttons
        btn_row = ttk.Frame(tab, style="TFrame")
        btn_row.pack(fill="x", padx=8, pady=4)
        ttk.Button(btn_row, text="💾 Save trains.txt",
                   command=self._save_trains_txt).pack(side="left", padx=4)
        ttk.Button(btn_row, text="🗑 Remove Selected",
                   style="Danger.TButton",
                   command=self._remove_selected_train).pack(side="left", padx=4)
        ttk.Button(btn_row, text="⚙️ Run Allocation (Option 2)",
                   style="Accent.TButton",
                   command=self._quick_allocate).pack(side="right", padx=4)

        self._pending_trains = []   # buffer before save

    # ──────────────────────────────────────────
    # TAB 2 – SCHEDULE VIEW
    # ──────────────────────────────────────────
    def _build_tab_schedule(self):
        tab = ttk.Frame(self.nb, style="TFrame")
        self.nb.add(tab, text=" 2. View Schedule ")

        info_row = ttk.Frame(tab, style="Card.TFrame")
        info_row.pack(fill="x", padx=8, pady=8)

        ttk.Label(info_row, text="CURRENT ALLOCATION (allocation.txt)",
                  style="Accent.TLabel").pack(side="left", padx=12, pady=8)

        self.min_platforms_lbl = ttk.Label(info_row,
                                           text="Min Platforms: —",
                                           style="Green.TLabel")
        self.min_platforms_lbl.pack(side="right", padx=12)

        cols = ("Train ID", "Arrival", "Departure", "Platform")
        self.sched_tree = self._make_tree(tab, cols, tag_col="Platform")

        btn_row = ttk.Frame(tab, style="TFrame")
        btn_row.pack(fill="x", padx=8, pady=4)
        ttk.Button(btn_row, text="🔄 Refresh",
                   command=self.refresh_all).pack(side="left", padx=4)
        ttk.Button(btn_row, text="📊 Platform Timeline",
                   command=self._show_timeline).pack(side="left", padx=4)

    # ──────────────────────────────────────────
    # TAB 3 – QUERY
    # ──────────────────────────────────────────
    def _build_tab_query(self):
        tab = ttk.Frame(self.nb, style="TFrame")
        self.nb.add(tab, text=" 3. Query Time ")

        top = ttk.Frame(tab, style="Card.TFrame")
        top.pack(fill="x", padx=8, pady=8)

        ttk.Label(top, text="PLATFORM STATUS AT TIME",
                  style="Accent.TLabel").pack(anchor="w", padx=12, pady=(8, 2))
        ttk.Label(top,
                  text="Shows which platforms are occupied or free at a given time.",
                  style="Muted.TLabel").pack(anchor="w", padx=12, pady=(0, 8))

        form = ttk.Frame(top, style="Card.TFrame")
        form.pack(fill="x", padx=12, pady=4)
        ttk.Label(form, text="Query Time:", style="Card.TLabel",
                  font=FONT_LABEL).pack(side="left", padx=(0, 8))
        self.query_time_entry = ttk.Entry(form, width=10)
        self.query_time_entry.insert(0, "10:00")
        self.query_time_entry.pack(side="left")
        ttk.Button(form, text="QUERY →", style="Accent.TButton",
                   command=self._run_query).pack(side="left", padx=10)

        # Results
        results_pane = ttk.Frame(tab, style="TFrame")
        results_pane.pack(fill="both", expand=True, padx=8, pady=(0, 8))

        # Occupied
        left = ttk.Frame(results_pane, style="Card.TFrame")
        left.pack(side="left", fill="both", expand=True, padx=(0, 4))
        ttk.Label(left, text="🔴  OCCUPIED", style="Accent.TLabel").pack(anchor="w", padx=8, pady=(8, 2))
        self.occupied_tree = self._make_tree(left,
            ("Platform", "Train ID", "Arrival", "Departure"), tag_col=None, height=8)

        right = ttk.Frame(results_pane, style="Card.TFrame")
        right.pack(side="left", fill="both", expand=True, padx=(4, 0))
        ttk.Label(right, text="🟢  FREE", style="Green.TLabel").pack(anchor="w", padx=8, pady=(8, 2))
        self.free_list = tk.Listbox(right,
                                    bg=PANEL, fg=GREEN,
                                    selectbackground=BORDER,
                                    font=FONT_MONO,
                                    relief="flat", bd=0,
                                    highlightthickness=0)
        self.free_list.pack(fill="both", expand=True, padx=8, pady=(0, 8))

        self.query_summary_lbl = ttk.Label(tab, text="", style="Muted.TLabel")
        self.query_summary_lbl.pack(anchor="w", padx=16, pady=4)

    # ──────────────────────────────────────────
    # TAB 4 – DELAY
    # ──────────────────────────────────────────
    def _build_tab_delay(self):
        tab = ttk.Frame(self.nb, style="TFrame")
        self.nb.add(tab, text=" 4. Apply Delay ")

        top = ttk.Frame(tab, style="Card.TFrame")
        top.pack(fill="x", padx=8, pady=8)

        ttk.Label(top, text="APPLY DELAY TO TRAIN",
                  style="Accent.TLabel").pack(anchor="w", padx=12, pady=(8, 2))
        ttk.Label(top,
                  text="Extends a train's departure time. Conflicts are auto-resolved via reallocation.",
                  style="Muted.TLabel").pack(anchor="w", padx=12, pady=(0, 8))

        form = ttk.Frame(top, style="Card.TFrame")
        form.pack(fill="x", padx=12, pady=4)

        ttk.Label(form, text="Train ID:", style="Card.TLabel",
                  font=FONT_LABEL).grid(row=0, column=0, padx=(0, 8), pady=4)
        self.delay_id_entry = ttk.Entry(form, width=14)
        self.delay_id_entry.grid(row=0, column=1, padx=(0, 20))

        ttk.Label(form, text="Delay (minutes):", style="Card.TLabel",
                  font=FONT_LABEL).grid(row=0, column=2, padx=(0, 8))
        self.delay_min_entry = ttk.Entry(form, width=8)
        self.delay_min_entry.grid(row=0, column=3, padx=(0, 20))

        ttk.Button(form, text="APPLY DELAY →", style="Accent.TButton",
                   command=self._apply_delay).grid(row=0, column=4)

        # Log
        log_frame = ttk.Frame(tab, style="Card.TFrame")
        log_frame.pack(fill="both", expand=True, padx=8, pady=(0, 8))
        ttk.Label(log_frame, text="OPERATION LOG", style="Muted.TLabel").pack(anchor="w", padx=8, pady=(6, 2))

        self.delay_log = tk.Text(log_frame,
                                 bg=PANEL, fg=TEXT,
                                 insertbackground=ACCENT,
                                 font=FONT_MONO_S,
                                 relief="flat", bd=0,
                                 state="disabled",
                                 highlightthickness=0,
                                 wrap="word")
        self.delay_log.pack(fill="both", expand=True, padx=8, pady=(0, 8))
        self.delay_log.tag_config("ok", foreground=GREEN)
        self.delay_log.tag_config("err", foreground=RED)
        self.delay_log.tag_config("info", foreground=ACCENT)

    # ──────────────────────────────────────────
    # TAB 5 – ADD TRAIN
    # ──────────────────────────────────────────
    def _build_tab_add_train(self):
        tab = ttk.Frame(self.nb, style="TFrame")
        self.nb.add(tab, text=" 5. Add New Train ")

        top = ttk.Frame(tab, style="Card.TFrame")
        top.pack(fill="x", padx=8, pady=8)

        ttk.Label(top, text="ADD TRAIN TO LIVE SCHEDULE",
                  style="Accent.TLabel").pack(anchor="w", padx=12, pady=(8, 2))
        ttk.Label(top,
                  text="Inserts a new train into the existing schedule without resetting it.",
                  style="Muted.TLabel").pack(anchor="w", padx=12, pady=(0, 8))

        form = ttk.Frame(top, style="Card.TFrame")
        form.pack(fill="x", padx=12, pady=4)

        labels = [("Train ID", 10), ("Arrival Time", 10), ("Departure Time", 10)]
        self.add_entries = []
        for i, (lbl, w) in enumerate(labels):
            ttk.Label(form, text=lbl, style="Card.TLabel",
                      font=FONT_LABEL).grid(row=0, column=i * 2, padx=(0, 6))
            e = ttk.Entry(form, width=w)
            e.grid(row=0, column=i * 2 + 1, padx=(0, 16))
            self.add_entries.append(e)

        ttk.Button(form, text="ADD TO SCHEDULE →", style="Accent.TButton",
                   command=self._add_to_schedule).grid(row=0, column=6)

        # Result log
        log_frame = ttk.Frame(tab, style="Card.TFrame")
        log_frame.pack(fill="both", expand=True, padx=8, pady=(0, 8))
        ttk.Label(log_frame, text="RESULT", style="Muted.TLabel").pack(anchor="w", padx=8, pady=(6, 2))

        self.add_log = tk.Text(log_frame,
                               bg=PANEL, fg=TEXT,
                               insertbackground=ACCENT,
                               font=FONT_MONO_S,
                               relief="flat", bd=0,
                               state="disabled",
                               highlightthickness=0,
                               wrap="word")
        self.add_log.pack(fill="both", expand=True, padx=8, pady=(0, 8))
        self.add_log.tag_config("ok", foreground=GREEN)
        self.add_log.tag_config("err", foreground=RED)
        self.add_log.tag_config("info", foreground=ACCENT)

    # ──────────────────────────────────────────
    # HELPERS
    # ──────────────────────────────────────────
    def _make_tree(self, parent, cols, tag_col=None, height=12):
        frame = ttk.Frame(parent, style="TFrame")
        frame.pack(fill="both", expand=True, padx=8, pady=4)

        sb = ttk.Scrollbar(frame, orient="vertical")
        tree = ttk.Treeview(frame, columns=cols, show="headings",
                            height=height, yscrollcommand=sb.set)
        sb.config(command=tree.yview)

        for c in cols:
            tree.heading(c, text=c)
            tree.column(c, anchor="center", width=130)

        tree.pack(side="left", fill="both", expand=True)
        sb.pack(side="right", fill="y")

        # Alternate row colors
        tree.tag_configure("odd", background="#161A28")
        tree.tag_configure("even", background=PANEL)

        # Platform colors
        platform_colors = [ACCENT, ACCENT2, "#FF79C6", "#BD93F9", "#FFB86C",
                           "#8BE9FD", "#50FA7B", "#FF5555"]
        for i in range(1, 16):
            color = platform_colors[(i - 1) % len(platform_colors)]
            tree.tag_configure(f"p{i}", foreground=color)

        return tree

    def _placeholder(self, entry, text):
        def on_focus_in(e):
            if entry.get() == text:
                entry.delete(0, "end")
                entry.config(foreground=TEXT)

        def on_focus_out(e):
            if not entry.get():
                entry.insert(0, text)
                entry.config(foreground=MUTED)

        entry.bind("<FocusIn>", on_focus_in)
        entry.bind("<FocusOut>", on_focus_out)

    def _tick_clock(self):
        self.clock_lbl.config(text=datetime.now().strftime("  %a %d %b %Y   %H:%M:%S  "))
        self.after(1000, self._tick_clock)

    def _log_to(self, widget, msg, tag=None):
        widget.config(state="normal")
        widget.insert("end", msg + "\n", tag)
        widget.see("end")
        widget.config(state="disabled")

    def _set_status(self, msg):
        self.status_var.set(msg)

    # ──────────────────────────────────────────
    # REFRESH
    # ──────────────────────────────────────────
    def refresh_all(self):
        self._refresh_trains_tab()
        self._refresh_schedule_tab()
        self._update_stats()
        self._set_status("Data refreshed.")

    def _refresh_trains_tab(self):
        self.trains_tree.delete(*self.trains_tree.get_children())
        trains = read_trains_txt()
        self._pending_trains = trains[:]
        for i, t in enumerate(trains):
            tag = "odd" if i % 2 else "even"
            self.trains_tree.insert("", "end",
                values=(t["id"], t["arrival"], t["departure"]), tags=(tag,))

    def _refresh_schedule_tab(self):
        self.sched_tree.delete(*self.sched_tree.get_children())
        min_p, trains = read_alloc_txt()
        self.min_platforms_lbl.config(text=f"Min Platforms Required: {min_p}" if min_p else "Min Platforms: —")
        for i, t in enumerate(trains):
            try:
                pid = int(t.get("platform", 0))
                ptag = f"p{pid}"
            except Exception:
                ptag = "odd"
            row_tag = "odd" if i % 2 else "even"
            self.sched_tree.insert("", "end",
                values=(t["id"], t["arrival"], t["departure"], t.get("platform", "—")),
                tags=(ptag,))

    def _update_stats(self):
        trains = read_trains_txt()
        self.stat_trains.config(text=str(len(trains)))
        min_p, alloc = read_alloc_txt()
        self.stat_platforms.config(text=str(min_p) if min_p else "—")

        now = datetime.now().strftime("%H:%M")
        now_m = time_to_min(now)
        busy = sum(1 for t in alloc
                   if time_to_min(t["arrival"]) <= now_m < time_to_min(t["departure"]))
        self.stat_busy.config(text=str(busy) if alloc else "—")

    # ──────────────────────────────────────────
    # TRAIN INPUT ACTIONS
    # ──────────────────────────────────────────
    def _add_train_to_list(self):
        tid = self.train_entries[0].get().strip()
        arr = self.train_entries[1].get().strip()
        dep = self.train_entries[2].get().strip()

        # strip placeholders
        for e, ph in zip(self.train_entries,
                         ["e.g. T1 or Express_101", "HH:MM  e.g. 09:00", "HH:MM  e.g. 11:30"]):
            if e.get() == ph:
                e.delete(0, "end")

        tid = self.train_entries[0].get().strip()
        arr = self.train_entries[1].get().strip()
        dep = self.train_entries[2].get().strip()

        err = validate_train_entry(tid, arr, dep)
        if err:
            messagebox.showerror("Validation Error", err)
            return

        # Check duplicate
        if any(t["id"] == tid for t in self._pending_trains):
            messagebox.showerror("Duplicate ID", f"Train '{tid}' already exists in the list.")
            return

        self._pending_trains.append({"id": tid, "arrival": arr, "departure": dep})
        n = len(self.trains_tree.get_children())
        tag = "odd" if n % 2 else "even"
        self.trains_tree.insert("", "end", values=(tid, arr, dep), tags=(tag,))

        for e in self.train_entries:
            e.delete(0, "end")

        self._set_status(f"Train {tid} added to list. Click 'Save trains.txt' to persist.")

    def _remove_selected_train(self):
        sel = self.trains_tree.selection()
        if not sel:
            return
        item = sel[0]
        vals = self.trains_tree.item(item, "values")
        tid = vals[0]
        self._pending_trains = [t for t in self._pending_trains if t["id"] != tid]
        self.trains_tree.delete(item)
        self._set_status(f"Removed {tid}.")

    def _save_trains_txt(self):
        if not self._pending_trains:
            messagebox.showwarning("No Data", "No trains to save.")
            return
        write_trains_txt(self._pending_trains)
        self._set_status(f"Saved {len(self._pending_trains)} trains to trains.txt.")
        messagebox.showinfo("Saved", f"{len(self._pending_trains)} trains saved to trains.txt.\n\nNow run allocation (Option 2) to generate the schedule.")

    # ──────────────────────────────────────────
    # ALLOCATION
    # ──────────────────────────────────────────
    def _quick_add_trains(self):
        self.nb.select(0)

    def _quick_allocate(self):
        trains = read_trains_txt()
        if not trains:
            messagebox.showwarning("No Data", "trains.txt is empty or missing.\nPlease enter trains first (Tab 1).")
            return

        try:
            subprocess.run([EXE_NAME], input="2\n0\n", text=True, encoding="utf-8", errors="replace", cwd=BASE_DIR, check=True, capture_output=True)
        except Exception as e:
            messagebox.showerror("Execution Error", f"Failed to run backend: {e}")
            return

        self.refresh_all()
        self.nb.select(1)
        min_p, alloc = read_alloc_txt()
        messagebox.showinfo("Allocation Complete",
                            f"✅ Schedule created!\n\nTrains: {len(alloc)}\nMinimum Platforms Required: {min_p}")
        self._set_status(f"Allocation complete. {len(alloc)} trains, {min_p} platforms.")

    # ──────────────────────────────────────────
    # QUERY
    # ──────────────────────────────────────────
    def _run_query(self):
        qt = self.query_time_entry.get().strip()
        if not validate_time(qt):
            messagebox.showerror("Invalid Time", f"'{qt}' is not a valid HH:MM time.")
            return

        _, trains = read_alloc_txt()
        if not trains:
            messagebox.showwarning("No Schedule", "allocation.txt not found or empty. Run allocation first.")
            return

        qt_m = time_to_min(qt)
        occupied = [t for t in trains
                    if time_to_min(t["arrival"]) <= qt_m < time_to_min(t["departure"])]
        all_pids = sorted(set(int(t["platform"]) for t in trains))
        occ_pids = set(int(t["platform"]) for t in occupied)
        free_pids = [p for p in all_pids if p not in occ_pids]

        self.occupied_tree.delete(*self.occupied_tree.get_children())
        for i, t in enumerate(sorted(occupied, key=lambda x: int(x["platform"]))):
            try:
                pid = int(t["platform"])
                ptag = f"p{pid}"
            except Exception:
                ptag = "odd"
            self.occupied_tree.insert("", "end",
                values=(t["platform"], t["id"], t["arrival"], t["departure"]),
                tags=(ptag,))

        self.free_list.delete(0, "end")
        for p in free_pids:
            self.free_list.insert("end", f"  Platform {p}")

        self.query_summary_lbl.config(
            text=f"Time {qt}  →  Total: {len(all_pids)}  |  Occupied: {len(occupied)}  |  Free: {len(free_pids)}")
        self._set_status(f"Query at {qt}: {len(occupied)} occupied, {len(free_pids)} free.")

    # ──────────────────────────────────────────
    # DELAY
    # ──────────────────────────────────────────
    def _apply_delay(self):
        tid = self.delay_id_entry.get().strip()
        try:
            delay_m = int(self.delay_min_entry.get().strip())
            if delay_m <= 0:
                raise ValueError()
        except ValueError:
            messagebox.showerror("Invalid Input", "Delay must be a positive integer (minutes).")
            return

        min_p, trains = read_alloc_txt()
        if not trains:
            self._log_to(self.delay_log, "ERROR: No allocation data found.", "err")
            return

        train_ids = [t["id"] for t in trains]
        if tid not in train_ids:
            self._log_to(self.delay_log, f"ERROR: Train '{tid}' not found in schedule.", "err")
            return

        self._log_to(self.delay_log, f"━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", "info")
        self._log_to(self.delay_log, f"Applying {delay_m} min delay to {tid}...", "info")

        try:
            res = subprocess.run([EXE_NAME], input=f"4\n{tid}\n{delay_m}\n0\n", text=True, encoding="utf-8", errors="replace", cwd=BASE_DIR, capture_output=True)
            stdout = res.stdout or ""
            for line in stdout.split('\n'):
                line = line.strip()
                if not line or line.startswith("Choice:") or line.startswith("╔") or line.startswith("║") or line.startswith("╠") or line.startswith("╚"):
                    continue
                if "[Error]" in line:
                    self._log_to(self.delay_log, line, "err")
                elif "WARNING" in line or "Conflict" in line:
                    self._log_to(self.delay_log, line, "err")
                elif "updated" in line or "resolved" in line or "complete" in line or "No conflict" in line:
                    self._log_to(self.delay_log, line, "ok")
                else:
                    self._log_to(self.delay_log, line, "info")
            self.refresh_all()
        except Exception as e:
            self._log_to(self.delay_log, f"ERROR running backend: {e}", "err")

        self._set_status(f"Delay of {delay_m} min applied to {tid}.")


    # ──────────────────────────────────────────
    # ADD TRAIN TO LIVE SCHEDULE
    # ──────────────────────────────────────────
    def _add_to_schedule(self):
        tid = self.add_entries[0].get().strip()
        arr = self.add_entries[1].get().strip()
        dep = self.add_entries[2].get().strip()

        err = validate_train_entry(tid, arr, dep)
        if err:
            messagebox.showerror("Validation Error", err)
            return

        min_p, trains = read_alloc_txt()
        if not trains:
            self._log_to(self.add_log, "ERROR: No allocation data. Run allocation first.", "err")
            return

        if any(t["id"] == tid for t in trains):
            self._log_to(self.add_log, f"ERROR: Train ID '{tid}' already exists.", "err")
            return

        self._log_to(self.add_log, f"━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━", "info")
        self._log_to(self.add_log, f"Adding train {tid} to live schedule...", "info")

        try:
            res = subprocess.run([EXE_NAME], input=f"6\n{tid}\n{arr}\n{dep}\n0\n", text=True, encoding="utf-8", errors="replace", cwd=BASE_DIR, capture_output=True)
            stdout = res.stdout or ""
            for line in stdout.split('\n'):
                line = line.strip()
                if not line or line.startswith("Choice:") or line.startswith("╔") or line.startswith("║") or line.startswith("╠") or line.startswith("╚") or "====" in line or "ADD NEW" in line or "TRAIN PLATFORM" in line:
                    continue
                if "[Error]" in line:
                    self._log_to(self.add_log, line, "err")
                elif "successfully" in line or "assigned" in line or "found" in line or "created" in line:
                    self._log_to(self.add_log, line, "ok")
                elif line.startswith("Train") or "Platform" in line:
                    self._log_to(self.add_log, line, "info")
            if res.returncode != 0:
                stderr = res.stderr or ""
                for line in stderr.split('\n'):
                    line = line.strip()
                    if line:
                        self._log_to(self.add_log, line, "err")
            self.refresh_all()
        except Exception as e:
            self._log_to(self.add_log, f"ERROR running backend: {e}", "err")

        self._set_status(f"Train {tid} added to live schedule.")

        for e in self.add_entries:
            e.delete(0, "end")

    # ──────────────────────────────────────────
    # TIMELINE POPUP
    # ──────────────────────────────────────────
    def _show_timeline(self):
        _, trains = read_alloc_txt()
        if not trains:
            messagebox.showwarning("No Data", "No allocation data to display.")
            return

        win = tk.Toplevel(self)
        win.title("Platform Timeline")
        win.configure(bg=BG)
        win.geometry("900x500")

        tk.Label(win, text="PLATFORM TIMELINE", bg=BG, fg=ACCENT,
                 font=(_MONO_FONT, 13, "bold")).pack(pady=(12, 4))
        tk.Label(win, text="Each bar represents a train's occupancy window.",
                 bg=BG, fg=MUTED, font=FONT_STATUS).pack()

        canvas = tk.Canvas(win, bg=PANEL, highlightthickness=0)
        canvas.pack(fill="both", expand=True, padx=12, pady=12)

        canvas.update_idletasks()
        W = canvas.winfo_width() or 860
        H = canvas.winfo_height() or 420

        all_times = [time_to_min(t["arrival"]) for t in trains] + \
                    [time_to_min(t["departure"]) for t in trains]
        t_min = min(all_times)
        t_max = max(all_times)
        t_range = max(t_max - t_min, 1)

        pids = sorted(set(int(t["platform"]) for t in trains))
        row_h = min(40, (H - 60) // max(len(pids), 1))
        LEFT_MARGIN = 80
        RIGHT_MARGIN = 20
        TOP_MARGIN = 40

        colors = [ACCENT, ACCENT2, "#FF79C6", "#BD93F9", "#FFB86C",
                  "#8BE9FD", "#50FA7B", "#FF5555"]

        # Time axis
        step_m = 60
        for hm in range(t_min - (t_min % 60), t_max + 60, step_m):
            x = LEFT_MARGIN + (hm - t_min) / t_range * (W - LEFT_MARGIN - RIGHT_MARGIN)
            canvas.create_line(x, TOP_MARGIN - 10, x, H - 10, fill=BORDER, dash=(2, 4))
            canvas.create_text(x, TOP_MARGIN - 18, text=min_to_time(hm),
                                fill=MUTED, font=FONT_STATUS, anchor="center")

        for row_i, pid in enumerate(pids):
            y_top = TOP_MARGIN + row_i * (row_h + 6)
            canvas.create_text(LEFT_MARGIN - 8, y_top + row_h // 2,
                                text=f"P{pid}", fill=ACCENT, font=FONT_LABEL, anchor="e")
            color = colors[(pid - 1) % len(colors)]
            for t in trains:
                if int(t["platform"]) == pid:
                    x1 = LEFT_MARGIN + (time_to_min(t["arrival"]) - t_min) / t_range * \
                         (W - LEFT_MARGIN - RIGHT_MARGIN)
                    x2 = LEFT_MARGIN + (time_to_min(t["departure"]) - t_min) / t_range * \
                         (W - LEFT_MARGIN - RIGHT_MARGIN)
                    canvas.create_rectangle(x1, y_top, x2, y_top + row_h,
                                            fill=color, outline=BG, width=2)
                    if x2 - x1 > 30:
                        canvas.create_text((x1 + x2) / 2, y_top + row_h // 2,
                                           text=t["id"], fill="#000",
                                           font=(_MONO_FONT, 9, "bold"))


# ─────────────────────────────────────────────
# ENTRY POINT
# ─────────────────────────────────────────────
if __name__ == "__main__":
    if not os.path.isfile(EXE_NAME):
        import tkinter as _tk
        _root = _tk.Tk()
        _root.withdraw()
        from tkinter import messagebox as _mb
        _mb.showerror(
            "Backend Not Found",
            f"Could not find the compiled backend:\n  {EXE_NAME}\n\n"
            f"Please build it first:\n"
            f"  Windows : g++ -std=c++17 -O2 -o train_system.exe main.cpp ...\n"
            f"  Linux/macOS: make"
        )
        sys.exit(1)
    app = TrainApp()
    app.mainloop()
