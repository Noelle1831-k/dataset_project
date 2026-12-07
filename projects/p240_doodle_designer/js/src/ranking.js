"use strict";

function rankingKey(stroke) {
  return [-stroke.ink, stroke.id];
}

function rankedStrokes(doodle) {
  const ordered = doodle.strokes.slice();
  ordered.sort((a, b) => {
    if (a.ink !== b.ink) {
      return b.ink - a.ink;
    }
    return a.id - b.id;
  });
  return ordered;
}

function rankLine(position, stroke) {
  return `RANK ${position} ${stroke.id} ${stroke.ink}`;
}

function rankLimit(doodle, limit) {
  const available = doodle.strokes.length;
  return limit < available ? limit : available;
}

function rankView(doodle, limit) {
  const ordered = rankedStrokes(doodle);
  const actual = rankLimit(doodle, limit);
  const lines = [`TOP ${limit} ${actual}`];
  let index = 0;
  while (index < actual) {
    const stroke = ordered[index];
    lines.push(rankLine(index + 1, stroke));
    index += 1;
  }
  return lines;
}

module.exports = { rankingKey, rankedStrokes, rankLine, rankLimit, rankView };
