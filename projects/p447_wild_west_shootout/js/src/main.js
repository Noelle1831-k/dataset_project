"use strict";

const fs = require("fs");
const { bounded, parseMode, parseRole } = require("./parser");
const { Game } = require("./store");
const { History } = require("./history");
const { add, shoot, train } = require("./mutations");
const { render } = require("./ranking");
const { statsLine } = require("./analytics");

function doInit(game, hist, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const capacity = bounded(args[0], 1, 64);
  const mode = parseMode(args[1]);
  if (capacity === null || mode === null) {
    return "ERR DOMAIN";
  }
  game.reset(capacity, mode);
  hist.clear();
  return "OK INIT " + String(capacity) + " " + mode;
}

function doRank(game, args) {
  if (!game.active) {
    return "ERR NO_INIT";
  }
  if (args.length !== 1 && args.length !== 2) {
    return "ERR ARGS";
  }
  const limit = bounded(args[0], 1, 64);
  if (limit === null) {
    return "ERR DOMAIN";
  }
  let role;
  if (args.length === 2) {
    role = parseRole(args[1]);
    if (role === null) {
      return "ERR DOMAIN";
    }
  }
  return render(game, limit, role);
}

function dispatch(game, hist, parts) {
  const command = parts[0];
  const args = parts.slice(1);
  if (command === "INIT") {
    return doInit(game, hist, args);
  }
  if (command === "ADD") {
    return add(game, hist, args);
  }
  if (command === "TRAIN") {
    return train(game, hist, args);
  }
  if (command === "SHOOT") {
    return shoot(game, hist, args);
  }
  if (command === "UNDO") {
    if (!game.active) {
      return "ERR NO_INIT";
    }
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    const label = hist.undo(game);
    return label === null ? "ERR UNDO_EMPTY" : "OK UNDO " + label;
  }
  if (command === "RANK") {
    return doRank(game, args);
  }
  if (command === "STATS") {
    if (!game.active) {
      return "ERR NO_INIT";
    }
    if (args.length !== 0) {
      return "ERR ARGS";
    }
    return statsLine(game);
  }
  return "ERR UNKNOWN";
}

function main() {
  const game = new Game();
  const hist = new History();
  const source = fs.readFileSync(0, "utf8");
  const lines = source.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    const parts = line.split(/\s+/);
    if (parts[0] === "QUIT") {
      break;
    }
    process.stdout.write(dispatch(game, hist, parts) + "\n");
  }
}

main();
