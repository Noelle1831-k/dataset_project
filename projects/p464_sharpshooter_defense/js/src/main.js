"use strict";

// Command router and stdin/stdout execution loop.

const fs = require("fs");
const { parseInteger, tokenize } = require("./parser");
const { newState } = require("./store");
const { History } = require("./history");
const { cmdDeploy, cmdInit, cmdRetire, cmdStep, cmdUpgrade } = require("./mutations");
const { queryLines } = require("./query");
const { statsLines } = require("./analytics");
const { topLines } = require("./ranking");

function withUndo(state, history, handler, args) {
  history.push(state);
  const lines = handler(state, args);
  if (lines.length > 0 && lines[0].startsWith("ERR ")) {
    history.pop();
  }
  return lines;
}

function topCommand(state, raw) {
  const k = parseInteger(raw);
  if (k === null) {
    return ["ERR ARG"];
  }
  if (k < 1 || k > state.units.length) {
    return ["ERR ARG"];
  }
  return topLines(state, k);
}

function dispatch(state, history, parts) {
  const cmd = parts[0];
  const args = parts.slice(1);
  if (cmd === "INIT") {
    history.clear();
    return cmdInit(state, args);
  }
  if (cmd === "DEPLOY") {
    return withUndo(state, history, cmdDeploy, args);
  }
  if (cmd === "UPGRADE") {
    return withUndo(state, history, cmdUpgrade, args);
  }
  if (cmd === "RETIRE") {
    return withUndo(state, history, cmdRetire, args);
  }
  if (cmd === "STEP") {
    return withUndo(state, history, cmdStep, args);
  }
  if (cmd === "QUERY") {
    return queryLines(state, args);
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return statsLines(state);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    if (!state.inited) {
      return ["ERR NO_INIT"];
    }
    const frame = history.rollback(state);
    if (frame === null) {
      return ["ERR NO_HISTORY"];
    }
    return [`ROLLBACK DEPTH=${history.depth()} TICK=${state.tick}`];
  }
  if (cmd === "TOP") {
    if (!state.inited) {
      return ["ERR NO_INIT"];
    }
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return topCommand(state, args[0]);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const state = newState();
  const history = new History();
  const rows = input.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    let line = rows[i];
    if (line.endsWith("\r")) {
      line = line.slice(0, -1);
    }
    const parts = tokenize(line);
    if (parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT") {
      if (parts.length !== 1) {
        console.log("ERR SYNTAX");
        continue;
      }
      if (state.inited) {
        console.log(`BYE TICK=${state.tick}`);
      } else {
        console.log("BYE");
      }
      return;
    }
    const lines = dispatch(state, history, parts);
    for (let j = 0; j < lines.length; j += 1) {
      console.log(lines[j]);
    }
  }
}

run();
