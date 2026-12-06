"use strict";

const fs = require("fs");

const { tokenize, validId, isIntToken, parseIntStrict } = require("./parser");
const { Store } = require("./store");
const { History, handleUndo } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function parseDays(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  const value = parseIntStrict(tok);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function simulate(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const bid = args[0];
  if (!validId(bid)) {
    return ["ERR BAD_ID"];
  }
  const body = store.get(bid);
  if (body === null) {
    return ["ERR NOT_FOUND"];
  }
  const days = parseDays(args[1]);
  if (days === null) {
    return ["ERR BAD_VALUE"];
  }
  const rem = days % body.orbit;
  const orbits = (days - rem) / body.orbit;
  const phase = Math.floor((rem * 360) / body.orbit);
  return ["OK SIM " + bid + " orbits=" + String(orbits) +
    " rem=" + String(rem) + " phase=" + String(phase)];
}

function pathOf(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const bid = args[0];
  if (!validId(bid)) {
    return ["ERR BAD_ID"];
  }
  if (!store.has(bid)) {
    return ["ERR NOT_FOUND"];
  }
  const chain = store.chain(bid);
  if (chain === null) {
    return ["ERR CYCLE"];
  }
  return ["OK PATH " + bid + " depth=" + String(chain.length - 1) +
    " chain=" + chain.join(">")];
}

function dispatch(store, hist, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "ADD") {
    return mutations.add(store, hist, args);
  }
  if (cmd === "UPDATE") {
    return mutations.update(store, hist, args);
  }
  if (cmd === "DEL") {
    return mutations.del(store, hist, args);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return handleUndo(store, hist);
  }
  if (cmd === "LIST") {
    return query.listBodies(store, args);
  }
  if (cmd === "TOPK") {
    return ranking.topk(store, args);
  }
  if (cmd === "SIM") {
    return simulate(store, args);
  }
  if (cmd === "PATH") {
    return pathOf(store, args);
  }
  if (cmd === "WINDOW") {
    return query.window(store, args);
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return analytics.stats(store);
  }
  return ["ERR UNKNOWN_CMD"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const store = new Store();
  const hist = new History();
  const lines = data.split("\n");
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const reply = dispatch(store, hist, tokens);
    for (const line of reply) {
      console.log(line);
    }
  }
  return 0;
}

process.exit(main());
