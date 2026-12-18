import fs from "node:fs";
import path from "node:path";
import crypto from "node:crypto";
import { execFileSync } from "node:child_process";

const root = process.cwd();
const manifestFile = path.join(root, "05-docs", "source-manifest.json");
if (!fs.existsSync(manifestFile)) {
  console.log("No source-bundle manifest found; nothing to restore.");
  process.exit(0);
}
const manifest = JSON.parse(fs.readFileSync(manifestFile, "utf8"));
if (manifest.format !== "ivhs-source-bundles-v1") throw new Error("Unsupported source bundle manifest format.");
const hash = buffer => crypto.createHash("sha256").update(buffer).digest("hex");
const extractedRoots = new Set();
for (const bundle of manifest.bundles) {
  const archivePath = path.join(root, bundle.archive);
  if (!fs.existsSync(archivePath)) throw new Error("Missing bundle: " + bundle.archive);
  const bytes = fs.readFileSync(archivePath);
  if (hash(bytes) !== bundle.sha256) throw new Error("Bundle checksum mismatch: " + bundle.archive);
  const listing = execFileSync("tar", ["-tzf", archivePath], { cwd: root, encoding: "utf8" });
  for (const entry of listing.split(/\r?\n/).filter(Boolean)) {
    const normalized = entry.replace(/\\/g, "/").replace(/\/+$/, "");
    if (!normalized || normalized.startsWith("/") || normalized.split("/").some(part => part === "..")) {
      throw new Error("Unsafe path in bundle " + bundle.archive + ": " + entry);
    }
  }
  execFileSync("tar", ["-xzf", archivePath, "-C", root], { cwd: root, stdio: "inherit" });
  for (const dir of bundle.sourceDirectories) extractedRoots.add(dir);
}
for (const entry of manifest.files) {
  const full = path.join(root, ...entry.path.split("/"));
  if (entry.kind === "symlink") {
    if (!fs.lstatSync(full).isSymbolicLink() || fs.readlinkSync(full) !== entry.target) {
      throw new Error("Restored symlink mismatch: " + entry.path);
    }
  } else {
    const bytes = fs.readFileSync(full);
    if (bytes.length !== entry.size || hash(bytes) !== entry.sha256) {
      throw new Error("Restored file checksum mismatch: " + entry.path);
    }
  }
}
try {
  const gitPath = execFileSync("git", ["rev-parse", "--git-path", "info/exclude"], {
    cwd: root, encoding: "utf8"
  }).trim();
  const excludePath = path.resolve(root, gitPath);
  if (fs.existsSync(path.dirname(excludePath))) {
    fs.mkdirSync(path.dirname(excludePath), { recursive: true });
    const existing = fs.existsSync(excludePath) ? fs.readFileSync(excludePath, "utf8") : "";
    const lines = new Set(existing.split(/\r?\n/).filter(Boolean));
    for (const dir of extractedRoots) lines.add("/" + dir + "/");
    fs.writeFileSync(excludePath, [...lines].sort().join("\n") + "\n");
  }
} catch {
  // Codeload source archives do not contain a .git directory.
}
console.log("Restored and SHA-256 verified " + manifest.files.length + " source files.");
