"use strict";

const parser = require("./parser");
const store = require("./store");

function score(state, item) {
  const depth = store.depthOf(state, item.id);
  return item.loc + item.cc * 10 + depth * 25 + Math.floor(item.dup / 100);
}

function risk(state, item) {
  const depth = store.depthOf(state, item.id);
  if (item.cc >= 15 || depth >= 4 || item.dup >= 3000) {
    return "HIGH";
  }
  if (item.cc >= 8 || depth >= 3 || item.dup >= 1500) {
    return "MED";
  }
  return "LOW";
}

function ranked(state) {
  const items = Object.keys(state.items).map((key) => state.items[key]);
  items.sort((left, right) => {
    const difference = score(state, right) - score(state, left);
    return difference !== 0 ? difference : left.id - right.id;
  });
  return items;
}

function top(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const count = parser.parseIntStrict(tokens[1]);
  if (count === null) {
    return ["ERR SYNTAX"];
  }
  if (count < 1 || count > 1000000) {
    return ["ERR VALUE"];
  }
  const items = ranked(state).slice(0, count);
  const lines = ["TOP " + items.length];
  items.forEach((item, index) => {
    lines.push("RANK " + (index + 1) + " " + item.id + " " + score(state, item));
  });
  lines.push("END");
  return lines;
}

module.exports = { score, risk, ranked, top };
