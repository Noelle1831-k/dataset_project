// Statistical rollups and canonical output formatters.
const { topEntry } = require("./search");

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  values.forEach((value) => {
    total += value;
  });
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function buildStats(registry) {
  const chars = registry.state.chars.filter((ch) => ch.active);
  const powers = chars.map((ch) => ch.power);
  const syncs = chars.map((ch) => ch.synergy);
  const best = topEntry(registry);
  return {
    chars: chars.length,
    parties: registry.countParties(),
    meanPower: meanOf(powers),
    medianPower: medianOf(powers),
    meanSync: meanOf(syncs),
    topScore: best === undefined ? 0 : best.score,
    topPid: best === undefined ? "NONE" : best.pid,
  };
}

function renderStats(stats) {
  return `OK STATS chars=${stats.chars} parties=${stats.parties} mean_power=${stats.meanPower} median_power=${stats.medianPower} mean_sync=${stats.meanSync} top_score=${stats.topScore} top_pid=${stats.topPid}`;
}

function renderRank(index, entry) {
  return `RANK ${index} pid=${entry.pid} score=${entry.score} roles=${entry.roles} harmony=${entry.harmony}`;
}

module.exports = { meanOf, medianOf, buildStats, renderStats, renderRank };
