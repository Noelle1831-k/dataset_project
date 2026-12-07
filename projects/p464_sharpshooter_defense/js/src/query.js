"use strict";

// Read-only inspection commands over the live state.

const { RIFLES } = require("./parser");
const { accBps, rifleTableLines } = require("./analytics");

function rifleName(unit) {
  if (unit.rifleIdx < 0 || unit.rifleIdx >= RIFLES.length) {
    return "NONE";
  }
  return RIFLES[unit.rifleIdx].name;
}

function queryLines(state, args) {
  if (!state.inited) {
    return ["ERR NO_INIT"];
  }
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const target = args[0];
  if (target === "BASE") {
    return [`BASE HP=${state.baseHp} MAX=${state.baseMax} CREDITS=${state.credits} TICK=${state.tick}`];
  }
  if (target === "ARSENAL") {
    return rifleTableLines();
  }
  if (target === "TICK") {
    return [`TICK ${state.tick}`];
  }
  if (target === "ENEMIES") {
    const lines = [`ENEMIES ${state.enemies.length}`];
    for (let i = 0; i < state.enemies.length; i += 1) {
      const enemy = state.enemies[i];
      lines.push(`ENEMY ${enemy.id} HP=${enemy.hp} POS=${enemy.x},${enemy.y}`);
    }
    return lines;
  }
  const unit = state.findUnit(target);
  if (unit === null) {
    return ["ERR NO_UNIT"];
  }
  return [
    `UNIT ${unit.id} RIFLE=${rifleName(unit)} POWER=${unit.power} LEVEL=${unit.level} ` +
      `KILLS=${unit.kills} SHOTS=${unit.shots} HITS=${unit.hits} ACC=${accBps(unit)} POS=${unit.x},${unit.y}`,
  ];
}

module.exports = { queryLines };
