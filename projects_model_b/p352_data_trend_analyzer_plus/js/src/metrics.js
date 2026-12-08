// Integer statistical rollups, forecast projections, and record formats.
const domain = require("./domain");
const lexer = require("./lexer");

function truncDiv(total, count) {
  if (count <= 0) {
    return 0;
  }
  if (total >= 0) {
    return Math.floor(total / count);
  }
  return -Math.floor((-total) / count);
}

function evaluateMetrics(series) {
  const values = series.values;
  if (values.length === 0) {
    return { mean: 0, median: 0, latest: 0, trend: 0 };
  }
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  const mean = truncDiv(total, values.length);
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  const median = ordered.length % 2 === 1
    ? ordered[middle]
    : truncDiv(ordered[middle - 1] + ordered[middle], 2);
  let deltas = 0;
  for (let index = 1; index < values.length; index += 1) {
    deltas += values[index] - values[index - 1];
  }
  const trend = values.length > 1 ? truncDiv(deltas, values.length - 1) : 0;
  return { mean, median, latest: values[values.length - 1], trend };
}

function formatRow(series) {
  const stats = evaluateMetrics(series);
  return "ROW id=" + series.seriesId + " mean=" + stats.mean +
    " median=" + stats.median + " latest=" + stats.latest +
    " n=" + series.values.length + " trend=" + stats.trend;
}

function forecastLines(registry, args) {
  lexer.requireArgs(args, ["id", "horizon"], ["id", "horizon"]);
  if (!domain.validToken(args.id, domain.MAX_ID)) {
    return { status: domain.ST.BAD_ID, lines: [] };
  }
  const series = registry.find(args.id);
  if (series === undefined) {
    return { status: domain.ST.NOT_FOUND, lines: [] };
  }
  if (series.values.length < 2) {
    return { status: domain.ST.EMPTY, lines: [] };
  }
  const horizon = lexer.parseHorizon(args.horizon);
  const stats = evaluateMetrics(series);
  const base = stats.latest;
  const slope = stats.trend;
  const lines = ["FORECAST id=" + args.id + " slope=" + slope +
    " base=" + base + " horizon=" + horizon];
  for (let step = 1; step <= horizon; step += 1) {
    lines.push("PREDICT step=" + step + " value=" + (base + slope * step));
  }
  return { status: domain.ST.OK, lines };
}

module.exports = { truncDiv, evaluateMetrics, formatRow, forecastLines };
