"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, journal, tokens) {
  const command = tokens[0];
  if (command === "PROFILE") {
    if (tokens.length < 2) {
      return "ERR ARGS";
    }
    if (tokens[1] === "ADD") {
      return mutations.addProfile(state, journal, tokens.slice(2));
    }
    if (tokens[1] === "UPDATE") {
      return mutations.updateProfile(state, journal, tokens.slice(2));
    }
    if (tokens[1] === "DEL") {
      return mutations.deleteProfile(state, journal, tokens.slice(2));
    }
    return "ERR ARGS";
  }
  if (command === "REQUEST") {
    if (tokens.length < 2) {
      return "ERR ARGS";
    }
    if (tokens[1] === "NEW") {
      return mutations.newRequest(state, journal, tokens.slice(2));
    }
    if (tokens[1] === "RESPOND") {
      return mutations.respondRequest(state, journal, tokens.slice(2));
    }
    return "ERR ARGS";
  }
  if (command === "MSG") {
    if (tokens.length < 2) {
      return "ERR ARGS";
    }
    if (tokens[1] === "SEND") {
      return mutations.sendMessage(state, journal, tokens.slice(2));
    }
    if (tokens[1] === "INBOX") {
      return query.runInbox(state, tokens.slice(2));
    }
    return "ERR ARGS";
  }
  if (command === "SEARCH") {
    return query.runSearch(state, tokens.slice(1));
  }
  if (command === "RANK") {
    return ranking.runRank(state, tokens.slice(1));
  }
  if (command === "STATS") {
    return analytics.runStats(state, tokens.slice(1));
  }
  if (command === "UNDO") {
    if (tokens.length !== 2) {
      return "ERR ARGS";
    }
    const amount = parser.inRange(tokens[1], 1, 999);
    if (amount === null) {
      return "ERR ARGS";
    }
    const actual = history.undo(state, journal, amount);
    return "OK UNDO " + String(actual);
  }
  return "ERR UNKNOWN";
}

function main() {
  const state = store.createStore();
  const journal = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const raw of lines) {
    const trimmed = raw.trim();
    if (trimmed === "EOF" || trimmed === "QUIT") {
      break;
    }
    const tokens = parser.splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(state, journal, tokens);
    if (result.length > 0) {
      process.stdout.write(result + "\n");
    }
  }
  return 0;
}

module.exports = { dispatch, main };

if (require.main === module) {
  main();
}
