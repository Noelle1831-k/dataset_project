"use strict";

const parseInteger = require("./parser").parseInteger;
const tokenUpper = require("./parser").tokenUpper;
const validId = require("./parser").validId;
const store = require("./store");

function matchFilters(enemy, mode, etype, low, high) {
  if (mode === "ALIVE" && !enemy.alive) {
    return false;
  }
  if (mode === "DEAD" && enemy.alive) {
    return false;
  }
  if (mode === "TYPE" && enemy.etype !== etype) {
    return false;
  }
  if (mode === "HP") {
    if (enemy.hp < low || enemy.hp > high) {
      return false;
    }
  }
  return true;
}

function formatEnemy(enemy) {
  const label = enemy.alive ? "ALIVE" : "DEAD";
  return "E " + enemy.id + " " + enemy.etype + " " + enemy.hp + "/" +
    enemy.maxHp + " " + enemy.threat + " " + label;
}

function cmdList(state, args) {
  let mode = "ALL";
  let etype = "";
  let low = 0;
  let high = 0;
  if (args.length === 0) {
    mode = "ALL";
  } else if (args.length === 1 && ["ALIVE", "DEAD"].indexOf(tokenUpper(args[0])) >= 0) {
    mode = tokenUpper(args[0]);
  } else if (args.length === 2 && tokenUpper(args[0]) === "TYPE") {
    etype = tokenUpper(args[1]);
    if (store.TYPE_STATS[etype] === undefined) {
      return "ERR ARG_TYPE";
    }
    mode = "TYPE";
  } else if (args.length === 3 && tokenUpper(args[0]) === "HP") {
    const okLow = parseInteger(args[1]);
    if (!okLow.ok) {
      return "ERR ARG_TYPE";
    }
    low = okLow.value;
    const okHigh = parseInteger(args[2]);
    if (!okHigh.ok) {
      return "ERR ARG_TYPE";
    }
    high = okHigh.value;
    if (low < 0 || high > 9999 || low > high) {
      return "ERR ARG_RANGE";
    }
    mode = "HP";
  } else {
    return "ERR ARG_COUNT";
  }
  const rows = state.enemies
    .filter((enemy) => matchFilters(enemy, mode, etype, low, high))
    .map((enemy) => formatEnemy(enemy));
  const lines = ["OK LIST count=" + rows.length];
  for (const row of rows) {
    lines.push(row);
  }
  return lines.join("\n");
}

function cmdQuery(state, args) {
  if (args.length !== 1) {
    return "ERR ARG_COUNT";
  }
  if (!validId(args[0])) {
    return "ERR BAD_ID";
  }
  const enemy = store.findEnemy(state, args[0]);
  if (enemy === null) {
    return "ERR NO_TARGET";
  }
  const label = enemy.alive ? "ALIVE" : "DEAD";
  return "OK QUERY id=" + enemy.id + " type=" + enemy.etype + " hp=" + enemy.hp +
    " max=" + enemy.maxHp + " threat=" + enemy.threat + " state=" + label +
    " spawned=" + enemy.spawned;
}

module.exports = { matchFilters, formatEnemy, cmdList, cmdQuery };
