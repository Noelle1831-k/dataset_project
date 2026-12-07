"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addTask, updateTask, deleteTask, setProgress } = require("./mutations");
const { listTasks } = require("./query");
const { rankCommand, scheduleCommand } = require("./ranking");
const { statsCommand } = require("./analytics");

function dispatch(store, history, parts) {
  const command = parts[0];
  if (command === "ADD") {
    return addTask(store, history, parts);
  }
  if (command === "UPDATE") {
    return updateTask(store, history, parts);
  }
  if (command === "DEL") {
    return deleteTask(store, history, parts);
  }
  if (command === "PROGRESS") {
    return setProgress(store, history, parts);
  }
  if (command === "UNDO") {
    return history.undo(store, parts);
  }
  if (command === "LIST") {
    return listTasks(store, parts);
  }
  if (command === "RANK") {
    return rankCommand(store, parts);
  }
  if (command === "SCHEDULE") {
    return scheduleCommand(store, parts);
  }
  if (command === "STATS") {
    return statsCommand(store, parts);
  }
  return "ERR UNKNOWN_CMD";
}

function main() {
  let input = "";
  try {
    input = fs.readFileSync(0, "utf8");
  } catch (error) {
    input = "";
  }
  const store = new Store();
  const history = new History();
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const parts = tokenize(raw);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT") {
      if (parts.length === 1) {
        break;
      }
      console.log("ERR ARGS");
      continue;
    }
    const result = dispatch(store, history, parts);
    if (result.length > 0) {
      console.log(result);
    }
  }
}

main();
