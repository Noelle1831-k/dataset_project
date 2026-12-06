"use strict";

const parser = require("./parser");

function rank(store, tokens) {
  if (tokens.length !== 2) {
    console.log("ERR SYNTAX");
    return;
  }
  const limit = parser.parseInteger(tokens[1]);
  if (limit === null || limit < 1 || limit > 1000000) {
    console.log("ERR ARG");
    return;
  }
  const scored = store.items.map((item) => ({
    score: parser.territoryScore(item.power, item.loyalty, item.terrain),
    tid: item.tid
  }));
  scored.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.tid - right.tid;
  });
  const actual = Math.min(limit, scored.length);
  console.log("OK RANK", actual);
  for (let index = 0; index < actual; index += 1) {
    console.log("R", index + 1, scored[index].tid, scored[index].score);
  }
}

module.exports = { rank };
