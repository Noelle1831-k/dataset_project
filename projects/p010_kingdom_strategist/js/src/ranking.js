"use strict";

const store = require("./store");

function score(kingdom) {
  let army = 0;
  for (let index = 0; index < 4; index += 1) {
    army += kingdom.army[index] * store.UNIT_ATK[index];
  }
  let buildings = 0;
  for (let index = 0; index < 5; index += 1) {
    buildings += kingdom.buildings[index] * store.BUILD_SCORE[index];
  }
  const resources = Math.floor(store.resourceTotal(kingdom) / 10);
  let total = army + buildings + resources + kingdom.lands * 50;
  if (kingdom.vassal) {
    total = Math.floor(total / 2);
  }
  return total;
}

function order(app) {
  const rows = [];
  for (const kingdom of app.kingdoms) {
    rows.push({ points: score(kingdom), kingdom });
  }
  rows.sort((left, right) => {
    if (right.points !== left.points) {
      return right.points - left.points;
    }
    if (left.kingdom.kid < right.kingdom.kid) {
      return -1;
    }
    if (left.kingdom.kid > right.kingdom.kid) {
      return 1;
    }
    return 0;
  });
  return rows.map((row) => row.kingdom);
}

function standing(app, kid) {
  let position = 1;
  for (const kingdom of order(app)) {
    if (kingdom.kid === kid) {
      return position;
    }
    position += 1;
  }
  return 0;
}

function topK(app, limit) {
  const ranked = order(app);
  if (limit >= ranked.length) {
    return ranked;
  }
  return ranked.slice(0, limit);
}

module.exports = { score, order, standing, topK };
