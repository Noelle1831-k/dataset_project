"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { dispatch } = require("./ops");

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const parsed = tokenize(raw);
      if (parsed === null) {
        continue;
      }
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        break;
      }
      output.push(...dispatch(registry, journal, parsed.command, parsed.args));
    } catch (error) {
      output.push(`ERR ${error instanceof LexError ? error.code : "SYNTAX"}`);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run };
