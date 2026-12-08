"use strict";
// stdin/stdout router that owns the process-lifetime simulation context.

const fs = require("fs");
const { tokenize, parseKv, boundedInt, tokenId, exactKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { selectSnipers, leaderboard } = require("./search");
const { summaryLine, renderSniper, renderMission } = require("./metrics");

function report(pairs, registry) {
  if (!("mode" in pairs)) {
    exactKeys(pairs, []);
    return [summaryLine(registry)];
  }
  const mode = pairs.mode.toLowerCase();
  if (mode === "summary") {
    exactKeys(pairs, ["mode"]);
    return [summaryLine(registry)];
  }
  if (mode === "filter") {
    exactKeys(pairs, ["mode", "field"], ["min", "max", "order", "limit"]);
    const field = pairs.field;
    const low = boundedInt(pairs.min === undefined ? "0" : pairs.min, -1, 1000);
    const high = boundedInt(pairs.max === undefined ? "100" : pairs.max, -1, 1000);
    const order = (pairs.order === undefined ? "desc" : pairs.order).toLowerCase();
    if (order !== "asc" && order !== "desc") throw new Error("range");
    const limit = boundedInt(pairs.limit === undefined ? "5" : pairs.limit, 1, 20);
    const found = selectSnipers(registry.sniperList(), field, low, high, order === "desc", limit);
    return [`REPORT mode=filter count=${found.total}`].concat(found.page.map(renderSniper));
  }
  if (mode === "leaderboard") {
    exactKeys(pairs, ["mode"], ["field", "limit"]);
    const field = pairs.field === undefined ? "skill" : pairs.field;
    const limit = boundedInt(pairs.limit === undefined ? "3" : pairs.limit, 1, 20);
    const found = leaderboard(registry.sniperList(), field, limit);
    return [`REPORT mode=leaderboard count=${found.total}`].concat(found.page.map(renderSniper));
  }
  if (mode === "query") {
    exactKeys(pairs, ["mode", "id"]);
    const sniper = registry.sniper(tokenId(pairs.id));
    if (!sniper) throw new Error("not_found");
    return [renderSniper(sniper)];
  }
  if (mode === "mission") {
    exactKeys(pairs, ["mode", "id"]);
    const mission = registry.mission(tokenId(pairs.id));
    if (!mission) throw new Error("not_found");
    return [renderMission(mission)];
  }
  throw new Error("syntax");
}

function handle(rawLine, context) {
  const tokens = tokenize(rawLine);
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  try {
    const pairs = parseKv(tokens.slice(1));
    let lines;
    if (command === "INIT") lines = context.operations.init(pairs);
    else if (command === "RECRUIT") lines = context.operations.recruit(pairs);
    else if (command === "MISSION") lines = context.operations.mission(pairs);
    else if (command === "ASSIGN") lines = context.operations.assign(pairs);
    else if (command === "FIRE") lines = context.operations.fire(pairs);
    else if (command === "REPORT") {
      if (!context.registry.isOnline()) throw new Error("no_init");
      lines = report(pairs, context.registry);
    } else if (command === "ROLLBACK") {
      if (!context.registry.isOnline()) throw new Error("no_init");
      exactKeys(pairs, [], ["steps"]);
      const steps = boundedInt(pairs.steps === undefined ? "1" : pairs.steps, 1, 1000000);
      const result = context.journal.rollback(steps);
      context.registry.restore(result.restored);
      lines = [
        `OK ROLLBACK steps=${steps} budget=${context.registry.budget()} ` +
        `snipers=${context.registry.sniperCount()} missions=${context.registry.missionCount()} ` +
        `history=${result.history - steps}`,
      ];
    } else {
      throw new Error("unknown_cmd");
    }
    return { lines, stop: false };
  } catch (issue) {
    const code = issue && issue.message ? issue.message.toUpperCase() : "STATE";
    return { lines: [`ERR ${code}`], stop: false };
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  for (const rawLine of input.split(/\r?\n/)) {
    if (!rawLine.trim()) continue;
    const outcome = handle(rawLine, { registry, journal, operations });
    for (const line of outcome.lines) console.log(line);
    if (outcome.stop) break;
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handle, main };
