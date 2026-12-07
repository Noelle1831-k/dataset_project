"use strict";

const KIND_SPEED = Object.freeze({ SCOUT: 1, DRONE: 2, TANK: 3 });
const KIND_POINTS = Object.freeze({ SCOUT: 10, DRONE: 20, TANK: 30 });
const KINDS = Object.freeze(["SCOUT", "DRONE", "TANK"]);

function createState(width, shields) {
  return {
    width,
    wave: 1,
    tick: 0,
    score: 0,
    shipX: width >> 1,
    shields,
    initialized: true,
    gameOver: false,
  };
}

function buildAlien(aid, kind, x, hp) {
  if (!KINDS.includes(kind) || hp < 1 || hp > 5 || aid < 1) {
    throw new Error("DOMAIN");
  }
  return {
    aid,
    kind,
    x,
    hp,
    maxHp: hp,
    points: KIND_POINTS[kind] * hp,
    alive: true,
  };
}

function damageAlien(alien, amount) {
  if (amount <= 0) {
    return false;
  }
  alien.hp = Math.max(0, alien.hp - amount);
  if (alien.hp === 0) {
    alien.alive = false;
    return true;
  }
  return false;
}

function stateHeader(state, alive, total) {
  const game = state.gameOver ? "OVER" : "ACTIVE";
  return `STATE width=${state.width} wave=${state.wave} tick=${state.tick} score=${state.score} ship=${state.shipX} shields=${state.shields} alive=${alive} total=${total} game=${game}`;
}

function alienLine(alien) {
  const status = alien.alive ? "ALIVE" : "DEAD";
  return `ALIEN id=${alien.aid} kind=${alien.kind} x=${alien.x} hp=${alien.hp}/${alien.maxHp} status=${status} points=${alien.points}`;
}

module.exports = { KIND_SPEED, KIND_POINTS, KINDS, createState, buildAlien, damageAlien, stateHeader, alienLine };
