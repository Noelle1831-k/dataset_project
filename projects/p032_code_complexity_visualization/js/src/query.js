"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function show(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const id = parser.parseIntStrict(tokens[1]);
  if (id === null) {
    return ["ERR SYNTAX"];
  }
  if (id < 1 || id > 1000000) {
    return ["ERR VALUE"];
  }
  const item = store.getItem(state, id);
  if (item === null) {
    return ["ERR NOT_FOUND"];
  }
  const parent = item.parent === 0 ? "-" : String(item.parent);
  const depth = store.depthOf(state, id);
  const lines = ["ITEM " + id + " " + parent + " " + item.name + " " + item.loc +
    " " + item.cc + " " + item.dup + " " + depth + " " +
    ranking.score(state, item) + " " + ranking.risk(state, item)];
  const children = store.childrenOf(state, id);
  children.sort((left, right) => {
    const difference = ranking.score(state, store.getItem(state, right)) -
      ranking.score(state, store.getItem(state, left));
    return difference !== 0 ? difference : left - right;
  });
  for (const child of children) {
    const entry = store.getItem(state, child);
    lines.push("CHILD " + child + " " + entry.name + " " + ranking.score(state, entry));
  }
  lines.push("END");
  return lines;
}

module.exports = { show };
