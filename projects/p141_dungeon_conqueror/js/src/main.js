"use strict";

const fs = require("fs");
const { tokenize, parseInteger, inRange } = require("./parser");
const { newGame, resetGame } = require("./store");
const { addEntity, moveHero, attackMonster } = require("./mutations");
const { runUndo } = require("./history");
const { runQuery } = require("./query");
const { runStats } = require("./analytics");

function initialize(game, tokens) {
  if (tokens.length !== 5) {
    return ["ERR BAD_ARGS"];
  }
  const values = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const number = parseInteger(tokens[i]);
    if (number === null) {
      return ["ERR BAD_INT"];
    }
    values.push(number);
  }
  const [width, height, heroHp, heroAtk] = values;
  if (!inRange(width, 1, 50) || !inRange(height, 1, 50)) {
    return ["ERR BAD_VALUE"];
  }
  if (!inRange(heroHp, 1, 10000) || !inRange(heroAtk, 1, 1000)) {
    return ["ERR BAD_VALUE"];
  }
  resetGame(game, width, height, heroHp, heroAtk);
  return ["OK INIT " + width + " " + height + " " + heroHp + " " + heroAtk];
}

function dispatch(game, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0];
  if (command === "INIT") {
    return initialize(game, tokens);
  }
  if (command === "ADD") {
    return addEntity(game, tokens);
  }
  if (command === "MOVE") {
    return moveHero(game, tokens);
  }
  if (command === "ATTACK") {
    return attackMonster(game, tokens);
  }
  if (command === "UNDO") {
    return runUndo(game, tokens);
  }
  if (command === "QUERY") {
    return runQuery(game, tokens);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    return runStats(game);
  }
  return ["ERR UNKNOWN_CMD"];
}

function main() {
  const game = newGame();
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split(/\r?\n/);
  const outputs = [];
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length > 0 && tokens[0] === "QUIT") {
      break;
    }
    for (const outputLine of dispatch(game, line)) {
      outputs.push(outputLine);
    }
  }
  if (outputs.length > 0) {
    process.stdout.write(outputs.join("\n") + "\n");
  }
}

main();
