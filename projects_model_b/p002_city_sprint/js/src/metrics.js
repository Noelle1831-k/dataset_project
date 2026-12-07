"use strict";

const { netOf } = require("./domain");
const { carOfField } = require("./search");

function floorDiv(total, divisor) {
  if (total >= 0) return Math.floor(total / divisor);
  return -Math.floor((-total + divisor - 1) / divisor);
}

function medianValue(values) {
  if (values.length === 0) return -1;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile90(values) {
  if (values.length === 0) return -1;
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.max(0, Math.min(Math.floor((ordered.length * 9 + 9) / 10) - 1,
    ordered.length - 1));
  return ordered[index];
}

function racerLine(racer) {
  return `RACER id=${racer.id} car=${racer.car} status=${racer.status} `
    + `score=${racer.score} penalty=${racer.penalty} net=${netOf(racer)} `
    + `best=${racer.bestMs} runs=${racer.runs}`;
}

function inspectLine(racer) {
  return `RACER id=${racer.id} car=${racer.car} pace=${racer.pace} grip=${racer.grip} `
    + `status=${racer.status} score=${racer.score} penalty=${racer.penalty} `
    + `net=${netOf(racer)} best=${racer.bestMs} runs=${racer.runs}`;
}

function renderFilter(rows) {
  return [`FILTER count=${rows.length}`, ...rows.map(racerLine)];
}

function renderLeaderboard(metric, rows) {
  const lines = [`LEADERBOARD metric=${metric} count=${rows.length}`];
  rows.forEach((row, index) => {
    lines.push(`RANK ${index + 1} id=${row.racer.id} value=${row.value}`);
  });
  return lines;
}

function renderReport(registry) {
  const counts = registry.statusCounts();
  const racers = registry.all();
  const totalNet = racers.reduce((accumulator, racer) => accumulator + netOf(racer), 0);
  const average = racers.length > 0 ? floorDiv(totalNet, racers.length) : 0;
  const bests = racers.filter((racer) => racer.runs > 0).map((racer) => racer.bestMs);
  return `REPORT total=${racers.length} ready=${counts.READY} raced=${counts.RACED} `
    + `penalty=${counts.PENALTY} banned=${counts.BANNED} avg_net=${average} `
    + `median_best=${medianValue(bests)} p90_best=${percentile90(bests)} `
    + `top_car=${carOfField(registry)}`;
}

module.exports = {
  floorDiv, medianValue, percentile90, racerLine, inspectLine,
  renderFilter, renderLeaderboard, renderReport,
};
