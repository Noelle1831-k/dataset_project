"use strict";

const parser = require("./parser");
const query = require("./query");

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function byCongestion(left, right) {
  if (left.queue !== right.queue) {
    return right.queue - left.queue;
  }
  return compareId(left.id, right.id);
}

function cmdRank(city, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return ["ERR ARG"];
  }
  const limit = parser.parseInteger(tokens[1]);
  if (limit === null) {
    return ["ERR ARG"];
  }
  if (limit < 1 || limit > 1000) {
    return ["ERR RANGE"];
  }
  let node = null;
  if (tokens.length === 3) {
    node = tokens[2];
    if (!parser.isName(node)) {
      return ["ERR ARG"];
    }
  }
  const pool = query.matching(city, node, 0);
  pool.sort(byCongestion);
  const shown = Math.min(limit, pool.length);
  const lines = ["RANK " + shown];
  let position = 1;
  while (position <= shown) {
    const road = pool[position - 1];
    lines.push(position + " " + road.id + " " + road.queue + " " +
      road.flow + " " + query.congestionBp(road));
    position += 1;
  }
  return lines;
}

module.exports = { compareId, byCongestion, cmdRank };
