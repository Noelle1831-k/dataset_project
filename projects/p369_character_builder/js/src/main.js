"use strict";

const fs = require("fs");
const { splitLine } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MUTATORS = {
  CREATE: mutations.cmdCreate,
  SET: mutations.cmdSet,
  EQUIP: mutations.cmdEquip,
  LEVELUP: mutations.cmdLevelup,
  DEL: mutations.cmdDel,
};

function dispatch(store, hist, tokens) {
  const out = [];
  if (tokens.length === 0) {
    return [out, false];
  }
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "INIT") {
    mutations.cmdInit(store, hist, args, out);
    return [out, false];
  }
  if (cmd === "QUIT") {
    return [out, true];
  }
  if (Object.prototype.hasOwnProperty.call(MUTATORS, cmd)) {
    MUTATORS[cmd](store, hist, args, out);
    return [out, false];
  }
  if (cmd === "GET") {
    query.cmdGet(store, args, out);
  } else if (cmd === "LIST") {
    query.cmdList(store, args, out);
  } else if (cmd === "TOP") {
    ranking.cmdTop(store, args, out);
  } else if (cmd === "STATS") {
    if (args.length !== 0) {
      out.push("ERR ARGS");
    } else {
      analytics.cmdStats(store, out);
    }
  } else if (cmd === "UNDO") {
    if (args.length !== 0) {
      out.push("ERR ARGS");
    } else {
      const op = hist.undo(store);
      if (op === null) {
        out.push("ERR EMPTY");
      } else {
        out.push("OK UNDO " + op);
      }
    }
  } else {
    out.push("ERR UNKNOWN");
  }
  return [out, false];
}

function run(text) {
  const store = new Store();
  const hist = new History();
  const emitted = [];
  const rows = text.split("\n");
  for (const raw of rows) {
    const tokens = splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    const pair = dispatch(store, hist, tokens);
    for (const line of pair[0]) {
      emitted.push(line);
    }
    if (pair[1]) {
      break;
    }
  }
  return emitted;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  for (const line of lines) {
    console.log(line);
  }
  return 0;
}

process.exit(main());
