"use strict";

const {
  LexError, METRICS, decodeEnum, decodeInt, decodeName, requireKeys
} = require("./lexer");

function evaluateMetrics(track) {
  const values = track.keys.map((key) => key.value);
  values.sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return null;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = Math.floor(total / count);
  let median;
  if (count % 2 === 1) {
    median = values[Math.floor(count / 2)];
  } else {
    median = Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
  }
  const p90 = values[Math.floor((count - 1) * 90 / 100)];
  const score = Math.floor((mean + median + p90) / 3);
  return {
    count, min: values[0], max: values[count - 1], mean, median, p90,
    span: values[count - 1] - values[0], score
  };
}

function reportLines(registry, args) {
  requireKeys(args, ["track"], ["track"]);
  const name = decodeName(args.track);
  const track = registry.find(name);
  if (track === undefined) {
    throw new LexError("NOT_FOUND");
  }
  const stats = evaluateMetrics(track);
  if (stats === null) {
    throw new LexError("EMPTY");
  }
  return [`REPORT track=${name} count=${stats.count} min=${stats.min} max=${stats.max} ` +
    `mean=${stats.mean} median=${stats.median} p90=${stats.p90} score=${stats.score}`];
}

function leaderboardLines(registry, args) {
  requireKeys(args, ["metric", "limit"], ["metric"]);
  const metric = decodeEnum(args.metric, METRICS);
  const limit = decodeInt(args.limit === undefined ? "3" : args.limit, 1, 32);
  const rows = registry.ordered().map((track) => {
    const stats = evaluateMetrics(track);
    return { name: track.name, value: stats === null ? 0 : stats[metric] };
  });
  rows.sort((left, right) => {
    if (right.value !== left.value) {
      return right.value - left.value;
    }
    if (left.name < right.name) {
      return -1;
    }
    return left.name > right.name ? 1 : 0;
  });
  const page = rows.slice(0, limit);
  const lines = [`LEADERBOARD metric=${metric}`];
  page.forEach((row, index) => {
    lines.push(`RANK ${index + 1} track=${row.name} value=${row.value}`);
  });
  return lines;
}

module.exports = { evaluateMetrics, reportLines, leaderboardLines };
