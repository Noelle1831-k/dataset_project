"use strict";

const { FILTER_SORTS, RANK_METRICS, recordMetric, validSport } = require("./domain");
const { exactKeys, intKey, parseArgs } = require("./lexer");

function fail(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function evaluateFilter(registry, tokens) {
  const args = parseArgs(tokens);
  if (!exactKeys(args, ["sport", "min_goals", "sort", "limit"])) return fail("SYNTAX");
  if (args.sport !== "ANY" && !validSport(args.sport)) return fail("ARG");
  const minGoals = intKey(args, "min_goals");
  const limit = intKey(args, "limit");
  if (minGoals === null || limit === null) return fail("ARG");
  if (minGoals < 0 || minGoals > 20 || limit < 1 || limit > 50) return fail("BOUNDS");
  if (!FILTER_SORTS.includes(args.sort)) return fail("ARG");
  const rows = [];
  for (const record of Object.values(registry.snapshot().records)) {
    const athlete = registry.getAthlete(record.athlete);
    if (athlete === undefined || record.goals < minGoals) continue;
    if (args.sport !== "ANY" && athlete.sport !== args.sport) continue;
    rows.push([record, athlete]);
  }
  const metric = args.sort;
  rows.sort((left, right) => (recordMetric(right[0], metric) - recordMetric(left[0], metric)) || (left[0].rec - right[0].rec));
  const chosen = rows.slice(0, limit);
  const lines = [`OK FILTER count=${chosen.length}`];
  for (const [record, athlete] of chosen) {
    lines.push(`ROW rec=R${record.rec} athlete=${record.athlete} match=${record.match} sport=${athlete.sport} goals=${record.goals} assists=${record.assists} minutes=${record.minutes} rating=${record.rating}`);
  }
  return { ok: true, lines };
}

function evaluateLeaderboard(registry, tokens) {
  const args = parseArgs(tokens);
  if (!exactKeys(args, ["sport", "metric", "top"])) return fail("SYNTAX");
  if (!validSport(args.sport)) return fail("ARG");
  if (!RANK_METRICS.includes(args.metric)) return fail("ARG");
  const top = intKey(args, "top");
  if (top === null) return fail("ARG");
  if (top < 1 || top > 50) return fail("BOUNDS");
  const entries = [];
  for (const athlete of Object.values(registry.snapshot().athletes)) {
    if (athlete.sport !== args.sport) continue;
    const aggregate = registry.aggregate(athlete.athlete);
    if (aggregate.games < 1) continue;
    entries.push([athlete.athlete, aggregate]);
  }
  entries.sort((left, right) => (right[1][args.metric] - left[1][args.metric]) || (left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0));
  const chosen = entries.slice(0, top);
  const lines = [`OK LEADERBOARD count=${chosen.length}`];
  chosen.forEach(([athleteId, total], index) => {
    lines.push(`RANK place=${index + 1} athlete=${athleteId} games=${total.games} goals=${total.goals} assists=${total.assists} minutes=${total.minutes} rating=${total.rating} score=${total.score}`);
  });
  return { ok: true, lines };
}

module.exports = { evaluateFilter, evaluateLeaderboard };
