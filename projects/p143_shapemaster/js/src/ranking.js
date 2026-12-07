"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

const RANK_LIMIT = 1000;

function compareShapes(a, b) {
  const delta = store.shapeArea(b) - store.shapeArea(a);
  if (delta !== 0) {
    return delta;
  }
  return a.id - b.id;
}

function ordered(state, group) {
  const items = query.select(state, group);
  items.sort(compareShapes);
  return items;
}

function cmdRank(state, tokens) {
  if (tokens.length < 1 || tokens.length > 2) {
    return "ERR SYNTAX";
  }
  const k = parser.parseIntStrict(tokens[0]);
  if (k === null) {
    return "ERR SYNTAX";
  }
  if (k < 1 || k > RANK_LIMIT) {
    return "ERR RANGE";
  }
  const [group, error] = query.parseGroup(tokens.slice(1));
  if (error !== null) {
    return "ERR " + error;
  }
  const items = ordered(state, group);
  const limit = k < items.length ? k : items.length;
  const lines = ["RANK " + limit];
  let rank = 1;
  for (const shape of items) {
    if (rank > limit) {
      break;
    }
    lines.push(rank + " " + shape.id + " " + store.shapeArea(shape));
    rank += 1;
  }
  return lines.join("\n");
}

module.exports = { RANK_LIMIT, compareShapes, ordered, cmdRank };
