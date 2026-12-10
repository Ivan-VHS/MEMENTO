import fs from "node:fs";
import path from "node:path";
import { execFileSync } from "node:child_process";
const bundleNames = ["01-core", "02-apps", "03-quality", "04-data", "05-docs"];
const manifestPath = "05-docs/source-manifest.json";
execFileSync("git", ["add", "-A"], { stdio: "inherit" });
const files = execFileSync("git", ["ls-files", "-z"], { encoding: "buffer" })
  .toString("utf8").split("\0").filter(Boolean);
if (files.length > 500) throw new Error("Tracked-file budget exceeded: " + files.length + " > 500.");
const rootDirs = new Set(files.filter(file => file.includes("/")).map(file => file.split("/")[0]));
const expected = new Set([...bundleNames, ".github"]);
const extra = [...rootDirs].filter(dir => !expected.has(dir));
const missing = [...expected].filter(dir => !rootDirs.has(dir));
if (extra.length || missing.length) {
  throw new Error("Expected five primary folders plus .github. Extra: " +
    extra.join(", ") + "; missing: " + missing.join(", "));
}
for (const name of bundleNames) {
  const archive = path.join(name, "payload.tar.gz");
  if (!fs.existsSync(archive) || !files.includes(archive)) throw new Error("Missing tracked bundle: " + archive);
}
if (!fs.existsSync(manifestPath) || !files.includes(manifestPath)) throw new Error("Missing tracked source manifest.");
const manifest = JSON.parse(fs.readFileSync(manifestPath, "utf8"));
if (manifest.format !== "ivhs-source-bundles-v1" || manifest.files.length !== manifest.sourceFileCount) {
  throw new Error("Manifest file count or format is invalid.");
}
console.log("Validated " + files.length + " tracked entries, five primary folders, and " +
  manifest.sourceFileCount + " preserved source files.");
