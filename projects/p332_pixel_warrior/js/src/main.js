"use strict";

// Entry point: stdin line loop and command dispatch.

const fs = require("fs");

const { stateLines, statsLines } = require("./analytics");
const { UndoLog } = require("./history");
const { spawn, strike, upgrade, wave } = require("./mutations");
const { inRange, parseInteger, tokenize } = require("./parser");
const { listEnemies } = require("./query");
const { topEnemies } = require("./ranking");
const { Game } = require("./store");

const KNOWN = [
  "INIT", "SPAWN", "STRIKE", "UPGRADE", "WAVE", "UNDO",
  "LIST", "TOP", "STATE", "STATS", "QUIT",
];
const MUTATIONS = {
  SPAWN: spawn,
  STRIKE: strike,
  UPGRADE: upgrade,
  WAVE: wave,
};

function runMutation(game, log, verb, args) {
  const handler = MUTATIONS[verb];
  const saved = game.snapshot();
  const result = handler(game, args);
  if (result.error !== null) {
    return ["ERR " + result.error];
  }
  log.push(saved, verb);
  return result.lines;
}

function execute(game, log, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (KNOWN.indexOf(verb) < 0) {
    return ["ERR CMD"];
  }
  if (!game.started && verb !== "INIT") {
    return ["ERR NOT_INIT"];
  }
  if (verb === "INIT") {
    if (args.length !== 2) {
      return ["ERR ARG"];
    }
    const waves = parseInteger(args[0]);
    const hp = parseInteger(args[1]);
    if (waves === null || hp === null) {
      return ["ERR ARG"];
    }
    if (!inRange(waves, 1, 20) || !inRange(hp, 1, 100000)) {
      return ["ERR RANGE"];
    }
    game.reset(waves, hp);
    log.clear();
    const line =
      `OK INIT wave=1 max_waves=${waves} hp=${hp} ` +
      `atk=${game.atk} score=0 coins=${game.coins}`;
    return [line];
  }
  if (Object.prototype.hasOwnProperty.call(MUTATIONS, verb)) {
    return runMutation(game, log, verb, args);
  }
  if (verb === "UNDO") {
    if (args.length !== 0) {
      return ["ERR ARG"];
    }
    const frame = log.pop();
    if (frame === null) {
      return ["ERR EMPTY"];
    }
    game.restore(frame.snapshot);
    const line =
      `OK UNDO cmd=${frame.verb} wave=${game.wave} hp=${game.hp} ` +
      `score=${game.score} coins=${game.coins}`;
    return [line];
  }
  if (verb === "LIST") {
    const result = listEnemies(game, args);
    if (result.error !== null) {
      return ["ERR " + result.error];
    }
    return result.lines;
  }
  if (verb === "TOP") {
    const result = topEnemies(game, args);
    if (result.error !== null) {
      return ["ERR " + result.error];
    }
    return result.lines;
  }
  if (verb === "STATE") {
    if (args.length !== 0) {
      return ["ERR ARG"];
    }
    return stateLines(game, log.depth());
  }
  if (verb === "STATS") {
    if (args.length !== 0) {
      return ["ERR ARG"];
    }
    return statsLines(game, log.depth());
  }
  return ["ERR CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const game = new Game();
  const log = new UndoLog();
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length > 1) {
        console.log("ERR ARG");
        continue;
      }
      console.log("OK QUIT");
      break;
    }
    for (const line of execute(game, log, tokens)) {
      console.log(line);
    }
  }
}

main();
