"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function cmd_init(state, tokens) {
  const values = parser.parse_args(tokens, 3);
  if (values === null) {
    return ["ERR ARGS"];
  }
  const level = values[0];
  const energy = values[1];
  const stealth = values[2];
  if (!parser.in_range(level, 1, 9)) {
    return ["ERR RANGE"];
  }
  if (!parser.in_range(energy, 1, 9999)) {
    return ["ERR RANGE"];
  }
  if (!parser.in_range(stealth, 0, 100)) {
    return ["ERR RANGE"];
  }
  const fresh = store.new_state();
  fresh.level = level;
  fresh.energy = energy;
  fresh.max_energy = energy;
  fresh.stealth = stealth;
  fresh.enemies = store.generate_enemies(level);
  for (const key of Object.keys(fresh)) {
    state[key] = fresh[key];
  }
  return ["OK INIT enemies=" + state.enemies.length];
}

function cmd_engage(state, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARGS"];
  }
  const enemyId = parser.parse_int(tokens[1]);
  if (enemyId === null) {
    return ["ERR ARGS"];
  }
  history.record(state);
  const message = mutations.engage(state, enemyId, tokens[2]);
  if (message.startsWith("ERR")) {
    state.history.pop();
  }
  return [message];
}

function cmd_move(state, tokens) {
  const values = parser.parse_args(tokens, 1);
  if (values === null) {
    return ["ERR ARGS"];
  }
  history.record(state);
  const message = mutations.move(state, values[0]);
  if (message.startsWith("ERR")) {
    state.history.pop();
  }
  return [message];
}

function dispatch(state, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const verb = tokens[0];
  if (verb === "INIT") {
    return cmd_init(state, tokens);
  }
  if (state.level === 0) {
    return ["ERR STATE"];
  }
  if (verb === "ENGAGE") {
    return cmd_engage(state, tokens);
  }
  if (verb === "MOVE") {
    return cmd_move(state, tokens);
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    const tick = history.undo(state);
    if (tick === null) {
      return ["ERR HISTORY"];
    }
    return ["OK UNDO tick=" + tick];
  }
  if (verb === "QUERY") {
    return query.dispatch(state, tokens, parser.parse_int);
  }
  if (verb === "STATS") {
    return tokens.length === 1 ? [analytics.stats_line(state)] : ["ERR ARGS"];
  }
  if (verb === "STATE") {
    return tokens.length === 1 ? [analytics.state_line(state)] : ["ERR ARGS"];
  }
  return ["ERR CMD"];
}

function run() {
  const state = store.new_state();
  const content = fs.readFileSync(0, "utf8");
  const lines = content.split("\n");
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 1 && tokens[0] === "QUIT") {
      console.log("OK QUIT");
      break;
    }
    for (const output of dispatch(state, line)) {
      console.log(output);
    }
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { dispatch, run };
