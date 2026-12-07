"use strict";

const fs = require("fs");
const { LexError, decode } = require("./lexer");
const { createEngine } = require("./ops");

const EXIT_WORDS = ["EXIT", "QUIT"];

function run(text, write) {
  // Drive the line protocol until EOF or an exit word is seen.
  const engine = createEngine();
  const lines = text.split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    const stripped = raw.trim();
    if (stripped === "") {
      continue;
    }
    let command;
    try {
      command = decode(stripped);
    } catch (error) {
      if (error instanceof LexError) {
        output.push("ERR " + error.code);
        continue;
      }
      throw error;
    }
    if (EXIT_WORDS.includes(command.verb)) {
      break;
    }
    for (const line of engine.dispatch(command.verb, command.args)) {
      output.push(line);
    }
  }
  write(output.length === 0 ? "" : output.join("\n") + "\n");
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input, (text) => process.stdout.write(text));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, main };
