import fs from "node:fs";
import path from "node:path";
import crypto from "node:crypto";
import { execFileSync, spawnSync } from "node:child_process";
import { gzipSync } from "node:zlib";

const root = process.cwd();
const bundleNames = ["01-core", "02-apps", "03-quality", "04-data", "05-docs"];
const archiveName = "payload.tar.gz";
const manifestPath = "05-docs/source-manifest.json";
function git(args, encoding = "utf8") {
  return execFileSync("git", args, { cwd: root, encoding, maxBuffer: 64 * 1024 * 1024 });
}
function hash(buffer) { return crypto.createHash("sha256").update(buffer).digest("hex"); }
function groupFor(name) {
  const value = name.toLowerCase().replace(/^\./, "");
  if (/^(docs?|book|research|spec|specs|manuals?|knowledge|whitepapers?|references?)$/.test(value)) return "05-docs";
  if (/^(tests?|fixtures|examples|conformance|benchmarks?|qa|quality|verification|validation|testdata)$/.test(value)) return "03-quality";
  if (/^(apps?|applications?|desktop|mobile|integrations?|plugins?|studio|mora|portal|services|ui|launchers?)$/.test(value)) return "02-apps";
  if (/^(assets?|data|schemas?|contracts?|i18n|locales|catalogs?|licenses?|policy|manifests?|evidence|distribution|packaging|translations?)$/.test(value)) return "04-data";
  if (value.startsWith("migration") || value.startsWith("realization") || value.startsWith("vhs")) return "05-docs";
  if (value.startsWith("beelzebul") || value.startsWith("veelsevul") || value.startsWith("dakstory") || value.startsWith("architecture")) return "04-data";
  return "01-core";
}
if (bundleNames.some(name => fs.existsSync(path.join(root, name, archiveName)))) {
  console.log("Source bundles already exist; compaction is idempotently skipped.");
  process.exit(0);
}
const rootDirs = git(["ls-tree", "-d", "--name-only", "-z", "HEAD"], null)
  .toString("utf8").split("\0").filter(Boolean)
  .filter(name => name !== ".github" && !bundleNames.includes(name)).sort();
if (!rootDirs.length) throw new Error("No source directories found to compact.");
const trackedPaths = git(["ls-files", "-z"], null).toString("utf8").split("\0").filter(Boolean);
const dirSet = new Set(rootDirs);
const sourcePaths = trackedPaths.filter(file => dirSet.has(file.split("/")[0])).sort();
const manifest = {
  format: "ivhs-source-bundles-v1", bundleDirectories: bundleNames,
  sourceDirectories: rootDirs, sourceFileCount: sourcePaths.length, bundles: [], files: []
};
for (const file of sourcePaths) {
  const full = path.join(root, ...file.split("/"));
  const stat = fs.lstatSync(full);
  if (stat.isSymbolicLink()) manifest.files.push({ path: file, kind: "symlink", target: fs.readlinkSync(full) });
  else if (stat.isFile()) {
    const bytes = fs.readFileSync(full);
    manifest.files.push({ path: file, kind: "file", size: bytes.length, sha256: hash(bytes) });
  } else throw new Error("Refusing to compact a non-file tracked entry: " + file);
}
for (const bundleName of bundleNames) {
  const dirs = rootDirs.filter(dir => groupFor(dir) === bundleName);
  fs.mkdirSync(path.join(root, bundleName), { recursive: true });
  const args = ["--format=gnu", "--sort=name", "--mtime=@0", "--owner=0", "--group=0",
    "--numeric-owner", "-cf", "-", "-C", root];
  if (dirs.length) args.push("--", ...dirs);
  else args.push("--files-from", "/dev/null");
  const packed = spawnSync("tar", args, { cwd: root, encoding: null, maxBuffer: 512 * 1024 * 1024 });
  if (packed.error) throw packed.error;
  if (packed.status !== 0) throw new Error("tar failed for " + bundleName + ": " + String(packed.stderr || ""));
  const archive = gzipSync(packed.stdout, { level: 9, mtime: 0 });
  fs.writeFileSync(path.join(root, bundleName, archiveName), archive);
  manifest.bundles.push({
    directory: bundleName, archive: bundleName + "/" + archiveName,
    sourceDirectories: dirs, size: archive.length, sha256: hash(archive)
  });
}
manifest.files.sort((a, b) => a.path.localeCompare(b.path));
fs.writeFileSync(path.join(root, manifestPath), JSON.stringify(manifest, null, 2) + "\n");
for (const dir of rootDirs) fs.rmSync(path.join(root, dir), { recursive: true, force: true });
const layoutDoc = [
  "# Repository source layout", "",
  "The complete original source tree is stored in five deterministic bundles:", "",
  "- 01-core/payload.tar.gz", "- 02-apps/payload.tar.gz", "- 03-quality/payload.tar.gz",
  "- 04-data/payload.tar.gz", "- 05-docs/payload.tar.gz", "",
  "All original paths and file bytes are preserved. A SHA-256 manifest is stored in",
  "05-docs/source-manifest.json. CI workflows restore the source tree before building or testing.", "",
  "To restore a working tree locally, run:", "",
  "    node .github/scripts/restore-bundles.mjs", "",
  "The restore operation is repeatable and verifies every restored file.",
  "The five bundle directories are the only primary source directories tracked at the root;",
  ".github remains CI infrastructure."
].join("\n") + "\n";
const docPath = path.join(root, "REPOSITORY_LAYOUT.md");
if (!fs.existsSync(docPath)) fs.writeFileSync(docPath, layoutDoc);
console.log("Compacted " + sourcePaths.length + " tracked source files from " +
  rootDirs.length + " directories into five deterministic bundles.");
