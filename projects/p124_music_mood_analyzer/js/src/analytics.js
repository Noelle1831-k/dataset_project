"use strict";

const { MOODS } = require("./store");

class Stats {
  constructor() {
    this.count = 0;
    this.total = 0;
    this.mean = 0;
    this.maximum = 0;
    this.minimum = 0;
    this.histogram = {};
  }

  moodCount(mood) {
    if (this.histogram[mood] !== undefined) {
      return this.histogram[mood];
    }
    return 0;
  }
}

function computeStats(tracks) {
  const stats = new Stats();
  stats.count = tracks.length;
  if (stats.count === 0) {
    for (const mood of MOODS) {
      stats.histogram[mood] = 0;
    }
    return stats;
  }
  stats.maximum = tracks[0].score;
  stats.minimum = tracks[0].score;
  for (const track of tracks) {
    stats.total += track.score;
    if (track.score > stats.maximum) {
      stats.maximum = track.score;
    }
    if (track.score < stats.minimum) {
      stats.minimum = track.score;
    }
    if (stats.histogram[track.mood] === undefined) {
      stats.histogram[track.mood] = 1;
    } else {
      stats.histogram[track.mood] += 1;
    }
  }
  stats.mean = Math.floor(stats.total / stats.count);
  return stats;
}

function formatStats(stats) {
  const pieces = ["OK", "STAT", String(stats.count), String(stats.mean),
    String(stats.maximum), String(stats.minimum)];
  pieces.push(String(stats.moodCount("euphoric")));
  pieces.push(String(stats.moodCount("calm")));
  pieces.push(String(stats.moodCount("energetic")));
  return pieces.join(" ");
}

function spread(stats) {
  if (stats.count === 0) {
    return 0;
  }
  if (stats.maximum < stats.minimum) {
    return 0;
  }
  return stats.maximum - stats.minimum;
}

function dominantMood(stats) {
  let winner = "-";
  let best = 0;
  for (const mood of MOODS) {
    const count = stats.moodCount(mood);
    if (count > best) {
      best = count;
      winner = mood;
    }
  }
  return winner;
}

function histogramLines(stats) {
  const lines = [];
  for (const mood of MOODS) {
    const count = stats.moodCount(mood);
    if (count === 0) {
      continue;
    }
    lines.push(mood + " " + String(count));
  }
  return lines;
}

module.exports = {
  Stats, computeStats, formatStats, spread, dominantMood, histogramLines,
};
