const { allHits, distinctSounds, distinctSteps } = require("./store");

function scoreEvent(state, hit) {
  const grid = state.grid;
  const half = Math.floor(grid / 2);
  let quantized = Math.floor((hit.step + half) / grid) * grid;
  if (quantized > 63) {
    quantized = 63;
  }
  const downbeat = hit.step % grid === 0 ? 20 : 0;
  const swingBonus = hit.step % 2 === 1 ? Math.floor(state.swing / 10) : 0;
  return hit.vel * 100 + (63 - quantized) * 5 + downbeat + swingBonus;
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function computeStats(state) {
  const hits = allHits(state);
  const count = hits.length;
  const velocities = hits.map((hit) => hit.vel);
  const steps = hits.map((hit) => hit.step);
  const total = velocities.reduce((sum, value) => sum + value, 0);
  return {
    hits: count,
    sounds: distinctSounds(state),
    steps: distinctSteps(state),
    totalVel: total,
    meanVel: count ? Math.floor(total / count) : 0,
    medianVel: medianValue(velocities),
    minStep: steps.length ? Math.min(...steps) : -1,
    maxStep: steps.length ? Math.max(...steps) : -1,
    densityBp: Math.floor(count * 10000 / 64),
  };
}

function formatStats(stats) {
  return `S hits=${stats.hits} sounds=${stats.sounds} steps=${stats.steps} `
    + `total_vel=${stats.totalVel} mean_vel=${stats.meanVel} `
    + `median_vel=${stats.medianVel} min_step=${stats.minStep} `
    + `max_step=${stats.maxStep} density_bp=${stats.densityBp}`;
}

module.exports = { scoreEvent, medianValue, computeStats, formatStats };
