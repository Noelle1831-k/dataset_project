"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { UndoLog } = require("./history");
const { doLoad, doCue, doShift, doDrift, doDrop } = require("./mutations");
const { doQuery } = require("./query");
const { doTop, bestTrack } = require("./ranking");
const { doStats, totalTimeline } = require("./analytics");

function dispatch(store, log, parts) {
  const command = parts[0];
  const args = parts.slice(1);
  if (command === "LOAD") {
    return [doLoad(store, log, args)];
  }
  if (command === "CUE") {
    return [doCue(store, log, args)];
  }
  if (command === "SHIFT") {
    return [doShift(store, log, args)];
  }
  if (command === "DRIFT") {
    return [doDrift(store, log, args)];
  }
  if (command === "QUERY") {
    return doQuery(store, args);
  }
  if (command === "STATS") {
    return doStats(store, args);
  }
  if (command === "TOP") {
    return doTop(store, args);
  }
  if (command === "DROP") {
    return [doDrop(store, log, args)];
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return [log.undo(store)];
  }
  if (command === "INFO") {
    const best = bestTrack(store);
    if (best === null) {
      return ["INFO 0 0 0"];
    }
    return ["INFO " + store.activeCount() + " " + totalTimeline(store)];
  }
  return ["ERR CMD"];
}

function main() {
  const store = new Store();
  const log = new UndoLog();
  const lines = fs.readFileSync(0, "utf8").split("\n");
  for (const raw of lines) {
    const parts = tokenize(raw);
    if (parts === null || parts.length === 0) {
      continue;
    }
    if (parts[0] === "QUIT" || parts[0] === "EOF") {
      break;
    }
    for (const line of dispatch(store, log, parts)) {
      process.stdout.write(line + "\n");
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, main };
