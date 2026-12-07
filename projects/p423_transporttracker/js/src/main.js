"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addVehicle, updateVehicle, deleteVehicle } = require("./mutations");
const { rankCommand, tripCommand } = require("./ranking");
const { statsCommand } = require("./analytics");

function dispatch(tokens, store, history) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "ADD") {
    return addVehicle(store, history, args);
  }
  if (command === "UPDATE") {
    return updateVehicle(store, history, args);
  }
  if (command === "DEL") {
    return deleteVehicle(store, history, args);
  }
  if (command === "RANK") {
    return rankCommand(store, args);
  }
  if (command === "TRIP") {
    return tripCommand(store, args);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    return statsCommand(store);
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return "ERR SYNTAX";
    }
    return history.undo(store);
  }
  return "ERR UNKNOWN";
}

function run(text) {
  const store = new Store();
  const history = new History();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      output.push("ERR SYNTAX");
      continue;
    }
    output.push(dispatch(tokens, store, history));
  }
  return output.join("\n");
}

const input = fs.readFileSync(0, "utf8");
const result = run(input);
if (result.length > 0) {
  process.stdout.write(result + "\n");
}
