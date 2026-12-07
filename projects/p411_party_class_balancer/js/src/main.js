"use strict";

const fs = require("fs");
const { Store } = require("./store");
const { History } = require("./history");
const { mutate } = require("./mutations");
const { listRecords } = require("./query");
const { bestParty, topRecords } = require("./ranking");
const { statsLine } = require("./analytics");

function dispatch(tokens, store, history) {
  const command = tokens[0];
  if (command === "CLASS" || command === "REMOVE" || command === "UNDO") {
    return mutate(store, history, tokens);
  }
  if (command === "LIST") { return listRecords(store, tokens); }
  if (command === "TOP") { return topRecords(store, tokens); }
  if (command === "PARTY") { return bestParty(store, tokens); }
  if (command === "STATS") {
    if (tokens.length !== 1) { return "ERR SYNTAX"; }
    return statsLine(store);
  }
  return "ERR CMD";
}

function run(text) {
  const store = new Store();
  const history = new History();
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const tokens = line.trim().split(/\s+/).filter((token) => token.length > 0);
    if (tokens.length === 0) { continue; }
    if (tokens[0] === "QUIT") { break; }
    console.log(dispatch(tokens, store, history));
  }
}

run(fs.readFileSync(0, "utf8"));
