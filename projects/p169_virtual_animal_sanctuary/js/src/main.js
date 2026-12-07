"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(state, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "RESCUE") {
    return mutations.rescue(state, tokens);
  }
  if (command === "CARE") {
    return mutations.care(state, tokens);
  }
  if (command === "MOVE") {
    return mutations.move(state, tokens);
  }
  if (command === "RELEASE") {
    return mutations.release(state, tokens);
  }
  if (command === "UNDO") {
    return history.undo(state);
  }
  if (command === "LIST") {
    return query.list_animals(state, tokens);
  }
  if (command === "TOP") {
    return ranking.top(state, tokens);
  }
  if (command === "STATS") {
    return analytics.stats(state, tokens);
  }
  return "ERR UNKNOWN";
}

function run(lines) {
  let state = store.new_state();
  const output = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT") {
      output.push("BYE " + state.steps);
      break;
    }
    if (command === "INIT") {
      if (tokens.length !== 3) {
        output.push("ERR ARGS");
        continue;
      }
      const capacity = parser.parse_range(tokens[1], 1, 50);
      const food = parser.parse_range(tokens[2], 0, 500);
      if (capacity === null || food === null) {
        output.push("ERR RANGE");
        continue;
      }
      state = store.init_state(capacity, food);
      output.push("OK INIT " + capacity + " " + food);
      continue;
    }
    if (!state.initialized) {
      output.push("ERR NOT_INIT");
      continue;
    }
    output.push(dispatch(state, tokens));
  }
  return output.join("\n");
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const text = run(data.split("\n"));
  if (text.length > 0) {
    console.log(text);
  }
}

main();

module.exports = { dispatch, run };
