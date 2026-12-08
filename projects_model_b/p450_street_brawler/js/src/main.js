"use strict";
// stdin -> stdout loop and command routing for the brawler arena.
const fs = require("fs");
const lexer = require("./lexer");
const { createOperations } = require("./ops");

function runStream(input) {
  const engine = createOperations();
  const output = [];
  const rows = input.split(/\r?\n/);
  for (const raw of rows) {
    try {
      const parsed = lexer.tokenizeLine(raw);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        if (Object.keys(parsed.args).length > 0) {
          throw new lexer.CommandError("BAD_ARG", "exit_args");
        }
        break;
      }
      const lines = engine.execute(parsed);
      for (const line of lines) output.push(line);
    } catch (error) {
      if (error instanceof lexer.CommandError) {
        output.push(`ERR ${error.code}`);
      } else {
        output.push("ERR BAD_ARG");
      }
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = runStream(text);
  if (lines.length > 0) process.stdout.write(lines.join("\n") + "\n");
}

main();
module.exports = { runStream, main };
