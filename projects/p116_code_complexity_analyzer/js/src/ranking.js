"use strict";

const parser = require("./parser");
const mutations = require("./mutations");

function comesBefore(left, right) {
  const leftScore = mutations.scoreOf(left);
  const rightScore = mutations.scoreOf(right);
  if (leftScore !== rightScore) {
    return leftScore > rightScore;
  }
  return left.id < right.id;
}

function rankAll(items) {
  const ordered = items.slice();
  let index = 1;
  while (index < ordered.length) {
    const key = ordered[index];
    let position = index - 1;
    while (position >= 0) {
      if (comesBefore(key, ordered[position])) {
        ordered[position + 1] = ordered[position];
        position -= 1;
      } else {
        break;
      }
    }
    ordered[position + 1] = key;
    index += 1;
  }
  return ordered;
}

function topK(registry, k) {
  const ordered = rankAll(registry.itemsSorted());
  let count = k;
  if (count > ordered.length) {
    count = ordered.length;
  }
  if (count < 0) {
    count = 0;
  }
  return ordered.slice(0, count);
}

function runTop(registry, tokens) {
  if (!parser.needArgs(tokens, 2)) {
    return ["ERR BAD_ARGS"];
  }
  const parsed = parser.parseInteger(tokens[1], 1, 10000);
  if (parsed.status !== "OK") {
    return ["ERR " + parsed.status];
  }
  const winners = topK(registry, parsed.value);
  const lines = ["TOP " + winners.length];
  let position = 0;
  while (position < winners.length) {
    const item = winners[position];
    const score = mutations.scoreOf(item);
    lines.push([position + 1, item.id, score, mutations.gradeOf(score)].join(" "));
    position += 1;
  }
  return lines;
}

module.exports = { comesBefore, rankAll, topK, runTop };
