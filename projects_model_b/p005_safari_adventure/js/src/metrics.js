"use strict";

const { sightingValue } = require("./domain");

function calculateMetrics(items) {
  const values = items
    .map((item) => sightingValue(item.species, item.count, item.distance))
    .sort((left, right) => left - right);
  let total = 0;
  for (const value of values) total += value;
  const count = values.length;
  let mean = 0;
  let median = 0;
  let top = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
    const middle = Math.floor(count / 2);
    median = count % 2 === 1
      ? values[middle]
      : Math.floor((values[middle - 1] + values[middle]) / 2);
    top = values[count - 1];
  }
  const conserved = items.filter((item) => item.conservation > 0).length;
  const photographed = items.filter((item) => item.photos > 0).length;
  return { count, totalValue: total, meanValue: mean,
    medianValue: median, topValue: top, conserved, photographed };
}

function formatSighting(item) {
  const value = sightingValue(item.species, item.count, item.distance);
  return `SIGHTING id=${item.id} species=${item.species} zone=${item.zone} ` +
    `count=${item.count} distance=${item.distance} value=${value} ` +
    `photos=${item.photos} conservation=${item.conservation}`;
}

function formatQuery(items) {
  const lines = [`COUNT ${items.length}`];
  for (const item of items) lines.push(formatSighting(item));
  return lines;
}

function renderReport(state) {
  const items = state.registry.all();
  const stats = calculateMetrics(items);
  const stateLine =
    `STATE turn=${state.turn} energy=${state.energy} supplies=${state.supplies} ` +
    `days=${state.days} credits=${state.credits} conservation=${state.conservation} ` +
    `sightings=${state.registry.count()} photos=${state.photosTotal}`;
  const summary =
    `STATS count=${stats.count} total_value=${stats.totalValue} ` +
    `mean_value=${stats.meanValue} median_value=${stats.medianValue} ` +
    `top_value=${stats.topValue} conserved=${stats.conserved} ` +
    `photographed=${stats.photographed}`;
  return [stateLine, summary];
}

module.exports = { calculateMetrics, formatSighting, formatQuery, renderReport };
