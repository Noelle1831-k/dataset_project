"use strict";

const fs = require("fs");
const { formatStats, summarize } = require("./analytics");
const { History } = require("./history");
const { dispatchMutation } = require("./mutations");
const {
  isBlank,
  tokenize,
  parseAdd,
  parseLog,
  parseUpd,
  parseDel,
  parseQuery,
  parsePlan,
  parseRank,
} = require("./parser");
const { runQuery } = require("./query");
const { runPlan, runRank } = require("./ranking");
const { Store } = require("./store");

const MUTATIONS = { ADD: parseAdd, LOG: parseLog, UPD: parseUpd, DEL: parseDel };

function runMutation(store, history, tokens) {
  const parsed = MUTATIONS[tokens[0]](tokens);
  if (parsed.error !== null) {
    return [parsed.error];
  }
  const result = dispatchMutation(store, tokens[0], parsed.payload);
  if (result.error !== null) {
    return [result.error];
  }
  if (result.record !== null) {
    history.push(result.record);
  }
  return [result.message];
}

function execute(store, history, tokens) {
  const command = tokens[0];
  let parsed;
  if (Object.prototype.hasOwnProperty.call(MUTATIONS, command)) {
    return runMutation(store, history, tokens);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [history.undo(store)];
  }
  if (command === "QUERY") {
    parsed = parseQuery(tokens);
    return parsed.error !== null ? [parsed.error] : runQuery(store, parsed.payload);
  }
  if (command === "PLAN") {
    parsed = parsePlan(tokens);
    return parsed.error !== null ? [parsed.error] : runPlan(store, parsed.payload.budget);
  }
  if (command === "RANK") {
    parsed = parseRank(tokens);
    return parsed.error !== null ? [parsed.error] : runRank(store, parsed.payload.topK);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [formatStats(summarize(store))];
  }
  return ["ERR SYNTAX"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const output = [];
  for (const line of data.split("\n")) {
    if (isBlank(line)) {
      continue;
    }
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const item of execute(store, history, tokens)) {
      output.push(item);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
