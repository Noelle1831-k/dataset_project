"use strict";

const parser = require("./parser");

function rank(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const limit = parser.parseUint(tokens[1], 1, 100);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const entries = store.allEntries();
  entries.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.eid - right.eid;
  });
  const top = entries.slice(0, limit);
  const lines = ["RANK " + top.length];
  let position = 0;
  for (const entry of top) {
    position += 1;
    lines.push(
      "R " + position + " " + entry.eid + " " + entry.vault + " " + entry.score + " " + entry.grade
    );
  }
  return lines;
}

module.exports = { rank };
