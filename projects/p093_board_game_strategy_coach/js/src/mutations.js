"use strict";

const { arity, parseIntStrict, parsePid, upperToken } = require("./parser");
const { ACTIONS, FIELDS } = require("./store");

function cmdInit(game, tokens) {
  if (!arity(tokens, 2)) {
    return ["ERR ARGS"];
  }
  const count = parseIntStrict(tokens[1], 1, 8);
  if (count === null) {
    return ["ERR RANGE"];
  }
  if (game.ready) {
    return ["ERR STATE"];
  }
  game.begin(count);
  return ["OK INIT " + String(count)];
}

function cmdSet(game, tokens) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (!arity(tokens, 4)) {
    return ["ERR ARGS"];
  }
  const pid = parsePid(tokens[1]);
  if (pid === null) {
    return ["ERR ARGS"];
  }
  const field = tokens[2].toLowerCase();
  const value = parseIntStrict(tokens[3], 0, 1000);
  const player = game.find(pid);
  if (player === null) {
    return ["ERR NO_PLAYER"];
  }
  if (!FIELDS.includes(field)) {
    return ["ERR BAD_FIELD"];
  }
  if (value === null) {
    return ["ERR RANGE"];
  }
  game.record({ kind: "set", pid, before: player.snapshot() });
  player.setField(field, value);
  game.sets += 1;
  return ["OK SET " + pid + " " + field + " " + String(value)];
}

function affordable(player, action) {
  if (action === "BUILD") {
    return Math.min(player.wood, player.stone);
  }
  if (action === "TRADE") {
    return Math.floor(player.coins / 2);
  }
  if (action === "RECRUIT") {
    return Math.floor(player.coins / 3);
  }
  if (action === "EXPAND") {
    return Math.min(Math.floor(player.coins / 4), player.wood);
  }
  return 0;
}

function canPay(player, action, amount) {
  if (amount <= 0) {
    return false;
  }
  return affordable(player, action) >= amount;
}

function applyAction(player, action, amount) {
  if (action === "BUILD") {
    player.wood -= amount;
    player.stone -= amount;
    player.vp += amount * 2;
  } else if (action === "TRADE") {
    player.coins -= amount * 2;
    player.wood += amount;
    player.stone += amount;
  } else if (action === "RECRUIT") {
    player.coins -= amount * 3;
    player.vp += amount;
  } else if (action === "EXPAND") {
    player.coins -= amount * 4;
    player.wood -= amount;
    player.vp += amount * 5;
  }
}

function cmdMove(game, tokens) {
  if (!game.ready) {
    return ["ERR NO_INIT"];
  }
  if (!arity(tokens, 4)) {
    return ["ERR ARGS"];
  }
  const pid = parsePid(tokens[1]);
  if (pid === null) {
    return ["ERR ARGS"];
  }
  const action = upperToken(tokens[2]);
  const amount = parseIntStrict(tokens[3], 1, 20);
  const player = game.find(pid);
  if (player === null) {
    return ["ERR NO_PLAYER"];
  }
  if (!ACTIONS.includes(action)) {
    return ["ERR BAD_ACTION"];
  }
  if (amount === null) {
    return ["ERR RANGE"];
  }
  if (!canPay(player, action, amount)) {
    return ["ERR INSUFFICIENT"];
  }
  game.record({ kind: "move", pid, before: player.snapshot() });
  applyAction(player, action, amount);
  game.moves += 1;
  game.actionCounts[action] += 1;
  return [
    "OK MOVE " +
      pid + " " + action + " " + String(amount) + " " +
      String(player.vp) + " " + String(player.coins) + " " +
      String(player.wood) + " " + String(player.stone),
  ];
}

module.exports = { cmdInit, cmdSet, cmdMove, affordable, canPay, applyAction };
