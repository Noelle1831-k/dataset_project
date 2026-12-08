"use strict";

function mean(values) {
  /** Floor-division arithmetic mean over a sample. */
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function median(values) {
  /** Integer median, averaging the middle pair with floor division. */
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size % 2 === 1) return ordered[Math.floor(size / 2)];
  return Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
}

function percentile(values, pct) {
  /** Ordered-sample percentile at an integer percentage. */
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((pct * (ordered.length - 1)) / 100);
  return ordered[index];
}

function renderRows(rows) {
  /** Render a listing header plus one ROW line per gradient. */
  const lines = [`OK FILTER count=${rows.length}`];
  for (const gradient of rows) {
    lines.push("ROW " + gradient.describe());
  }
  return lines;
}

function renderStats(rows) {
  /** Render integer aggregate statistics for the filtered row set. */
  const stops = rows.map((gradient) => gradient.stops.length);
  let total = 0;
  for (const value of stops) total += value;
  const opacity = rows.map((gradient) => gradient.opacity);
  return `OK STATS count=${rows.length} stops_total=${total} stops_mean=${mean(stops)} stops_median=${median(stops)} stops_p90=${percentile(stops, 90)} opacity_mean=${mean(opacity)}`;
}

module.exports = { mean, median, percentile, renderRows, renderStats };
