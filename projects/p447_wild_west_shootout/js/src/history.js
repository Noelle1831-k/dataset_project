"use strict";

const { Fighter, Game } = require("./store");

const LIMIT = 20;

function cloneGame(game) {
  const copy = new Game();
  copy.active = game.active;
  copy.capacity = game.capacity;
  copy.mode = game.mode;
  copy.shots = game.shots;
  copy.hits = game.hits;
  copy.misses = game.misses;
  copy.kills = game.kills;
  copy.civilianHits = game.civilianHits;
  copy.fighters = [];
  for (const fighter of game.fighters) {
    const saved = new Fighter(fighter.id, fighter.role, fighter.hp, fighter.ammo, fighter.power);
    saved.score = fighter.score;
    copy.fighters.push(saved);
  }
  return copy;
}

class History {
  constructor() {
    this.snapshots = [];
  }

  clear() {
    this.snapshots = [];
  }

  push(game, label) {
    if (this.snapshots.length >= LIMIT) {
      this.snapshots.shift();
    }
    this.snapshots.push({ label, game: cloneGame(game) });
  }

  undo(game) {
    if (this.snapshots.length === 0) {
      return null;
    }
    const snapshot = this.snapshots.pop();
    Object.assign(game, snapshot.game);
    return snapshot.label;
  }

  depth() {
    return this.snapshots.length;
  }
}

module.exports = { History, cloneGame, LIMIT };
