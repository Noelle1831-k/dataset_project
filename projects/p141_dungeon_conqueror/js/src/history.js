"use strict";

const MAX_HISTORY = 1024;

function capture(game) {
  const entities = game.entities.map((entity) => ({
    id: entity.id,
    kind: entity.kind,
    x: entity.x,
    y: entity.y,
    hp: entity.hp,
    atk: entity.atk,
    gold: entity.gold,
    alive: entity.alive,
  }));
  return {
    width: game.width,
    height: game.height,
    heroHp: game.heroHp,
    heroMax: game.heroMax,
    heroAtk: game.heroAtk,
    posX: game.posX,
    posY: game.posY,
    gold: game.gold,
    turns: game.turns,
    kills: game.kills,
    entities,
  };
}

function pushHistory(game) {
  if (game.history.length >= MAX_HISTORY) {
    game.history.shift();
  }
  game.history.push(capture(game));
}

function restore(game, snapshot) {
  game.width = snapshot.width;
  game.height = snapshot.height;
  game.heroHp = snapshot.heroHp;
  game.heroMax = snapshot.heroMax;
  game.heroAtk = snapshot.heroAtk;
  game.posX = snapshot.posX;
  game.posY = snapshot.posY;
  game.gold = snapshot.gold;
  game.turns = snapshot.turns;
  game.kills = snapshot.kills;
  game.entities = snapshot.entities.map((entity) => ({
    id: entity.id,
    kind: entity.kind,
    x: entity.x,
    y: entity.y,
    hp: entity.hp,
    atk: entity.atk,
    gold: entity.gold,
    alive: entity.alive,
  }));
}

function runUndo(game, tokens) {
  const { parseInteger, inRange } = require("./parser");
  if (!game.inited) {
    return ["ERR NO_INIT"];
  }
  if (tokens.length !== 1 && tokens.length !== 2) {
    return ["ERR BAD_COUNT"];
  }
  let amount = 1;
  if (tokens.length === 2) {
    const parsed = parseInteger(tokens[1]);
    if (parsed === null) {
      return ["ERR BAD_INT"];
    }
    if (!inRange(parsed, 1, 1000)) {
      return ["ERR BAD_COUNT"];
    }
    amount = parsed;
  }
  if (amount > game.history.length) {
    return ["ERR NO_UNDO"];
  }
  for (let i = 0; i < amount; i += 1) {
    restore(game, game.history.pop());
  }
  return ["OK UNDO " + amount + " turn=" + game.turns];
}

module.exports = { MAX_HISTORY, capture, pushHistory, restore, runUndo };
