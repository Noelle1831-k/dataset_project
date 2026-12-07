"use strict";
const { modelProbabilities, STATUSES } = require("./domain");
const { topEdge } = require("./search");
const compareId = (left, right) => (left < right ? -1 : left > right ? 1 : 0);

function average(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor(((ordered.length - 1) * percent) / 100)];
}

function outlierCount(values) {
  if (values.length < 3) return 0;
  const mean = average(values);
  return values.filter((value) => Math.abs(value - mean) > 250).length;
}

function summarize(matches) {
  const homeProbs = matches.map((match) => modelProbabilities(match)[0]);
  const edgeValues = matches.map(topEdge);
  const counts = { OPEN: 0, VOID: 0, SETTLED: 0 };
  for (const match of matches) counts[match.status] += 1;
  let top = "-";
  if (matches.length > 0) {
    const ordered = matches.slice().sort((left, right) => {
      const gap = topEdge(right) - topEdge(left);
      return gap !== 0 ? gap : compareId(left.matchId, right.matchId);
    });
    top = ordered[0].matchId;
  }
  return {
    matches: matches.length, open: counts.OPEN, void: counts.VOID,
    settled: counts.SETTLED, avg_home: average(homeProbs),
    median_edge: median(edgeValues), p90_edge: percentile(edgeValues, 90),
    outliers: outlierCount(edgeValues), top,
  };
}

function renderReport(summary) {
  return "OK REPORT matches=" + summary.matches + " open=" + summary.open +
    " void=" + summary.void + " settled=" + summary.settled +
    " avg_home=" + summary.avg_home + " median_edge=" + summary.median_edge +
    " p90_edge=" + summary.p90_edge + " outliers=" + summary.outliers +
    " top=" + summary.top;
}

function renderFilterRow(match, probability, edge) {
  return "ROW id=" + match.matchId + " league=" + match.league + " status=" +
    match.status + " prob=" + probability + " edge=" + edge;
}

module.exports = { average, median, percentile, outlierCount, summarize, renderReport, renderFilterRow };
