"use strict";

const domain = require("./domain");
const search = require("./search");

function evaluateMetrics(registry) {
  function collect(kind) {
    const values = registry.active()
      .filter((record) => kind === "ALL" || record.kind === kind)
      .map((record) => record.value);
    return values.sort((left, right) => left - right);
  }

  function mean(values) {
    if (values.length === 0) return 0;
    let total = 0;
    values.forEach((value) => {
      total += value;
    });
    return domain.truncDiv(total, values.length);
  }

  function median(values) {
    if (values.length === 0) return 0;
    return values[Math.floor((values.length - 1) / 2)];
  }

  function percentile(values, pct) {
    if (values.length === 0) return 0;
    let rank = Math.floor((pct * values.length + 99) / 100);
    if (rank < 1) rank = 1;
    return values[rank - 1];
  }

  function deviation(values, center) {
    if (values.length === 0) return 0;
    let total = 0;
    values.forEach((value) => {
      total += Math.abs(value - center);
    });
    return domain.truncDiv(total, values.length);
  }

  function outliers(values, center, spread) {
    if (spread === 0) return 0;
    let count = 0;
    values.forEach((value) => {
      if (Math.abs(value - center) >= 2 * spread) count += 1;
    });
    return count;
  }

  function report(kind) {
    const values = collect(kind);
    const totals = registry.totals();
    const center = mean(values);
    const spread = deviation(values, center);
    const sum = values.reduce((acc, value) => acc + value, 0);
    const lines = [
      "REPORT " + search.scopeLabel(kind) +
        " count=" + values.length +
        " sum=" + sum +
        " min=" + (values.length ? values[0] : 0) +
        " max=" + (values.length ? values[values.length - 1] : 0) +
        " mean=" + center +
        " median=" + median(values) +
        " p90=" + percentile(values, 90) +
        " mad=" + spread +
        " outliers=" + outliers(values, center, spread)
    ];
    lines.push("INVENTORY live=" + totals[0] + " archived=" + totals[1] +
      " issued=" + totals[2] + " total=" + search.kindTotal(registry, kind));
    return lines;
  }

  return { collect, mean, median, percentile, deviation, outliers, report };
}

function renderInspect(record) {
  if (record === null || record === undefined) return ["ERR NOT_FOUND"];
  return ["INSPECT " + record.rid + " " + record.name + " " + record.kind + " " +
    record.value + " " + record.status + " " + record.ops + " " + record.rev];
}

module.exports = { evaluateMetrics, renderInspect };
