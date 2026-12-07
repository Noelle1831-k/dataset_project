"use strict";

const MAX_FIGHTERS = 128;
const MAX_HP = 100;
const MAX_ARMOR = 50;
const START_HP = 100;

const WEAPONS = {
  PISTOL: { range: 2, damage: 10 },
  RIFLE: { range: 3, damage: 20 },
  SHOTGUN: { range: 1, damage: 35 },
  SNIPER: { range: 6, damage: 40 },
};

function weaponRange(name) {
  const spec = WEAPONS[name];
  return spec === undefined ? 0 : spec.range;
}

function weaponDamage(name) {
  const spec = WEAPONS[name];
  return spec === undefined ? 0 : spec.damage;
}

function manhattan(x1, y1, x2, y2) {
  let dx = x1 - x2;
  let dy = y1 - y2;
  if (dx < 0) {
    dx = -dx;
  }
  if (dy < 0) {
    dy = -dy;
  }
  return dx + dy;
}

class Arena {
  constructor() {
    this.ready = false;
    this.width = 0;
    this.height = 0;
    this.tick = 0;
    this.moves = 0;
    this.attacks = 0;
    this.pickups = 0;
    this.damage = 0;
    this.kills = 0;
    this.fighters = [];
  }

  reset(width, height) {
    this.ready = true;
    this.width = width;
    this.height = height;
    this.tick = 0;
    this.moves = 0;
    this.attacks = 0;
    this.pickups = 0;
    this.damage = 0;
    this.kills = 0;
    this.fighters = [];
  }

  find(fid) {
    for (let i = 0; i < this.fighters.length; i += 1) {
      if (this.fighters[i].id === fid) {
        return this.fighters[i];
      }
    }
    return undefined;
  }

  aliveCount() {
    let count = 0;
    for (const f of this.fighters) {
      if (f.alive) {
        count += 1;
      }
    }
    return count;
  }

  sumHp() {
    let total = 0;
    for (const f of this.fighters) {
      if (f.alive) {
        total += f.hp;
      }
    }
    return total;
  }

  sumArmor() {
    let total = 0;
    for (const f of this.fighters) {
      if (f.alive) {
        total += f.armor;
      }
    }
    return total;
  }

  living() {
    const out = [];
    for (const f of this.fighters) {
      if (f.alive) {
        out.push(f);
      }
    }
    return out;
  }

  add(fid, x, y) {
    const fighter = {
      id: fid,
      x: x,
      y: y,
      hp: START_HP,
      armor: 0,
      weapon: "PISTOL",
      alive: true,
      kills: 0,
    };
    this.fighters.push(fighter);
    return fighter;
  }

  snapshot() {
    const fighters = [];
    for (const f of this.fighters) {
      fighters.push({
        id: f.id, x: f.x, y: f.y, hp: f.hp, armor: f.armor,
        weapon: f.weapon, alive: f.alive, kills: f.kills,
      });
    }
    return {
      width: this.width, height: this.height, tick: this.tick,
      moves: this.moves, attacks: this.attacks, pickups: this.pickups,
      damage: this.damage, kills: this.kills, fighters: fighters,
    };
  }

  restore(snap) {
    this.width = snap.width;
    this.height = snap.height;
    this.tick = snap.tick;
    this.moves = snap.moves;
    this.attacks = snap.attacks;
    this.pickups = snap.pickups;
    this.damage = snap.damage;
    this.kills = snap.kills;
    const fighters = [];
    for (const f of snap.fighters) {
      fighters.push({
        id: f.id, x: f.x, y: f.y, hp: f.hp, armor: f.armor,
        weapon: f.weapon, alive: f.alive, kills: f.kills,
      });
    }
    this.fighters = fighters;
  }
}

module.exports = {
  MAX_FIGHTERS,
  MAX_HP,
  MAX_ARMOR,
  START_HP,
  WEAPONS,
  weaponRange,
  weaponDamage,
  manhattan,
  Arena,
};
