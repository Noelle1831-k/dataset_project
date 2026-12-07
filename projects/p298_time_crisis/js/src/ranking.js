"use strict";

const parseRange = require("./parser").parseRange;
const MAX_ENEMIES = require("./store").MAX_ENEMIES;

function rankKey(a, b) {
  if (a.threat !== b.threat) {
    return b.threat - a.threat;
  }
  if (a.hp !== b.hp) {
    return a.hp - b.hp;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function collectLive(state) {
  const live = [];
  for (const enemy of state.enemies) {
    if (enemy.alive) {
      live.push(enemy);
    }
  }
  return live;
}

function orderLive(state) {
  const live = collectLive(state);
  live.sort(rankKey);
  return live;
}

function cmdRank(state, args) {
  if (args.length !== 1) {
    return "ERR ARG_COUNT";
  }
  const parsed = parseRange(args[0], 1, MAX_ENEMIES);
  if (!parsed.ok) {
    return "ERR ARG_RANGE";
  }
  const ordered = orderLive(state);
  let limit = parsed.value;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  const lines = ["OK RANK count=" + limit];
  let pos = 0;
  while (pos < limit) {
    const enemy = ordered[pos];
    lines.push("R " + (pos + 1) + " " + enemy.id + " " + enemy.etype + " " +
      enemy.threat + " " + enemy.hp);
    pos += 1;
  }
  return lines.join("\n");
}

module.exports = { rankKey, collectLive, orderLive, cmdRank };
