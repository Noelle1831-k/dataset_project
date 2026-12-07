// TimeWise command router and stdin to stdout execution loop.
"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(db, hist, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "QUIT") {
    return null;
  }
  if (command === "ADD") {
    return [mutations.add_task(db, hist, args)];
  }
  if (command === "UPDATE") {
    return [mutations.update_task(db, hist, args)];
  }
  if (command === "DEL") {
    return [mutations.delete_task(db, hist, args)];
  }
  if (command === "DONE") {
    return [mutations.complete_task(db, hist, args)];
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARG"];
    }
    return [history.undo(db, hist)];
  }
  if (command === "PLAN") {
    return ranking.handle_plan(db, args);
  }
  if (command === "RANK") {
    return ranking.handle_rank(db, args);
  }
  if (command === "QUERY") {
    return query.handle_query(db, args);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return ["ERR ARG"];
    }
    return analytics.handle_stats(db);
  }
  return ["ERR CMD"];
}

function run(text) {
  const db = store.new_store();
  const hist = history.new_history();
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const response = dispatch(db, hist, tokens);
    if (response === null) {
      break;
    }
    for (const line of response) {
      console.log(line);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const status = run(input);
  process.exit(status);
}

main();

module.exports = {
  dispatch: dispatch,
  run: run,
};
