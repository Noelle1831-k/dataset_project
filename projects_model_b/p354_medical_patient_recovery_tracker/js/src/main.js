"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");

function textField(pairs, key) {
  if (!(key in pairs)) throw lexer.makeError("ARG");
  return pairs[key];
}

function handleRegister(engine, pairs) {
  lexer.rejectExtra(pairs, ["id", "name", "plan", "baseline"]);
  const plan = lexer.decodeWord(pairs, "plan", domain.PLANS);
  const baseline = lexer.decodeInt(pairs, "baseline", domain.BASELINE_MIN, domain.BASELINE_MAX);
  return [engine.register(textField(pairs, "id"), textField(pairs, "name"), plan, baseline)];
}

function handleMilestone(engine, pairs) {
  lexer.rejectExtra(pairs, ["id", "kind", "points"]);
  const kind = lexer.decodeWord(pairs, "kind", domain.KINDS);
  const points = lexer.decodeInt(pairs, "points", 0, domain.POINTS_MAX);
  return [engine.milestone(textField(pairs, "id"), kind, points)];
}

function handleUpdate(engine, pairs) {
  lexer.rejectExtra(pairs, ["id", "status"]);
  const status = lexer.decodeWord(pairs, "status", domain.STATUSES);
  return [engine.update(textField(pairs, "id"), status)];
}

function handleReport(engine, pairs) {
  lexer.rejectExtra(pairs, ["id"]);
  return [engine.report(textField(pairs, "id"))];
}

function handleFilter(engine, pairs) {
  lexer.rejectExtra(pairs, ["status", "plan", "min_score", "kind", "sort", "k"]);
  const status = lexer.decodeWord(pairs, "status", domain.STATUSES, null);
  const plan = lexer.decodeWord(pairs, "plan", domain.PLANS, null);
  const kind = lexer.decodeWord(pairs, "kind", domain.KINDS, null);
  const sortKey = lexer.decodeWord(pairs, "sort", search.SORTS, "score");
  const minScore = lexer.decodeInt(pairs, "min_score", 0, domain.SCORE_CAP, 0);
  const limit = lexer.decodeInt(pairs, "k", 0, 100, 0);
  const selected = search.filterPatients(engine.registry, status, plan, minScore, kind, sortKey, limit);
  return metrics.filterBlock(selected);
}

function handleLeaderboard(engine, pairs) {
  lexer.rejectExtra(pairs, ["k"]);
  const topK = lexer.decodeInt(pairs, "k", 1, 50);
  if (engine.registry.size() === 0) throw lexer.makeError("EMPTY");
  return metrics.leaderboardBlock(search.leaderboard(engine.registry, topK));
}

function handleRollback(engine, pairs) {
  lexer.rejectExtra(pairs, ["id", "steps"]);
  const pid = "id" in pairs ? pairs.id : undefined;
  const steps = lexer.decodeInt(pairs, "steps", 1, 99, 1);
  return [engine.rollback(pid, steps)];
}

const ROUTES = {
  REGISTER: handleRegister,
  MILESTONE: handleMilestone,
  UPDATE: handleUpdate,
  REPORT: handleReport,
  FILTER: handleFilter,
  LEADERBOARD: handleLeaderboard,
  ROLLBACK: handleRollback,
};

function run(text, streamOut) {
  const out = streamOut || process.stdout;
  const registry = createRegistry();
  const engine = createEngine(registry, createJournal());
  for (const raw of text.split(/\r?\n/)) {
    if (raw.trim().length === 0) continue;
    let lines;
    try {
      const tokens = lexer.splitTokens(raw);
      const command = lexer.decodeCommand(tokens);
      if (command === "EXIT" || command === "QUIT") return 0;
      const pairs = lexer.decodePairs(tokens);
      const handler = ROUTES[command];
      if (!handler) throw lexer.makeError("UNKNOWN_CMD");
      lines = handler(engine, pairs);
    } catch (error) {
      const code = error && error.code ? error.code : "ARG";
      lines = ["ERR " + code];
    }
    for (const item of lines) out.write(item + "\n");
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  main();
}

module.exports = { ROUTES, run, main };
