"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(state, hist, fields) {
  const cmd = fields[0];
  if (cmd === "INIT") {
    if (fields.length !== 1) {
      return ["ERR ARG"];
    }
    state.players = {};
    hist.stack = [];
    return ["OK INIT"];
  }
  if (cmd === "ADD") {
    return mutations.doAdd(state, hist, fields);
  }
  if (cmd === "RECORD") {
    return mutations.doRecord(state, hist, fields);
  }
  if (cmd === "DEL") {
    return mutations.doDel(state, hist, fields);
  }
  if (cmd === "UNDO") {
    if (fields.length !== 1) {
      return ["ERR ARG"];
    }
    const action = hist.undo(state);
    if (action === null) {
      return ["ERR NO_UNDO"];
    }
    return ["OK UNDO " + action];
  }
  if (cmd === "SHOW") {
    return query.doShow(state, fields);
  }
  if (cmd === "LIST") {
    return query.doList(state, fields);
  }
  if (cmd === "RANK") {
    return ranking.doRank(state, fields);
  }
  if (cmd === "STATS") {
    return analytics.doStats(state, fields);
  }
  if (cmd === "QUIT") {
    return null;
  }
  return ["ERR CMD"];
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const raw = text.split("\n");
  const state = store.newStore();
  const hist = new history.History();
  const out = [];
  for (let i = 0; i < raw.length; i += 1) {
    const fields = parser.splitFields(raw[i]);
    if (fields.length === 0) {
      continue;
    }
    const result = dispatch(state, hist, fields);
    if (result === null) {
      out.push("OK QUIT");
      break;
    }
    for (let j = 0; j < result.length; j += 1) {
      out.push(result[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

run();
