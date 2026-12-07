"use strict";

function medianLower(values) {
  if (values.length === 0) return 0;
  return values[Math.floor((values.length - 1) / 2)];
}

function percentileNearest(values, numerator, denominator) {
  if (values.length === 0) return 0;
  const rank = Math.floor((numerator * values.length + denominator - 1) / denominator);
  return values[rank - 1];
}

function evaluateMetrics(repository) {
  const roads = repository.allRoads();
  const traffic = roads.map((road) => road.traffic).sort((a, b) => a - b);
  let averageQuality = 0;
  let top = "-";
  if (roads.length > 0) {
    const totalQuality = roads.reduce((total, road) => total + road.quality, 0);
    averageQuality = Math.floor(totalQuality / roads.length);
    const ordered = roads.slice().sort((a, b) => {
      if (a.quality !== b.quality) return b.quality - a.quality;
      return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
    });
    top = ordered[0].id;
  }
  const totalDistance = roads.reduce((total, road) => total + road.distance, 0);
  return {
    roads: roads.length,
    nodes: repository.nodeCount(),
    distance: totalDistance,
    avgQuality: averageQuality,
    medianTraffic: medianLower(traffic),
    p90Traffic: percentileNearest(traffic, 9, 10),
    top,
  };
}

function renderReport(data) {
  return `OK REPORT roads=${data.roads} nodes=${data.nodes} `
    + `distance=${data.distance} avg_quality=${data.avgQuality} `
    + `median_traffic=${data.medianTraffic} p90_traffic=${data.p90Traffic} `
    + `top=${data.top}`;
}

module.exports = { evaluateMetrics, renderReport };
