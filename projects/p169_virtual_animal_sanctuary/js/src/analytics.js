"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function average(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function dominant_zone(state) {
  let best_zone = "-";
  let best_count = 0;
  for (let z = 0; z < parser.ZONES.length; z += 1) {
    const zone = parser.ZONES[z];
    let count = 0;
    for (let i = 0; i < state.animals.length; i += 1) {
      if (state.animals[i].zone === zone) {
        count += 1;
      }
    }
    if (count > best_count) {
      best_count = count;
      best_zone = zone;
    }
  }
  return best_zone;
}

function stats(state, tokens) {
  if (tokens.length !== 1) {
    return "ERR ARGS";
  }
  const count = state.animals.length;
  let total_health = 0;
  let total_age = 0;
  let total_score = 0;
  let alerts = 0;
  for (let i = 0; i < count; i += 1) {
    const animal = state.animals[i];
    total_health += animal.health;
    total_age += animal.age;
    total_score += ranking.wellness(animal);
    if (animal.health < 25) {
      alerts += 1;
    }
  }
  return (
    "STATS count=" + count
    + " avg_health=" + average(total_health, count)
    + " avg_age=" + average(total_age, count)
    + " food_left=" + state.food
    + " alerts=" + alerts
    + " released=" + state.released
    + " best_zone=" + dominant_zone(state)
    + " wellness=" + total_score
  );
}

module.exports = { average, dominant_zone, stats };
