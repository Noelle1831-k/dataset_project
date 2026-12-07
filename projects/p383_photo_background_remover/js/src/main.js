"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { Err, tokenize } = require("./parser");
const { Store } = require("./store");

function dispatch(store, history, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "DEF") {
    return mutations.cmd_def(store, history, args);
  }
  if (command === "BG") {
    return mutations.cmd_bg(store, history, args);
  }
  if (command === "SELECT") {
    return mutations.cmd_select(store, history, args);
  }
  if (command === "REPLACE") {
    return mutations.cmd_replace(store, history, args);
  }
  if (command === "CROP") {
    return mutations.cmd_crop(store, history, args);
  }
  if (command === "QUERY") {
    return query.cmd_query(store, history, args);
  }
  if (command === "TOP") {
    return ranking.cmd_top(store, history, args);
  }
  if (command === "STATS") {
    return analytics.cmd_stats(store, history, args);
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      throw new Err("ARGS");
    }
    return ["OK UNDO " + history.undo(store)];
  }
  throw new Err("UNKNOWN");
}

function run(lines) {
  const store = new Store();
  const history = new History();
  const output = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    try {
      const produced = dispatch(store, history, tokens);
      for (let j = 0; j < produced.length; j += 1) {
        output.push(produced[j]);
      }
    } catch (error) {
      if (error instanceof Err) {
        output.push(error.render());
        continue;
      }
      throw error;
    }
  }
  return output;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r\n|\n|\r/);
  const output = run(lines);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
