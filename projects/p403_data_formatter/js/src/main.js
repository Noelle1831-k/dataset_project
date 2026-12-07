"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function run(text) {
  const dataStore = new storeModule.Store();
  const undoStack = new historyModule.History();
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const parsed = parser.splitLine(raw);
    const command = parsed.command;
    const args = parsed.args;
    if (command === "") {
      continue;
    }
    if (command === "QUIT") {
      break;
    }
    if (command === "ADD") {
      console.log(mutations.addRecord(dataStore, undoStack, args));
    } else if (command === "UPDATE") {
      console.log(mutations.updateRecord(dataStore, undoStack, args));
    } else if (command === "DELETE") {
      console.log(mutations.deleteRecord(dataStore, undoStack, args));
    } else if (command === "FORMAT") {
      console.log(mutations.formatData(dataStore, undoStack, args));
    } else if (command === "QUERY") {
      for (const line of query.queryRecords(dataStore, args)) {
        console.log(line);
      }
    } else if (command === "TOP") {
      for (const line of ranking.rankRecords(dataStore, args)) {
        console.log(line);
      }
    } else if (command === "STATS") {
      if (args.length > 0) {
        console.log("ERR ARGS");
      } else {
        for (const line of analytics.statsReport(dataStore)) {
          console.log(line);
        }
      }
    } else if (command === "UNDO") {
      if (args.length > 0) {
        console.log("ERR ARGS");
      } else if (undoStack.canUndo()) {
        undoStack.undo(dataStore);
        console.log("OK UNDO " + dataStore.size());
      } else {
        console.log("ERR EMPTY");
      }
    } else {
      console.log("ERR CMD");
    }
  }
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run };
