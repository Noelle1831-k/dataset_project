"use strict";

const fs = require("fs");

const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function emit(line) {
  console.log(line);
}

function dispatch(state, hist, tokens) {
  const verb = parser.parseCommand(tokens);
  if (verb === null) {
    emit("ERR " + parser.ERR_SYNTAX);
    return;
  }
  if (mutations.MUTATORS[verb] !== undefined) {
    const snapshot = store.copyState(state);
    const err = mutations.MUTATORS[verb](state, tokens);
    if (err !== null) {
      emit("ERR " + err);
      return;
    }
    history.push(hist, verb, snapshot);
    if (verb === "DOC") {
      emit("OK DOC " + tokens[1]);
    } else if (verb === "ADD") {
      emit("OK ADD " + tokens[1] + " " + tokens[2]);
    } else if (verb === "EDIT") {
      emit("OK EDIT " + tokens[1] + " " + tokens[2] + " " + tokens[3]);
    } else if (verb === "DEL") {
      emit("OK DEL " + tokens[1] + " " + tokens[2]);
    } else {
      emit("OK LAYOUT " + tokens[1] + " " + tokens[2]);
    }
    return;
  }
  if (verb === "PAGE") {
    if (tokens.length !== 2) {
      emit("ERR " + parser.ERR_SYNTAX);
      return;
    }
    if (!parser.isValidId(tokens[1])) {
      emit("ERR " + parser.ERR_ID);
      return;
    }
    const doc = store.findDoc(state, tokens[1]);
    if (doc === null) {
      emit("ERR " + parser.ERR_NOENT);
      return;
    }
    emit(query.formatPage(doc));
    return;
  }
  if (verb === "RANK") {
    if (tokens.length !== 3) {
      emit("ERR " + parser.ERR_SYNTAX);
      return;
    }
    if (!parser.isValidType(tokens[1])) {
      emit("ERR " + parser.ERR_TYPE);
      return;
    }
    const limit = parser.isPlainInt(tokens[2], 1, 64);
    if (limit === null) {
      emit("ERR " + parser.ERR_ARG);
      return;
    }
    const lines = ranking.formatRank(ranking.rankDocs(state, tokens[1], limit));
    for (let i = 0; i < lines.length; i += 1) {
      emit(lines[i]);
    }
    return;
  }
  if (verb === "STATS") {
    if (tokens.length !== 1) {
      emit("ERR " + parser.ERR_SYNTAX);
      return;
    }
    emit(analytics.formatStats(analytics.summarize(state)));
    return;
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      emit("ERR " + parser.ERR_SYNTAX);
      return;
    }
    const entry = history.undo(hist);
    if (entry === null) {
      emit("ERR " + parser.ERR_STATE);
      return;
    }
    history.replay(state, entry.snapshot);
    emit("UNDO " + entry.label);
  }
}

function run() {
  const state = store.newState();
  const hist = history.createHistory();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.splitLine(lines[i]);
    if (tokens === null) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    dispatch(state, hist, tokens);
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { run, dispatch };
