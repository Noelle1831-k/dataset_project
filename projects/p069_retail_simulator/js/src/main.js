"use strict";

const fs = require("fs");
const {
  MAX_CASH, MAX_DAYS, MAX_HISTORY, MAX_PRICE, MAX_STOCK,
  splitLine, isWord, parseInteger, asError,
} = require("./parser");
const { emptyStore, createStore, MAX_PRODUCTS } = require("./store");
const {
  addProduct, updateProduct, deleteProduct, advanceDays,
} = require("./mutations");
const { undoLast } = require("./history");
const { runQuery } = require("./query");

function fail(code) {
  console.log(asError(code));
}

function doInit(args) {
  if (args.length !== 3) {
    return { store: null, err: "ERR ARG_COUNT" };
  }
  const cash = parseInteger(args[0], 0, MAX_CASH);
  if (cash.err) {
    return { store: null, err: cash.err };
  }
  const cap = parseInteger(args[1], 1, MAX_PRODUCTS);
  if (cap.err) {
    return { store: null, err: cap.err };
  }
  const fee = parseInteger(args[2], 0, MAX_PRICE);
  if (fee.err) {
    return { store: null, err: fee.err };
  }
  const store = createStore(cash.value, cap.value, fee.value);
  console.log("OK INIT cash=" + cash.value + " capacity=" + cap.value +
    " fee=" + fee.value);
  return { store, err: "" };
}

function handleAdd(tokens, state) {
  if (tokens.length !== 7) {
    fail("ERR ARG_COUNT");
    return;
  }
  const pid = tokens[1];
  const name = tokens[2];
  const category = tokens[3];
  if (!isWord(pid) || !isWord(name) || !isWord(category)) {
    fail("ERR_WORD");
    return;
  }
  const cost = parseInteger(tokens[4], 1, MAX_PRICE);
  const price = parseInteger(tokens[5], 1, MAX_PRICE);
  const stock = parseInteger(tokens[6], 0, MAX_STOCK);
  const err = cost.err || price.err || stock.err;
  if (err) {
    fail(err);
    return;
  }
  const result = addProduct(state, pid, name, category, cost.value,
    price.value, stock.value);
  if (result) {
    fail(result);
  } else {
    console.log("OK ADD id=" + pid + " stock=" + stock.value +
      " cash=" + state.cash);
  }
}

function handleUpdate(tokens, state) {
  if (tokens.length !== 5) {
    fail("ERR ARG_COUNT");
    return;
  }
  if (!isWord(tokens[1])) {
    fail("ERR WORD");
    return;
  }
  const price = parseInteger(tokens[2], 1, MAX_PRICE);
  const stock = parseInteger(tokens[3], 0, MAX_STOCK);
  const promo = parseInteger(tokens[4], 0, 9000);
  const err = price.err || stock.err || promo.err;
  if (err) {
    fail(err);
    return;
  }
  const result = updateProduct(state, tokens[1], price.value,
    stock.value, promo.value);
  if (result) {
    fail(result);
  } else {
    console.log("OK UPDATE id=" + tokens[1] + " price=" + price.value +
      " stock=" + stock.value + " promo=" + promo.value + " cash=" + state.cash);
  }
}

function handleDelete(tokens, state) {
  if (tokens.length !== 2) {
    fail("ERR ARG_COUNT");
    return;
  }
  if (!isWord(tokens[1])) {
    fail("ERR_WORD");
    return;
  }
  const result = deleteProduct(state, tokens[1]);
  if (result) {
    fail(result);
  } else {
    console.log("OK DELETE id=" + tokens[1] + " products=" +
      state.products.length + " cash=" + state.cash);
  }
}

function runCommand(tokens, state) {
  const command = tokens[0];
  if (command === "INIT") {
    const init = doInit(tokens.slice(1));
    if (init.err) {
      fail(init.err);
      return state;
    }
    return init.store;
  }
  if (!state.ready) {
    fail("ERR NO_INIT");
    return state;
  }
  if (command === "ADD") {
    handleAdd(tokens, state);
    return state;
  }
  if (command === "UPDATE") {
    handleUpdate(tokens, state);
    return state;
  }
  if (command === "DELETE") {
    handleDelete(tokens, state);
    return state;
  }
  if (command === "ADVANCE") {
    if (tokens.length !== 2) {
      fail("ERR ARG_COUNT");
      return state;
    }
    const days = parseInteger(tokens[1], 1, MAX_DAYS);
    if (days.err) {
      fail(days.err);
      return state;
    }
    const summary = advanceDays(state, days.value);
    console.log("OK ADVANCE days=" + days.value + " sold=" + summary.sold +
      " revenue=" + summary.revenue + " fees=" + summary.fees +
      " cash=" + state.cash);
    return state;
  }
  if (command === "UNDO") {
    if (tokens.length > 2) {
      fail("ERR ARG_COUNT");
      return state;
    }
    let count = 1;
    if (tokens.length === 2) {
      const parsed = parseInteger(tokens[1], 1, MAX_HISTORY);
      if (parsed.err) {
        fail(parsed.err);
        return state;
      }
      count = parsed.value;
    }
    const result = undoLast(state, count);
    if (result) {
      fail(result);
    } else {
      console.log("OK UNDO reverted=" + count + " cash=" + state.cash +
        " products=" + state.products.length);
    }
    return state;
  }
  if (command === "QUERY") {
    const result = runQuery(state, tokens.slice(1));
    if (result.err) {
      fail(result.err);
    } else {
      for (const line of result.lines) {
        console.log(line);
      }
    }
    return state;
  }
  fail("ERR UNKNOWN");
  return state;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  let state = emptyStore();
  for (const line of lines) {
    const tokens = splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      fail("ERR ARG_COUNT");
      continue;
    }
    state = runCommand(tokens, state);
  }
  return 0;
}

main();
