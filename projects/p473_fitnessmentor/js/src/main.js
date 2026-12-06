"use strict";

const fs = require("fs");
const P = require("./parser");
const S = require("./store");
const H = require("./history");
const M = require("./mutations");
const R = require("./ranking");
const A = require("./analytics");

const ROUTES = {
  ADD: M.cmdAdd,
  DEL: M.cmdDel,
  USER: M.cmdUser,
  AVAIL: M.cmdAvail,
  PLAN: R.cmdPlan,
  LOG: M.cmdLog,
  RANK: R.cmdRank,
  STATS: A.cmdStats,
};

function cmdUndo(store, toks) {
  if (toks.length !== 1) {
    return ["ERR BAD_ARGS"];
  }
  if (!H.hasUndo(store)) {
    return ["ERR NO_UNDO"];
  }
  const kind = H.undoLast(store);
  if (kind === null) {
    return ["ERR NO_UNDO"];
  }
  return ["OK UNDO " + kind];
}

function dispatch(store, toks) {
  const verb = toks[0];
  if (verb === "UNDO") {
    return cmdUndo(store, toks);
  }
  if (Object.prototype.hasOwnProperty.call(ROUTES, verb)) {
    return ROUTES[verb](store, toks);
  }
  return ["ERR UNKNOWN_CMD"];
}

function runStream(text) {
  const store = S.createStore();
  const lines = text.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const toks = P.tokenize(lines[i]);
    if (toks.length === 0) {
      continue;
    }
    if (toks[0] === "QUIT") {
      break;
    }
    const result = dispatch(store, toks);
    for (let j = 0; j < result.length; j += 1) {
      out.push(result[j]);
    }
  }
  return out;
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (err) {
    text = "";
  }
  const out = runStream(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  process.exit(0);
}

main();
