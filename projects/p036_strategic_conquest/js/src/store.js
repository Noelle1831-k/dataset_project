"use strict";

const { defenseBonus } = require("./parser");

const MAX_TERRITORIES = 200;
const MAX_EMPIRES = 64;
const MAX_TROOPS = 999;
const NEUTRAL = -1;

class Territory {
  constructor(tid, terrain, troops, income) {
    this.tid = tid;
    this.terrain = terrain;
    this.owner = NEUTRAL;
    this.troops = troops;
    this.income = income;
    this.defense = defenseBonus(terrain);
    this.neighbors = [];
  }
}

class Empire {
  constructor(name) {
    this.name = name;
    this.gold = 20;
  }
}

class Game {
  constructor() {
    this.ready = false;
    this.count = 0;
    this.tick = 0;
    this.territories = [];
    this.empires = [];
    this.history = [];
  }

  reset(count) {
    this.ready = true;
    this.count = count;
    this.tick = 0;
    this.territories = [];
    this.empires = [];
    for (let i = 0; i < count; i += 1) {
      const code = (i * 13 + 5) % 100;
      let terrain = 0;
      if (code < 40) {
        terrain = 0;
      } else if (code < 65) {
        terrain = 1;
      } else if (code < 82) {
        terrain = 2;
      } else if (code < 94) {
        terrain = 3;
      } else {
        terrain = 4;
      }
      const troops = 4 + ((i * 11 + 7) % 23);
      const income = 2 + ((i * 3 + 1) % 7);
      this.territories.push(new Territory(i + 1, terrain, troops, income));
    }
    if (count >= 2) {
      for (let i = 0; i < count; i += 1) {
        const links = new Set();
        links.add((i + 1) % count);
        links.add((i - 1 + count) % count);
        links.add((i * 3 + 1) % count);
        links.delete(i);
        const list = Array.from(links);
        list.sort((a, b) => a - b);
        this.territories[i].neighbors = list;
      }
    }
  }

  findEmpire(name) {
    for (let idx = 0; idx < this.empires.length; idx += 1) {
      if (this.empires[idx].name === name) {
        return idx;
      }
    }
    return -1;
  }

  createEmpire(name) {
    if (this.empires.length >= MAX_EMPIRES) {
      return -1;
    }
    this.empires.push(new Empire(name));
    return this.empires.length - 1;
  }

  ownedCount(owner) {
    let total = 0;
    for (const terr of this.territories) {
      if (terr.owner === owner) {
        total += 1;
      }
    }
    return total;
  }

  ownedTroops(owner) {
    let total = 0;
    for (const terr of this.territories) {
      if (terr.owner === owner) {
        total += terr.troops;
      }
    }
    return total;
  }

  ownedIncome(owner) {
    let total = 0;
    for (const terr of this.territories) {
      if (terr.owner === owner) {
        total += terr.income;
      }
    }
    return total;
  }
}

function adjacent(game, fromTid, toTid) {
  const source = game.territories[fromTid - 1];
  for (const nid of source.neighbors) {
    if (nid === toTid - 1) {
      return true;
    }
  }
  return false;
}

module.exports = {
  Game,
  Territory,
  Empire,
  MAX_TERRITORIES,
  MAX_EMPIRES,
  MAX_TROOPS,
  NEUTRAL,
  adjacent,
};
