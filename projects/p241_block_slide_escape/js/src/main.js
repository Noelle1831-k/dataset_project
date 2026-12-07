"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function failed(state, code) {
  state.stats.failed += 1;
  return ["ERR " + code];
}

function runInit(state, level) {
  store.resetState(state, level);
  return ["INIT level=" + level + " rows=" + state.rows + " cols=" + state.cols +
    " player=0,0 exit=" + state.exit[0] + "," + state.exit[1] +
    " blocks=" + Object.keys(state.blocks).length];
}

function runBlock(state, args) {
  const action = args[0];
  if (action === "ADD") {
    const bid = args[1];
    const r = args[2];
    const c = args[3];
    const w = args[4];
    const h = args[5];
    const error = mutations.addBlock(state, bid, r, c, w, h);
    if (error) {
      return failed(state, error.slice(4));
    }
    return ["BLOCK ADD id=" + bid + " r=" + r + " c=" + c + " w=" + w + " h=" + h];
  }
  if (action === "DEL") {
    const bid = args[1];
    const error = mutations.deleteBlock(state, bid);
    if (error) {
      return failed(state, error.slice(4));
    }
    return ["BLOCK DEL id=" + bid];
  }
  const bid = args[1];
  const direction = args[2];
  const error = mutations.slideBlock(state, bid, args[3], args[4], args[5]);
  if (error) {
    return failed(state, error.slice(4));
  }
  const block = state.blocks[bid];
  return ["BLOCK MOVE id=" + bid + " dir=" + direction + " steps=" + args[5] +
    " r=" + block.r + " c=" + block.c];
}

function runMove(state, args) {
  const error = mutations.movePlayer(state, args[1], args[2]);
  if (error) {
    return failed(state, error.slice(4));
  }
  return ["MOVE dir=" + args[0] + " player=" + state.player[0] + "," + state.player[1] +
    " moves=" + state.moves + " status=" + state.status];
}

function runUndo(state, count) {
  if (!history.undo(state, count)) {
    return failed(state, "UNDO_LIMIT");
  }
  return ["UNDO n=" + count + " status=" + state.status +
    " player=" + state.player[0] + "," + state.player[1] +
    " history=" + state.history.length];
}

function runState(state, args) {
  if (args[0] === "ALL") {
    return [query.summary(state)];
  }
  if (args[0] === "BLOCK") {
    const line = query.blockInfo(state, args[1]);
    return line === null ? failed(state, "NO_BLOCK") : [line];
  }
  return [query.cellInfo(state, args[1], args[2])];
}

function dispatch(state, command, args) {
  if (command === "INIT") {
    return runInit(state, args[0]);
  }
  if (command === "BLOCK") {
    return runBlock(state, args);
  }
  if (command === "MOVE") {
    return runMove(state, args);
  }
  if (command === "UNDO") {
    return runUndo(state, args[0]);
  }
  if (command === "STATE") {
    if (state.status === "IDLE") {
      return failed(state, "STATE");
    }
    return runState(state, args);
  }
  if (command === "STATS") {
    return [analytics.statsLine(state)];
  }
  if (command === "RANK") {
    return ranking.rankRecords(state, args[0]);
  }
  return failed(state, "CMD");
}

function main() {
  const state = store.makeState();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const parts = parser.splitLine(line);
    if (parts.length === 0) {
      continue;
    }
    const routed = parser.route(parts);
    if (routed === null) {
      state.stats.failed += 1;
      console.log("ERR ARG");
      continue;
    }
    if (routed.command === "QUIT") {
      break;
    }
    for (const output of dispatch(state, routed.command, routed.args)) {
      console.log(output);
    }
  }
  return 0;
}

process.exitCode = main();
