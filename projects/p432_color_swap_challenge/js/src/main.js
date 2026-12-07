"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function error(code) {
  console.log("ERR " + code);
}

function cmdInit(game, args) {
  if (!parser.exactly(args, 6)) {
    error("BAD_ARGS");
    return;
  }
  const values = parser.parseMany(args);
  if (values === null) {
    error("BAD_ARGS");
    return;
  }
  const [w, h, colors, seed, moves, target] = values;
  if (!(w >= 3 && w <= 10 && h >= 3 && h <= 10 && colors >= 3 &&
      colors <= 6)) {
    error("BAD_INIT");
    return;
  }
  if (!(seed >= 0 && seed <= 999999 && moves >= 1 && moves <= 100 &&
      target >= 1 && target <= 1000)) {
    error("BAD_INIT");
    return;
  }
  game.reset(w, h, colors, seed, moves, target);
  console.log("OK INIT " + w + " " + h + " " + colors + " " + moves + " " +
    target);
}

function cmdSwap(game, args) {
  if (!parser.exactly(args, 4)) {
    error("BAD_ARGS");
    return;
  }
  const values = parser.parseMany(args);
  if (values === null) {
    error("BAD_ARGS");
    return;
  }
  const result = mutations.attemptSwap(game, values[0], values[1], values[2],
    values[3]);
  if (result.code !== null) {
    error(result.code);
    return;
  }
  const info = result.info;
  console.log("OK SWAP " + info.removed + " " + info.gained + " " + info.chain +
    " " + info.score + " " + info.moves + " " +
    analytics.statusName(info.status));
}

function cmdSet(game, args) {
  if (!parser.exactly(args, 3)) {
    error("BAD_ARGS");
    return;
  }
  const values = parser.parseMany(args);
  if (values === null) {
    error("BAD_ARGS");
    return;
  }
  const code = mutations.paintCell(game, values[0], values[1], values[2]);
  if (code !== null) {
    error(code);
    return;
  }
  console.log("OK SET " + values[0] + " " + values[1] + " " + values[2]);
}

function cmdUndo(game, args) {
  if (!parser.exactly(args, 0)) {
    error("BAD_ARGS");
    return;
  }
  const code = history.undo(game);
  if (code !== null) {
    error(code);
    return;
  }
  console.log("OK UNDO " + game.score + " " + game.movesLeft + " " +
    analytics.statusName(game.status));
}

function cmdState(game, args) {
  if (!parser.exactly(args, 0)) {
    error("BAD_ARGS");
  } else if (!game.active) {
    error("NOT_INITIALIZED");
  } else {
    const lines = analytics.stateLines(game);
    for (let i = 0; i < lines.length; i += 1) {
      console.log(lines[i]);
    }
  }
}

function cmdScan(game, args) {
  if (!parser.exactly(args, 0)) {
    error("BAD_ARGS");
  } else if (!game.active) {
    error("NOT_INITIALIZED");
  } else {
    console.log(analytics.scanLine(query.availableSwaps(game)));
  }
}

function cmdStats(game, args) {
  if (!parser.exactly(args, 0)) {
    error("BAD_ARGS");
  } else if (!game.active) {
    error("NOT_INITIALIZED");
  } else {
    const lines = analytics.statsLines(game);
    for (let i = 0; i < lines.length; i += 1) {
      console.log(lines[i]);
    }
  }
}

function runLine(game, line) {
  const parts = parser.tokenize(line);
  if (parts.length === 0) {
    return true;
  }
  const parsed = parser.parseCommand(parts);
  const command = parsed.command;
  const args = parsed.args;
  if (command === "QUIT" || command === "EOF") {
    return false;
  }
  if (command === "INIT") {
    cmdInit(game, args);
  } else if (command === "SWAP") {
    cmdSwap(game, args);
  } else if (command === "SET") {
    cmdSet(game, args);
  } else if (command === "UNDO") {
    cmdUndo(game, args);
  } else if (command === "STATE") {
    cmdState(game, args);
  } else if (command === "SCAN") {
    cmdScan(game, args);
  } else if (command === "STATS") {
    cmdStats(game, args);
  } else {
    error("UNKNOWN_CMD");
  }
  return true;
}

function main() {
  const game = new store.GameState();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    if (!runLine(game, lines[i])) {
      break;
    }
  }
}

main();
