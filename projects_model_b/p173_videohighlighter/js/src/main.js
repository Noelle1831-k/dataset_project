"use strict";

// stdin-to-stdout driver for the VideoHighlighter line protocol.
const fs = require("fs");
const { tokenize } = require("./lexer");
const { createOperationEngine } = require("./ops");

function runLines(lines) {
  const engine = createOperationEngine();
  const output = [];
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "EXIT" || tokens[0] === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    output.push(...engine.dispatch(tokens));
  }
  return output;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const output = runLines(lines);
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { runLines };
