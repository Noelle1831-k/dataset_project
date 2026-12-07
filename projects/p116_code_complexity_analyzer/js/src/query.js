"use strict";

const parser = require("./parser");
const mutations = require("./mutations");

function predicate(item, minScore, maxDepth) {
  const score = mutations.scoreOf(item);
  if (score < minScore) {
    return false;
  }
  if (item.depth > maxDepth) {
    return false;
  }
  return true;
}

function select(registry, minScore, maxDepth) {
  const matched = [];
  const items = registry.itemsSorted();
  for (let index = 0; index < items.length; index += 1) {
    if (predicate(items[index], minScore, maxDepth)) {
      matched.push(items[index]);
    }
  }
  return matched;
}

function runQuery(registry, tokens) {
  if (!parser.needArgs(tokens, 3)) {
    return ["ERR BAD_ARGS"];
  }
  const floor = parser.parseInteger(tokens[1], 0, 1000000);
  if (floor.status !== "OK") {
    return ["ERR " + floor.status];
  }
  const ceiling = parser.parseInteger(tokens[2], 0, 1000);
  if (ceiling.status !== "OK") {
    return ["ERR " + ceiling.status];
  }
  const matched = select(registry, floor.value, ceiling.value);
  const lines = ["QUERY " + matched.length];
  let index = 0;
  while (index < matched.length) {
    const item = matched[index];
    const score = mutations.scoreOf(item);
    lines.push([item.id, score, mutations.gradeOf(score), item.depth].join(" "));
    index += 1;
  }
  return lines;
}

function countGrade(registry, grade) {
  let total = 0;
  const items = registry.itemsSorted();
  for (let index = 0; index < items.length; index += 1) {
    if (mutations.gradeOf(mutations.scoreOf(items[index])) === grade) {
      total += 1;
    }
  }
  return total;
}

module.exports = { predicate, select, runQuery, countGrade };
