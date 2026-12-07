"use strict";

// Aggregate empire statistics and the composite score.

const store = require("./store");

function empireScore(game) {
  let techSum = 0;
  for (const tid of Object.keys(game.tech)) {
    techSum += game.tech[tid];
  }
  return (
    game.credits +
    Object.keys(game.colonies).length * 100 +
    store.totalPop(game) * 10 +
    techSum * 50 +
    store.totalPower(game) * 20
  );
}

function peakPower(game) {
  let best = 0;
  for (const sid of Object.keys(game.ships)) {
    const value = store.power(game, game.ships[sid]);
    if (value > best) {
      best = value;
    }
  }
  return best;
}

function statsLine(game) {
  if (!game.ready) {
    return "ERR STATE";
  }
  let techSum = 0;
  for (const tid of Object.keys(game.tech)) {
    techSum += game.tech[tid];
  }
  return (
    "STATS tick=" + game.tick +
    " credits=" + game.credits +
    " fuel=" + game.fuel +
    " ships=" + Object.keys(game.ships).length +
    " colonies=" + Object.keys(game.colonies).length +
    " pop=" + store.totalPop(game) +
    " income=" + store.income(game) +
    " tech=" + techSum +
    " power=" + peakPower(game) +
    " score=" + empireScore(game)
  );
}

module.exports = { empireScore, peakPower, statsLine };
