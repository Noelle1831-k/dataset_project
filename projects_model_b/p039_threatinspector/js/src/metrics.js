"use strict";

const { KINDS, VERDICTS } = require("./domain");

function evaluateMetrics(registry) {
  function scores() {
    return registry.ordered().map((record) => record.score).sort((a, b) => a - b);
  }

  function mean(values) {
    if (values.length === 0) return 0;
    let total = 0;
    for (const value of values) total += value;
    return Math.floor(total / values.length);
  }

  function median(values) {
    if (values.length === 0) return 0;
    const middle = Math.floor(values.length / 2);
    if (values.length % 2 === 1) return values[middle];
    return Math.floor((values[middle - 1] + values[middle]) / 2);
  }

  function percentile90(values) {
    if (values.length === 0) return 0;
    const index = Math.floor((90 * values.length + 99) / 100) - 1;
    const bounded = Math.max(0, Math.min(index, values.length - 1));
    return values[bounded];
  }

  function render() {
    const values = scores();
    const count = values.length;
    const lines = [
      `REPORT count=${count} mean_score=${mean(values)} `
      + `median_score=${median(values)} p90_score=${percentile90(values)} `
      + `min_score=${recovered(values[0])} max_score=${recovered(values[count - 1])}`,
    ];
    const verdictCounts = registry.getVerdictCounts();
    lines.push("VERDICT " + VERDICTS.map(
      (verdict) => `${verdict}=${verdictCounts[verdict]}`).join(" "));
    const kindCounts = registry.getKindCounts();
    lines.push("KIND " + KINDS.map(
      (kind) => `${kind}=${kindCounts[kind]}`).join(" "));
    let critical = 0;
    for (const value of values) {
      if (value >= 8000) critical += 1;
    }
    lines.push(`ALERT total=${registry.getAlerts()} critical=${critical}`);
    return lines;
  }

  function recovered(value) {
    return value === undefined ? 0 : value;
  }

  return { scores, mean, median, percentile90, render };
}

module.exports = { evaluateMetrics };
