"use strict";

const { CLASSES } = require("./domain");
const { decodeChoice, rejectExtra } = require("./lexer");

function percentileIndex(count, percent) {
  if (count <= 0) return 0;
  return Math.floor(((count - 1) * percent) / 100);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summarize(registry, klass) {
  const racers = registry.all().filter((r) => klass === "all" || r.klass === klass);
  const results = registry.getResults().filter((item) => klass === "all" || item.klass === klass);
  const scores = results.map((item) => item.score);
  const runs = scores.length;
  let total = 0;
  for (const score of scores) total += score;
  const mean = runs ? Math.floor(total / runs) : 0;
  const ordered = scores.slice().sort((a, b) => a - b);
  const p90 = runs ? ordered[percentileIndex(runs, 90)] : 0;
  let best = 0;
  for (const score of scores) if (score > best) best = score;
  const busts = results.filter((item) => item.busted).length;
  return { racers: racers.length, runs, mean, median: median(scores), p90, best, busts };
}

function stats(registry, args) {
  if (rejectExtra(args, ["class"])) return ["ERR ARG"];
  const klass = decodeChoice(args.class, ["all"].concat(CLASSES), "all");
  if (klass === null) return ["ERR ARG"];
  const report = summarize(registry, klass);
  return ["OK STATS racers=" + report.racers + " runs=" + report.runs
    + " mean=" + report.mean + " median=" + report.median + " p90=" + report.p90
    + " best=" + report.best + " busts=" + report.busts];
}

module.exports = { percentileIndex, median, summarize, stats };
