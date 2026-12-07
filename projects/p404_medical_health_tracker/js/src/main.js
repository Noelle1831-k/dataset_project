"use strict";

const fs = require("fs");
const { splitLine, parseInteger } = require("./parser");
const { State } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function runCommand(state, tokens) {
  const command = tokens[0];
  const rest = tokens.slice(1);
  if (command === "ADD") {
    return mutations.cmdAdd(state, rest);
  }
  if (command === "UPDATE") {
    return mutations.cmdUpdate(state, rest);
  }
  if (command === "DEL") {
    return mutations.cmdDel(state, rest);
  }
  if (command === "UNDO") {
    if (rest.length !== 1) {
      return "ERR ARG";
    }
    const amount = parseInteger(rest[0]);
    if (amount === null) {
      return "ERR ARG";
    }
    return history.undo(state, amount);
  }
  if (command === "LIST") {
    return query.cmdList(state, rest);
  }
  if (command === "RANK") {
    return ranking.cmdRank(state, rest);
  }
  if (command === "STATS") {
    return analytics.cmdStats(state, rest);
  }
  return "ERR CMD";
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const state = new State();
  for (const line of lines) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const result = runCommand(state, tokens);
    if (Array.isArray(result)) {
      for (const output of result) {
        console.log(output);
      }
    } else {
      console.log(result);
    }
  }
}

main();
