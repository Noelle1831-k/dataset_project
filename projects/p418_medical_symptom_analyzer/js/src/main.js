"use strict";

const fs = require("fs");
const { globalStats, patientStats } = require("./analytics");
const { History } = require("./history");
const {
  addCondition,
  analyze,
  deleteCondition,
  updateCondition,
} = require("./mutations");
const { ParseError, parseCaseId, parseInteger } = require("./parser");
const { listConditions } = require("./query");
const { Store } = require("./store");

function dispatch(store, history, command, args) {
  if (command === "ADD_COND") {
    return addCondition(store, history, args);
  }
  if (command === "UPDATE_COND") {
    return updateCondition(store, history, args);
  }
  if (command === "DEL_COND") {
    return deleteCondition(store, history, args);
  }
  if (command === "ANALYZE") {
    return analyze(store, history, args);
  }
  if (command === "LIST") {
    return listConditions(store, args);
  }
  if (command === "STATS") {
    if (args.length === 0) {
      return [globalStats(store)];
    }
    if (args.length === 1) {
      return [patientStats(store, parseCaseId(args[0]))];
    }
    throw new ParseError("SYNTAX");
  }
  if (command === "HISTORY") {
    let limit = 10;
    if (args.length === 1) {
      limit = parseInteger(args[0], 0, 100);
    } else if (args.length !== 0) {
      throw new ParseError("SYNTAX");
    }
    const actions = history.recent(limit);
    const lines = [];
    for (const action of actions) {
      lines.push("ACT " + action.seq + " " + action.kind + " " + action.entity);
    }
    lines.push("END " + actions.length);
    return lines;
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      throw new ParseError("SYNTAX");
    }
    const action = history.undo(store);
    if (action === null) {
      throw new ParseError("NO_HISTORY");
    }
    return ["UNDO " + action.kind + " " + action.entity];
  }
  throw new ParseError("UNKNOWN_CMD");
}

function run() {
  const store = new Store();
  const history = new History();
  const text = fs.readFileSync(0, "utf8");
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    if (line.toUpperCase() === "QUIT") {
      break;
    }
    const fields = line.split(/\s+/);
    const command = fields[0].toUpperCase();
    const args = fields.slice(1);
    try {
      const lines = dispatch(store, history, command, args);
      for (const output of lines) {
        console.log(output);
      }
    } catch (error) {
      if (error instanceof ParseError) {
        console.log("ERR " + error.code);
      } else {
        throw error;
      }
    }
  }
}

run();
