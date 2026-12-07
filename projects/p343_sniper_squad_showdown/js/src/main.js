"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");

function runLine(state, stack, line) {
  const toks = parser.tokenize(line);
  if (toks.length === 0) {
    return { lines: [], alive: true };
  }
  const cmd = toks[0].toUpperCase();
  if (cmd === "QUIT") {
    return { lines: [], alive: false };
  }
  if (cmd === "INIT") {
    return { lines: mutations.cmdInit(state, toks), alive: true };
  }
  if (cmd === "UNDO") {
    return { lines: history.cmdUndo(state, toks, stack), alive: true };
  }
  let snapshotted = false;
  if (history.isMutating(cmd)) {
    history.push(state, stack);
    snapshotted = true;
  }
  let out = null;
  if (cmd === "RECRUIT") {
    out = mutations.cmdRecruit(state, toks);
  } else if (cmd === "TARGET") {
    out = mutations.cmdTarget(state, toks);
  } else if (cmd === "PLAN") {
    out = mutations.cmdPlan(state, toks);
  } else if (cmd === "STEP") {
    out = mutations.cmdStep(state, toks);
  } else if (cmd === "QUERY") {
    out = query.dispatch(state, toks);
  }
  if (out === null) {
    if (snapshotted) {
      stack.pop();
    }
    return { lines: ["ERR UNKNOWN"], alive: true };
  }
  if (snapshotted && stack.length > 0 && out.length > 0 && out[0].indexOf("ERR ") === 0) {
    stack.pop();
  }
  return { lines: out, alive: true };
}

function main() {
  const state = store.newState();
  const stack = [];
  const data = fs.readFileSync(0, "utf8");
  const rows = data.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const result = runLine(state, stack, rows[i]);
    for (let j = 0; j < result.lines.length; j += 1) {
      console.log(result.lines[j]);
    }
    if (!result.alive) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { runLine, main };
