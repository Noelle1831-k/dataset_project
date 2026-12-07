const fs = require("fs");
const { cmdOutliers, cmdReport, cmdStats } = require("./analytics");
const { History } = require("./history");
const { applyAdd, applyDelete, applyUndo, applyUpdate } = require("./mutations");
const { arityOk, commandName, isIdentifier, isMetric, normalizeMetric, parseInteger, tokenize } = require("./parser");
const { cmdList, cmdRank } = require("./query");
const { Store } = require("./store");

function dispatch(store, history, tokens) {
  const command = commandName(tokens[0]);
  if (command === "ADD") {
    if (!arityOk(tokens, 4)) {
      return ["ERR SYNTAX"];
    }
    if (!isIdentifier(tokens[1])) {
      return ["ERR ID"];
    }
    if (!isMetric(tokens[2])) {
      return ["ERR METRIC"];
    }
    const value = parseInteger(tokens[3]);
    if (value === null) {
      return ["ERR VALUE"];
    }
    return [applyAdd(store, history, tokens[1], normalizeMetric(tokens[2]), value)];
  }
  if (command === "UPDATE") {
    if (!arityOk(tokens, 3)) {
      return ["ERR SYNTAX"];
    }
    if (!isIdentifier(tokens[1])) {
      return ["ERR ID"];
    }
    const value = parseInteger(tokens[2]);
    if (value === null) {
      return ["ERR VALUE"];
    }
    return [applyUpdate(store, history, tokens[1], value)];
  }
  if (command === "DEL") {
    if (!arityOk(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    if (!isIdentifier(tokens[1])) {
      return ["ERR ID"];
    }
    return [applyDelete(store, history, tokens[1])];
  }
  if (command === "UNDO") {
    if (!arityOk(tokens, 1)) {
      return ["ERR SYNTAX"];
    }
    return [applyUndo(store, history)];
  }
  if (command === "LIST") {
    if (!arityOk(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    if (!isMetric(tokens[1])) {
      return ["ERR METRIC"];
    }
    return cmdList(store, normalizeMetric(tokens[1]));
  }
  if (command === "STATS") {
    if (!arityOk(tokens, 2)) {
      return ["ERR SYNTAX"];
    }
    if (!isMetric(tokens[1])) {
      return ["ERR METRIC"];
    }
    return cmdStats(store, normalizeMetric(tokens[1]));
  }
  if (command === "RANK") {
    if (!arityOk(tokens, 3)) {
      return ["ERR SYNTAX"];
    }
    if (!isMetric(tokens[1])) {
      return ["ERR METRIC"];
    }
    const count = parseInteger(tokens[2], 0, 1000);
    if (count === null) {
      return ["ERR ARG"];
    }
    return cmdRank(store, normalizeMetric(tokens[1]), count);
  }
  if (command === "OUTLIERS") {
    if (!arityOk(tokens, 3)) {
      return ["ERR SYNTAX"];
    }
    if (!isMetric(tokens[1])) {
      return ["ERR METRIC"];
    }
    const factor = parseInteger(tokens[2], 0, 100);
    if (factor === null) {
      return ["ERR ARG"];
    }
    return cmdOutliers(store, normalizeMetric(tokens[1]), factor);
  }
  if (command === "REPORT") {
    if (!arityOk(tokens, 1)) {
      return ["ERR SYNTAX"];
    }
    return cmdReport(store);
  }
  return ["ERR COMMAND"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const store = new Store();
  const history = new History();
  for (const rawLine of lines) {
    const tokens = tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    if (commandName(tokens[0]) === "QUIT") {
      break;
    }
    const output = dispatch(store, history, tokens);
    for (const line of output) {
      console.log(line);
    }
  }
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, main };
