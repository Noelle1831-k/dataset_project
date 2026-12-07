"use strict";

const MAX_ENTITIES = 128;

function makeEntity(id, kind, x, y, hp, atk, gold) {
  return { id, kind, x, y, hp, atk, gold, alive: true };
}

function newGame() {
  return {
    inited: false,
    width: 0,
    height: 0,
    heroHp: 0,
    heroMax: 0,
    heroAtk: 0,
    posX: 0,
    posY: 0,
    gold: 0,
    turns: 0,
    kills: 0,
    entities: [],
    history: [],
  };
}

function resetGame(game, width, height, heroHp, heroAtk) {
  game.inited = true;
  game.width = width;
  game.height = height;
  game.heroHp = heroHp;
  game.heroMax = heroHp;
  game.heroAtk = heroAtk;
  game.posX = 0;
  game.posY = 0;
  game.gold = 0;
  game.turns = 0;
  game.kills = 0;
  game.entities = [];
  game.history = [];
}

function findEntity(game, id) {
  for (let i = 0; i < game.entities.length; i += 1) {
    if (game.entities[i].id === id) {
      return game.entities[i];
    }
  }
  return null;
}

function sortedEntities(game, kind, aliveOnly) {
  const selected = [];
  for (const entity of game.entities) {
    if (aliveOnly && !entity.alive) {
      continue;
    }
    if (kind !== null && kind !== undefined && entity.kind !== kind) {
      continue;
    }
    selected.push(entity);
  }
  selected.sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return selected;
}

function countAlive(game, kind) {
  let total = 0;
  for (const entity of game.entities) {
    if (!entity.alive) {
      continue;
    }
    if (kind !== null && kind !== undefined && entity.kind !== kind) {
      continue;
    }
    total += 1;
  }
  return total;
}

module.exports = {
  MAX_ENTITIES,
  makeEntity,
  newGame,
  resetGame,
  findEntity,
  sortedEntities,
  countAlive,
};
