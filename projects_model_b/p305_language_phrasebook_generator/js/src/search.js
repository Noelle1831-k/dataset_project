"use strict";

const { masteryBp, summaryLine } = require("./metrics");

function buildLeaderboard(registry, top, category, level) {
  const ranked = [];
  for (const bookId of registry.ids()) {
    const book = registry.get(bookId);
    if (level !== null && book.level !== level) continue;
    if (category !== null && !book.phrases.some((phrase) => phrase.category === category)) {
      continue;
    }
    let attempts = 0;
    let correct = 0;
    for (const phrase of book.phrases) {
      attempts += phrase.attempts;
      correct += phrase.correct;
    }
    ranked.push({
      id: bookId,
      score: masteryBp(correct, attempts),
      phrases: book.phrases.length,
      level: book.level
    });
  }
  ranked.sort((left, right) => right.score - left.score ||
    right.phrases - left.phrases || right.level - left.level ||
    (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const lines = [];
  const visible = ranked.slice(0, top);
  for (let index = 0; index < visible.length; index += 1) {
    const row = visible[index];
    lines.push("TOP " + (index + 1) + " " + row.id + " mastery=" + row.score +
      " phrases=" + row.phrases + " level=" + row.level);
  }
  lines.push(summaryLine(ranked.map((row) => row.score)));
  return lines;
}

module.exports = { buildLeaderboard };
