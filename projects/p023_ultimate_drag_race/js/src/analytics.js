"use strict";

const DASH = "-";

function doStats(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const cars = state.cars;
  let finished = 0;
  let sumBest = 0;
  let minBest = 0;
  let maxBest = 0;
  let nitroTotal = 0;
  let bestId = DASH;
  let maxWins = 0;
  let leaderId = DASH;
  for (let i = 0; i < cars.length; i += 1) {
    const car = cars[i];
    nitroTotal += car.nitro;
    const wins = car.wins;
    if (wins > maxWins) {
      maxWins = wins;
      leaderId = car.id;
    } else if (wins === maxWins && wins > 0) {
      if (car.id < leaderId) {
        leaderId = car.id;
      }
    }
    const best = car.best;
    if (best <= 0) {
      continue;
    }
    finished += 1;
    sumBest += best;
    if (finished === 1) {
      minBest = best;
      maxBest = best;
      bestId = car.id;
      continue;
    }
    if (best < minBest) {
      minBest = best;
      bestId = car.id;
    } else if (best === minBest && car.id < bestId) {
      bestId = car.id;
    }
    if (best > maxBest) {
      maxBest = best;
    }
  }
  let average = 0;
  let spread = 0;
  if (finished > 0) {
    average = Math.floor(sumBest / finished);
    spread = maxBest - minBest;
  }
  const line =
    "STATS CARS=" + cars.length +
    " RACES=" + state.racesDone +
    " FINISHED=" + finished +
    " BEST=" + bestId +
    " BESTTIME=" + minBest +
    " AVG=" + average +
    " SPREAD=" + spread +
    " NITRO=" + nitroTotal +
    " LEADER=" + leaderId;
  return [line];
}

module.exports = {
  DASH,
  doStats,
};
