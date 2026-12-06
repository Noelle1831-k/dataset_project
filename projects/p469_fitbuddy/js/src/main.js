"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { parseIntStrict, tokenize } = require("./parser");
const { Store } = require("./store");

function dispatch(store, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADDEX") {
    return mutations.addExercise(store, tokens);
  }
  if (cmd === "UPDEX") {
    return mutations.updateExercise(store, tokens);
  }
  if (cmd === "DELEX") {
    return mutations.deleteExercise(store, tokens);
  }
  if (cmd === "SETGOAL") {
    return mutations.setGoal(store, tokens);
  }
  if (cmd === "LOG") {
    return mutations.logSession(store, tokens);
  }
  if (cmd === "PLAN") {
    return ranking.buildPlan(store, tokens);
  }
  if (cmd === "RANK") {
    return ranking.rankExercises(store, tokens);
  }
  if (cmd === "LIST") {
    return query.listCommand(store, tokens);
  }
  if (cmd === "STATS") {
    return analytics.statsCommand(store, tokens);
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const k = parseIntStrict(tokens[1]);
    if (k === null) {
      return ["ERR ARG"];
    }
    if (k < 1 || k > 20) {
      return ["ERR RANGE"];
    }
    return ["UNDO " + String(history.undo(store, k))];
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new Store();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const rows = dispatch(store, tokens);
    for (let j = 0; j < rows.length; j += 1) {
      out.push(rows[j]);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const rows = run(data);
  if (rows.length > 0) {
    process.stdout.write(rows.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run };
