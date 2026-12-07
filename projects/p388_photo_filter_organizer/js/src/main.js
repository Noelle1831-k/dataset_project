"use strict";

const fs = require("fs");
const {
  MAX_TOKENS, tokenize, parseIntStrict, validToken, validTag, withinRange,
} = require("./parser");
const { newStore, findFilter } = require("./store");
const {
  newHistory, historyCount, historyUndo,
} = require("./history");
const {
  addCommand, updateCommand, deleteCommand, batchCommand,
} = require("./mutations");
const { listFilters, getFilter } = require("./query");
const { rankFilters } = require("./ranking");
const { buildStats } = require("./analytics");

function handle(tokens, store, history) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "QUIT" || command === "EXIT") {
    return null;
  }
  if (command === "ADD") {
    return [addCommand(store, history, args)];
  }
  if (command === "UPDATE") {
    return [updateCommand(store, history, args)];
  }
  if (command === "DELETE") {
    return [deleteCommand(store, history, args)];
  }
  if (command === "GET") {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    const fid = parseIntStrict(args[0]);
    if (fid === null) {
      return ["ERR NUM"];
    }
    if (!withinRange(fid, 1, 1000000000)) {
      return ["ERR RANGE"];
    }
    const row = getFilter(store, fid);
    return [row !== null ? row : "ERR NOT_FOUND"];
  }
  if (command === "LIST") {
    if (args.length !== 4) {
      return ["ERR ARGS"];
    }
    const category = args[0];
    const tag = args[1];
    if (category !== "*" && !validToken(category, 24)) {
      return ["ERR TOKEN"];
    }
    if (tag !== "*" && !validTag(tag)) {
      return ["ERR TOKEN"];
    }
    const low = parseIntStrict(args[2]);
    const high = parseIntStrict(args[3]);
    if (low === null || high === null) {
      return ["ERR NUM"];
    }
    if (!withinRange(low, 0, 100) || !withinRange(high, 0, 100) || low > high) {
      return ["ERR RANGE"];
    }
    return listFilters(store, category, tag, low, high);
  }
  if (command === "RANK") {
    if (args.length !== 2) {
      return ["ERR ARGS"];
    }
    const limit = parseIntStrict(args[0]);
    if (limit === null) {
      return ["ERR NUM"];
    }
    if (!withinRange(limit, 1, 1000000)) {
      return ["ERR RANGE"];
    }
    const category = args[1];
    if (category !== "*" && !validToken(category, 24)) {
      return ["ERR TOKEN"];
    }
    return rankFilters(store, limit, category);
  }
  if (command === "STATS") {
    let category = "*";
    if (args.length > 1) {
      return ["ERR ARGS"];
    }
    if (args.length === 1) {
      category = args[0];
      if (category !== "*" && !validToken(category, 24)) {
        return ["ERR TOKEN"];
      }
    }
    return buildStats(store, category);
  }
  if (command === "BATCH") {
    return [batchCommand(store, history, args)];
  }
  if (command === "HISTORY") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    return ["HISTORY " + historyCount(history)];
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    const remaining = historyUndo(history, store);
    if (remaining === null) {
      return ["ERR NO_UNDO"];
    }
    return ["OK UNDO " + remaining];
  }
  return ["ERR CMD"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const store = newStore();
  const history = newHistory();
  const output = [];
  for (let idx = 0; idx < lines.length; idx += 1) {
    const tokens = tokenize(lines[idx]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens.length > MAX_TOKENS) {
      output.push("ERR ARGS");
      continue;
    }
    const result = handle(tokens, store, history);
    if (result === null) {
      break;
    }
    for (let pos = 0; pos < result.length; pos += 1) {
      output.push(result[pos]);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
