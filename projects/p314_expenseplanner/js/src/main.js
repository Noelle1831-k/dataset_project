"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function dispatch(command, store, undoLog) {
  switch (command.op) {
    case "ADD":
      return [mutations.add(store, command, undoLog)];
    case "UPDATE":
      return [mutations.update(store, command, undoLog)];
    case "DELETE":
      return [mutations.remove(store, command, undoLog)];
    case "BUDGET":
      return [mutations.budget(store, command, undoLog)];
    case "QUERY":
      return query.runQuery(store, command);
    case "TOP":
      return ranking.runTop(store, command);
    case "REPORT":
      return analytics.runReport(store, command);
    case "UNDO": {
      const reverted = history.undo(store, undoLog);
      if (reverted === null) {
        return ["ERR HISTORY_EMPTY"];
      }
      return ["OK UNDO " + reverted[0] + " " + reverted[1]];
    }
    default:
      return ["ERR CMD"];
  }
}

function emit(lines) {
  if (lines.length > 0) {
    console.log(lines.join("\n"));
  }
}

function main() {
  const store = new Store();
  const undoLog = new history.History();
  const input = fs.readFileSync(0, "utf8");
  const inputLines = input.split(/\r?\n/);
  for (const raw of inputLines) {
    const command = parser.parseLine(raw);
    if (command.op === "EMPTY") {
      continue;
    }
    if (command.op === "QUIT") {
      break;
    }
    if (command.op === "ERROR") {
      emit([command.code]);
      continue;
    }
    emit(dispatch(command, store, undoLog));
  }
}

main();
