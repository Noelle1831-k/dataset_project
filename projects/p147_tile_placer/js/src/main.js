"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(st, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "INIT") {
    return st.cmdInit(args);
  }
  if (command === "QUIT") {
    return null;
  }
  if (st.nPlayers === 0) {
    return "ERR NO_INIT";
  }
  if (command === "PLACE") {
    return mutations.cmdPlace(st, args);
  } else if (command === "REMOVE") {
    return mutations.cmdRemove(st, args);
  } else if (command === "PATTERN") {
    return ranking.cmdPattern(st, args);
  } else if (command === "UNDO") {
    return history.cmdUndo(st, args);
  } else if (command === "QUERY") {
    return query.cmdQuery(st, args);
  } else if (command === "RANK") {
    return ranking.cmdRank(st, args);
  } else if (command === "STATS") {
    return analytics.cmdStats(st, args);
  } else if (command === "STATE") {
    return query.cmdState(st, args);
  }
  return "ERR UNKNOWN_CMD";
}

function run(text) {
  const st = new store.Store();
  const out = [];
  const lines = text.split("\n");
  let index = 0;
  while (index < lines.length) {
    const tokens = parser.tokenize(lines[index]);
    index += 1;
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(st, tokens);
    if (result === null) {
      break;
    }
    const pieces = result.split("\n");
    for (let i = 0; i < pieces.length; i += 1) {
      out.push(pieces[i]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  for (let i = 0; i < out.length; i += 1) {
    console.log(out[i]);
  }
}

main();
