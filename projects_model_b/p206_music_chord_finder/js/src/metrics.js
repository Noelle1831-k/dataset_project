"use strict";

function topLabel(labels) {
  const counts = {};
  for (const label of labels) {
    counts[label] = (counts[label] === undefined ? 0 : counts[label]) + 1;
  }
  let winner = null;
  let best = -1;
  for (const label of Object.keys(counts).sort()) {
    if (counts[label] > best) {
      winner = label;
      best = counts[label];
    }
  }
  return winner;
}

function evaluateMetrics(events) {
  if (events.length === 0) {
    return ["ERR EMPTY"];
  }
  const velocities = events.map((event) => event.velocity).sort((a, b) => a - b);
  const count = events.length;
  const totalBeats = events.reduce((total, event) => total + event.beats, 0);
  const totalVelocity = events.reduce((total, event) => total + event.velocity, 0);
  let median;
  if (count % 2 === 1) {
    median = velocities[Math.floor(count / 2)];
  } else {
    median = Math.floor((velocities[count / 2 - 1] + velocities[count / 2]) / 2);
  }
  const topChord = topLabel(events.map((event) => event.chord));
  const topQuality = topLabel(events.map((event) => event.quality));
  return [`REPORT count=${count} total_beats=${totalBeats} `
    + `mean_velocity=${Math.floor(totalVelocity / count)} median_velocity=${median} `
    + `min_velocity=${velocities[0]} max_velocity=${velocities[count - 1]} `
    + `top_chord=${topChord} top_quality=${topQuality}`];
}

module.exports = { evaluateMetrics, topLabel };
