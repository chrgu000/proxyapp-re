#!/usr/bin/env python3
"""Inventory all Mach-O binaries in re/extracted -> re/inventory/*.json + *.txt"""
import json, os, plistlib, re, subprocess, sys, zipfile
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
APP = ROOT / "extracted/Payload/Shadowrocket.app"
OUT = ROOT / "inventory"; OUT.mkdir(parents=True, exist_ok=True)

def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw).stdout

def macho_files():
    out = []
    for p in sorted(APP.rglob("*")):
        if p.is_file() and p.suffix not in (".plist", ".png", ".db", ".car", ".strings", ".html", ".conf", ".ttf", ".xcprivacy", ".entitlements", ".json", ".css", ".js"):
            with open(p, "rb") as f:
                if f.read(4) in (b"\xcf\xfa\xed\xfe", b"\xce\xfa\xed\xfe"):
                    out.append(p)
    return out

def cryptid(p):
    m = re.search(r"cryptid\s+(\d+)", run(["otool", "-l", str(p)]))
    return int(m.group(1)) if m else None

def load_commands(p):
    out = run(["otool", "-l", str(p)])
    return re.findall(r"cmd\s+(\S+)", out)

def linked_libs(p):
    return [l.strip() for l in run(["otool", "-L", str(p)]).splitlines()[1:] if l.strip()]

def segments(p):
    seg = {}
    for block in run(["otool", "-l", str(p)]).split("Load command")[1:]:
        m = re.search(r"cmd\s+(LC_SEGMENT_64|LC_SEGMENT)\s*\n\s*segname\s+(\S+)", block)
        if m: seg[m.group(2)] = block.strip()
    return list(seg)

def objc_classes(p):
    """Parse `otool -ov` __objc_classlist / class name strings heuristically."""
    out = run(["otool", "-ov", str(p)])
    names = sorted(set(re.findall(r"^\s*name\s+0x[0-9a-f]+\s+(\S+)", out, re.M)))
    return names

def symbols(p):
    return sorted(set(l.split()[-1] for l in run(["nm", "-m", str(p)]).splitlines() if l.strip() and " (undefined)" not in l))

def main():
    inv = {"source_ipa": "decrypted/Shadowrocket-2.2.93-decrypted.ipa", "binaries": {}}
    for p in macho_files():
        key = str(p.relative_to(APP))
        info = {
            "path": key, "size": p.stat().st_size,
            "cryptid": cryptid(p), "segments": segments(p),
            "linked_libraries": linked_libs(p),
            "objc_classes": objc_classes(p),
        }
        inv["binaries"][key] = info
        (OUT / (key.replace("/", "__") + ".json")).write_text(json.dumps(info, indent=2, ensure_ascii=False))
        (OUT / (key.replace("/", "__") + ".symbols.txt")).write_text("\n".join(symbols(p)))
        print(f"{key}: cryptid={info['cryptid']} classes={len(info['objc_classes'])} libs={len(info['linked_libraries'])}")
    (OUT / "summary.json").write_text(json.dumps(inv, indent=2, ensure_ascii=False))

    # Info.plist of each bundle
    for plist in [APP / "Info.plist"] + sorted(APP.rglob("Info.plist")):
        if plist.parent == APP or plist.suffix == ".plist":
            try:
                with open(plist, "rb") as f: data = plistlib.load(f)
                rel = str(plist.relative_to(ROOT))
                (OUT / (rel.replace("/", "__") + ".json")).write_text(json.dumps(data, indent=2, ensure_ascii=False, default=str))
            except Exception as e:
                print("plist fail", plist, e)
    print("done ->", OUT)

if __name__ == "__main__":
    main()
