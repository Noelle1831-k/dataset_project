"use strict";

const query = require("./query");

function totalMinutes(cards) {
  let total = 0;
  for (const card of cards) {
    total += card.minutes;
  }
  return total;
}

function totalScore(cards) {
  let total = 0;
  for (const card of cards) {
    total += card.score;
  }
  return total;
}

function meanScore(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianScore(cards) {
  if (cards.length === 0) {
    return 0;
  }
  const scores = cards.map((card) => card.score);
  scores.sort((a, b) => a - b);
  const idx = Math.floor((scores.length - 1) / 2);
  return scores[idx];
}

function difficultyHistogram(cards) {
  const buckets = [0, 0, 0, 0, 0];
  for (const card of cards) {
    const level = card.difficulty;
    if (level >= 1 && level <= 5) {
      buckets[level - 1] += 1;
    }
  }
  return buckets;
}

function categoryRows(store) {
  const rows = [];
  for (const name of query.distinctCategories(store)) {
    const members = query.cardsInCategory(store, name);
    rows.push([name, members.length, totalMinutes(members)]);
  }
  return rows;
}

function renderStats(store) {
  const cards = query.select(store, "*", 0);
  const count = cards.length;
  const minutes = totalMinutes(cards);
  const scores = totalScore(cards);
  const lines = [];
  let head = "STATS " + String(count) + " " + String(minutes);
  head += " " + String(meanScore(scores, count));
  head += " " + String(medianScore(cards));
  lines.push(head);
  const buckets = difficultyHistogram(cards);
  lines.push("DIFF " + buckets.join(" "));
  const rows = categoryRows(store);
  lines.push("CATS " + String(rows.length));
  for (const row of rows) {
    lines.push("CAT " + row[0] + " " + String(row[1]) + " " + String(row[2]));
  }
  return lines;
}

module.exports = {
  totalMinutes,
  totalScore,
  meanScore,
  medianScore,
  difficultyHistogram,
  categoryRows,
  renderStats
};
