"use strict";

const fs = require("fs");
const { LedgerEngine } = require("./core");

function main() {
  const raw = fs.readFileSync(0, "utf8");
  if (!raw) {
    return;
  }
  const engine = new LedgerEngine();
  const lines = raw.split(/\r?\n/);
  const out = [];
  for (let i = 0; i < lines.length; i++) {
    const res = engine.processLine(lines[i]);
    for (let j = 0; j < res.lines.length; j++) {
      out.push(res.lines[j]);
    }
    if (res.stop) {
      break;
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
