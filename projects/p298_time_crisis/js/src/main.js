"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");
const mutations = require("./mutations");

const HANDLERS = {
  INIT: mutations.cmdInit,
  SPAWN: mutations.cmdSpawn,
  ENGAGE: mutations.cmdEngage,
  COVER: mutations.cmdCover,
  STEP: mutations.cmdStep,
  DESPAWN: mutations.cmdDespawn,
  UNDO: history.cmdUndo,
  LIST: query.cmdList,
  QUERY: query.cmdQuery,
  RANK: ranking.cmdRank,
  STATS: analytics.cmdStats,
};

function dispatch(state, cmd, args) {
  if (HANDLERS[cmd] === undefined) {
    return "ERR UNKNOWN_CMD";
  }
  if (cmd !== "INIT" && !state.init) {
    return "ERR NO_INIT";
  }
  return HANDLERS[cmd](state, args);
}

function runText(text) {
  const state = store.newState();
  const lines = text.split("\n");
  const out = [];
  for (const raw of lines) {
    const parts = parser.tokenize(raw);
    if (parts.length === 0) {
      continue;
    }
    const cmd = parser.tokenUpper(parts[0]);
    if (cmd === "QUIT") {
      break;
    }
    out.push(dispatch(state, cmd, parts.slice(1)));
  }
  return out;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const out = runText(input);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
