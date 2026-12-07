const fs = require("fs");
const { splitLine } = require("./parser");
const { Store } = require("./store");
const { addAsset, scanAsset, verifyAsset, updateAsset, deleteAsset } = require("./mutations");
const { undo } = require("./history");
const { reportRange } = require("./query");
const { reportTop } = require("./ranking");
const { reportStats, reportAlerts } = require("./analytics");

function dispatch(tokens, store, history) {
  const command = tokens[0];
  if (command === "ADD") {
    return [addAsset(store, history, tokens.slice(1))];
  }
  if (command === "SCAN") {
    return [scanAsset(store, history, tokens.slice(1))];
  }
  if (command === "VERIFY") {
    return [verifyAsset(store, history, tokens.slice(1))];
  }
  if (command === "UPDATE") {
    return [updateAsset(store, history, tokens.slice(1))];
  }
  if (command === "DELETE") {
    return [deleteAsset(store, history, tokens.slice(1))];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return [undo(history, store)];
  }
  if (command === "REPORT") {
    if (tokens.length < 2) {
      return ["ERR ARG"];
    }
    const mode = tokens[1];
    if (mode === "STATS") {
      return reportStats(store, tokens.slice(2));
    }
    if (mode === "TOP") {
      return reportTop(store, tokens.slice(2));
    }
    if (mode === "RANGE") {
      return reportRange(store, tokens.slice(2));
    }
    if (mode === "ALERTS") {
      return reportAlerts(store, tokens.slice(2));
    }
    return ["ERR ARG"];
  }
  return ["ERR CMD"];
}

function runEngine(input) {
  const store = new Store();
  const history = [];
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = splitLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "EOF" || tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        return;
      }
      console.log("ERR ARG");
      continue;
    }
    const output = dispatch(tokens, store, history);
    for (const line of output) {
      console.log(line);
    }
  }
}

runEngine(fs.readFileSync(0, "utf8"));

module.exports = { dispatch, runEngine };
