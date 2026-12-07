"use strict";

const fs = require("fs");

const { handleStats } = require("./analytics");
const { History, handleUndo } = require("./history");
const { handleFire, handleInit, handleMove, handleSpawn, handleUpgrade } = require("./mutations");
const { err, splitTokens } = require("./parser");
const { handleList, handleState } = require("./query");
const { handleRank } = require("./ranking");
const { Game } = require("./store");

const NEED_INIT = ["SPAWN", "MOVE", "FIRE", "UPGRADE", "UNDO", "LIST", "RANK",
  "STATS", "STATE"];

function dispatch(game, history, tokens) {
  const cmd = tokens[0];
  if (cmd === "INIT") {
    return handleInit(game, history, tokens);
  }
  if (game.initialized === false && NEED_INIT.indexOf(cmd) >= 0) {
    return [err("STATE")];
  }
  if (cmd === "SPAWN") {
    return handleSpawn(game, history, tokens);
  }
  if (cmd === "MOVE") {
    return handleMove(game, history, tokens);
  }
  if (cmd === "FIRE") {
    return handleFire(game, history, tokens);
  }
  if (cmd === "UPGRADE") {
    return handleUpgrade(game, history, tokens);
  }
  if (cmd === "UNDO") {
    return handleUndo(game, history, tokens);
  }
  if (cmd === "LIST") {
    return handleList(game, tokens);
  }
  if (cmd === "RANK") {
    return handleRank(game, tokens);
  }
  if (cmd === "STATS") {
    return handleStats(game, tokens);
  }
  if (cmd === "STATE") {
    return handleState(game, history, tokens);
  }
  return [err("CMD")];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const game = new Game();
  const history = new History();
  const out = [];
  for (const raw of input.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = splitTokens(line);
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      out.push(err("ARGS"));
      continue;
    }
    const produced = dispatch(game, history, tokens);
    for (const text of produced) {
      out.push(text);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
