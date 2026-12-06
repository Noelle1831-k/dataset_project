"use strict";

const MAX_ENEMIES = 200;
const AMMO_CAP = 30;
const START_AMMO = 10;
const KIND_BITE = { GRUNT: 3, SWARM: 1, BRUTE: 8, ELITE: 5 };

class Enemy {
  constructor(eid, kind, hp, bounty, dist, speed) {
    this.eid = eid;
    this.kind = kind;
    this.hp = hp;
    this.bounty = bounty;
    this.dist = dist;
    this.speed = speed;
  }

  bite() {
    return KIND_BITE[this.kind];
  }
}

class GameState {
  constructor() {
    this.initialized = false;
    this.reset(1, 1, 1, 1);
  }

  reset(radius, interval, amount, playerHp) {
    this.initialized = true;
    this.tick = 0;
    this.arena = radius;
    this.initRadius = radius;
    this.shrinkInterval = interval;
    this.shrinkAmount = amount;
    this.maxHp = playerHp;
    this.hp = playerHp;
    this.ammo = START_AMMO;
    this.score = 0;
    this.kills = 0;
    this.combo = 0;
    this.bestCombo = 0;
    this.shots = 0;
    this.hits = 0;
    this.alive = true;
    this.enemies = [];
  }

  find(eid) {
    for (const enemy of this.enemies) {
      if (enemy.eid === eid) {
        return enemy;
      }
    }
    return undefined;
  }

  add(enemy) {
    this.enemies.push(enemy);
    return enemy;
  }

  drop(eid) {
    const kept = this.enemies.filter((enemy) => enemy.eid !== eid);
    const removed = kept.length !== this.enemies.length;
    this.enemies = kept;
    return removed;
  }

  count() {
    return this.enemies.length;
  }
}

function cloneState(state) {
  const copy = new GameState();
  copy.initialized = state.initialized;
  copy.tick = state.tick;
  copy.arena = state.arena;
  copy.initRadius = state.initRadius;
  copy.shrinkInterval = state.shrinkInterval;
  copy.shrinkAmount = state.shrinkAmount;
  copy.maxHp = state.maxHp;
  copy.hp = state.hp;
  copy.ammo = state.ammo;
  copy.score = state.score;
  copy.kills = state.kills;
  copy.combo = state.combo;
  copy.bestCombo = state.bestCombo;
  copy.shots = state.shots;
  copy.hits = state.hits;
  copy.alive = state.alive;
  copy.enemies = state.enemies.map(
    (enemy) => new Enemy(enemy.eid, enemy.kind, enemy.hp, enemy.bounty, enemy.dist, enemy.speed)
  );
  return copy;
}

module.exports = {
  MAX_ENEMIES,
  AMMO_CAP,
  START_AMMO,
  KIND_BITE,
  Enemy,
  GameState,
  cloneState,
};
