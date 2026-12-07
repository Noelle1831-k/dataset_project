"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const analytics = require("./analytics");

function handleInit(state, args) {
  if (args.length !== 4) {
    return "ERR BAD_CMD";
  }
  const maxhp = parser.inRange(args[0], 1, 9999);
  const atk = parser.inRange(args[1], 1, 999);
  const defense = parser.inRange(args[2], 0, 999);
  const potions = parser.inRange(args[3], 0, 99);
  if (maxhp === null || atk === null || defense === null || potions === null) {
    return "ERR BAD_ARG";
  }
  state.hero = store.newHero(maxhp, atk, defense, potions);
  state.rooms = {};
  state.history = [];
  let line = "OK INIT hp=" + maxhp + " atk=" + atk;
  line += " def=" + defense + " potions=" + potions;
  return line;
}

function handleUndo(state, args) {
  if (state.hero === null) {
    return "ERR NO_INIT";
  }
  if (args.length > 1) {
    return "ERR BAD_CMD";
  }
  let steps = 1;
  if (args.length === 1) {
    steps = parser.inRange(args[0], 1, 1000);
    if (steps === null) {
      return "ERR BAD_ARG";
    }
  }
  const actual = history.undo(state, steps);
  if (actual === 0) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO " + actual + " undoable=" + history.depth(state);
}

function dispatch(state, command, args) {
  if (command === "INIT") {
    return handleInit(state, args);
  }
  if (command === "ROOM") {
    return mutations.runRoom(state, args);
  }
  if (command === "MOVE") {
    if (state.hero === null) {
      return "ERR NO_INIT";
    }
    return mutations.move(state, args);
  }
  if (command === "FIGHT") {
    if (state.hero === null) {
      return "ERR NO_INIT";
    }
    return mutations.fight(state, args);
  }
  if (command === "UNDO") {
    return handleUndo(state, args);
  }
  if (command === "QUERY") {
    return query.runQuery(state, args);
  }
  if (command === "STATS") {
    if (state.hero === null) {
      return "ERR NO_INIT";
    }
    if (args.length !== 0) {
      return "ERR BAD_CMD";
    }
    return analytics.statsLine(state);
  }
  return "ERR BAD_CMD";
}

function run(text) {
  const state = store.newState();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line === "") {
      continue;
    }
    const words = parser.tokens(line);
    if (words.length === 0) {
      continue;
    }
    const command = words[0].toUpperCase();
    if (command === "QUIT") {
      break;
    }
    out.push(dispatch(state, command, words.slice(1)));
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  main();
}

module.exports = { run, dispatch, handleInit, handleUndo };
