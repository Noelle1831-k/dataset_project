"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { handleVideo, handleFrame } = require("./mutations");
const { handleScene, handleQuery } = require("./query");
const { handleTop } = require("./ranking");
const { handleStats } = require("./analytics");
const { handleUndo } = require("./history");

function dispatch(store, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "VIDEO") {
    return handleVideo(store, args);
  }
  if (command === "FRAME") {
    return handleFrame(store, args);
  }
  if (command === "SCENE") {
    return handleScene(store, args);
  }
  if (command === "QUERY") {
    return handleQuery(store, args);
  }
  if (command === "TOP") {
    return handleTop(store, args);
  }
  if (command === "STATS") {
    return handleStats(store, args);
  }
  if (command === "UNDO") {
    return handleUndo(store, args);
  }
  return ["ERR CMD"];
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const store = new Store();
  const output = [];
  const lines = data.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = dispatch(store, tokens);
    for (const row of result) {
      output.push(row);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, main };
