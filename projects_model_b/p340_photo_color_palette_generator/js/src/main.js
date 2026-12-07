"use strict";

const fs = require("fs");
const { LexError, tokenizeLine } = require("./lexer");
const { createOps } = require("./ops");

function run(input) {
  const engine = createOps();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const command = tokenizeLine(raw);
      if (command === null) continue;
      if (command.verb === "EXIT" || command.verb === "QUIT") break;
      output.push(...engine.dispatch(command));
    } catch (error) {
      const code = error instanceof LexError ? error.code : "BAD_ARG";
      output.push("ERR " + code);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
module.exports = { run, main };
