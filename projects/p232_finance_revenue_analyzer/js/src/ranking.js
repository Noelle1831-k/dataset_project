"use strict";

const parser = require("./parser");
const query = require("./query");

const MAX_TOP = 10000;

function ranked(store) {
  const rows = query.gather(store, undefined);
  rows.sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    return query.compareId(left.id, right.id);
  });
  return rows;
}

function topLines(store, countText) {
  const count = parser.parseIntStrict(countText);
  if (count === null || count <= 0 || count > MAX_TOP) {
    return ["ERR ARG"];
  }
  const rows = ranked(store);
  if (rows.length === 0) {
    return ["NONE"];
  }
  const limit = count > rows.length ? rows.length : count;
  const lines = [];
  for (let i = 0; i < limit; i += 1) {
    const source = rows[i];
    lines.push(`${i + 1} ${source.id} ${source.total}`);
  }
  return lines;
}

function bestSource(store) {
  const rows = ranked(store);
  if (rows.length === 0) {
    return null;
  }
  return rows[0];
}

module.exports = { MAX_TOP, ranked, topLines, bestSource };
