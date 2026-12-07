"use strict";

const fs = require("fs");
const { K_MIN, K_MAX, parseInteger, tokenize } = require("./parser");
const { Store } = require("./store");
const { History, undoCommand } = require("./history");
const { addHero, deleteHero, updateHero } = require("./mutations");
const { queryCommand } = require("./query");
const { bestFormation, breakdown } = require("./ranking");
const { evalLines, statsLines } = require("./analytics");

function doForm(store, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const parsed = parseInteger(args[0]);
  if (!parsed.ok || parsed.value < K_MIN || parsed.value > K_MAX) {
    return ["ERR K"];
  }
  const found = bestFormation(store, parsed.value);
  if (found === null) {
    return ["ERR NO_SOLUTION"];
  }
  store.formation = found.ids;
  store.formationScore = found.info.score;
  return ["FORMATION " + found.info.score + " " + found.ids.join(" ")];
}

function doEval(store) {
  if (store.formation === null) {
    return ["ERR NO_FORMATION"];
  }
  const chosen = [];
  for (let i = 0; i < store.formation.length; i += 1) {
    const hero = store.find(store.formation[i]);
    if (hero === null) {
      return ["ERR NO_FORMATION"];
    }
    chosen.push(hero);
  }
  return evalLines(breakdown(chosen));
}

function dispatch(store, history, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "INIT") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    store.reset();
    history.reset();
    return ["OK INIT"];
  }
  if (verb === "ADD") {
    return addHero(store, history, args);
  }
  if (verb === "UPD") {
    return updateHero(store, history, args);
  }
  if (verb === "DEL") {
    return deleteHero(store, history, args);
  }
  if (verb === "FORM") {
    return doForm(store, args);
  }
  if (verb === "EVAL") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return doEval(store);
  }
  if (verb === "UNDO") {
    return undoCommand(store, history, args);
  }
  if (verb === "QUERY") {
    return queryCommand(store, args);
  }
  if (verb === "STATS") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return statsLines(store);
  }
  return ["ERR CMD"];
}

function run() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  const out = [];
  for (let i = 0; i < rows.length; i += 1) {
    const tokens = tokenize(rows[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      out.push("BYE");
      break;
    }
    const lines = dispatch(store, history, tokens);
    for (let j = 0; j < lines.length; j += 1) {
      out.push(lines[j]);
    }
  }
  process.stdout.write(out.join("\n") + (out.length > 0 ? "\n" : ""));
}

run();
