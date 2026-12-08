"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createPlanner } = require("./ops");

function bootstrap() {
  return createPlanner(createRegistry(), createJournal());
}

function runStream(text) {
  const planner = bootstrap();
  let output = "";
  for (const raw of text.split("\n")) {
    if (raw.trim().length === 0) {
      continue;
    }
    try {
      const { cmd, pairs } = tokenize(raw);
      if (cmd === "EXIT" || cmd === "QUIT") {
        break;
      }
      const lines = planner.dispatch(cmd, pairs);
      for (const line of lines) {
        output += line + "\n";
      }
    } catch (err) {
      if (!(err instanceof LexError)) {
        throw err;
      }
      output += "ERR " + err.code + "\n";
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  process.stdout.write(runStream(input));
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { bootstrap, runStream };
