"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function listCommand(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  let bid;
  try {
    bid = parser.requireId(args[0]);
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  return query.listNotes(store, bid);
}

function searchCommand(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG_COUNT"];
  }
  let bid;
  let prefix;
  try {
    bid = parser.requireId(args[0]);
    prefix = parser.requireToken(args[1]);
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  return query.searchNotes(store, bid, prefix);
}

function rankCommand(store, args) {
  if (args.length !== 2) {
    return ["ERR ARG_COUNT"];
  }
  let bid;
  let k;
  try {
    bid = parser.requireId(args[0]);
    k = parser.parseUint(args[1], 1, storeModule.MAX_UNDO, "BAD_NUM");
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  return ranking.rankNotes(store, bid, k);
}

function statsCommand(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  let bid;
  try {
    bid = parser.requireId(args[0]);
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  return analytics.statsLine(store, bid);
}

function topsCommand(store, args) {
  if (args.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  let k;
  try {
    k = parser.parseUint(args[0], 1, storeModule.MAX_UNDO, "BAD_NUM");
  } catch (err) {
    if (err instanceof parser.ParseError) {
      return ["ERR " + err.code];
    }
    throw err;
  }
  return ranking.topBooks(store, k);
}

function dispatch(store, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "BOOK") {
    return mutations.handleBook(store, args);
  }
  if (command === "NOTE") {
    return mutations.handleNote(store, args);
  }
  if (command === "REVISE") {
    return mutations.handleRevise(store, args);
  }
  if (command === "DEL") {
    return mutations.handleDel(store, args);
  }
  if (command === "UNDO") {
    return mutations.handleUndo(store, args);
  }
  if (command === "LIST") {
    return listCommand(store, args);
  }
  if (command === "SEARCH") {
    return searchCommand(store, args);
  }
  if (command === "RANK") {
    return rankCommand(store, args);
  }
  if (command === "STATS") {
    return statsCommand(store, args);
  }
  if (command === "TOPS") {
    return topsCommand(store, args);
  }
  if (command === "QUIT") {
    return null;
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(lines) {
  const engine = new storeModule.Store();
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(engine, tokens);
    if (result === null) {
      break;
    }
    for (let j = 0; j < result.length; j += 1) {
      out.push(result[j]);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const out = run(lines);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run };
