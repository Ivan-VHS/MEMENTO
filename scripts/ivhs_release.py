from __future__ import annotations
import argparse, hashlib, json, re, stat, zipfile
from datetime import datetime, timezone
from pathlib import Path, PurePosixPath
PLATFORMS={"windows-x64":("windows","x86_64"),"linux-x64":("linux","x86_64"),"macos-x64":("macos","x86_64"),"macos-arm64":("macos","arm64")}
def sha256(p):
 h=hashlib.sha256()
 with p.open("rb") as f:
  for b in iter(lambda:f.read(1048576),b""): h.update(b)
 return h.hexdigest()
def safe_relative(v):
 p=PurePosixPath(v.replace("\\","/"))
 if p.is_absolute() or not p.parts or any(x in {"",".",".."} for x in p.parts): raise SystemExit(f"Unsafe path: {v!r}")
 return p.as_posix()
def package(a):
 src=Path(a.source_dir).resolve(); out=Path(a.output_dir).resolve()
 if not src.is_dir(): raise SystemExit(f"Missing package directory: {src}")
 if a.platform not in PLATFORMS: raise SystemExit("Unsupported platform")
 if not re.fullmatch(r"[a-z0-9][a-z0-9-]{1,63}",a.product_id): raise SystemExit("Invalid product ID")
 os_name,arch=PLATFORMS[a.platform]; entry=safe_relative(a.entrypoint) if a.entrypoint else None
 if entry and not (src/entry).exists(): raise SystemExit(f"Missing entrypoint: {entry}")
 m={"schema":"ivhs.application-release","schema_version":1,"publisher":"Ivan-VHS","product_id":a.product_id,"product_name":a.name,"version":a.version,"repository":a.repository,"source":{"ref":a.source_ref,"commit":a.commit},"platform":{"os":os_name,"architecture":arch,"id":a.platform},"entrypoints":{os_name:entry} if entry else {}}
 (src/"ivhs-app.json").write_text(json.dumps(m,indent=2)+"\n",encoding="utf-8")
 out.mkdir(parents=True,exist_ok=True); zpath=out/f"ivhs-{a.product_id}-{a.platform}.zip"
 files=sorted(p for p in src.rglob("*") if p.is_file())
 if not files: raise SystemExit("Empty package refused")
 for p in src.rglob("*"):
  if p.is_symlink(): raise SystemExit(f"Symlink refused: {p}")
 with zipfile.ZipFile(zpath,"w",zipfile.ZIP_DEFLATED,compresslevel=9,allowZip64=True) as z:
  for p in files:
   info=zipfile.ZipInfo(p.relative_to(src).as_posix(),(1980,1,1,0,0,0)); info.external_attr=((stat.S_IFREG|stat.S_IMODE(p.stat().st_mode))&65535)<<16; info.compress_type=zipfile.ZIP_DEFLATED; z.writestr(info,p.read_bytes())
 print(f"IVHS_PACKAGE={zpath}"); print(f"IVHS_SHA256={sha256(zpath)}")
def finalize(a):
 root=Path(a.asset_dir).resolve(); archives=sorted(root.glob("ivhs-*.zip"))
 if not archives: raise SystemExit("No IVHS application archives found")
 entries=[]; checks=[]
 for p in archives:
  with zipfile.ZipFile(p) as z: m=json.loads(z.read("ivhs-app.json").decode("utf-8"))
  if m.get("schema")!="ivhs.application-release" or m.get("schema_version")!=1: raise SystemExit(f"Invalid manifest in {p.name}")
  h=sha256(p); entries.append({"name":p.name,"product_id":m.get("product_id"),"platform":m.get("platform",{}).get("id"),"size_bytes":p.stat().st_size,"sha256":h}); checks.append(f"{h}  {p.name}")
 manifest={"schema":"ivhs.release-manifest","schema_version":1,"publisher":"Ivan-VHS","repository":a.repository,"version":a.version,"source_commit":a.commit,"created_at_utc":datetime.now(timezone.utc).replace(microsecond=0).isoformat(),"artifacts":entries}
 (root/"IVHS-RELEASE-MANIFEST.json").write_text(json.dumps(manifest,indent=2)+"\n",encoding="utf-8"); (root/"SHA256SUMS.txt").write_text("\n".join(checks)+"\n",encoding="ascii"); print(f"IVHS_RELEASE_ARTIFACTS={len(entries)}")
def main():
 p=argparse.ArgumentParser(); s=p.add_subparsers(dest="command",required=True); x=s.add_parser("package")
 for n in ("source-dir","output-dir","product-id","name","version","platform","repository","source-ref","commit"): x.add_argument("--"+n,required=True)
 x.add_argument("--entrypoint",default=""); x.set_defaults(run=package)
 y=s.add_parser("finalize")
 for n in ("asset-dir","repository","version","commit"): y.add_argument("--"+n,required=True)
 y.set_defaults(run=finalize); a=p.parse_args(); a.run(a)
if __name__=="__main__": main()
