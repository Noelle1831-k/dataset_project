"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const EXIT_WORDS = ["QUIT", "EOF"];

function normalize(result) {
  if (Array.isArray(result)) {
    return result;
  }
  return [result];
}

function dispatch(vault, line) {
  const tokens = parser.splitTokens(line);
  if (tokens === null) {
    return ["ERR ARG"];
  }
  if (tokens.length === 0) {
    return [];
  }
  const head = tokens[0].toUpperCase();
  if (head === "BOOK") {
    return normalize(mutations.opBook(vault, tokens));
  }
  if (head === "ADD") {
    return normalize(mutations.opAdd(vault, tokens));
  }
  if (head === "EDIT") {
    return normalize(mutations.opEdit(vault, tokens));
  }
  if (head === "DEL") {
    return normalize(mutations.opDel(vault, tokens));
  }
  if (head === "FIND") {
    return query.opFind(vault, tokens);
  }
  if (head === "RANK") {
    return ranking.opRank(vault, tokens);
  }
  if (head === "STATS") {
    return analytics.opStats(vault, tokens);
  }
  if (head === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return [history.undoLast(vault)];
  }
  return ["ERR CMD"];
}

function run(text) {
  const vault = new store.Vault();
  const out = [];
  const lines = text.split("\n");
  for (const raw of lines) {
    const stripped = raw.trim();
    if (stripped.length === 0) {
      continue;
    }
    const probe = parser.splitTokens(stripped);
    if (probe !== null && probe.length > 0 && EXIT_WORDS.indexOf(probe[0].toUpperCase()) >= 0) {
      break;
    }
    for (const line of dispatch(vault, stripped)) {
      out.push(line);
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

process.exit(main());
