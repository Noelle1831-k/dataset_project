"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const { History, performUndo } = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function handleLine(store, undoStack, line) {
  const parsed = parser.parseCommand(line);
  if (parsed === null) {
    return [];
  }
  const command = parsed.command;
  const args = parsed.args;
  if (command === "ADD") {
    return [mutations.addProduct(store, undoStack, args)];
  }
  if (command === "UPDATE") {
    return [mutations.updateProduct(store, undoStack, args)];
  }
  if (command === "DELETE") {
    return [mutations.deleteProduct(store, undoStack, args)];
  }
  if (command === "UNDO") {
    return args.length === 0 ? [performUndo(store, undoStack)] : ["ERR ARGS"];
  }
  if (command === "LIST") {
    if (args.length > 1) {
      return ["ERR ARGS"];
    }
    const category = args.length === 1 ? args[0] : null;
    if (category !== null && !parser.validCategory(category)) {
      return ["ERR ARGS"];
    }
    return query.listProducts(store, category);
  }
  if (command === "RANK") {
    if (args.length !== 1 && args.length !== 2) {
      return ["ERR ARGS"];
    }
    const limit = parser.parsePositiveInt(args[0]);
    if (limit === null) {
      return ["ERR ARGS"];
    }
    const category = args.length === 2 ? args[1] : null;
    if (category !== null && !parser.validCategory(category)) {
      return ["ERR ARGS"];
    }
    return ranking.rankLines(store, category, limit);
  }
  if (command === "REPORT") {
    if (args.length > 1) {
      return ["ERR ARGS"];
    }
    const category = args.length === 1 ? args[0] : null;
    if (category !== null && !parser.validCategory(category)) {
      return ["ERR ARGS"];
    }
    return analytics.reportLines(store, category);
  }
  return ["ERR CMD"];
}

function emit(lines) {
  for (const line of lines) {
    console.log(line);
  }
}

function main() {
  const store = new Store();
  const undoStack = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const line of lines) {
    const parsed = parser.parseCommand(line);
    if (parsed === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      if (parsed.args.length > 0) {
        console.log("ERR ARGS");
        continue;
      }
      break;
    }
    emit(handleLine(store, undoStack, line));
  }
}

main();
