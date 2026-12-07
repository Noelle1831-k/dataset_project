"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeLib = require("./store");
const historyLib = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, hist, parts) {
  const verb = parts[0];
  const args = parts.slice(1);
  if (verb === "ADD") {
    return mutations.cmdAdd(store, hist, args);
  }
  if (verb === "IMPORT") {
    return mutations.cmdImport(store, hist, args);
  }
  if (verb === "SET") {
    return mutations.cmdSet(store, hist, args);
  }
  if (verb === "DEL") {
    return mutations.cmdDel(store, hist, args);
  }
  if (verb === "MOVE") {
    return mutations.cmdMove(store, hist, args);
  }
  if (verb === "QUERY") {
    return query.cmdQuery(store, args);
  }
  if (verb === "RANK") {
    return ranking.cmdRank(store, args);
  }
  if (verb === "STATS") {
    if (args.length > 0) {
      return parser.err("ARGS");
    }
    return analytics.cmdStats(store);
  }
  if (verb === "UNDO") {
    if (args.length > 0) {
      return parser.err("ARGS");
    }
    return hist.undo(store);
  }
  if (verb === "LIST") {
    const parsed = parser.parseSliceArgs(args);
    if (typeof parsed === "string") {
      return parser.err(parsed);
    }
    return query.cmdList(store, parsed.start, parsed.count);
  }
  return parser.err("UNKNOWN");
}

function runStream(text, out) {
  const store = new storeLib.Store();
  const hist = new historyLib.History(64);
  const lines = text.split("\n");
  let idx = 0;
  while (idx < lines.length) {
    const parts = parser.tokenize(lines[idx]);
    idx += 1;
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT") {
      break;
    }
    out.push(dispatch(store, hist, parts));
  }
  return store;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = [];
  runStream(text, out);
  for (let i = 0; i < out.length; i += 1) {
    console.log(out[i]);
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, runStream, main };
