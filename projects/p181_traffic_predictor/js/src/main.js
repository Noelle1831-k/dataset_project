"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(st, hist, word, tokens) {
  if (!parser.knownCommand(word)) {
    return "ERR CMD";
  }
  if (!parser.checkArity(word, tokens)) {
    return "ERR ARG";
  }
  if (word === "ADD") {
    return mutations.cmdAdd(st, hist, tokens);
  }
  if (word === "OBS") {
    return mutations.cmdObs(st, hist, tokens);
  }
  if (word === "DEL") {
    return mutations.cmdDel(st, hist, tokens);
  }
  if (word === "PREDICT") {
    return ranking.cmdPredict(st, tokens);
  }
  if (word === "RANK") {
    return ranking.cmdRank(st, tokens);
  }
  if (word === "QUERY") {
    return query.cmdQuery(st, tokens);
  }
  if (word === "STATS") {
    return analytics.cmdStats(st, tokens);
  }
  return mutations.cmdUndo(st, hist);
}

function run(text) {
  const lines = text.split("\n");
  const st = store.createStore();
  const hist = history.createHistory();
  let index = 0;
  while (index < lines.length) {
    const line = lines[index];
    index += 1;
    if (parser.isBlank(line)) {
      continue;
    }
    const tokens = parser.splitLine(line);
    const word = tokens[0];
    if (word === "QUIT") {
      break;
    }
    console.log(dispatch(st, hist, word, tokens));
  }
  return 0;
}

const payload = fs.readFileSync(0, "utf8");
run(payload);
