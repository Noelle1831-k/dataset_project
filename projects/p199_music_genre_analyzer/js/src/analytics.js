"use strict";

const { classify } = require("./ranking");
const { allPredictions, countsByGenre, topGenre } = require("./query");

function average(total, count) {
  return count <= 0 ? 0 : Math.floor(total / count);
}

function computeStats(store) {
  const count = store.count();
  if (count === 0) {
    return {
      count: 0,
      avg_bpm: 0,
      avg_energy: 0,
      avg_acoustic: 0,
      avg_valence: 0,
      avg_duration: 0,
      top_genre: "NONE",
      top_count: 0,
      avg_confidence: 0,
    };
  }
  let totalBpm = 0;
  let totalEnergy = 0;
  let totalAcoustic = 0;
  let totalValence = 0;
  let totalDuration = 0;
  let totalConfidence = 0;
  for (const item of allPredictions(store, classify)) {
    const track = item.track;
    totalBpm += track.bpm;
    totalEnergy += track.energy;
    totalAcoustic += track.acoustic;
    totalValence += track.valence;
    totalDuration += track.duration;
    totalConfidence += item.prediction.confidence;
  }
  const [topName, topCount] = topGenre(countsByGenre(store, classify));
  return {
    count,
    avg_bpm: average(totalBpm, count),
    avg_energy: average(totalEnergy, count),
    avg_acoustic: average(totalAcoustic, count),
    avg_valence: average(totalValence, count),
    avg_duration: average(totalDuration, count),
    top_genre: topName,
    top_count: topCount,
    avg_confidence: average(totalConfidence, count),
  };
}

function formatStats(stats) {
  return "STATS " + stats.count + " " + stats.avg_bpm + " " +
    stats.avg_energy + " " + stats.avg_acoustic + " " +
    stats.avg_valence + " " + stats.avg_duration + " " +
    stats.top_genre + " " + stats.top_count + " " +
    stats.avg_confidence;
}

module.exports = { average, computeStats, formatStats };
