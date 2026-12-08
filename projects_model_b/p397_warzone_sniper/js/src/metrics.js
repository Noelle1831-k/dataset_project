"use strict";

const domain = require("./domain");

function renderTargetRow(prefix, target) {
  return `${prefix} id=${target.ident} distance=${target.distance} ` +
    `threat=${target.threat} priority=${target.priority} armor=${target.armor} ` +
    `status=${domain.targetLabel(target)} hp=${target.hp} ` +
    `shots=${target.shots} score=${target.best}`;
}

function median(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return values[Math.floor(count / 2)];
  }
  return Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
}

function percentile(values, percentage) {
  if (values.length === 0) {
    return 0;
  }
  const rank = Math.floor((percentage * values.length + 99) / 100);
  const index = Math.max(0, rank - 1);
  return values[index];
}

function summarize(repository) {
  const targets = Array.from(repository.getItems().values());
  const total = targets.length;
  let active = 0;
  for (const target of targets) {
    if (target.status === domain.ACTIVE) {
      active += 1;
    }
  }
  if (total === 0) {
    return "STATS total=0 active=0 mean_distance=0 median_distance=0 " +
      "p90_distance=0 mean_threat=0 max_threat=0 outliers=0";
  }
  const distances = targets.map((target) => target.distance).sort((a, b) => a - b);
  let distanceSum = 0;
  let threatSum = 0;
  let maxThreat = 0;
  for (const target of targets) {
    distanceSum += target.distance;
    threatSum += target.threat;
    maxThreat = Math.max(maxThreat, target.threat);
  }
  const meanDistance = Math.floor(distanceSum / total);
  const medianDistance = median(distances);
  const p90Distance = percentile(distances, 90);
  const meanThreat = Math.floor(threatSum / total);
  let outliers = 0;
  for (const value of distances) {
    if (value > meanDistance * 2) {
      outliers += 1;
    }
  }
  return `STATS total=${total} active=${active} mean_distance=${meanDistance} ` +
    `median_distance=${medianDistance} p90_distance=${p90Distance} ` +
    `mean_threat=${meanThreat} max_threat=${maxThreat} outliers=${outliers}`;
}

module.exports = { renderTargetRow, median, percentile, summarize };
