"use strict";

const store = require("./store");
const ranking = require("./ranking");

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort(function (a, b) {
    return a - b;
  });
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function collect(state) {
  const ids = store.allIds(state);
  let totalGold = 0;
  let totalEhp = 0;
  let totalScore = 0;
  let cleared = 0;
  let hidden = 0;
  let keysLeft = 0;
  let maxDepth = 0;
  let bestId = "-";
  let bestScore = 0;
  let first = true;
  const depths = [];
  for (let i = 0; i < ids.length; i += 1) {
    const rid = ids[i];
    const room = store.lookup(state, rid);
    const value = ranking.score(room);
    totalGold += room.gold;
    totalEhp += room.ehp;
    totalScore += value;
    keysLeft += room.key;
    depths.push(room.depth);
    if (room.cleared !== 0) {
      cleared += 1;
    }
    if (room.hidden !== 0) {
      hidden += 1;
    }
    if (room.depth > maxDepth) {
      maxDepth = room.depth;
    }
    if (first || value > bestScore || value === bestScore && rid < bestId) {
      bestId = rid;
      bestScore = value;
      first = false;
    }
  }
  const count = ids.length;
  const avgEhp = count > 0 ? Math.floor(totalEhp / count) : 0;
  return {
    rooms: count,
    cleared: cleared,
    hidden: hidden,
    keysleft: keysLeft,
    goldleft: totalGold,
    ehpsum: totalEhp,
    avgehp: avgEhp,
    maxdepth: maxDepth,
    meddepth: lowerMedian(depths),
    bestid: bestId,
    bestscore: bestScore,
    total: totalScore,
  };
}

function statsLine(state) {
  const data = collect(state);
  const heroGold = state.hero === null ? 0 : state.hero.gold;
  let line = "STATS rooms=" + data.rooms;
  line += " cleared=" + data.cleared;
  line += " hidden=" + data.hidden;
  line += " keysleft=" + data.keysleft;
  line += " goldleft=" + data.goldleft;
  line += " ehpsum=" + data.ehpsum;
  line += " avgehp=" + data.avgehp;
  line += " maxdepth=" + data.maxdepth;
  line += " meddepth=" + data.meddepth;
  line += " best=" + data.bestid + ":" + data.bestscore;
  line += " total=" + data.total;
  line += " herogold=" + heroGold;
  return line;
}

module.exports = {
  lowerMedian,
  collect,
  statsLine,
};
