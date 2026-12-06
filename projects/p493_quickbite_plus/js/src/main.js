"use strict";

const fs = require("fs");

const mutations = require("./mutations");
const query = require("./query");
const { statsLines } = require("./analytics");
const { History } = require("./history");
const { arity, checkInt, tokenize, validToken } = require("./parser");
const { Store } = require("./store");

function dispatch(store, journal, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD_RESTAURANT") {
    if (!arity(tokens, 6, 6)) {
      return ["ERR ARGS"];
    }
    const out = mutations.addRestaurant(store, tokens);
    if (out.err !== null) {
      return ["ERR " + out.err];
    }
    journal.record("RESTAURANT", tokens[1], out.payload);
    return [out.line];
  }
  if (cmd === "ADD_DISH") {
    if (!arity(tokens, 7, 7)) {
      return ["ERR ARGS"];
    }
    const out = mutations.addDish(store, tokens);
    if (out.err !== null) {
      return ["ERR " + out.err];
    }
    journal.record("DISH", tokens[1], out.payload);
    return [out.line];
  }
  if (cmd === "ADD_USER") {
    if (!arity(tokens, 5, 5)) {
      return ["ERR ARGS"];
    }
    const out = mutations.addUser(store, tokens);
    if (out.err !== null) {
      return ["ERR " + out.err];
    }
    journal.record("USER", tokens[1], out.payload);
    return [out.line];
  }
  if (cmd === "ORDER") {
    if (!arity(tokens, 6, 6)) {
      return ["ERR ARGS"];
    }
    const out = mutations.placeOrder(store, tokens);
    if (out.err !== null) {
      return ["ERR " + out.err];
    }
    journal.record("ORDER", tokens[1], out.payload);
    return [out.line];
  }
  if (cmd === "CANCEL") {
    if (!arity(tokens, 2, 2)) {
      return ["ERR ARGS"];
    }
    const out = mutations.cancelOrder(store, tokens);
    if (out.err !== null) {
      return ["ERR " + out.err];
    }
    journal.record("CANCEL", tokens[1], out.payload);
    return [out.line];
  }
  if (cmd === "MENU") {
    if (!arity(tokens, 2, 4)) {
      return ["ERR ARGS"];
    }
    if (!validToken(tokens[1])) {
      return ["ERR BAD_ID"];
    }
    let maxPrice = 99999;
    let limit = 50;
    if (tokens.length >= 3) {
      const price = checkInt(tokens[2], 0, 99999);
      if (price.err !== null) {
        return ["ERR " + price.err];
      }
      maxPrice = price.value;
    }
    if (tokens.length === 4) {
      const cap = checkInt(tokens[3], 1, 50);
      if (cap.err !== null) {
        return ["ERR " + cap.err];
      }
      limit = cap.value;
    }
    if (store.restaurant(tokens[1]) === null) {
      return ["ERR NO_RESTAURANT"];
    }
    const out = query.menuLines(store, tokens[1], maxPrice, limit);
    return out.rows.concat(["END " + out.count]);
  }
  if (cmd === "RECOMMEND") {
    if (!arity(tokens, 3, 3)) {
      return ["ERR ARGS"];
    }
    if (!validToken(tokens[1])) {
      return ["ERR BAD_ID"];
    }
    const k = checkInt(tokens[2], 1, 20);
    if (k.err !== null) {
      return ["ERR " + k.err];
    }
    const user = store.user(tokens[1]);
    if (user === null) {
      return ["ERR NO_USER"];
    }
    const out = query.recommendLines(store, user, k.value);
    return out.rows.concat(["END " + out.count]);
  }
  if (cmd === "KIT") {
    if (!arity(tokens, 4, 4)) {
      return ["ERR ARGS"];
    }
    if (!validToken(tokens[1])) {
      return ["ERR BAD_ID"];
    }
    const weeks = checkInt(tokens[2], 1, 8);
    if (weeks.err !== null) {
      return ["ERR " + weeks.err];
    }
    const budget = checkInt(tokens[3], 0, 1000000);
    if (budget.err !== null) {
      return ["ERR " + budget.err];
    }
    if (store.user(tokens[1]) === null) {
      return ["ERR NO_USER"];
    }
    const out = query.kitLines(store, weeks.value, budget.value);
    return out.rows.concat([out.tail]);
  }
  if (cmd === "STATS") {
    if (!arity(tokens, 1, 1)) {
      return ["ERR ARGS"];
    }
    return statsLines(store, journal).lines;
  }
  if (cmd === "UNDO") {
    if (!arity(tokens, 1, 1)) {
      return ["ERR ARGS"];
    }
    const out = journal.undo(store);
    if (out.err !== null) {
      return ["ERR " + out.err];
    }
    return [out.line];
  }
  return ["ERR UNKNOWN"];
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const store = new Store();
  const journal = new History();
  const chunks = [];
  for (const line of raw.split("\n")) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const out of dispatch(store, journal, tokens)) {
      chunks.push(out);
    }
  }
  if (chunks.length > 0) {
    process.stdout.write(chunks.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
