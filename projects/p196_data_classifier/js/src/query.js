"use strict";

const ranking = require("./ranking");

function squaredDistance(left, right) {
  let total = 0;
  for (let i = 0; i < left.length; i += 1) {
    const diff = left[i] - right[i];
    total += diff * diff;
  }
  return total;
}

function buildNeighbors(dataset, features, excludeId) {
  const neighbors = [];
  for (const sample of dataset.sampleList()) {
    if (excludeId !== null && sample.sampleId === excludeId) {
      continue;
    }
    neighbors.push({
      distance: squaredDistance(features, sample.features),
      sampleId: sample.sampleId,
      label: sample.label,
    });
  }
  return neighbors;
}

function selectNeighbors(dataset, features, excludeId = null) {
  const neighbors = buildNeighbors(dataset, features, excludeId);
  return ranking.nearest(neighbors, dataset.modelK);
}

function vote(selected) {
  const counts = {};
  const sums = {};
  for (const neighbor of selected) {
    const key = String(neighbor.label);
    counts[key] = (counts[key] || 0) + 1;
    sums[key] = (sums[key] || 0) + neighbor.distance;
  }
  let winner = -1;
  let bestCount = -1;
  for (const key of Object.keys(counts)) {
    const label = Number.parseInt(key, 10);
    const count = counts[key];
    if (count > bestCount || (count === bestCount && label < winner)) {
      winner = label;
      bestCount = count;
    }
  }
  const votes = counts[String(winner)];
  const confidence = Math.floor((votes * 10000) / selected.length);
  const meanDistance = Math.floor(sums[String(winner)] / votes);
  return [winner, confidence, meanDistance];
}

function predict(dataset, features) {
  const selected = selectNeighbors(dataset, features);
  if (selected.length === 0) {
    return null;
  }
  return vote(selected);
}

module.exports = { squaredDistance, buildNeighbors, selectNeighbors, vote, predict };
