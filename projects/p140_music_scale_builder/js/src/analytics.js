const { failure } = require("./parser");

function collect(state) {
  const counts = [];
  let total = 0;
  let empty = 0;
  for (const scale of state.scales) {
    const count = scale.count();
    counts.push(count);
    total += count;
    if (count === 0) {
      empty += 1;
    }
  }
  return { counts, total, empty };
}

function distribution(counts) {
  const buckets = new Map();
  for (const count of counts) {
    const seen = buckets.get(count);
    buckets.set(count, seen === undefined ? 1 : seen + 1);
  }
  const rows = [];
  const keys = Array.from(buckets.keys()).sort((left, right) => left - right);
  for (const key of keys) {
    rows.push([key, buckets.get(key)]);
  }
  return rows;
}

function stats(state, req) {
  if (!req.arity(1)) {
    return failure(req);
  }
  const scales = state.scales.length;
  if (scales === 0) {
    return "STATS 0 0 0 0 0 0";
  }
  const { counts, total, empty } = collect(state);
  const ordered = counts.slice().sort((left, right) => left - right);
  const mean = Math.floor(total / scales);
  const median = ordered[Math.floor((scales - 1) / 2)];
  const maximum = ordered[ordered.length - 1];
  const lines = ["STATS " + scales + " " + total + " " + mean + " " + median + " " + maximum + " " + empty];
  for (const row of distribution(counts)) {
    lines.push("DIST " + row[0] + " " + row[1]);
  }
  return lines.join("\n");
}

module.exports = { collect, distribution, stats };
