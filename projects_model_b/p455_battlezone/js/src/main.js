"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createEngine } = require("./ops");

function run(source) {
  const engine = createEngine();
  const output = [];
  for (const raw of source.split(/\r?\n/)) {
    const tokens = lexer.splitLine(raw);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length > 1) {
        output.push("ERR BAD_ARG");
        continue;
      }
      output.push("OK EXIT");
      return output;
    }
    if (!lexer.COMMANDS.has(command)) {
      output.push("ERR UNKNOWN_CMD");
      continue;
    }
    output.push(...engine.execute(command, tokens));
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

process.exitCode = main();
