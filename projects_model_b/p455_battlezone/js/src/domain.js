"use strict";

const PROFILES = {
  light: { hp: 60, power: 12, speed: 3 },
  medium: { hp: 90, power: 18, speed: 2 },
  heavy: { hp: 140, power: 26, speed: 1 },
};

function createTank(ident, kind, x, y) {
  const profile = PROFILES[kind];
  return {
    ident,
    kind,
    x,
    y,
    hp: profile.hp,
    maxHp: profile.hp,
    power: profile.power,
    speed: profile.speed,
    alive: true,
    kills: 0,
    shots: 0,
    score: 0,
  };
}

function cloneTank(tank) {
  return {
    ident: tank.ident,
    kind: tank.kind,
    x: tank.x,
    y: tank.y,
    hp: tank.hp,
    maxHp: tank.maxHp,
    power: tank.power,
    speed: tank.speed,
    alive: tank.alive,
    kills: tank.kills,
    shots: tank.shots,
    score: tank.score,
  };
}

function renderTank(tank) {
  return "TANK id=" + tank.ident + " kind=" + tank.kind + " x=" + tank.x +
    " y=" + tank.y + " hp=" + tank.hp + " kills=" + tank.kills +
    " shots=" + tank.shots + " score=" + tank.score;
}

function invariantOk(tank, arenaSize) {
  return tank.hp >= 0 && tank.hp <= tank.maxHp && tank.speed > 0 &&
    tank.x >= 0 && tank.x < arenaSize && tank.y >= 0 && tank.y < arenaSize &&
    tank.alive === (tank.hp > 0);
}

module.exports = { PROFILES, createTank, cloneTank, renderTank, invariantOk };
