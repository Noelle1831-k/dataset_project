"use strict";

function meanTicks(racers) {
  if (racers.length === 0) {
    return 0;
  }
  let total = 0;
  for (const racer of racers) {
    total += racer.best;
  }
  return Math.floor(total / racers.length);
}

function medianTicks(racers) {
  if (racers.length === 0) {
    return 0;
  }
  const times = racers.map((racer) => racer.best).sort((left, right) => left - right);
  const middle = Math.floor(times.length / 2);
  if (times.length % 2 === 1) {
    return times[middle];
  }
  return Math.floor((times[middle - 1] + times[middle]) / 2);
}

function summary(racers) {
  return "LEADERBOARD count=" + racers.length +
    " mean_ticks=" + meanTicks(racers) +
    " median_ticks=" + medianTicks(racers);
}

function rankLines(racers) {
  const lines = [];
  for (let index = 0; index < racers.length; index += 1) {
    const racer = racers[index];
    lines.push(
      "RANK " + (index + 1) + " id=" + racer.ident + " best=" + racer.best +
      " score=" + racer.bestScore + " runs=" + racer.totalRuns
    );
  }
  return lines;
}

module.exports = { meanTicks, medianTicks, summary, rankLines };
