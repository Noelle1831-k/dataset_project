"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { World } = require("./store");
const { handleUser, handleLog, handleUpd, handleDel } = require("./mutations");
const { handleUndo } = require("./history");
const { handleList } = require("./query");
const { handleRank } = require("./ranking");
const { handleRec, handleStats } = require("./analytics");

const HANDLERS = {
  USER: handleUser,
  LOG: handleLog,
  UPD: handleUpd,
  DEL: handleDel,
  UNDO: handleUndo,
  LIST: handleList,
  STATS: handleStats,
  RANK: handleRank,
  REC: handleRec,
};

function dispatch(world, line) {
  const toks = tokenize(line);
  if (toks.length === 0) {
    return true;
  }
  const command = toks[0];
  if (command === "EOF" || command === "QUIT") {
    return false;
  }
  if (!Object.prototype.hasOwnProperty.call(HANDLERS, command)) {
    console.log("ERR UNKNOWN");
    return true;
  }
  HANDLERS[command](world, toks);
  return true;
}

function run(text) {
  const world = new World();
  const lines = text.split(/\r\n|\r|\n|\x0b|\x0c|\u2028|\u2029/);
  for (const line of lines) {
    if (!dispatch(world, line)) {
      break;
    }
  }
}

function main() {
  run(fs.readFileSync(0, "utf8"));
  return 0;
}

process.exitCode = main();
