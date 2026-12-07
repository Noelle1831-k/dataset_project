"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

const HANDLERS = {
  BUY: mutations.buy,
  DISH: mutations.addDish,
  STAFF: mutations.addStaff,
  SERVE: mutations.serve,
  DROP: mutations.dropDish,
};

function apply(state, hist, handler, args) {
  history.record(state, hist);
  const result = handler(state, args);
  if (result.startsWith("ERR")) {
    history.drop(hist);
  }
  return result;
}

function init(state, hist, args) {
  if (args.length !== 2) {
    return { state, result: "ERR SYNTAX" };
  }
  const cash = parser.parseInteger(args[0]);
  const stock = parser.parseInteger(args[1]);
  if (cash === null || stock === null) {
    return { state, result: "ERR SYNTAX" };
  }
  if (cash < 0 || cash > 1000000000 || stock < 0 || stock > 1000000) {
    return { state, result: "ERR ARG" };
  }
  hist.length = 0;
  const fresh = store.newState(cash, stock);
  return { state: fresh, result: "OK INIT " + cash + " " + stock };
}

function dispatch(state, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "INIT") {
    return init(state, hist, args);
  }
  if (state === null) {
    return { state, result: "ERR NO_INIT" };
  }
  if (cmd === "UNDO") {
    if (args.length === 0) {
      return { state, result: history.undoSteps(state, hist, 1) };
    }
    if (args.length !== 1) {
      return { state, result: "ERR SYNTAX" };
    }
    const steps = parser.parseInteger(args[0]);
    if (steps === null) {
      return { state, result: "ERR SYNTAX" };
    }
    if (steps < 1 || steps > store.MAX_HISTORY) {
      return { state, result: "ERR ARG" };
    }
    return { state, result: history.undoSteps(state, hist, steps) };
  }
  if (cmd === "STEP") {
    history.record(state, hist);
    const result = mutations.closeTick(state);
    if (result.startsWith("ERR")) {
      history.drop(hist);
    }
    return { state, result };
  }
  if (cmd === "RANK") {
    if (args.length !== 1) {
      return { state, result: "ERR SYNTAX" };
    }
    const k = parser.parseInteger(args[0]);
    if (k === null) {
      return { state, result: "ERR SYNTAX" };
    }
    if (k < 1 || k > store.MAX_DISHES) {
      return { state, result: "ERR ARG" };
    }
    return { state, result: ranking.rankDishes(state, k) };
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return { state, result: "ERR SYNTAX" };
    }
    return { state, result: analytics.buildStats(state, history.depth(hist)) };
  }
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, cmd)) {
    return { state, result: "ERR SYNTAX" };
  }
  return { state, result: apply(state, hist, HANDLERS[cmd], args) };
}

function run() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  let state = null;
  const hist = [];
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const outcome = dispatch(state, hist, tokens);
    state = outcome.state;
    console.log(outcome.result);
  }
}

run();
