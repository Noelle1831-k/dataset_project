// Integer-only statistical rollups and canonical protocol formatting.
const { computeScore, classifyStatus } = require("./domain");

function percentile90(scores) {
  if (scores.length === 0) return 0;
  const ordered = scores.slice().sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * 90) / 100);
  return ordered[index];
}

function summarize(registry, journal) {
  const tracks = registry.tracks();
  const scores = tracks.map((track) => computeScore(track));
  let mean = 0;
  let median = 0;
  let minimum = 0;
  let maximum = 0;
  if (scores.length > 0) {
    const total = scores.reduce((sum, value) => sum + value, 0);
    mean = Math.floor(total / scores.length);
    const ordered = scores.slice().sort((left, right) => left - right);
    const middle = Math.floor(ordered.length / 2);
    median = ordered.length % 2 === 1
      ? ordered[middle]
      : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
    minimum = ordered[0];
    maximum = ordered[ordered.length - 1];
  }
  const counters = registry.counters();
  return {
    tracks: scores.length,
    mean,
    median,
    p90: percentile90(scores),
    min: minimum,
    max: maximum,
    created: counters.created,
    removed: counters.removed,
    history: journal.depth(),
  };
}

function formatTrack(track) {
  return `${track.id} lang=${track.lang} cues=${track.cues} offset=${track.offset} `
    + `conf=${track.confidence} score=${computeScore(track)} status=${classifyStatus(track)}`;
}

function formatReport(summary) {
  return `REPORT tracks=${summary.tracks} mean_score=${summary.mean} `
    + `median_score=${summary.median} p90_score=${summary.p90} `
    + `min_score=${summary.min} max_score=${summary.max} `
    + `created=${summary.created} removed=${summary.removed} history=${summary.history}`;
}

function reportLines(registry, journal) {
  return [formatReport(summarize(registry, journal))];
}

module.exports = { percentile90, summarize, formatTrack, formatReport, reportLines };
