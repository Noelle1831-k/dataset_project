"use strict";

const syntax = require("./parser.js");

function compareRank(left, right) {
  const first = left.varNum();
  const second = right.varNum();
  if (first !== second) {
    return second - first;
  }
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function commandRank(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = syntax.parsePositive(args[0], 100);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const ordered = store.variables.slice();
  ordered.sort(compareRank);
  const rows = [];
  for (let pos = 0; pos < ordered.length; pos += 1) {
    if (rows.length >= limit) {
      break;
    }
    const variable = ordered[pos];
    rows.push("R " + (rows.length + 1) + " " + variable.name + " " +
      variable.meanMilli() + " " + variable.varNum());
  }
  return ["RANK " + limit + " " + rows.length].concat(rows);
}

module.exports = { commandRank };
