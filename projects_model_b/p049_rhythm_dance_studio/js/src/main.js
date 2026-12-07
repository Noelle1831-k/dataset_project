'use strict';
// stdin -> stdout loop with an explicit command router table.
const fs = require("fs");
const { splitLine, decode } = require("./lexer");
const { createEngine } = require("./ops");

const TERMINAL = ["EXIT", "QUIT"];

function run(text, out) {
  const engine = createEngine();
  const router = engine.router;
  const lines = text.split("\n");
  let index = 0;
  while (index < lines.length) {
    const tokens = splitLine(lines[index]);
    index += 1;
    if (tokens.length === 0) {
      continue;
    }
    const decoded = decode(tokens);
    if (!decoded.ok) {
      out.write("ERR " + decoded.code + "\n");
      continue;
    }
    if (TERMINAL.indexOf(decoded.cmd) >= 0) {
      break;
    }
    const results = router[decoded.cmd](decoded.args);
    results.forEach((line) => out.write(line + "\n"));
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input, process.stdout);
}

main();

module.exports = { run };
