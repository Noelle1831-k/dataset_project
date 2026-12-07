"use strict";

const { impact, validToken } = require("./domain");
const { exactKeys, parseArgs } = require("./lexer");

function createMetricsCalculator() {
  function summarize(values) {
    if (values.length === 0) return { mean: 0, median: 0, p90: 0, best: 0 };
    const ordered = values.slice().sort((left, right) => left - right);
    let total = 0;
    for (const value of ordered) total += value;
    const count = ordered.length;
    const mean = Math.floor(total / count);
    const median = count % 2 === 1 ? ordered[Math.floor(count / 2)] :
      Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
    const index = Math.floor(((count - 1) * 9) / 10);
    return { mean, median, p90: ordered[index], best: ordered[ordered.length - 1] };
  }

  function report(registry, tokens) {
    const args = parseArgs(tokens);
    if (!exactKeys(args, ["athlete"])) return { ok: false, lines: ["ERR SYNTAX"] };
    if (!validToken(args.athlete)) return { ok: false, lines: ["ERR ARG"] };
    const athlete = registry.getAthlete(args.athlete);
    if (athlete === undefined) return { ok: false, lines: ["ERR NOT_FOUND"] };
    const records = registry.recordsFor(args.athlete);
    const aggregate = registry.aggregate(args.athlete);
    const ratings = records.map((record) => record.rating);
    const impacts = records.map((record) => impact(record));
    const rating = summarize(ratings);
    const score = summarize(impacts);
    let outliers = 0;
    for (const value of impacts) {
      if (value > 2 * score.mean) outliers += 1;
    }
    const lines = [
      `OK REPORT athlete=${args.athlete} games=${aggregate.games}`,
      `SUMMARY goals=${aggregate.goals} assists=${aggregate.assists} minutes=${aggregate.minutes} score=${aggregate.score}`,
      `METRIC rating mean=${rating.mean} median=${rating.median} p90=${rating.p90} best=${rating.best}`,
      `METRIC impact mean=${score.mean} median=${score.median} p90=${score.p90} best=${score.best}`,
      `FLAG outliers=${outliers}`
    ];
    return { ok: true, lines };
  }

  return { summarize, report };
}

module.exports = { createMetricsCalculator };
