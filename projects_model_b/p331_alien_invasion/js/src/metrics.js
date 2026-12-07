"use strict";
// Integer rollups and canonical report rendering.
const { threatBand } = require("./domain");
const { activeContacts, sectorCounts } = require("./registry");
const { threatOrder } = require("./search");

function evaluateMetrics(registry, score) {
  const active = activeContacts(registry);
  const values = active.map((alien) => alien.power).sort((a, b) => a - b);
  const count = values.length;
  const total = values.reduce((sum, value) => sum + value, 0);
  const meanBp = count ? Math.floor((total * 10000) / count) : 0;
  let median = 0;
  let p90 = 0;
  if (count) {
    const middle = Math.floor(count / 2);
    median = count % 2 ? values[middle] : Math.floor((values[middle - 1] + values[middle]) / 2);
    p90 = values[Math.floor(((count - 1) * 90) / 100)];
  }
  return { count, total, meanBp, max: values.length ? values[values.length - 1] : 0,
    median, p90, threat: threatBand(total), sectors: sectorCounts(registry),
    top: active.length ? threatOrder(active)[0] : null, score };
}

function renderReport(state) {
  const stats = evaluateMetrics(state.registry, state.score);
  const lines = [
    `REPORT base=${state.base} difficulty=${state.difficulty} revision=${state.revision}`,
    `COUNTS total=${state.registry.items.length} active=${stats.count} down=${state.registry.items.length - stats.count}`,
    `SCORE total=${stats.score}`,
    `POWER total=${stats.total} mean_bp=${stats.meanBp} max=${stats.max} median=${stats.median} p90=${stats.p90}`,
    `THREAT=${stats.threat}`,
  ];
  const sectors = Object.keys(stats.sectors).sort();
  lines.push("SECTOR " + (sectors.length ? sectors.map((key) =>
    `${key}=${stats.sectors[key]}`).join(" ") : "none"));
  lines.push(stats.top ? `TOP id=${stats.top.ident} power=${stats.top.power} type=${stats.top.kind}` : "TOP none");
  return lines;
}

module.exports = { evaluateMetrics, renderReport };
