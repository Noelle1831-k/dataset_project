"use strict";

const TERRAINS = ["PLAIN", "FOREST", "HILL", "SWAMP", "MOUNTAIN"];
const MODIFIERS = {
  PLAIN: [10000, 10000, 10000, 10000, 10000],
  FOREST: [8000, 6000, 15000, 12000, 9000],
  HILL: [7000, 13000, 8000, 14000, 10000],
  SWAMP: [6000, 5000, 7000, 9000, 7000],
  MOUNTAIN: [5000, 16000, 6000, 16000, 8000],
};
const FIELDS = ["gold", "food", "wood", "army", "farms", "mines", "mills", "barracks", "prestige"];
const BUILD_COSTS = { FARM: [10, 20], MINE: [15, 30], MILL: [20, 10], BARRACKS: [30, 40] };
const UNIT_COSTS = { INF: [3, 2, 1, 1], ARCH: [4, 2, 3, 2], CAV: [6, 4, 2, 3] };

class Kingdom {
  constructor(kid, name, terrain, gold, food, wood, army) {
    this.id = kid;
    this.name = name;
    this.terrain = terrain;
    this.gold = gold;
    this.food = food;
    this.wood = wood;
    this.army = army;
    this.farms = 0;
    this.mines = 0;
    this.mills = 0;
    this.barracks = 0;
    this.prestige = 0;
    this.alive = true;
  }

  mods() {
    return MODIFIERS[this.terrain];
  }

  score() {
    let base = Math.floor(this.gold / 10) + Math.floor(this.food / 10) + Math.floor(this.wood / 10);
    base += this.army + this.prestige;
    base += (this.farms + this.mines + this.mills + this.barracks) * 5;
    return base;
  }

  defense() {
    const mod = this.mods()[3];
    return Math.floor((this.army * mod) / 10000) + this.barracks * 8 + this.mills * 2;
  }

  row() {
    const values = [this.name, this.terrain];
    for (const key of FIELDS) {
      values.push(this[key]);
    }
    values.push(this.alive ? 1 : 0);
    return values;
  }

  load(row) {
    this.name = row[0];
    this.terrain = row[1];
    FIELDS.forEach((key, index) => {
      this[key] = row[index + 2];
    });
    this.alive = row[FIELDS.length + 2] === 1;
  }
}

class Store {
  constructor() {
    this.kingdoms = new Map();
    this.tick = 0;
    this.battles = 0;
    this.conquests = 0;
  }

  add(kingdom) {
    this.kingdoms.set(kingdom.id, kingdom);
  }

  get(kid) {
    return this.kingdoms.get(kid);
  }

  allIds() {
    return Array.from(this.kingdoms.keys()).sort();
  }

  aliveIds() {
    return this.allIds().filter((kid) => this.kingdoms.get(kid).alive);
  }

  snapshot() {
    const rows = this.allIds().map((kid) => [kid, this.kingdoms.get(kid).row()]);
    return { rows, tick: this.tick, battles: this.battles, conquests: this.conquests };
  }

  restore(snap) {
    this.kingdoms = new Map();
    for (const entry of snap.rows) {
      const kingdom = new Kingdom(entry[0], "", "PLAIN", 0, 0, 0, 0);
      kingdom.load(entry[1]);
      this.kingdoms.set(entry[0], kingdom);
    }
    this.tick = snap.tick;
    this.battles = snap.battles;
    this.conquests = snap.conquests;
  }
}

module.exports = {
  TERRAINS, MODIFIERS, FIELDS, BUILD_COSTS, UNIT_COSTS, Kingdom, Store,
};
