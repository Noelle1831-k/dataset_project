"use strict";

const fs = require("fs");
const { filterLine, stateLine, statsLine, tickLine } = require("./analytics");
const { History } = require("./history");
const { act, fire, hire, tick } = require("./mutations");
const { CommandError, parseInteger, splitLine } = require("./parser");
const { filterEmployees } = require("./query");
const { topLine } = require("./ranking");
const { freshState } = require("./store");

function mutate(state, history, label, operation) {
  const snapshot = history.makeSnapshot(state, label);
  const result = operation();
  history.push(snapshot);
  return result;
}

function handleReport(state, words) {
  if (words.length < 2) {
    throw new CommandError("ARG");
  }
  const mode = words[1].toUpperCase();
  if (mode === "STATE") {
    if (words.length !== 2) {
      throw new CommandError("ARG");
    }
    return stateLine(state);
  }
  if (mode === "STATS") {
    if (words.length !== 2) {
      throw new CommandError("ARG");
    }
    return statsLine(state);
  }
  if (mode === "TOP") {
    if (words.length !== 3) {
      throw new CommandError("ARG");
    }
    const count = parseInteger(words[2], 1, 200);
    return topLine(state, count);
  }
  if (mode === "FILTER") {
    if (words.length !== 5) {
      throw new CommandError("ARG");
    }
    return filterLine(filterEmployees(state, words[2], words[3], words[4]));
  }
  throw new CommandError("REPORT");
}

function route(state, history, words) {
  const command = words[0].toUpperCase();
  if (command === "INIT") {
    if (words.length !== 3) {
      throw new CommandError("ARG");
    }
    const capacity = parseInteger(words[1], 1, 200);
    const budget = parseInteger(words[2], 0, 1000000);
    const next = freshState(capacity, budget);
    state.capacity = next.capacity;
    state.budget = next.budget;
    state.week = next.week;
    state.ready = true;
    state.employees = [];
    history.reset();
    return "OK INIT " + capacity + " " + budget;
  }
  if (!state.ready) {
    throw new CommandError("STATE");
  }
  if (command === "HIRE") {
    const eid = mutate(state, history, "HIRE", () => hire(state, words.slice(1)));
    return "OK HIRE " + eid;
  }
  if (command === "ACT") {
    if (words.length < 4) {
      throw new CommandError("ARG");
    }
    const eid = words[1];
    const action = words[2].toLowerCase();
    mutate(state, history, "ACT", () => act(state, eid, action, words.slice(3)));
    return "OK ACT " + eid + " " + action;
  }
  if (command === "FIRE") {
    if (words.length !== 2) {
      throw new CommandError("ARG");
    }
    const eid = mutate(state, history, "FIRE", () => fire(state, words[1]));
    return "OK FIRE " + eid;
  }
  if (command === "TICK") {
    if (words.length !== 2) {
      throw new CommandError("ARG");
    }
    const weeks = parseInteger(words[1], 1, 52);
    const payroll = mutate(state, history, "TICK", () => tick(state, weeks));
    return tickLine(state, payroll);
  }
  if (command === "UNDO") {
    if (words.length !== 1) {
      throw new CommandError("ARG");
    }
    return "OK UNDO " + history.restore(state);
  }
  if (command === "REPORT") {
    return handleReport(state, words);
  }
  throw new CommandError("CMD");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const state = freshState(0, 0);
  state.ready = false;
  const history = new History();
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const words = splitLine(line);
    if (words.length === 0) {
      continue;
    }
    if (words[0].toUpperCase() === "QUIT") {
      break;
    }
    try {
      console.log(route(state, history, words));
    } catch (error) {
      if (error instanceof CommandError) {
        console.log("ERR " + error.code);
      } else {
        console.log("ERR INTERNAL");
      }
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { mutate, handleReport, route, main };
