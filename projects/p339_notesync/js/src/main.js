"use strict";

// NoteSync+ stdin -> stdout command loop.

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const ranking = require("./ranking");
const storeMod = require("./store");

function dispatch(st, hist, verb, argv) {
  if (verb === "CREATE") {
    return mutations.handleCreate(st, hist, argv);
  }
  if (verb === "EDIT") {
    return mutations.handleEdit(st, hist, argv);
  }
  if (verb === "TAG") {
    return mutations.handleTag(st, hist, argv);
  }
  if (verb === "DEL") {
    return mutations.handleDel(st, hist, argv);
  }
  if (verb === "SYNC") {
    return mutations.handleSync(st, argv);
  }
  if (verb === "HIST") {
    return history.handleHist(st, argv);
  }
  if (verb === "RESTORE") {
    return history.handleRestore(st, hist, argv);
  }
  if (verb === "UNDO") {
    return history.handleUndo(st, hist, argv);
  }
  if (verb === "RANK") {
    return ranking.handleRank(st, argv);
  }
  if (verb === "STATS") {
    return analytics.handleStats(st, argv);
  }
  return ["ERR CMD"];
}

function run(data) {
  const st = new storeMod.Store();
  const hist = new history.History();
  const lines = data.split("\n");
  for (const raw of lines) {
    let line = raw;
    if (line.endsWith("\r")) {
      line = line.slice(0, line.length - 1);
    }
    const fields = parser.tokenize(line);
    if (fields.length === 0) {
      continue;
    }
    const verb = fields[0].toUpperCase();
    if (verb === "QUIT") {
      break;
    }
    const argv = fields.slice(1);
    for (const out of dispatch(st, hist, verb, argv)) {
      process.stdout.write(out + "\n");
    }
  }
}

function main() {
  let data = "";
  try {
    data = fs.readFileSync(0, "utf8");
  } catch (err) {
    data = "";
  }
  run(data);
}

main();
