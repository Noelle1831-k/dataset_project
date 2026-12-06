"use strict";

const fs = require("fs");
const { AppError, fail, tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { applyAdd, applyUpdate, applyDelete, applyUndo } = require("./mutations");
const { getOne, listRecords } = require("./query");
const { applyRank } = require("./ranking");
const { applyStats } = require("./analytics");

function dispatch(store, history, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return applyAdd(store, history, tokens);
  }
  if (cmd === "UPDATE") {
    return applyUpdate(store, history, tokens);
  }
  if (cmd === "DEL") {
    return applyDelete(store, history, tokens);
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      fail("SYNTAX");
    }
    return applyUndo(store, history);
  }
  if (cmd === "GET") {
    return getOne(store, tokens);
  }
  if (cmd === "LIST") {
    return listRecords(store, tokens);
  }
  if (cmd === "RANK") {
    return applyRank(store, tokens);
  }
  if (cmd === "STATS") {
    return applyStats(store, tokens);
  }
  fail("SYNTAX");
}

function run(text) {
  const store = new Store();
  const history = new History();
  const lines = text.split("\n");
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    let output;
    try {
      output = dispatch(store, history, tokens);
    } catch (err) {
      if (err instanceof AppError) {
        console.log("ERR " + err.code);
        continue;
      }
      throw err;
    }
    for (const outLine of output) {
      console.log(outLine);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const code = run(input);
  process.exitCode = code;
}

main();
