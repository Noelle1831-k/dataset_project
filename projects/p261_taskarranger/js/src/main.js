"use strict";

const fs = require("fs");
const parser = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MUTATORS = {
  ADD: mutations.doAdd,
  UPD: mutations.doUpdate,
  DEL: mutations.doDelete,
  SCHED: mutations.doSchedule,
};

function successLine(store, verb, args) {
  if (verb === "SCHED") {
    return "OK SCHED " + args[0] + " " + store.find(args[0]).start;
  }
  return "OK " + verb + " " + args[0];
}

function dispatch(store, history, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (Object.prototype.hasOwnProperty.call(MUTATORS, verb)) {
    const before = store.snapshot();
    const error = MUTATORS[verb](store, args);
    if (error !== null) {
      return ["ERR " + error];
    }
    history.record(before);
    return [successLine(store, verb, args)];
  }
  if (verb === "LIST") {
    return query.renderList(store, args);
  }
  if (verb === "TOP") {
    return ranking.renderTop(store, args);
  }
  if (verb === "STATS") {
    return args.length > 0 ? ["ERR ARGS"] : analytics.renderStats(store);
  }
  if (verb === "UNDO") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return history.undo(store) ? ["OK UNDO"] : ["ERR EMPTY"];
  }
  return ["ERR CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  const store = new Store();
  const history = new History();
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const linesOut = dispatch(store, history, tokens);
    for (let j = 0; j < linesOut.length; j += 1) {
      out.push(linesOut[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
