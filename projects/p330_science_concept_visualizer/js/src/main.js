"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const { History, undoCommand } = require("./history");
const mutations = require("./mutations");
const { queryScenes } = require("./query");
const { rankScenes } = require("./ranking");
const { statsScenes } = require("./analytics");

const EXIT_WORDS = ["QUIT", "EOF"];

function dispatch(store, hist, tokens) {
  const verb = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (verb === "ADD") {
    return mutations.addScene(store, hist, args);
  }
  if (verb === "UPD") {
    return mutations.updateScene(store, hist, args);
  }
  if (verb === "DEL") {
    return mutations.deleteScene(store, hist, args);
  }
  if (verb === "UNDO") {
    return undoCommand(store, hist, args);
  }
  if (verb === "LINK") {
    return mutations.linkScenes(store, hist, args);
  }
  if (verb === "QUERY") {
    return queryScenes(store, args);
  }
  if (verb === "RANK") {
    return rankScenes(store, args);
  }
  if (verb === "STATS") {
    return statsScenes(store, args);
  }
  return "ERR BAD_CMD";
}

function run(text) {
  const store = new Store();
  const hist = new History();
  const lines = text.split("\n");
  const out = [];
  for (const raw of lines) {
    const tokens = parser.tokenize(raw.replace(/\r$/, ""));
    if (tokens.length === 0) {
      continue;
    }
    if (EXIT_WORDS.includes(tokens[0].toUpperCase())) {
      break;
    }
    let line;
    try {
      line = dispatch(store, hist, tokens);
    } catch (error) {
      line = "ERR INTERNAL";
    }
    out.push(line);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { dispatch, run, main };
