// Inclusive predicate filtering, multi-key sorting, and top-K projection.
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

function compareRows(mode, left, right) {
  let delta = 0;
  if (mode === "mean") {
    delta = metrics.evaluateMetrics(left).mean - metrics.evaluateMetrics(right).mean;
  } else if (mode === "latest") {
    delta = metrics.evaluateMetrics(left).latest - metrics.evaluateMetrics(right).latest;
  } else if (mode === "trend") {
    delta = metrics.evaluateMetrics(left).trend - metrics.evaluateMetrics(right).trend;
  }
  if (delta !== 0) {
    return delta < 0 ? -1 : 1;
  }
  if (left.seriesId < right.seriesId) {
    return -1;
  }
  return left.seriesId > right.seriesId ? 1 : 0;
}

function filterSeries(registry, args) {
  lexer.requireArgs(args, ["min", "max", "sort", "top"], ["min", "max"]);
  const low = lexer.parseValue(args.min);
  const high = lexer.parseValue(args.max);
  if (low > high) {
    throw new lexer.LexError("RANGE");
  }
  const mode = Object.prototype.hasOwnProperty.call(args, "sort")
    ? args.sort.toLowerCase() : "id";
  if (!["id", "mean", "latest", "trend"].includes(mode)) {
    return { status: domain.ST.ARG, lines: [] };
  }
  const limit = Object.prototype.hasOwnProperty.call(args, "top")
    ? lexer.parseTop(args.top) : null;
  const selected = registry.ordered().filter((series) => {
    if (series.values.length === 0) {
      return false;
    }
    const mean = metrics.evaluateMetrics(series).mean;
    return low <= mean && mean <= high;
  });
  selected.sort((left, right) => compareRows(mode, left, right));
  const shown = limit !== null && limit < selected.length
    ? selected.slice(0, limit) : selected;
  const lines = ["RESULT count=" + shown.length + " total=" + registry.totalPoints()];
  for (let index = 0; index < shown.length; index += 1) {
    lines.push(metrics.formatRow(shown[index]));
  }
  return { status: domain.ST.OK, lines };
}

module.exports = { filterSeries };
