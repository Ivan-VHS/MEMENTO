import fs from "node:fs";
import path from "node:path";
const dir = ".github/workflows";
const repo = (process.env.GITHUB_REPOSITORY || "").toLowerCase();
function isRootCheckout(block) {
  if (!/^\s*uses:\s*actions\/checkout@/im.test(block)) return false;
  const repository = block.match(/^\s*repository:\s*["']?([^\s"'#]+)["']?\s*$/im)?.[1];
  if (repository && repo && repository.toLowerCase() !== repo) return false;
  const checkoutPath = block.match(/^\s*path:\s*["']?([^\s"'#]+)["']?\s*$/im)?.[1];
  if (checkoutPath && checkoutPath !== "." && checkoutPath !== "./") return false;
  return true;
}
function isCurrentCodeload(block) {
  if (!/codeload\.github\.com/i.test(block) || !/\btar\s+-x/i.test(block)) return false;
  if (!/GITHUB_WORKSPACE|\-C\s+["']?\.[\"']?/i.test(block)) return false;
  if (!repo) return true;
  const escapedRepo = repo.replace("/", "\\/");
  return new RegExp("codeload\\\\.github\\\\.com/" + escapedRepo, "i").test(block);
}
function patch(text) {
  const lines = text.split(/\r?\n/);
  const insertions = [];
  for (let i = 0; i < lines.length; i++) {
    const match = /^(\s*)steps:\s*(?:#.*)?$/.exec(lines[i]);
    if (!match) continue;
    const stepsIndent = match[1].length;
    const stepIndent = stepsIndent + 2;
    let end = i + 1;
    while (end < lines.length) {
      const line = lines[end];
      if (line.trim() && !line.trimStart().startsWith("#") &&
          line.match(/^ */)[0].length <= stepsIndent) break;
      end++;
    }
    const blocks = [];
    let p = i + 1;
    while (p < end) {
      const startMatch = /^( *)-\s+/.exec(lines[p]);
      if (!startMatch || startMatch[1].length !== stepIndent) { p++; continue; }
      const start = p++;
      while (p < end) {
        const next = /^( *)-\s+/.exec(lines[p]);
        if (next && next[1].length === stepIndent) break;
        p++;
      }
      blocks.push({ start, end: p, text: lines.slice(start, p).join("\n") });
    }
    const codeloadBlocks = blocks.filter(block => isCurrentCodeload(block.text));
    const candidates = codeloadBlocks.length ? codeloadBlocks : blocks.filter(block => isRootCheckout(block.text)).slice(0, 1);
    for (const block of candidates) {
      if (/uses:\s*\.\/\.github\/actions\/bootstrap\b/i.test(block.text)) continue;
      const near = lines.slice(block.end, Math.min(end, block.end + 8)).join("\n");
      if (/uses:\s*\.\/\.github\/actions\/bootstrap\b/i.test(near)) continue;
      const pad = " ".repeat(stepIndent);
      insertions.push({
        at: block.end,
        lines: [pad + "- name: Restore compacted repository source tree",
          pad + "  uses: ./.github/actions/bootstrap"]
      });
    }
    i = end - 1;
  }
  for (const item of insertions.sort((a, b) => b.at - a.at)) lines.splice(item.at, 0, ...item.lines);
  return { text: lines.join("\n"), count: insertions.length };
}
if (!fs.existsSync(dir)) process.exit(0);
let changed = 0;
for (const name of fs.readdirSync(dir).filter(file => /\.ya?ml$/i.test(file) && file !== "component-layout.yml")) {
  const filePath = path.join(dir, name);
  const before = fs.readFileSync(filePath, "utf8");
  const result = patch(before);
  if (result.count && result.text !== before) {
    fs.writeFileSync(filePath, result.text.endsWith("\n") ? result.text : result.text + "\n");
    changed++;
  }
}
console.log("Patched " + changed + " workflow file(s) to restore source bundles before CI.");
