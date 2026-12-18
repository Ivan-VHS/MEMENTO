#!/usr/bin/env python3
"""Install the centrally published VHS Type Foundry 150 package."""
from __future__ import annotations
import argparse, io, json, sys, urllib.error, urllib.request, zipfile
from pathlib import Path, PurePosixPath
URL="https://raw.githubusercontent.com/Ivan-VHS/DAK/main/assets/type-foundry/VHS-Type-Foundry-150.zip"
def safe_target(root: Path, name: str) -> Path:
    p=PurePosixPath(name)
    if p.is_absolute() or ".." in p.parts: raise ValueError(f"Unsafe path: {name}")
    out=(root/Path(*p.parts)).resolve()
    if root.resolve() not in out.parents and out!=root.resolve(): raise ValueError(f"Path escapes destination: {name}")
    return out
def main() -> int:
    ap=argparse.ArgumentParser(description="Install VHS Type Foundry 150")
    ap.add_argument("--destination",type=Path,default=Path("assets/type-foundry"))
    args=ap.parse_args()
    try:
        req=urllib.request.Request(URL,headers={"User-Agent":"VHS-Type-Foundry-Installer/1.0"})
        with urllib.request.urlopen(req,timeout=90) as response: data=response.read()
    except (urllib.error.URLError,TimeoutError) as exc:
        print(f"Central package is not available: {exc}. Merge DAK PR #563 and rerun after its build.",file=sys.stderr); return 2
    try:
        with zipfile.ZipFile(io.BytesIO(data)) as z:
            names=z.namelist()
            manifest=next((n for n in names if PurePosixPath(n).name=="catalog.json"),None)
            if not manifest: raise ValueError("catalog.json missing")
            catalog=json.loads(z.read(manifest).decode("utf-8"))
            ttf=sum(n.lower().endswith(".ttf") for n in names)
            woff=sum(n.lower().endswith(".woff2") for n in names)
            if (len(catalog),ttf,woff)!=(150,150,150): raise ValueError(f"Expected 150 catalog/TTF/WOFF2, got {len(catalog)}/{ttf}/{woff}")
            root=args.destination; root.mkdir(parents=True,exist_ok=True)
            for name in names:
                dest=safe_target(root,name)
                if name.endswith("/"): dest.mkdir(parents=True,exist_ok=True)
                else: dest.parent.mkdir(parents=True,exist_ok=True); dest.write_bytes(z.read(name))
    except (zipfile.BadZipFile,UnicodeDecodeError,json.JSONDecodeError,ValueError) as exc:
        print(f"Invalid archive: {exc}",file=sys.stderr); return 3
    print(f"Installed 150 display families into {args.destination}"); return 0
if __name__=="__main__": raise SystemExit(main())
