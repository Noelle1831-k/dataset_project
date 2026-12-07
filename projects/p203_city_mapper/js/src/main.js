"use strict";

const fs = require("fs");
const { stats } = require("./analytics");
const { History } = require("./history");
const { applyAdd, applyDelete, applyUpdate } = require("./mutations");
const { parseMode, parseStop, parseUint, tokenize } = require("./parser");
const { bestRoute, listLegs } = require("./query");
const { rank } = require("./ranking");
const { Store } = require("./store");

function routeLines(store, src, dst) {
  const found = bestRoute(store, src, dst);
  if (found === null) {
    return ["ERR NO_ROUTE"];
  }
  const ids = found[2].join(" ");
  return ["ROUTE " + found[2].length + " " + found[0] + " " + found[1] + " " + ids];
}

function dispatch(cmd, args, store, history) {
  if (cmd === "ADD") {
    if (args.length !== 5) {
      return ["ERR BAD_ARGS"];
    }
    const mode = parseMode(args[0]);
    if (mode === null) {
      return ["ERR BAD_MODE"];
    }
    const src = parseStop(args[1]);
    const dst = parseStop(args[2]);
    const dist = parseUint(args[3]);
    const dur = parseUint(args[4]);
    if (src === null || dst === null || dist === null || dur === null) {
      return ["ERR BAD_ARGS"];
    }
    if (dist <= 0 || dur <= 0) {
      return ["ERR BAD_ARGS"];
    }
    return applyAdd(store, history, mode, src, dst, dist, dur);
  }
  if (cmd === "UPD") {
    if (args.length !== 3) {
      return ["ERR BAD_ARGS"];
    }
    const legId = parseUint(args[0]);
    const dist = parseUint(args[1]);
    const dur = parseUint(args[2]);
    if (legId === null || dist === null || dur === null) {
      return ["ERR BAD_ARGS"];
    }
    if (legId === 0) {
      return ["ERR BAD_ID"];
    }
    if (dist <= 0 || dur <= 0) {
      return ["ERR BAD_ARGS"];
    }
    return applyUpdate(store, history, legId, dist, dur);
  }
  if (cmd === "DEL") {
    if (args.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    const legId = parseUint(args[0]);
    if (legId === null) {
      return ["ERR BAD_ARGS"];
    }
    if (legId === 0) {
      return ["ERR BAD_ID"];
    }
    return applyDelete(store, history, legId);
  }
  if (cmd === "LIST") {
    if (args.length !== 2) {
      return ["ERR BAD_ARGS"];
    }
    const mode = parseMode(args[0]);
    if (mode === null) {
      return ["ERR BAD_MODE"];
    }
    const limit = parseUint(args[1]);
    if (limit === null) {
      return ["ERR BAD_ARGS"];
    }
    const rows = listLegs(store, mode, limit);
    rows.push("END " + rows.length);
    return rows;
  }
  if (cmd === "ROUTE") {
    if (args.length !== 2) {
      return ["ERR BAD_ARGS"];
    }
    const src = parseStop(args[0]);
    const dst = parseStop(args[1]);
    if (src === null || dst === null) {
      return ["ERR BAD_ARGS"];
    }
    if (src === dst) {
      return ["ERR SAME_STOP"];
    }
    return routeLines(store, src, dst);
  }
  if (cmd === "RANK") {
    if (args.length !== 2) {
      return ["ERR BAD_ARGS"];
    }
    const mode = parseMode(args[0]);
    if (mode === null) {
      return ["ERR BAD_MODE"];
    }
    const limit = parseUint(args[1]);
    if (limit === null || limit === 0) {
      return ["ERR BAD_ARGS"];
    }
    return rank(store, mode, limit);
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return ["ERR BAD_ARGS"];
    }
    return stats(store);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR BAD_ARGS"];
    }
    const undone = history.undo(store);
    if (undone === null) {
      return ["ERR EMPTY_HISTORY"];
    }
    return ["OK " + undone];
  }
  return ["ERR UNKNOWN_CMD"];
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const row of dispatch(tokens[0], tokens.slice(1), store, history)) {
      console.log(row);
    }
  }
  return 0;
}

process.exitCode = main();
