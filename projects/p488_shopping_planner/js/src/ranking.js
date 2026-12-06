"use strict";

const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function lineCost(item) {
  return item.qty * item.price;
}

function rankedUnchecked(listId) {
  const picks = query.uncheckedOf(listId);
  picks.sort((left, right) => {
    const costLeft = lineCost(left);
    const costRight = lineCost(right);
    if (costLeft !== costRight) {
      return costRight - costLeft;
    }
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    return left.id - right.id;
  });
  return picks;
}

function handleTop(tokens) {
  if (tokens.length !== 3) {
    console.log("ERR ARG");
    return;
  }
  const listId = parser.requireInt(tokens[1], 1, 1000000);
  if (listId === null) {
    return;
  }
  const limit = parser.requireInt(tokens[2], 1, 1000);
  if (limit === null) {
    return;
  }
  if (store.findList(listId) === null) {
    console.log("ERR NO_LIST");
    return;
  }
  const picks = rankedUnchecked(listId);
  const shown = picks.length > limit ? picks.slice(0, limit) : picks;
  const parts = ["TOP", shown.length];
  for (const entry of shown) {
    parts.push(entry.id + ":" + lineCost(entry));
  }
  console.log(parts.join(" "));
}

module.exports = { lineCost, rankedUnchecked, handleTop };
