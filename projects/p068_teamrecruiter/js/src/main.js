const fs = require("fs");
const { tokenize } = require("./parser");
const { State } = require("./store");
const {
  handleAdd,
  handleInit,
  handleRelease,
  handleSign,
  handleTrain,
} = require("./mutations");
const { handleUndo } = require("./history");
const { handleQuery } = require("./query");
const { handleRank } = require("./ranking");
const { handleStats } = require("./analytics");

function dispatch(state, parts) {
  const command = parts[0].toUpperCase();
  if (command === "INIT") {
    return handleInit(state, parts);
  }
  if (command === "ADD") {
    return handleAdd(state, parts);
  }
  if (command === "SIGN") {
    return handleSign(state, parts);
  }
  if (command === "RELEASE") {
    return handleRelease(state, parts);
  }
  if (command === "TRAIN") {
    return handleTrain(state, parts);
  }
  if (command === "UNDO") {
    return handleUndo(state, parts);
  }
  if (command === "QUERY") {
    return handleQuery(state, parts);
  }
  if (command === "RANK") {
    return handleRank(state, parts);
  }
  if (command === "STATS") {
    return handleStats(state, parts);
  }
  return ["ERR UNKNOWN_CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const state = new State();
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const parts = tokenize(line);
    if (parts.length === 0) {
      continue;
    }
    const command = parts[0].toUpperCase();
    if (command === "QUIT" || command === "EOF") {
      break;
    }
    const result = dispatch(state, parts);
    for (const output of result) {
      console.log(output);
    }
  }
}

main();
