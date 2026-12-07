"use strict";

const fs = require("fs");
const { tokenize } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MUTATORS = {
  SUITE: mutations.op_suite,
  ADD: mutations.op_add,
  UPD: mutations.op_upd,
  DEL: mutations.op_del,
  GEN: mutations.op_gen,
};

function commit(store, history, fn, tok) {
  const trial = store.clone();
  const msg = fn(trial, tok);
  if (msg.startsWith("ERR")) {
    return [msg, store];
  }
  history.push(store, "MUT");
  return [msg, trial];
}

function do_undo(store, history) {
  const restored = history.undo(store);
  if (restored === null) {
    return ["ERR STATE", store];
  }
  return ["OK UNDO " + String(history.depth()), restored];
}

function route(store, history, tok) {
  const cmd = tok[0];
  const rest = tok.slice(1);
  if (Object.prototype.hasOwnProperty.call(MUTATORS, cmd)) {
    return commit(store, history, MUTATORS[cmd], rest);
  }
  if (cmd === "UNDO") {
    if (rest.length > 0) {
      return ["ERR ARG", store];
    }
    return do_undo(store, history);
  }
  if (cmd !== "QUERY") {
    return ["ERR SYNTAX", store];
  }
  if (rest.length < 2) {
    return ["ERR ARG", store];
  }
  const sub = rest[1];
  if (sub === "LIST") {
    return [query.op_list(store, rest), store];
  }
  if (sub === "FIND") {
    return [query.op_find(store, rest), store];
  }
  if (sub === "TOP") {
    return [ranking.op_top(store, rest), store];
  }
  if (sub === "STATS") {
    return [analytics.op_stats(store, rest), store];
  }
  if (sub === "EXPORT") {
    return [analytics.op_export(store, rest), store];
  }
  return ["ERR MODE", store];
}

function main() {
  let store = new Store();
  const history = new History();
  const data = fs.readFileSync(0, "utf8");
  const raws = data.split("\n");
  for (const raw of raws) {
    const line = raw.replace(/\r$/, "");
    if (line.trim() === "") {
      continue;
    }
    const tok = tokenize(line);
    if (tok.length === 0) {
      continue;
    }
    if (tok[0] === "QUIT") {
      break;
    }
    const result = route(store, history, tok);
    store = result[1];
    if (result[0]) {
      console.log(result[0]);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { commit, do_undo, route, main };
