"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function numericCommand(store, tokens) {
  const command = tokens[0];
  if (command === "ADD") {
    parser.expectArgc(tokens, 5);
    const pid = parser.expectId(tokens[1]);
    const cid = parser.expectId(tokens[2]);
    const cell = parser.parseInteger(tokens[3], 0, 63);
    const duration = parser.parseInteger(tokens[4], 100, 600000);
    const speed = parser.parseInteger(tokens[5], 250, 40000);
    return mutations.addClip(store, pid, cid, cell, duration, speed);
  }
  if (command === "MOVE") {
    parser.expectArgc(tokens, 2);
    const cid = parser.expectId(tokens[1]);
    return mutations.moveClip(store, cid, parser.parseInteger(tokens[2], 0, 63));
  }
  if (command === "UPDATE") {
    parser.expectArgc(tokens, 3);
    const cid = parser.expectId(tokens[1]);
    const duration = parser.parseInteger(tokens[2], 100, 600000);
    const speed = parser.parseInteger(tokens[3], 250, 40000);
    return mutations.updateClip(store, cid, duration, speed);
  }
  return null;
}

function queryCommand(store, tokens) {
  if (tokens.length === 2) {
    return query.queryReport(store, parser.expectId(tokens[1]));
  }
  if (tokens.length !== 5) {
    throw new parser.CommandError("SYNTAX");
  }
  const pid = parser.expectId(tokens[1]);
  const field = tokens[2];
  if (field !== "cell" && field !== "duration" && field !== "speed") {
    throw new parser.CommandError("ARGS");
  }
  const low = parser.parseInteger(tokens[3], 0, 1000000000);
  const high = parser.parseInteger(tokens[4], 0, 1000000000);
  if (low > high) {
    throw new parser.CommandError("ARGS");
  }
  return query.queryReport(store, pid, field, low, high);
}

function dispatch(store, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  const command = tokens[0];
  if (command === "CREATE") {
    parser.expectArgc(tokens, 3);
    return mutations.createProject(
      store,
      parser.expectId(tokens[1]),
      parser.parseInteger(tokens[2], 1, 8),
      parser.parseInteger(tokens[3], 1, 8)
    );
  }
  if (command === "REMOVE") {
    parser.expectArgc(tokens, 1);
    return mutations.removeClip(store, parser.expectId(tokens[1]));
  }
  if (command === "UNDO") {
    parser.expectArgc(tokens, 0);
    return `OK UNDO ${history.undo(store)}`;
  }
  if (command === "QUERY") {
    return queryCommand(store, tokens);
  }
  if (command === "RANK") {
    parser.expectArgc(tokens, 2);
    return ranking.rankReport(
      store,
      parser.expectId(tokens[1]),
      parser.parseInteger(tokens[2], 1, 1024)
    );
  }
  if (command === "STATS") {
    parser.expectArgc(tokens, 1);
    return analytics.statsReport(store, parser.expectId(tokens[1]));
  }
  const numeric = numericCommand(store, tokens);
  if (numeric !== null) {
    return numeric;
  }
  throw new parser.CommandError("SYNTAX");
}

function run() {
  const store = new Store();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  for (const raw of rows) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 1 && tokens[0] === "QUIT") {
      break;
    }
    if (tokens.length === 0) {
      continue;
    }
    try {
      const output = dispatch(store, raw);
      if (output !== null) {
        console.log(output);
      }
    } catch (error) {
      if (error instanceof parser.CommandError) {
        console.log(`ERR ${error.code}`);
      } else {
        throw error;
      }
    }
  }
}

if (require.main === module) {
  run();
}

module.exports = { dispatch, run };
