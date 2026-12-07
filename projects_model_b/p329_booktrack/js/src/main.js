"use strict";

const fs = require("fs");
const { createEngine } = require("./ops");
const { createJournal } = require("./journal");
const { protocolError, parseLine } = require("./lexer");
const { createRegistry } = require("./registry");

function run(text) {
  const repository = createRegistry();
  const engine = createEngine(repository, createJournal());
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") {
        console.log("BYE");
        break;
      }
      console.log(engine.execute(parsed.command, parsed.args));
    } catch (error) {
      if (error && typeof error.code === "string") console.log(`ERR ${error.code}`);
      else console.log("ERR SYNTAX");
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { run, main };
