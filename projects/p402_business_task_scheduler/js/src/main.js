"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const HANDLERS = {
  ADD: mutations.applyAdd,
  UPDATE: mutations.applyUpdate,
  ASSIGN: mutations.applyAssign,
  PROGRESS: mutations.applyProgress,
  DEL: mutations.applyDel,
  LIST: query.listTasks,
  RANK: ranking.rank,
  SCHED: analytics.sched,
  STATS: analytics.stats,
};

function dispatch(state, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [history.undo(state)];
  }
  const handler = HANDLERS[command];
  if (handler === undefined) {
    return ["ERR SYNTAX"];
  }
  const result = handler(state, tokens);
  if (Array.isArray(result)) {
    return result;
  }
  return [result];
}

function run(text) {
  const state = store.newStore();
  const output = [];
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = parser.splitLine(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR SYNTAX");
        continue;
      }
      break;
    }
    const result = dispatch(state, tokens);
    for (let offset = 0; offset < result.length; offset += 1) {
      output.push(result[offset]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
