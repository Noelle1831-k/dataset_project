"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { Store } = require("./store");

const HELP = "ADD UPDATE DEL UNDO GET LIST TOP STATS EXT CAP QUIT";

function dispatch(store, hist, tokens) {
  const name = tokens[0];
  const args = tokens.slice(1);
  if (name === "ADD") {
    return mutations.cmdAdd(store, hist, args);
  }
  if (name === "UPDATE") {
    return mutations.cmdUpdate(store, hist, args);
  }
  if (name === "DEL") {
    return mutations.cmdDel(store, hist, args);
  }
  if (name === "CAP") {
    return mutations.cmdCap(store, hist, args);
  }
  if (name === "UNDO") {
    return mutations.cmdUndo(store, hist, args);
  }
  if (name === "GET") {
    return query.cmdGet(store, args);
  }
  if (name === "LIST") {
    return query.cmdList(store, args);
  }
  if (name === "TOP") {
    return query.cmdTop(store, args);
  }
  if (name === "STATS") {
    return analytics.cmdStats(store, args);
  }
  if (name === "EXT") {
    return analytics.cmdExt(store, args);
  }
  if (name === "HELP") {
    return ["OK " + HELP];
  }
  return ["ERR BAD_CMD"];
}

function run(text) {
  const store = new Store();
  const hist = new History();
  const lines = text.split("\n");
  const out = [];
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const response = dispatch(store, hist, tokens);
    for (const entry of response) {
      out.push(entry);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
