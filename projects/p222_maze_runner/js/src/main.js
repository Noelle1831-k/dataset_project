"use strict";

const fs = require("fs");

const { splitLine } = require("./parser");
const { Game } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handle(game, history, line) {
  const tokens = splitLine(line);
  if (tokens.length === 0) {
    return null;
  }
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "QUIT") {
    return "QUIT";
  }
  if (verb === "INIT") {
    return mutations.cmdInit(game, history, args);
  }
  if (!game.inited) {
    return "ERR STATE";
  }
  if (verb === "SET") {
    return mutations.cmdSet(game, args);
  }
  if (verb === "MOVE") {
    return mutations.cmdMove(game, history, args);
  }
  if (verb === "NEXT") {
    return mutations.cmdNext(game, history, args);
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    const result = history.undo(game);
    if (result === null) {
      return "ERR STATE";
    }
    return result;
  }
  if (verb === "STATE") {
    return query.cmdState(game, args);
  }
  if (verb === "PATH") {
    return query.cmdPath(game, args);
  }
  if (verb === "NEAREST") {
    return ranking.cmdNearest(game, args);
  }
  if (verb === "STATS") {
    return analytics.cmdStats(game, args);
  }
  return "ERR UNKNOWN";
}

function run(data) {
  const game = new Game();
  const history = new History();
  const lines = data.split("\n");
  for (const raw of lines) {
    const result = handle(game, history, raw);
    if (result === "QUIT") {
      return 0;
    }
    if (result !== null) {
      console.log(result);
    }
  }
  return 0;
}

function main() {
  let data = "";
  try {
    data = fs.readFileSync(0, "utf8");
  } catch (err) {
    data = "";
  }
  return run(data);
}

main();
