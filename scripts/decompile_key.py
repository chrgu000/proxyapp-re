#!/usr/bin/env python3
"""Decompile key functions per binary with zword CLI -> re/decompiled/<bin>/<addr>_<name>.c"""
import json, re, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
SRC = Path("/Users/George/zword/samples/shadowrocket")
OUT = ROOT / "decompiled"

# (binary relative path, [function name or address patterns])
TARGETS = {
    "Shadowrocket": ["-[AppDelegate application:didFinishLaunchingWithOptions:]",
                     "-[DLWConfigUploadViewController setupTableViewManager]",
                     "-[DLWConfigUploadViewController viewDidLoad]"],
    "PlugIns/PacketTunnel.appex/PacketTunnel": [],
    "PlugIns/Today.appex/Today": [],
    "PlugIns/Intents.appex/Intents": [],
    "Extensions/Shortcuts.appex/Shortcuts": [],
}

def zword(*args):
    return subprocess.run(["zword", *args, "--store", str(ROOT / ".zword")], capture_output=True, text=True, timeout=300)

def functions(bin_path):
    all_fns, offset = [], 0
    while True:
        r = zword("preview-function-inventory", str(bin_path), "--offset", str(offset), "--limit", "256")
        try: d = json.loads(r.stdout)
        except Exception: print("preview fail", bin_path, r.stdout[:200], r.stderr[:200]); break
        all_fns += d.get("functions", [])
        if d.get("next_offset") is None or len(all_fns) >= d.get("index", {}).get("functions", 0): break
        offset = d["next_offset"]
    return all_fns

def decompile(bin_path, fn):
    r = subprocess.run(["zword", "decompile", str(bin_path), "--store", str(ROOT / ".zword"), "--", fn], capture_output=True, text=True, timeout=300)
    try: return json.loads(r.stdout)
    except Exception: return {"pseudocode": r.stdout, "address": fn}

def main():
    for rel, wanted in TARGETS.items():
        src = SRC / rel
        if not src.exists(): print("missing", src); continue
        name = rel.replace("/", "__")
        ddir = OUT / name; ddir.mkdir(parents=True, exist_ok=True)
        fns = functions(src)
        print(f"{rel}: {len(fns)} functions")
        (ddir / "functions.json").write_text(json.dumps(fns, indent=2, ensure_ascii=False))
        # pick: entry + first 20 named ObjC + wanted
        picks = []
        seen = set()
        for f in fns:
            fn_name = f.get("name", "")
            if fn_name and fn_name not in seen:
                if fn_name in wanted or (fn_name.startswith("-") or fn_name.startswith("+")) and len(picks) < 25:
                    picks.append(fn_name); seen.add(fn_name)
        byname = {f.get("name"): f for f in fns}
        for fn in picks:
            d = decompile(src, byname.get(fn, {}).get("address", fn))
            addr = d.get("address", byname.get(fn, {}).get("address", "0x0"))
            safe = re.sub(r"[^A-Za-z0-9_.-]+", "_", fn)[:80]
            (ddir / f"{addr}_{safe}.c").write_text(f"// {fn} @ {addr} ({rel})\n// zword pseudocode\n\n{d.get('pseudocode','')}\n")
        print(f"  decompiled {len(picks)} -> {ddir}")
    # entry points
    for rel in TARGETS:
        src = SRC / rel
        if src.exists():
            d = decompile(src, "--entry") if False else None
            r = zword("decompile", str(src), "--entry")
            try:
                j = json.loads(r.stdout)
                ddir = OUT / rel.replace("/", "__"); ddir.mkdir(parents=True, exist_ok=True)
                (ddir / "entry.c").write_text(f"// entry @ {j.get('address')}\n\n{j.get('pseudocode','')}\n")
            except Exception as e: print("entry fail", rel, e)

if __name__ == "__main__":
    main()
