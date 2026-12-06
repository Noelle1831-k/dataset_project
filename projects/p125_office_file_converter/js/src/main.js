"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(store, hist, tokens) {
  const name = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (name === "ADD") {
    return mutations.cmdAdd(store, hist, args);
  }
  if (name === "SET") {
    return mutations.cmdSet(store, hist, args);
  }
  if (name === "RUN") {
    return mutations.cmdRun(store, hist, args);
  }
  if (name === "DEL") {
    return mutations.cmdDel(store, hist, args);
  }
  if (name === "UNDO") {
    if (args.length !== 0) {
      throw new parser.Err("SYNTAX");
    }
    return historyModule.undo(store, hist);
  }
  if (name === "LIST") {
    return query.cmdList(store, args);
  }
  if (name === "RANK") {
    return ranking.cmdRank(store, args);
  }
  if (name === "STATS") {
    return analytics.cmdStats(store, args);
  }
  throw new parser.Err("SYNTAX");
}

function emit(result) {
  if (Array.isArray(result)) {
    for (let index = 0; index < result.length; index += 1) {
      process.stdout.write(result[index] + "\n");
    }
  } else {
    process.stdout.write(result + "\n");
  }
}

function run(text) {
  const store = new storeModule.Store();
  const hist = new historyModule.History();
  const rows = text.split(/\r\n|\r|\n/);
  for (let index = 0; index < rows.length; index += 1) {
    const line = rows[index].trim();
    if (!line) {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      return 0;
    }
    try {
      emit(dispatch(store, hist, tokens));
    } catch (error) {
      if (error instanceof parser.Err) {
        process.stdout.write("ERR " + error.code + "\n");
      } else {
        process.stdout.write("ERR SYNTAX\n");
      }
    }
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  return run(data);
}

process.exitCode = main();
