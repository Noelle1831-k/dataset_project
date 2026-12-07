"use strict";

const { STATUSES } = require("./domain");
const { ensureKeys, parseEnum, parseIntStrict } = require("./lexer");

const SORT_FIELDS = ["id", "score", "level", "lines", "status"];

function sortValue(run, field) {
  if (field === "score") return run.score;
  if (field === "level") return run.level;
  if (field === "lines") return run.lines;
  if (field === "status") return run.status;
  return run.id;
}

function queryRuns(registry, args) {
  ensureKeys(args, ["level", "status", "min_score", "sort", "order", "limit"]);
  const level = parseIntStrict(args, "level", false, null, 1, 5);
  const status = parseEnum(args, "status", STATUSES, false, null);
  const minScore = parseIntStrict(args, "min_score", false, null, 0, null);
  const sort = parseEnum(args, "sort", SORT_FIELDS, false, "id");
  const order = parseEnum(args, "order", ["asc", "desc"], false, "asc");
  const limit = parseIntStrict(args, "limit", false, 50, 1, 50);
  const selected = [];
  for (const run of registry.ordered()) {
    if (level !== null && run.level !== level) continue;
    if (status !== null && run.status !== status) continue;
    if (minScore !== null && run.score < minScore) continue;
    selected.push(run);
  }
  selected.sort((left, right) => left.id - right.id);
  selected.sort((left, right) => {
    const a = sortValue(left, sort);
    const b = sortValue(right, sort);
    if (a < b) return order === "asc" ? -1 : 1;
    if (a > b) return order === "asc" ? 1 : -1;
    return 0;
  });
  const lines = [];
  for (const run of selected.slice(0, limit)) {
    lines.push(`RUN id=${run.id} level=${run.level} status=${run.status} ` +
      `score=${run.score} lines=${run.lines} moves=${run.moves} target=${run.target}`);
  }
  const shown = Math.min(selected.length, limit);
  lines.push(`END count=${shown} total=${registry.total()}`);
  return lines;
}

function leaderboard(registry, level = null, limit = 3) {
  const candidates = [];
  for (const run of registry.ordered()) {
    if (level !== null && run.level !== level) continue;
    if (run.status === "active") continue;
    candidates.push(run);
  }
  candidates.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.lines !== right.lines) return right.lines - left.lines;
    return left.id - right.id;
  });
  return candidates.slice(0, limit);
}

module.exports = { SORT_FIELDS, sortValue, queryRuns, leaderboard };
