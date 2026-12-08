"use strict";

const fs = require("fs");
const { tokenize } = require("./lexer");
const { createEngine } = require("./ops");

function runLines(lines) {
  const engine = createEngine();
  const outputs = [];
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
      break;
    }
    outputs.push(engine.execute(tokens));
  }
  return outputs;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  const outputs = runLines(lines);
  for (const line of outputs) {
    if (line.length > 0) {
      console.log(line);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { runLines, main };
