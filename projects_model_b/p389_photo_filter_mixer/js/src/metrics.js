"use strict";

function summarize(values) {
  if (values.length === 0) {
    return { count: 0, mean: 0, median: 0, maximum: 0, spread: 0 };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  ordered.forEach((value) => {
    total += value;
  });
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  let median = ordered[middle];
  if (count % 2 === 0) {
    median = Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  }
  const maximum = ordered[count - 1];
  const spread = maximum - ordered[0];
  return { count, mean, median, maximum, spread };
}

function renderMixLine(values) {
  const stats = summarize(values);
  return `MIX count=${stats.count} mean=${stats.mean} median=${stats.median} `
    + `max=${stats.maximum} spread=${stats.spread}`;
}

function renderSearchHeader(count, values) {
  const stats = summarize(values);
  return `SEARCH count=${count} mean=${stats.mean} median=${stats.median} max=${stats.maximum}`;
}

function formatDelta(preset) {
  return `${preset.rShift},${preset.gShift},${preset.bShift}`;
}

function formatFilterLine(preset, uses) {
  return `FILTER id=${preset.filterId} category=${preset.category} `
    + `strength=${preset.strengthBp} delta=${formatDelta(preset)} uses=${uses}`;
}

module.exports = {
  summarize,
  renderMixLine,
  renderSearchHeader,
  formatDelta,
  formatFilterLine,
};
