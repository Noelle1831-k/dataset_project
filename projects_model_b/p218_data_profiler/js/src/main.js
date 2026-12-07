"use strict";

const fs = require("fs");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { CommandError, tokenize, decodeId, requireKeys, rejectUnknown } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { formatProfile, decodeBand } = require("./metrics");
const { filterDatasets, rankDatasets } = require("./search");

function createApp() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);

  function dispatch(command, params) {
    if (command === "REGISTER") return [engine.register(params)];
    if (command === "UPDATE") return [engine.update(params)];
    if (command === "REMOVE") return [engine.remove(params)];
    if (command === "ROLLBACK") return [engine.rollback(params)];
    if (command === "PROFILE") {
      rejectUnknown(params, ["id", "band"]);
      requireKeys(params, ["id"]);
      const dataset = registry.get(decodeId(params.id));
      if (!dataset) throw new CommandError("NOT_FOUND");
      return [formatProfile(dataset, decodeBand(params))];
    }
    if (command === "RANK") return rankDatasets(registry, params);
    if (command === "FILTER") return filterDatasets(registry, params);
    throw new CommandError("UNKNOWN_CMD");
  }

  function run(source) {
    const rows = source.split(/\r?\n/);
    let stopped = false;
    for (const raw of rows) {
      if (stopped) break;
      try {
        const parsed = tokenize(raw);
        if (parsed === null) continue;
        if (parsed.command === "EXIT" || parsed.command === "QUIT") {
          stopped = true;
          continue;
        }
        const lines = dispatch(parsed.command, parsed.params);
        for (const line of lines) process.stdout.write(line + "\n");
      } catch (error) {
        if (error instanceof CommandError) {
          process.stdout.write("ERR " + error.code + "\n");
        } else {
          process.stdout.write("ERR INTERNAL\n");
        }
      }
    }
    return 0;
  }

  return { dispatch, run };
}

function main() {
  const source = fs.readFileSync(0, "utf8");
  return createApp().run(source);
}

if (require.main === module) main();

module.exports = { createApp, main };
