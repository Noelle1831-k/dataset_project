"use strict";

const { activePilots, countStatus, totalPower } = require("./search");

function floorMean(total, count) {
  if (count <= 0) return 0;
  return Math.floor(total / count);
}

function lowerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function computeStats(pilots, sectors, history) {
  const scores = pilots.map((pilot) => pilot.score);
  const hulls = pilots.map((pilot) => pilot.hull);
  const active = activePilots(pilots);
  const kills = pilots.reduce((total, pilot) => total + pilot.kills, 0);
  return {
    pilots: pilots.length,
    active: active.length,
    sectors: sectors.length,
    cleared: countStatus(sectors, "CLEARED"),
    kills,
    meanScore: floorMean(scores.reduce((a, b) => a + b, 0), scores.length),
    medianScore: lowerMedian(scores),
    meanHull: floorMean(hulls.reduce((a, b) => a + b, 0), hulls.length),
    power: totalPower(active),
    history,
  };
}

function formatStats(stats) {
  return (
    `STATS pilots=${stats.pilots} active=${stats.active} ` +
    `sectors=${stats.sectors} cleared=${stats.cleared} ` +
    `kills=${stats.kills} mean_score=${stats.meanScore} ` +
    `median_score=${stats.medianScore} mean_hull=${stats.meanHull} ` +
    `power=${stats.power} history=${stats.history}`
  );
}

function formatRankRow(place, pilot, metric) {
  const value = metric === "score" ? pilot.score : metric === "kills" ? pilot.kills : pilot.hull;
  return (
    `${place} pilot=${pilot.ident} metric=${metric} value=${value} ` +
    `score=${pilot.score} kills=${pilot.kills} hull=${pilot.hull} ` +
    `status=${pilot.status}`
  );
}

module.exports = { floorMean, lowerMedian, computeStats, formatStats, formatRankRow };
