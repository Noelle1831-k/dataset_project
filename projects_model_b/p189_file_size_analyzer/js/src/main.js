"use strict";

const fs = require("fs");
const { parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    try {
      const request = parseLine(raw);
      if (request === null) continue;
      if (request.cmd === "EXIT") break;
      const produced = engine.execute(request);
      for (const line of produced) output.push(line);
    } catch (error) {
      output.push("ERR " + (error.code || "INTERNAL"));
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) process.exit(run());

module.exports = { run };
