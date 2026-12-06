"use strict";

const fs = require("fs");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const parser = require("./parser");

function dispatch(state, past, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    parser.requireCount(tokens, 0);
    store.resetState(state);
    history.clear(past);
    return { text: "OK INIT", quit: false };
  }
  if (command === "ADD") {
    parser.requireCount(tokens, 4);
    const tid = tokens[1];
    const zone = tokens[2];
    if (!parser.validName(tid) || !parser.validName(zone)) {
      throw new parser.CommandError("BAD_ID");
    }
    const difficulty = parser.boundedInteger(tokens[3], 1, 100);
    const value = parser.boundedInteger(tokens[4], 0, 10000);
    return { text: mutations.addTarget(state, past, tid, zone, difficulty, value), quit: false };
  }
  if (command === "UPDATE") {
    parser.requireCount(tokens, 3);
    if (!parser.validName(tokens[1])) {
      throw new parser.CommandError("BAD_ID");
    }
    return { text: mutations.updateTarget(state, past, tokens[1], tokens[2], tokens[3]), quit: false };
  }
  if (command === "REMOVE") {
    parser.requireCount(tokens, 1);
    if (!parser.validName(tokens[1])) {
      throw new parser.CommandError("BAD_ID");
    }
    return { text: mutations.removeTarget(state, past, tokens[1]), quit: false };
  }
  if (command === "STRIKE") {
    parser.requireCount(tokens, 3);
    if (!parser.validName(tokens[1])) {
      throw new parser.CommandError("BAD_ID");
    }
    const power = parser.boundedInteger(tokens[2], 1, 100);
    const stealth = parser.boundedInteger(tokens[3], 0, 100);
    return { text: mutations.strikeTarget(state, past, tokens[1], power, stealth), quit: false };
  }
  if (command === "UNDO") {
    parser.requireCount(tokens, 0);
    return { text: "OK UNDO " + history.undo(past, state), quit: false };
  }
  if (command === "QUERY") {
    parser.requireCount(tokens, 3);
    const zone = tokens[1];
    if (zone !== "-" && !parser.validName(zone)) {
      throw new parser.CommandError("BAD_ID");
    }
    const status = tokens[2].toLowerCase();
    if (status !== "-" && status !== "active" && status !== "down") {
      throw new parser.CommandError("BAD_FIELD");
    }
    const minimum = parser.boundedInteger(tokens[3], 0, 10000);
    return { text: query.runQuery(state, zone, status, minimum), quit: false };
  }
  if (command === "RANK") {
    parser.requireCount(tokens, 1);
    const limit = parser.boundedInteger(tokens[1], 1, 100);
    return { text: ranking.runRank(state, limit), quit: false };
  }
  if (command === "STATS") {
    parser.requireCount(tokens, 0);
    return { text: analytics.statsLine(state), quit: false };
  }
  if (command === "QUIT") {
    parser.requireCount(tokens, 0);
    return { text: "OK QUIT", quit: true };
  }
  throw new parser.CommandError("BAD_CMD");
}

function main() {
  const state = store.newState();
  const past = [];
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = parser.tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = dispatch(state, past, tokens);
    } catch (error) {
      if (error instanceof parser.CommandError) {
        process.stdout.write("ERR " + error.code + "\n");
      } else {
        process.stdout.write("ERR SYNTAX\n");
      }
      continue;
    }
    process.stdout.write(result.text + "\n");
    if (result.quit) {
      break;
    }
  }
  return 0;
}

main();
