'use strict';

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summarize(missions) {
  let total = 0;
  let maximum = 0;
  const values = [];
  for (const mission of missions) {
    total += mission.science;
    values.push(mission.science);
    if (mission.science > maximum) maximum = mission.science;
  }
  const count = values.length;
  const mean = count === 0 ? 0 : Math.floor(total / count);
  return { count, total, mean, median: median(values), maximum };
}

function renderSummary(summary) {
  return `SUMMARY missions=${summary.count} science_total=${summary.total} science_mean=${summary.mean} ` +
    `science_median=${summary.median} science_max=${summary.maximum}`;
}

function renderMission(mission) {
  return `MISSION id=${mission.mid} at=${mission.at} fuel=${mission.fuel}/${mission.fuelMax} ` +
    `hull=${mission.hull}/${mission.hullMax} credits=${mission.credits} science=${mission.science} ` +
    `scans=${mission.scans} lab=${mission.lab} alerts=${mission.alerts}`;
}

function renderRank(place, mission) {
  return `RANK rank=${place} id=${mission.mid} science=${mission.science} fuel=${mission.fuel} ` +
    `hull=${mission.hull} at=${mission.at}`;
}

module.exports = { summarize, renderSummary, renderMission, renderRank };
