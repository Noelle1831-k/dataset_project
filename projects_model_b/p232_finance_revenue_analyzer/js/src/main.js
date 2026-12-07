"use strict";

const fs = require("fs");
const { CliError, tokenize, checkArgs } = require("./lexer");
const { createRegistry } = require("./registry");
const { createEngine } = require("./ops");

function handleCommand(engine, line) {
  const { command, args } = tokenize(line);
  if (command === "EXIT" || command === "QUIT") {
    checkArgs(args, []);
    return { lines: [], stop: true };
  }
  return { lines: engine.execute(command, args), stop: false };
}

function runStream(text, write) {
  const engine = createEngine(createRegistry());
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (line.length === 0) continue;
    try {
      const result = handleCommand(engine, line);
      for (const output of result.lines) write(output + "\n");
      if (result.stop) break;
    } catch (error) {
      if (!(error instanceof CliError)) throw error;
      write(`ERR ${error.code}\n`);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runStream(input, (line) => process.stdout.write(line));
}

if (require.main === module) main();
module.exports = { handleCommand, runStream };
