"use strict";

const fs = require("fs");
const { tokenize, isBlank } = require("./parser");
const { Store } = require("./store");
const { handleAdd, handleUpd, handleDel, handleGoal } = require("./mutations");
const { handleList } = require("./query");
const { handleRank } = require("./ranking");
const { handleStats } = require("./analytics");
const { handleUndo } = require("./history");

function dispatch(store, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return handleAdd(store, tokens);
  }
  if (cmd === "UPD") {
    return handleUpd(store, tokens);
  }
  if (cmd === "DEL") {
    return handleDel(store, tokens);
  }
  if (cmd === "GOAL") {
    return handleGoal(store, tokens);
  }
  if (cmd === "LIST") {
    return handleList(store, tokens);
  }
  if (cmd === "RANK") {
    return handleRank(store, tokens);
  }
  if (cmd === "STATS") {
    return handleStats(store);
  }
  if (cmd === "UNDO") {
    return handleUndo(store);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  const store = new Store();
  const output = [];
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i];
    if (isBlank(line)) {
      continue;
    }
    const trimmed = line.trim();
    if (trimmed === "QUIT") {
      break;
    }
    const produced = dispatch(store, trimmed);
    for (let j = 0; j < produced.length; j += 1) {
      output.push(produced[j]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
