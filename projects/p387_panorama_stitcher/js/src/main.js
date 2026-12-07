"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const { History } = require("./history");
const { parseBounded, splitTokens } = require("./parser");
const { rankIds } = require("./ranking");
const { CAPACITY, Store } = require("./store");

function dispatch(store, history, command, tokens) {
  if (command === "ADD") {
    const error = mutations.applyAdd(store, history, tokens);
    if (error !== null) {
      return ["ERR " + error];
    }
    const frame = store.find(tokens[1]);
    return ["OK ADD " + frame.fid + " " + frame.x + " " + frame.y + " " +
      frame.w + " " + frame.h + " " + frame.lum];
  }
  if (command === "MOVE") {
    const error = mutations.applyMove(store, history, tokens);
    if (error !== null) {
      return ["ERR " + error];
    }
    const frame = store.find(tokens[1]);
    return ["OK MOVE " + frame.fid + " " + frame.x + " " + frame.y];
  }
  if (command === "EXPOSE") {
    const error = mutations.applyExpose(store, history, tokens);
    if (error !== null) {
      return ["ERR " + error];
    }
    const frame = store.find(tokens[1]);
    return ["OK EXPOSE " + frame.fid + " " + frame.lum];
  }
  if (command === "ALIGN") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const tolerance = parseBounded(tokens[1], 0, 1000000);
    if (tolerance === null) {
      return ["ERR ARG"];
    }
    const result = mutations.alignFrames(store, history, tolerance);
    return ["OK ALIGN " + result.join(" ")];
  }
  if (command === "QUERY") {
    const parsed = query.parseRegion(tokens);
    if (parsed.error !== null) {
      return ["ERR " + parsed.error];
    }
    return [analytics.idsLine("OK QUERY", query.rangeScan(store, parsed.region))];
  }
  if (command === "RANK") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const limit = parseBounded(tokens[1], 1, CAPACITY);
    if (limit === null) {
      return ["ERR ARG"];
    }
    return [analytics.idsLine("OK RANK", rankIds(store, limit))];
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return [analytics.statsLine(analytics.computeStats(store))];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const replayed = history.undo(store);
    if (replayed === null) {
      return ["ERR EMPTY_HISTORY"];
    }
    return ["OK UNDO " + replayed];
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new Store();
  const history = new History();
  const lines = [];
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = splitTokens(line);
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      break;
    }
    for (const output of dispatch(store, history, command, tokens)) {
      lines.push(output);
    }
  }
  return lines;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
