"use strict";

const ranking = require("./ranking");
const store = require("./store");

function playerArmy(app) {
  const player = app.kingdoms[0];
  return [player.army[0], player.army[1], player.army[2], player.army[3]];
}

function scoreBoard(app) {
  const values = [];
  for (const kingdom of app.kingdoms) {
    values.push(ranking.score(kingdom));
  }
  values.sort((left, right) => left - right);
  return values;
}

function summary(app) {
  const values = scoreBoard(app);
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const mean = Math.floor(total / values.length);
  const median = Math.floor((values[2] + values[3]) / 2);
  return [mean, median, values[values.length - 1], values[0]];
}

function statsLines(app) {
  const army = playerArmy(app);
  let total = 0;
  for (const value of army) {
    total += value;
  }
  const [mean, median, high, low] = summary(app);
  return [
    "STATS ARMY " + army.join(" ") + " " + total,
    "STATS SCORE " + mean + " " + median + " " + high + " " + low,
  ];
}

function economyLine(app) {
  const player = app.kingdoms[0];
  const total = store.resourceTotal(player);
  return "ECONOMY " + player.gold + " " + player.food + " " + player.wood + " " +
    player.stone + " " + total;
}

module.exports = { playerArmy, scoreBoard, summary, statsLines, economyLine };
