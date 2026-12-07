"use strict";

const { living, roleCounts, totalHp } = require("./query");

function averageHp(game) {
  const alive = living(game);
  if (alive.length === 0) {
    return 0;
  }
  return Math.floor(totalHp(game) / alive.length);
}

function topScore(game) {
  let best = 0;
  let first = true;
  for (const fighter of living(game)) {
    if (first || fighter.score > best) {
      best = fighter.score;
      first = false;
    }
  }
  return best;
}

function statsLine(game) {
  const alive = living(game).length;
  const counts = roleCounts(game);
  const fields = [
    "STATS",
    String(alive),
    String(counts[0]),
    String(counts[1]),
    String(counts[2]),
    String(game.shots),
    String(game.hits),
    String(game.misses),
    String(game.kills),
    String(game.civilianHits),
    String(averageHp(game)),
    String(topScore(game)),
  ];
  return fields.join(" ");
}

module.exports = { averageHp, topScore, statsLine };
