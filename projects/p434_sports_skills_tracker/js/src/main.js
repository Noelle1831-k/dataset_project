"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const TOP_LIMIT = 100;

function optionalCategory(tokens) {
  if (tokens.length === 1) {
    return { ok: true, category: null };
  }
  if (tokens.length !== 2) {
    return { ok: false, category: null };
  }
  if (!parser.isIdent(tokens[1], parser.MAX_CATEGORY_LEN)) {
    return { ok: false, category: null };
  }
  return { ok: true, category: tokens[1] };
}

function dispatch(store, tokens) {
  const verb = tokens[0];
  if (verb === "ADD") {
    return [mutations.doAdd(store, tokens)];
  }
  if (verb === "LOG") {
    return [mutations.doLog(store, tokens)];
  }
  if (verb === "SET") {
    return [mutations.doSet(store, tokens)];
  }
  if (verb === "DEL") {
    return [mutations.doDel(store, tokens)];
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return [history.undo(store)];
  }
  if (verb === "TOP") {
    if (tokens.length < 2 || tokens.length > 3) {
      return ["ERR ARGS"];
    }
    const k = parser.parseInteger(tokens[1]);
    if (k === null) {
      return ["ERR ARGS"];
    }
    if (k < 1 || k > TOP_LIMIT) {
      return ["ERR RANGE"];
    }
    let category = null;
    if (tokens.length === 3) {
      if (!parser.isIdent(tokens[2], parser.MAX_CATEGORY_LEN)) {
        return ["ERR ARGS"];
      }
      category = tokens[2];
    }
    return ranking.topLines(store, k, category);
  }
  if (verb === "LIST") {
    const picked = optionalCategory(tokens);
    if (!picked.ok) {
      return ["ERR ARGS"];
    }
    return query.listLines(store, picked.category);
  }
  if (verb === "SEARCH") {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    if (!parser.isIdent(tokens[1], parser.MAX_NAME_LEN)) {
      return ["ERR ARGS"];
    }
    return query.searchLines(store, tokens[1]);
  }
  if (verb === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return [analytics.statsLine(store)];
  }
  if (verb === "QUIT") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    return null;
  }
  return ["ERR CMD"];
}

function run() {
  const store = new Store();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(store, tokens);
    if (result === null) {
      break;
    }
    for (let r = 0; r < result.length; r += 1) {
      console.log(result[r]);
    }
  }
}

run();

module.exports = { optionalCategory, dispatch, run };
