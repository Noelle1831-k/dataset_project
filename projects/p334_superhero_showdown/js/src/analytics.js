const { activeHeroes } = require("./store");

function activeCount(store) {
  let total = 0;
  for (const hero of store.heroes) {
    if (hero.active) {
      total += 1;
    }
  }
  return total;
}

function scoreTotal(store) {
  let total = 0;
  for (const hero of activeHeroes(store)) {
    total += hero.score;
  }
  return total;
}

function statsReport(store) {
  const active = activeHeroes(store);
  let powerTotal = 0;
  let totalScore = 0;
  for (const hero of active) {
    powerTotal += hero.power;
    totalScore += hero.score;
  }
  const count = active.length;
  const average = count > 0 ? Math.floor(powerTotal / count) : 0;
  let best = null;
  for (const hero of active) {
    if (best === null || hero.score > best.score ||
        (hero.score === best.score && hero.id < best.id)) {
      best = hero;
    }
  }
  const bestId = best === null ? "NONE" : best.id;
  const bestScore = best === null ? 0 : best.score;
  return "STATS " + count + " " + powerTotal + " " + average + " " +
    totalScore + " " + bestId + " " + bestScore;
}

module.exports = { activeCount, scoreTotal, statsReport };
