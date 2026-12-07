"use strict";

const KIND_WEIGHT = [0, 20, 100];
const MAX_ENEMIES = 256;
const SHIP_FIELDS = ["level", "hp", "max_hp", "weapon", "shield", "engine",
  "credits", "kills", "shots"];

class Game {
  constructor() {
    this.initialized = false;
    this.level = 0;
    this.hp = 0;
    this.max_hp = 0;
    this.weapon = 0;
    this.shield = 0;
    this.engine = 0;
    this.credits = 0;
    this.kills = 0;
    this.shots = 0;
    this.enemies = [];
  }
}

function baseHp(kind, level) {
  if (kind === 0) {
    return 10 + level * 2;
  }
  if (kind === 1) {
    return 30 + level * 3;
  }
  return 200 + level * 20;
}

function baseBounty(kind, level) {
  if (kind === 0) {
    return 5 + level;
  }
  if (kind === 1) {
    return 12 + level * 2;
  }
  return 80 + level * 5;
}

function setupLevel(game, level) {
  game.initialized = true;
  game.level = level;
  game.max_hp = 100 + 50 * level;
  game.hp = game.max_hp;
  game.weapon = 1;
  game.shield = 0;
  game.engine = 1;
  game.credits = 100 + 25 * level;
  game.kills = 0;
  game.shots = 0;
  game.enemies = [];
  let count = 4 + Math.floor(level / 3);
  if (count > 10) {
    count = 10;
  }
  for (let i = 0; i < count; i += 1) {
    let kind = 0;
    if (level >= 3 && i === 0) {
      kind = 2;
    } else if (i % 3 === 1) {
      kind = 1;
    }
    game.enemies.push({
      id: "E" + (i + 1),
      kind: kind,
      x: (level * 7 + i * 13) % 41 - 20,
      y: (level * 5 + i * 11) % 31 - 15,
      hp: baseHp(kind, level),
      bounty: baseBounty(kind, level),
      alive: true,
    });
  }
  return count;
}

function findEnemy(game, eid) {
  let i = 0;
  while (i < game.enemies.length) {
    if (game.enemies[i].id === eid) {
      return game.enemies[i];
    }
    i += 1;
  }
  return null;
}

function aliveEnemies(game) {
  const result = [];
  for (const enemy of game.enemies) {
    if (enemy.alive) {
      result.push(enemy);
    }
  }
  return result;
}

function aliveCount(game) {
  let total = 0;
  for (const enemy of game.enemies) {
    if (enemy.alive) {
      total += 1;
    }
  }
  return total;
}

function threat(enemy) {
  return enemy.hp * 10 + enemy.bounty * 5 + KIND_WEIGHT[enemy.kind];
}

function snapshot(game) {
  const ship = {};
  for (const field of SHIP_FIELDS) {
    ship[field] = game[field];
  }
  const enemies = [];
  for (const enemy of game.enemies) {
    enemies.push(Object.assign({}, enemy));
  }
  return { ship: ship, enemies: enemies };
}

function restore(game, snap) {
  for (const field of SHIP_FIELDS) {
    game[field] = snap.ship[field];
  }
  game.enemies = [];
  for (const enemy of snap.enemies) {
    game.enemies.push(Object.assign({}, enemy));
  }
}

module.exports = {
  KIND_WEIGHT,
  MAX_ENEMIES,
  Game,
  setupLevel,
  findEnemy,
  aliveEnemies,
  aliveCount,
  threat,
  snapshot,
  restore,
};
