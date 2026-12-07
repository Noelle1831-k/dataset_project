"use strict";

function idiv(num, den) {
  if (den === 0) {
    return 0;
  }
  const q = Math.floor(num / den);
  return q;
}

function attrMod(value) {
  return idiv(value - 10 + 1000, 2) - 500;
}

function charScore(ch) {
  let base = ch.level * 100;
  base += attrMod(ch.str) * 7;
  base += attrMod(ch.dex) * 5;
  base += attrMod(ch.int) * 6;
  base += attrMod(ch.vit) * 8;
  base += ch.equipCount() * 15;
  return base;
}

function charPower(ch) {
  const total = ch.str + ch.dex + ch.int + ch.vit;
  return total * 2 + ch.level * 3 + ch.equipCount() * 11;
}

function spentPoints(ch) {
  return (ch.level - 1) * 3;
}

function aggregate(store) {
  const count = store.count();
  let totalScore = 0;
  let totalPower = 0;
  let spent = 0;
  let maxScore = 0;
  let minScore = 0;
  let first = true;
  for (const ch of store.scan()) {
    const score = charScore(ch);
    totalScore += score;
    totalPower += charPower(ch);
    spent += spentPoints(ch);
    if (first) {
      maxScore = score;
      minScore = score;
      first = false;
    } else {
      if (score > maxScore) {
        maxScore = score;
      }
      if (score < minScore) {
        minScore = score;
      }
    }
  }
  return [count, totalScore, totalPower, spent, maxScore, minScore];
}

function cmdStats(store, out) {
  const agg = aggregate(store);
  const count = agg[0];
  let totalScore = agg[1];
  const totalPower = agg[2];
  const spent = agg[3];
  let maxScore = agg[4];
  let minScore = agg[5];
  let mean = 0;
  if (count === 0) {
    mean = 0;
    maxScore = 0;
    minScore = 0;
  } else {
    mean = idiv(totalScore, count);
  }
  out.push("STATS " + count + " " + totalScore + " " + mean + " " + maxScore
    + " " + minScore + " " + totalPower + " " + spent);
  return true;
}

module.exports = {
  idiv, attrMod, charScore, charPower, spentPoints, aggregate, cmdStats,
};
