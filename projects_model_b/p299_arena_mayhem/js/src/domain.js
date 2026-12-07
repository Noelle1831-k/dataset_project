"use strict";

const ALIVE = "alive";
const DOWN = "down";
const TEAMS = Object.freeze(["red", "blue"]);
const WEAPON_NAMES = Object.freeze(["rifle", "shotgun", "sniper"]);
const MAX_PLAYERS = 48;
const MAX_ATK = 60;
const MAX_ARMOR = 40;

const WEAPONS = Object.freeze({
  rifle: Object.freeze({ maxHp: 100, atk: 18, armor: 6, credits: 60 }),
  shotgun: Object.freeze({ maxHp: 90, atk: 24, armor: 4, credits: 55 }),
  sniper: Object.freeze({ maxHp: 80, atk: 30, armor: 2, credits: 50 }),
});

function createPlayer(id, name, team, weapon) {
  const template = WEAPONS[weapon];
  return {
    id,
    name,
    team,
    weapon,
    maxHp: template.maxHp,
    hp: template.maxHp,
    atk: template.atk,
    armor: template.armor,
    status: ALIVE,
    score: 0,
    kills: 0,
    credits: template.credits,
  };
}

function clonePlayer(player) {
  return { ...player };
}

function isAlive(player) {
  return player !== undefined && player !== null && player.status === ALIVE;
}

function markDowned(player) {
  player.hp = 0;
  player.status = DOWN;
}

module.exports = {
  ALIVE,
  DOWN,
  TEAMS,
  WEAPON_NAMES,
  WEAPONS,
  MAX_PLAYERS,
  MAX_ATK,
  MAX_ARMOR,
  createPlayer,
  clonePlayer,
  isAlive,
  markDowned,
};
