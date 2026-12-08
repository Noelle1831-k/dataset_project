"use strict";
const ARCHETYPES = ["RUSH", "CONTROL", "ECON", "HYBRID"];

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function evaluateMetrics(registry) {
  const items = registry.values();
  if (items.length === 0) {
    return ["REPORT strategies=0 moves=0 total_score=0 avg_score=0 median_score=0 max_score=0 min_score=0"];
  }
  let total = 0;
  let moves = 0;
  const scores = [];
  for (const item of items) {
    total += item.score;
    moves += item.moves;
    scores.push(item.score);
  }
  const lines = [`REPORT strategies=${items.length} moves=${moves} total_score=${total} avg_score=${Math.floor(total / items.length)} median_score=${median(scores)} max_score=${Math.max(...scores)} min_score=${Math.min(...scores)}`];
  for (const archetype of ARCHETYPES) {
    const group = items.filter((item) => item.archetype === archetype);
    if (group.length === 0) continue;
    let groupTotal = 0;
    let groupMoves = 0;
    for (const item of group) { groupTotal += item.score; groupMoves += item.moves; }
    lines.push(`ARCH ${archetype} count=${group.length} moves=${groupMoves} score=${groupTotal} avg=${Math.floor(groupTotal / group.length)}`);
  }
  return lines;
}

module.exports = { evaluateMetrics };
