/* Integer statistical rollups and stable formatters. */
const { STATUS } = require("./domain");

function summarize(racers) {
  const values = racers.map((racer) => racer.distance).sort((a, b) => a - b);
  const totals = {
    READY: 0,
    ACTIVE: 0,
    LOW: 0,
    FINISHED: 0,
  };
  for (const racer of racers) {
    if (Object.prototype.hasOwnProperty.call(totals, racer.status)) {
      totals[racer.status] += 1;
    }
  }
  const count = values.length;
  if (count === 0) {
    return {
      count: 0, mean: 0, median: 0, min: 0, max: 0,
      ready: 0, active: 0, low: 0, finished: 0,
    };
  }
  let totalDistance = 0;
  for (const value of values) {
    totalDistance += value;
  }
  return {
    count,
    mean: Math.floor(totalDistance / count),
    median: values[Math.floor((count - 1) / 2)],
    min: values[0],
    max: values[count - 1],
    ready: totals[STATUS.READY],
    active: totals[STATUS.ACTIVE],
    low: totals[STATUS.LOW],
    finished: totals[STATUS.FINISHED],
  };
}

function renderStats(summary) {
  return (
    `STATS count=${summary.count} mean=${summary.mean} ` +
    `median=${summary.median} min=${summary.min} max=${summary.max} ` +
    `ready=${summary.ready} active=${summary.active} ` +
    `low=${summary.low} finished=${summary.finished}`
  );
}

module.exports = { summarize, renderStats };
