"use strict";
// stdin-to-stdout CLI router.
const fs = require("fs");
const { InputError, parseLine } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { createEngine } = require("./ops");
const { filterRequest, kRequest } = require("./domain");
const { filterQuotes, leaderboard, statistics } = require("./search");
const { renderFilter, renderLeaderboard, renderReport } = require("./metrics");

function dispatch(engine, command, pairs) {
  switch (command) {
    case "REGISTER": return engine.register(pairs);
    case "UPDATE": return engine.update(pairs);
    case "QUOTE": return engine.quote(pairs);
    case "FILTER": {
      const request = filterRequest(pairs);
      return renderFilter(filterQuotes(engine.registry.quotes, request.mode, request.maximum));
    }
    case "LEADERBOARD":
      return renderLeaderboard(leaderboard(engine.registry.quotes, kRequest(pairs)));
    case "ROLLBACK": return engine.rollback(pairs);
    case "REPORT":
      if (Object.keys(pairs).length > 0) throw new InputError("BAD_SYNTAX");
      return renderReport(statistics(engine.registry.quotes), engine.registry.providerCount());
    default: throw new InputError("UNKNOWN_COMMAND");
  }
}

function run(text, out) {
  const engine = createEngine(createRegistry(), createJournal());
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) continue;
    if (line.toUpperCase() === "EXIT" || line.toUpperCase() === "QUIT") break;
    try {
      const parsed = parseLine(line);
      const replies = dispatch(engine, parsed.command, parsed.pairs);
      for (const reply of replies) out.write(reply + "\n");
    } catch (error) {
      const code = error instanceof InputError ? error.code : "INTERNAL";
      out.write("ERR " + code + "\n");
    }
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"), process.stdout);
  return 0;
}

if (require.main === module) process.exitCode = main();
module.exports = { dispatch, run };
