"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function statusName(game) {
  if (!game.active) {
    return "IDLE";
  }
  return game.completed ? "COMPLETE" : "ACTIVE";
}

function undoLine(game) {
  if (!history.undo(game)) {
    return "ERR UNDO_EMPTY";
  }
  return `OK UNDO level=${game.level} row=${game.row} col=${game.col} ticks=${game.ticks} moves=${game.moves} status=${statusName(game)}`;
}

function dispatch(game, name, args) {
  if (name === "INIT") {
    return [mutations.startLevel(game, args[0])];
  }
  if (name === "MOVE") {
    return [mutations.movePlayer(game, args[0])];
  }
  if (name === "UNDO") {
    return [undoLine(game)];
  }
  if (name === "STATE") {
    return [query.stateLine(game)];
  }
  if (name === "MAP") {
    return query.mapRegion(game, args);
  }
  if (name === "RANK") {
    return ranking.rankLines(game, args[0]);
  }
  if (name === "STATS") {
    return [analytics.statsLine(game)];
  }
  return [];
}

function run() {
  const game = new store.Game();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.splitLine(line);
    if (tokens.length === 0) {
      continue;
    }
    const parsed = parser.parseCommand(tokens);
    if (parsed.error !== null) {
      console.log("ERR " + parsed.error);
      continue;
    }
    if (parsed.name === "QUIT") {
      break;
    }
    for (const output of dispatch(game, parsed.name, parsed.args)) {
      console.log(output);
    }
  }
  return 0;
}

run();
