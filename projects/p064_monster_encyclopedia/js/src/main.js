"use strict";

const fs = require("fs");
const P = require("./parser");
const S = require("./store");
const M = require("./mutations");
const H = require("./history");
const Q = require("./query");
const A = require("./analytics");

function dispatch(state, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  let result;
  if (cmd === "QUIT") {
    if (args.length > 0) {
      return { alive: true, lines: ["ERR ARG"] };
    }
    return { alive: false, lines: [] };
  }
  if (cmd === "ADD") {
    result = M.addMonster(state, args);
  } else if (cmd === "UPDATE") {
    result = M.updateMonster(state, args);
  } else if (cmd === "DEFEAT") {
    result = M.defeatMonster(state, args);
  } else if (cmd === "QUERY") {
    result = Q.detail(state, args);
  } else if (cmd === "SEARCH") {
    result = Q.search(state, args);
  } else if (cmd === "STATS") {
    result = A.stats(state, args);
  } else if (cmd === "UNDO") {
    if (args.length > 0) {
      result = { code: "ERR", payload: "ARG" };
    } else {
      result = H.undo(state);
    }
  } else {
    return { alive: true, lines: ["ERR CMD"] };
  }
  if (result.code !== "OK") {
    return { alive: true, lines: ["ERR " + result.payload] };
  }
  H.record(state, result.entry);
  return { alive: true, lines: result.payload.split("\n") };
}

function run(text) {
  const state = S.newState();
  H.initState(state);
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = P.tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    const outcome = dispatch(state, tokens);
    for (let out = 0; out < outcome.lines.length; out += 1) {
      console.log(outcome.lines[out]);
    }
    if (!outcome.alive) {
      break;
    }
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  run(text);
  return 0;
}

main();
