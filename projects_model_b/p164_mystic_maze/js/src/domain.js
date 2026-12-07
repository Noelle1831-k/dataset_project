"use strict";

const GRID = 10;
const STATUS_ACTIVE = "active";
const STATUS_FALLEN = "fallen";

const THREAT_KINDS = {
  goblin: 10000,
  wraith: 12500,
  golem: 15000,
};

function createHero(fields) {
  return {
    id: fields.id,
    hp: fields.hp,
    power: fields.power,
    armor: fields.armor,
    cell: fields.cell || 0,
    kills: 0,
    score: 0,
    moves: 0,
    status: STATUS_ACTIVE,
  };
}

function cloneHero(hero) {
  return {
    id: hero.id,
    hp: hero.hp,
    power: hero.power,
    armor: hero.armor,
    cell: hero.cell,
    kills: hero.kills,
    score: hero.score,
    moves: hero.moves,
    status: hero.status,
  };
}

function heroFloor(hero) {
  return Math.floor(hero.cell / GRID);
}

function heroRoom(hero) {
  return hero.cell % GRID;
}

function isAlive(hero) {
  return hero.status === STATUS_ACTIVE;
}

module.exports = {
  GRID,
  STATUS_ACTIVE,
  STATUS_FALLEN,
  THREAT_KINDS,
  createHero,
  cloneHero,
  heroFloor,
  heroRoom,
  isAlive,
};
