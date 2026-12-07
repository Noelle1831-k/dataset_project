"use strict";

const syntax = require("./parser.js");

function queryList(store, args) {
  if (args.length > 1) {
    return ["ERR SYNTAX"];
  }
  let group = null;
  if (args.length === 1) {
    if (!syntax.isName(args[0])) {
      return ["ERR NAME"];
    }
    group = args[0];
  }
  const rows = [];
  const ordered = store.ordered();
  for (let pos = 0; pos < ordered.length; pos += 1) {
    const variable = ordered[pos];
    if (group !== null && variable.group !== group) {
      continue;
    }
    rows.push("VAR " + variable.name + " " + variable.group + " " + variable.count());
  }
  return ["LIST " + rows.length].concat(rows);
}

function queryRange(store, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const name = args[0];
  const low = syntax.parseIndex(args[1]);
  const high = syntax.parseIndex(args[2]);
  if (low === null || high === null || low > high) {
    return ["ERR RANGE"];
  }
  const variable = store.lookup(name);
  if (variable === null) {
    return ["ERR NOENT"];
  }
  const rows = [];
  for (let pos = 0; pos < variable.samples.length; pos += 1) {
    const pair = variable.samples[pos];
    if (pair[0] < low || pair[0] > high) {
      continue;
    }
    rows.push("PT " + pair[0] + " " + pair[1]);
  }
  return ["RANGE " + name + " " + rows.length].concat(rows);
}

module.exports = { queryList, queryRange };
