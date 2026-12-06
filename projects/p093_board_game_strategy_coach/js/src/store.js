"use strict";

const FIELDS = ["coins", "wood", "stone", "vp"];
const ACTIONS = ["BUILD", "TRADE", "RECRUIT", "EXPAND"];

function scoreOf(player) {
  return player.vp * 100 + player.coins * 2 + player.wood * 5 + player.stone * 6;
}

class Player {
  constructor(pid) {
    this.pid = pid;
    this.coins = 10;
    this.wood = 2;
    this.stone = 2;
    this.vp = 0;
  }

  getField(field) {
    if (field === "score") {
      return scoreOf(this);
    }
    if (!FIELDS.includes(field)) {
      return null;
    }
    return this[field];
  }

  setField(field, value) {
    if (FIELDS.includes(field)) {
      this[field] = value;
    }
  }

  snapshot() {
    return {
      pid: this.pid,
      coins: this.coins,
      wood: this.wood,
      stone: this.stone,
      vp: this.vp,
    };
  }

  restore(snap) {
    this.coins = snap.coins;
    this.wood = snap.wood;
    this.stone = snap.stone;
    this.vp = snap.vp;
  }
}

class Game {
  constructor() {
    this.reset();
  }

  reset() {
    this.ready = false;
    this.players = [];
    this.history = [];
    this.moves = 0;
    this.undos = 0;
    this.sets = 0;
    this.actionCounts = { BUILD: 0, TRADE: 0, RECRUIT: 0, EXPAND: 0 };
  }

  begin(count) {
    this.reset();
    for (let number = 1; number <= count; number += 1) {
      this.players.push(new Player("P" + String(number)));
    }
    this.ready = true;
  }

  find(pid) {
    for (const player of this.players) {
      if (player.pid === pid) {
        return player;
      }
    }
    return null;
  }

  record(entry) {
    this.history.push(entry);
    if (this.history.length > 400) {
      this.history = this.history.slice(-400);
    }
  }

  playerCount() {
    return this.players.length;
  }
}

module.exports = { FIELDS, ACTIONS, scoreOf, Player, Game };
