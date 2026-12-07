"use strict";

const fs = require("fs");
const {
  MAX_MONEY, MAX_PRICE, MAX_UNITS, ParseError,
  tokenize, parseInteger, parseWord, expectArgs, parseCommand
} = require("./parser");
const { opAdd, opBuy, opInit, opMarket, opPrice, opStep } = require("./mutations");
const { OpError } = require("./mutations");
const { History, rollback } = require("./history");
const { byCategory, sortedProducts } = require("./query");
const { rankProducts } = require("./ranking");
const { statsLines } = require("./analytics");

const HISTORY_LIMIT = 200;
const MAX_NAME = 24;

class Engine {
  constructor() {
    this.store = null;
    this.history = new History(HISTORY_LIMIT);
  }

  requireStore() {
    if (this.store === null) {
      throw new ParseError("ERR NO_INIT");
    }
    return this.store;
  }

  mutate(action) {
    const snapshot = this.store.snapshot();
    this.history.push(snapshot);
    try {
      return action();
    } catch (err) {
      if (err instanceof OpError) {
        this.history.pop();
      }
      throw err;
    }
  }

  dispatch(verb, args) {
    if (verb === "QUIT") {
      expectArgs(args, 0);
      return { lines: ["BYE"], stop: true };
    }
    if (verb === "INIT") {
      expectArgs(args, 2);
      const cash = parseInteger(args[0], 0, MAX_MONEY, "ERR RANGE");
      const capacity = parseInteger(args[1], 1, MAX_UNITS, "ERR RANGE");
      const opened = opInit(cash, capacity);
      this.store = opened.store;
      this.history.clear();
      return { lines: opened.lines, stop: false };
    }

    const store = this.requireStore();
    let lines;

    if (verb === "ADD") {
      expectArgs(args, 6);
      const sku = parseInteger(args[0], 1, MAX_UNITS, "ERR RANGE");
      const name = parseWord(args[1], MAX_NAME);
      const price = parseInteger(args[2], 1, MAX_PRICE, "ERR RANGE");
      const cost = parseInteger(args[3], 1, MAX_PRICE, "ERR RANGE");
      const stock = parseInteger(args[4], 0, MAX_UNITS, "ERR RANGE");
      const category = parseWord(args[5], 16).toLowerCase();
      lines = this.mutate(function () {
        return opAdd(store, sku, name, price, cost, stock, category);
      });
    } else if (verb === "PRICE") {
      expectArgs(args, 2);
      const sku = parseInteger(args[0], 1, MAX_UNITS, "ERR RANGE");
      const price = parseInteger(args[1], 1, MAX_PRICE, "ERR RANGE");
      lines = this.mutate(function () {
        return opPrice(store, sku, price);
      });
    } else if (verb === "BUY") {
      expectArgs(args, 2);
      const sku = parseInteger(args[0], 1, MAX_UNITS, "ERR RANGE");
      const qty = parseInteger(args[1], 1, MAX_UNITS, "ERR RANGE");
      lines = this.mutate(function () {
        return opBuy(store, sku, qty);
      });
    } else if (verb === "MARKET") {
      expectArgs(args, 1);
      const budget = parseInteger(args[0], 1, MAX_MONEY, "ERR RANGE");
      lines = this.mutate(function () {
        return opMarket(store, budget);
      });
    } else if (verb === "STEP") {
      expectArgs(args, 0);
      lines = this.mutate(function () {
        return opStep(store);
      });
    } else if (verb === "UNDO") {
      expectArgs(args, 0);
      if (!rollback(this.history, store)) {
        throw new OpError("ERR NO_HISTORY");
      }
      lines = ["OK UNDO " + store.turn];
    } else if (verb === "RANK") {
      if (args.length !== 1 && args.length !== 2) {
        throw new ParseError("ERR ARGS");
      }
      const limit = parseInteger(args[0], 0, MAX_UNITS, "ERR RANGE");
      let products = sortedProducts(store);
      if (args.length === 2) {
        products = byCategory(store, parseWord(args[1], 16).toLowerCase());
      }
      lines = rankProducts(products, limit);
    } else if (verb === "STATS") {
      expectArgs(args, 0);
      lines = statsLines(store, sortedProducts(store));
    } else {
      throw new ParseError("ERR UNKNOWN");
    }
    return { lines, stop: false };
  }
}

function readStdin() {
  try {
    return fs.readFileSync(0, "utf8");
  } catch (err) {
    return "";
  }
}

function main() {
  const engine = new Engine();
  const rawLines = readStdin().split("\n");
  let stop = false;
  for (let i = 0; i < rawLines.length; i += 1) {
    if (stop) {
      break;
    }
    const words = tokenize(rawLines[i]);
    if (words.length === 0) {
      continue;
    }
    try {
      const request = parseCommand(words);
      const result = engine.dispatch(request.verb, request.args);
      if (result.lines.length > 0) {
        process.stdout.write(result.lines.join("\n") + "\n");
      }
      stop = result.stop;
    } catch (err) {
      if (err instanceof ParseError || err instanceof OpError) {
        process.stdout.write(err.code + "\n");
      } else {
        throw err;
      }
    }
  }
  return 0;
}

process.exitCode = main();
