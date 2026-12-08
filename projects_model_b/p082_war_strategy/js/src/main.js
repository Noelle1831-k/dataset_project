"use strict";

const fs = require("fs");
const {
  ProtocolError, BAD_ARG, allowOnly, parseLine,
} = require("./lexer");
const { createOperationEngine } = require("./ops");
const { filterTerritories, leaderboard } = require("./search");
const {
  renderInspect, renderFilter, renderLeaderboard, renderStats,
} = require("./metrics");

const REPORT_KEYS = [
  "mode", "owner", "terrain", "min_income", "max_income", "min_troops",
  "max_troops", "sort", "dir", "limit", "k",
];

function handleReport(engine, args) {
  allowOnly(args, REPORT_KEYS);
  if (!Object.prototype.hasOwnProperty.call(args, "mode")) {
    throw new ProtocolError(BAD_ARG, "missing mode");
  }
  if (args.mode === "filter") {
    return renderFilter(filterTerritories(engine.registry.allItems(), args));
  }
  if (args.mode === "leaderboard") {
    allowOnly(args, ["mode", "k"]);
    return renderLeaderboard(leaderboard(engine.registry.ownerTotals(), args));
  }
  if (args.mode === "stats") {
    allowOnly(args, ["mode"]);
    const items = engine.registry.allItems();
    return [renderStats(items, engine.registry.ownerTotals().length)];
  }
  throw new ProtocolError(BAD_ARG, "mode " + args.mode);
}

function dispatch(engine, command, args) {
  if (command === "INIT") return [engine.init(args)];
  if (command === "REGISTER") return [engine.register(args)];
  if (command === "MOBILIZE") return [engine.mobilize(args)];
  if (command === "MARCH") return [engine.march(args)];
  if (command === "ROLLBACK") return [engine.rollback(args)];
  if (command === "INSPECT") return [renderInspect(engine.inspect(args))];
  if (command === "REPORT") return handleReport(engine, args);
  throw new ProtocolError("UNKNOWN_CMD", command);
}

function run(text) {
  const engine = createOperationEngine();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    try {
      const parsed = parseLine(lines[index]);
      if (parsed === null) continue;
      if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
      const produced = dispatch(engine, parsed.command, parsed.args);
      for (const line of produced) output.push(line);
    } catch (error) {
      if (error instanceof ProtocolError) {
        output.push("ERR " + error.code);
      } else {
        output.push("ERR INTERNAL");
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
}

main();

module.exports = { handleReport, dispatch, run };
