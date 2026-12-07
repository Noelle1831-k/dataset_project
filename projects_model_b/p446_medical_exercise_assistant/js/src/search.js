"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

function compareId(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function handleFilter(registry, args) {
  const bad = lexer.requireKeys(args,
    ["condition", "max_level", "max_impact", "sort", "limit"], ["condition"]);
  if (bad) return [bad];
  const condition = lexer.readId(args, "condition", true);
  const maxLevel = lexer.parseIntArg(args, "max_level", false, 5, 1, 5);
  const maxImpact = lexer.parseIntArg(args, "max_impact", false, 100, 0, 100);
  const limit = lexer.parseIntArg(args, "limit", false, 100, 1, 100);
  const sort = lexer.readId(args, "sort", false);
  if (condition.error || maxLevel.error || maxImpact.error || limit.error ||
      sort.error) {
    return [condition.error || maxLevel.error || maxImpact.error ||
      limit.error || sort.error];
  }
  let sortKey = sort.value;
  if (sortKey === null) sortKey = "id";
  if (!domain.SORT_KEYS.includes(sortKey)) return ["ERR ARG"];
  const selected = [];
  for (const item of registry.exercises.values()) {
    if (item.condition !== condition.value) continue;
    if (item.level > maxLevel.value || item.impact > maxImpact.value) continue;
    selected.push(item);
  }
  if (sortKey === "level") {
    selected.sort((a, b) => (a.level - b.level) || compareId(a.exId, b.exId));
  } else if (sortKey === "impact") {
    selected.sort((a, b) => (a.impact - b.impact) || compareId(a.exId, b.exId));
  } else {
    selected.sort((a, b) => compareId(a.exId, b.exId));
  }
  const rows = selected.slice(0, limit.value);
  const lines = [];
  for (const item of rows) {
    lines.push("EX id=" + item.exId + " name=" + item.name + " condition=" +
      item.condition + " level=" + item.level + " reps=" + item.reps +
      " hold=" + item.hold + " impact=" + item.impact);
  }
  lines.push("COUNT " + rows.length);
  return lines;
}

function evaluateLeaderboard(registry, k, condition) {
  const candidates = [];
  for (const [patient, plan] of registry.plans) {
    const exercise = registry.getExercise(plan.exId);
    if (exercise === null) continue;
    if (condition !== null && exercise.condition !== condition) continue;
    const stats = metrics.evaluateMetrics(registry, patient);
    if (stats === null || Object.keys(stats).length === 0) continue;
    candidates.push({ patient, stats });
  }
  candidates.sort((a, b) => (b.stats.score - a.stats.score) ||
    (b.stats.adherence - a.stats.adherence) || compareId(a.patient, b.patient));
  const rows = candidates.slice(0, k);
  const lines = [];
  rows.forEach((row, index) => {
    lines.push(metrics.formatRank(index + 1, row.patient, row.stats));
  });
  return lines.length === 0 ? ["ERR EMPTY"] : lines;
}

function handleLeaderboard(registry, args) {
  const bad = lexer.requireKeys(args, ["k", "condition"], []);
  if (bad) return [bad];
  const k = lexer.parseIntArg(args, "k", false, 5, 1, 20);
  const condition = lexer.readId(args, "condition", false);
  if (k.error || condition.error) return [k.error || condition.error];
  return evaluateLeaderboard(registry, k.value, condition.value);
}

module.exports = { handleFilter, handleLeaderboard, evaluateLeaderboard };
