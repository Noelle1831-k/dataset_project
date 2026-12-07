"use strict";

// stdin -> stdout command router for the Business Tycoon engine.

const fs = require("fs");

const mut = require("./mutations");
const { stateLine, statsLine } = require("./analytics");
const { History, undo } = require("./history");
const { Err, argInt, inRange, need, tokens } = require("./parser");
const { query } = require("./query");
const { rank } = require("./ranking");
const { State } = require("./store");

const HANDLERS = {
  HIRE: mut.hire,
  FIRE: mut.fire,
  RAISE: mut.payraise,
  BUY: mut.buy,
  PRICE: mut.price,
  SELL: mut.sell,
  MARKET: mut.market,
  STEP: mut.step,
  TOP: rank,
  QUERY: query,
  STATE: stateLine,
  STATS: statsLine,
};

const MUTATING = ["HIRE", "FIRE", "RAISE", "BUY", "PRICE", "SELL", "MARKET", "STEP"];

function initCompany(state, history, toks) {
  need(toks, 3);
  const cash = inRange(argInt(toks, 1), 0, 1000000000000);
  const capacity = inRange(argInt(toks, 2), 0, 100000);
  state.reset(cash, capacity);
  history.clear();
  return ["OK INIT " + cash + " " + capacity];
}

function dispatch(state, history, toks) {
  const name = toks[0].toUpperCase();
  if (name === "INIT") {
    return initCompany(state, history, toks);
  }
  if (name === "QUIT") {
    need(toks, 1);
    return null;
  }
  if (name === "UNDO") {
    if (!state.initialized) {
      throw new Err("STATE");
    }
    return undo(state, history, toks);
  }
  const handler = HANDLERS[name];
  if (handler === undefined) {
    throw new Err("UNKNOWN");
  }
  if (!state.initialized) {
    throw new Err("STATE");
  }
  if (MUTATING.indexOf(name) >= 0) {
    history.push(state);
    try {
      return handler(state, toks);
    } catch (err) {
      history.pop();
      throw err;
    }
  }
  return handler(state, toks);
}

function run() {
  const data = fs.readFileSync(0, "utf8");
  const state = new State();
  const history = new History();
  const out = [];
  for (const raw of data.split("\n")) {
    const toks = tokens(raw);
    if (toks.length === 0) {
      continue;
    }
    let result;
    try {
      result = dispatch(state, history, toks);
    } catch (err) {
      if (err instanceof Err) {
        result = ["ERR " + err.code];
      } else {
        result = ["ERR INTERNAL"];
      }
    }
    if (result === null) {
      break;
    }
    for (const line of result) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

run();
