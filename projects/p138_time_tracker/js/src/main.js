"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

const MUTATIONS = {
  TASK: mutations.createTask,
  DEL: mutations.deleteTask,
  START: mutations.startTimer,
  STOP: mutations.stopTimer,
  ALARM: mutations.addAlarm
};

const REPORTS = {
  QUERY: query.runQuery,
  RANK: ranking.runRank,
  STATS: analytics.runStats
};

function dispatch(store, history, command, args) {
  if (Object.prototype.hasOwnProperty.call(MUTATIONS, command)) {
    const snapshot = store.snapshot();
    const result = MUTATIONS[command](store, args);
    if (result.ok) {
      history.push(snapshot);
    }
    return result;
  }
  if (Object.prototype.hasOwnProperty.call(REPORTS, command)) {
    return REPORTS[command](store, args);
  }
  return { ok: false, line: "ERR CMD" };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split(/\r?\n/);
  const out = [];
  const store = new storeModule.Store();
  const history = new historyModule.History();
  for (let index = 0; index < rows.length; index += 1) {
    const tokens = parser.tokenize(rows[index]);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0];
    const args = tokens.slice(1);
    if (command === "QUIT") {
      break;
    }
    let result;
    if (command === "UNDO") {
      result = history.undo(store);
    } else {
      result = dispatch(store, history, command, args);
    }
    out.push(result.line);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
