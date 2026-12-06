"use strict";

const fs = require("fs");
const { splitLine, commandName } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const {
  addNote,
  updateNote,
  deleteNote,
  batchUpdate,
} = require("./mutations");
const { renderQuery } = require("./query");
const { renderTop } = require("./ranking");
const { summarize } = require("./analytics");

function execute(store, history, parts) {
  const command = commandName(parts);
  let outcome;
  if (command === "ADD") {
    outcome = addNote(store, parts);
  } else if (command === "UPDATE") {
    outcome = updateNote(store, parts);
  } else if (command === "DEL") {
    outcome = deleteNote(store, parts);
  } else if (command === "BATCH") {
    outcome = batchUpdate(store, parts);
  } else if (command === "UNDO") {
    if (parts.length !== 1) {
      return "ERR ARGS";
    }
    return history.undo(store);
  } else if (command === "QUERY") {
    return renderQuery(store, parts);
  } else if (command === "TOP") {
    return renderTop(store, parts);
  } else if (command === "STATS") {
    if (parts.length !== 1) {
      return "ERR ARGS";
    }
    return summarize(store);
  } else {
    return "ERR UNKNOWN";
  }
  history.remember(outcome.record);
  return outcome.message;
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const parts = splitLine(raw);
    if (parts === null) {
      continue;
    }
    if (commandName(parts) === "QUIT") {
      break;
    }
    console.log(execute(store, history, parts));
  }
}

main();
