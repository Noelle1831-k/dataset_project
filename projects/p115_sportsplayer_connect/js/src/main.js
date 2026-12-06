"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const FIND_MIN = 1;
const FIND_MAX = 10;


function runFind(store, toks) {
  if (toks.length !== 3) {
    return "ERR BAD_ARG";
  }
  const target = store.find(toks[1]);
  if (target === null) {
    return "ERR NO_ID";
  }
  const limit = parser.parseInteger(toks[2]);
  if (!parser.inRange(limit, FIND_MIN, FIND_MAX)) {
    return "ERR BAD_ARG";
  }
  const rows = ranking.takeTop(query.buildCandidates(store, target), limit);
  if (rows.length === 0) {
    return "OK NONE";
  }
  return analytics.findLines(rows);
}


function dispatch(store, history, toks) {
  const verb = toks[0].toUpperCase();
  if (verb === "ADD") {
    return mutations.applyAdd(store, history, toks);
  }
  if (verb === "UPDATE") {
    return mutations.applyUpdate(store, history, toks);
  }
  if (verb === "DEL") {
    return mutations.applyDelete(store, history, toks);
  }
  if (verb === "BOOK") {
    return mutations.applyBook(store, history, toks);
  }
  if (verb === "FIND") {
    return runFind(store, toks);
  }
  if (verb === "UNDO") {
    if (toks.length !== 1) {
      return "ERR BAD_ARG";
    }
    return history.undo(store);
  }
  if (verb === "STATS") {
    if (toks.length !== 1) {
      return "ERR BAD_ARG";
    }
    return analytics.statsLines(store).join("\n");
  }
  if (verb === "QUIT") {
    return null;
  }
  return "ERR UNKNOWN_CMD";
}


function main() {
  const text = fs.readFileSync(0, "utf8");
  const store = new storeModule.Store();
  const history = new historyModule.History();
  const replies = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i];
    if (parser.isBlank(line) || parser.isComment(line)) {
      continue;
    }
    const toks = parser.splitTokens(line);
    if (toks.length === 0) {
      continue;
    }
    const reply = dispatch(store, history, toks);
    if (reply === null) {
      break;
    }
    replies.push(reply);
  }
  if (replies.length > 0) {
    process.stdout.write(replies.join("\n") + "\n");
  }
}


main();


module.exports = { runFind, dispatch, main };
