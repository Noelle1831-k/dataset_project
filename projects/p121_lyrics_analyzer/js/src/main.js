"use strict";

const fs = require("fs");
const { splitFields, validId } = require("./parser");
const { Store } = require("./store");
const { History, doUndo } = require("./history");
const { doLoad, doAppend, doUpdate, doDelete } = require("./mutations");
const { doList } = require("./query");
const { doTop, doRank } = require("./ranking");
const { statsLine } = require("./analytics");

function doStats(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const sid = args[0];
  if (!validId(sid)) {
    return ["ERR ID"];
  }
  const song = store.get(sid);
  if (song === null) {
    return ["ERR NOTFOUND"];
  }
  return [statsLine(song)];
}

function handle(store, history, command, args) {
  if (command === "LOAD") {
    return doLoad(store, history, args);
  }
  if (command === "APPEND") {
    return doAppend(store, history, args);
  }
  if (command === "UPDATE") {
    return doUpdate(store, history, args);
  }
  if (command === "DELETE") {
    return doDelete(store, history, args);
  }
  if (command === "UNDO") {
    return doUndo(store, history, args);
  }
  if (command === "LIST") {
    return doList(store, args);
  }
  if (command === "STATS") {
    return doStats(store, args);
  }
  if (command === "TOP") {
    return doTop(store, args);
  }
  if (command === "RANK") {
    return doRank(store, args);
  }
  return ["ERR CMD"];
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const lines = text.split("\n");
  for (const raw of lines) {
    const fields = splitFields(raw);
    if (fields.length === 0) {
      continue;
    }
    if (fields[0] === "QUIT" || fields[0] === "EOF") {
      break;
    }
    for (const row of handle(store, history, fields[0], fields.slice(1))) {
      console.log(row);
    }
  }
  return 0;
}

run();
