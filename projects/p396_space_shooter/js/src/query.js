"use strict";

const { KINDS, err, kindIndex } = require("./parser");
const { aliveCount, aliveEnemies } = require("./store");

function compareIds(a, b) {
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function handleList(game, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  const wanted = tokens[1];
  let kind = -1;
  if (wanted !== "ALL") {
    kind = kindIndex(wanted);
    if (kind < 0) {
      return [err("KIND")];
    }
  }
  const rows = [];
  for (const enemy of aliveEnemies(game)) {
    if (kind >= 0 && enemy.kind !== kind) {
      continue;
    }
    rows.push(enemy);
  }
  rows.sort(compareIds);
  const lines = ["OK LIST " + rows.length];
  for (const enemy of rows) {
    lines.push(enemy.id + " " + KINDS[enemy.kind] + " " + enemy.x + " " +
      enemy.y + " " + enemy.hp + " " + enemy.bounty);
  }
  return lines;
}

function handleState(game, history, tokens) {
  if (tokens.length !== 1) {
    return [err("ARGS")];
  }
  return ["OK STATE level=" + game.level + " hp=" + game.hp + " maxhp=" +
    game.max_hp + " weapon=" + game.weapon + " shield=" + game.shield +
    " engine=" + game.engine + " credits=" + game.credits + " kills=" +
    game.kills + " alive=" + aliveCount(game) + " depth=" + history.depth()];
}

module.exports = { handleList, handleState };
