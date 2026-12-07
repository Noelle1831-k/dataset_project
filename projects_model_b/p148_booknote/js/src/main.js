"use strict";

const fs = require("fs");
const { CommandError, parseLine } = require("./lexer");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { searchNotes } = require("./search");
const { report } = require("./metrics");

function handleCommand(parsed, engine) {
  const result = (lines) => ({ ok: true, lines, stop: false });
  switch (parsed.command) {
    case "REGISTER": return result(engine.register(parsed.args));
    case "NOTE": return result(engine.addNote(parsed.args));
    case "UPDATE": return result(engine.update(parsed.args));
    case "REMOVE": return result(engine.remove(parsed.args));
    case "SEARCH": return result(searchNotes(engine.registry, parsed.args));
    case "REPORT": return result(report(engine.registry, parsed.args));
    case "ROLLBACK": return result(engine.rollback(parsed.args));
    case "EXIT":
    case "QUIT": return { ok: true, lines: [], stop: true };
    default: throw new CommandError("UNKNOWN_COMMAND");
  }
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const output = [];
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) continue;
      const result = handleCommand(parsed, engine);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (error) {
      output.push(error instanceof CommandError ? `ERR ${error.code}` : "ERR SYNTAX");
    }
  }
  if (output.length) process.stdout.write(`${output.join("\n")}\n`);
  return 0;
}

if (require.main === module) run();
module.exports = { run, handleCommand };
