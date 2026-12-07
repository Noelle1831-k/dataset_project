"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createSearch } = require("./search");
const { evaluateMetrics } = require("./metrics");

const ARGS = {
  INIT: new Set(["gold", "mana", "wood", "pop", "happy"]),
  BUILD: new Set(["id", "type", "x", "y", "tier"]),
  UPGRADE: new Set(["id"]),
  DEMOLISH: new Set(["id"]),
  STEP: new Set(["n"]),
  UNDO: new Set(["n"]),
};
const REPORT_ARGS = {
  summary: new Set(),
  inspect: new Set(["id"]),
  list: new Set(["type", "tier", "sort", "order", "limit"]),
  leaderboard: new Set(["limit"]),
  stats: new Set(),
};

function routeReport(pairs, search, metrics, state, registry) {
  const mode = (pairs.mode || "summary").toLowerCase();
  if (!Object.prototype.hasOwnProperty.call(REPORT_ARGS, mode)) {
    return ["ERR BAD_MODE mode=" + mode];
  }
  const allowed = new Set(REPORT_ARGS[mode]);
  allowed.add("mode");
  const extra = lexer.rejectExtra(pairs, allowed);
  if (extra !== null) return [extra];
  if (mode === "summary") return [metrics.summary(state)];
  if (mode === "stats") return [metrics.statistics(registry.items())];
  if (mode === "inspect") {
    const lookup = lexer.getArg(pairs, "id");
    const id = lexer.decodeId(lookup.value);
    if (lookup.error !== null || id === null) return [lookup.error || "ERR BAD_VALUE"];
    const item = registry.find(id);
    return item === undefined ? ["ERR NOT_FOUND id=" + id] : [metrics.inspect(item)];
  }
  const fallback = mode === "leaderboard" ? "5" : "50";
  const limit = lexer.decodeInt(pairs.limit === undefined ? fallback : pairs.limit);
  if (limit === null || limit < 1 || limit > 100) return ["ERR BAD_VALUE"];
  if (mode === "leaderboard") {
    const rows = search.leaderboard(limit);
    const lines = rows.map((item, index) => metrics.rankRow(index + 1, item));
    lines.push("COUNT n=" + rows.length);
    return lines;
  }
  const kind = (pairs.type || "all").toLowerCase();
  if (kind !== "all" && lexer.decodeType(kind) === null) return ["ERR BAD_VALUE"];
  const tier = lexer.decodeInt(pairs.tier === undefined ? "0" : pairs.tier);
  if (tier === null || tier < 0 || tier > domain.MAX_TIER) return ["ERR BAD_VALUE"];
  const sortKey = (pairs.sort || "value").toLowerCase();
  const order = (pairs.order || "desc").toLowerCase();
  if (!["id", "tier", "value"].includes(sortKey)) return ["ERR BAD_VALUE"];
  if (!["asc", "desc"].includes(order)) return ["ERR BAD_VALUE"];
  let rows = search.filtered(kind, tier);
  rows = search.ordered(rows, sortKey, order === "desc").slice(0, limit);
  const lines = rows.map((item, index) => metrics.listRow(index + 1, item));
  lines.push("COUNT n=" + rows.length);
  return lines;
}

function dispatch(command, pairs, engine, search, metrics) {
  if (command !== "REPORT") {
    const extra = lexer.rejectExtra(pairs, ARGS[command]);
    if (extra !== null) return [extra];
  }
  if (command === "INIT") return engine.reset(pairs);
  if (command === "BUILD") return engine.build(pairs);
  if (command === "UPGRADE") return engine.upgrade(pairs);
  if (command === "DEMOLISH") return engine.demolish(pairs);
  if (command === "STEP") return engine.step(pairs);
  if (command === "UNDO") return engine.undo(pairs);
  return routeReport(pairs, search, metrics, engine.getState(), engine.registry);
}

function main() {
  const registry = createRegistry();
  const engine = createEngine(registry, createJournal());
  engine.registry = registry;
  const search = createSearch(registry);
  const metrics = evaluateMetrics(registry);
  const lines = fs.readFileSync(0, "utf8").split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    const parsed = lexer.splitLine(raw);
    const command = parsed.command;
    if (command === null) continue;
    if (command === "EXIT" || command === "QUIT") break;
    const loading = lexer.decodePairs(parsed.tokens);
    if (loading.error !== null) {
      output.push(loading.error);
      continue;
    }
    if (Object.prototype.hasOwnProperty.call(ARGS, command) === false && command !== "REPORT") {
      output.push("ERR UNKNOWN_CMD");
      continue;
    }
    if (engine.getState() === null && command !== "INIT") {
      output.push("ERR NOT_INITIALIZED");
      continue;
    }
    for (const line of dispatch(command, loading.pairs, engine, search, metrics)) {
      output.push(line);
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

if (require.main === module) main();

module.exports = { routeReport, dispatch, main };
