"use strict";
// Aggregate statistics and report formatting.

const ranking = require("./ranking");

function totalScore(world) {
  let total = 0;
  for (let i = 0; i < world.cars.length; i += 1) {
    total += world.cars[i].score;
  }
  return total;
}

function maxScore(world) {
  let best = 0;
  for (let i = 0; i < world.cars.length; i += 1) {
    if (world.cars[i].score > best) {
      best = world.cars[i].score;
    }
  }
  return best;
}

function minScore(world) {
  let low = null;
  for (let i = 0; i < world.cars.length; i += 1) {
    const value = world.cars[i].score;
    if (low === null || value < low) {
      low = value;
    }
  }
  if (low === null) {
    return 0;
  }
  return low;
}

function meanScore(world) {
  const count = world.cars.length;
  if (count === 0) {
    return 0;
  }
  return Math.floor(totalScore(world) / count);
}

function sumField(world, key) {
  let total = 0;
  for (let i = 0; i < world.cars.length; i += 1) {
    total += world.cars[i][key];
  }
  return total;
}

function spreadScore(world) {
  if (world.cars.length === 0) {
    return 0;
  }
  return maxScore(world) - minScore(world);
}

function statsLines(world) {
  const count = world.cars.length;
  const lines = [
    "STATS " +
      count +
      " " +
      totalScore(world) +
      " " +
      meanScore(world) +
      " " +
      maxScore(world) +
      " " +
      sumField(world, "drifts") +
      " " +
      sumField(world, "spins"),
  ];
  const top = ranking.bestCar(world);
  if (top === null) {
    lines.push("BEST NONE");
  } else {
    lines.push("BEST " + top.id + " " + top.name + " " + top.score);
  }
  return lines;
}

module.exports = { totalScore, maxScore, minScore, meanScore, sumField, spreadScore, statsLines };
