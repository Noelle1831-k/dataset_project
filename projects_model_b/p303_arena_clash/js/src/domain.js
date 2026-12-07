"use strict";

const HEROES = Object.freeze(["blade", "guard", "scout"]);
const TEAMS = Object.freeze(["red", "blue"]);
const ACTIVE = "ACTIVE";
const DOWN = "DOWN";
const MAX_DAMAGE = 50;

function createCounters(initial) {
  const source = initial || {};
  return {
    total_registered: source.total_registered || 0,
    total_removed: source.total_removed || 0,
    total_strikes: source.total_strikes || 0,
    total_damage: source.total_damage || 0,
    knockouts: source.knockouts || 0,
  };
}

function cloneCounters(counters) {
  return createCounters(counters);
}

function createPlayer(hero, team, attack, defense, maxHp, pid, hp, status, wins, losses, damage) {
  return {
    hero,
    team,
    attack,
    defense,
    max_hp: maxHp,
    pid: pid === undefined ? "" : pid,
    hp: hp === undefined ? 0 : hp,
    status: status === undefined ? ACTIVE : status,
    wins: wins === undefined ? 0 : wins,
    losses: losses === undefined ? 0 : losses,
    damage: damage === undefined ? 0 : damage,
  };
}

function playerScore(player) {
  return player.wins * 1000 + player.damage * 10 + player.hp;
}

function clonePlayer(player) {
  return createPlayer(
    player.hero,
    player.team,
    player.attack,
    player.defense,
    player.max_hp,
    player.pid,
    player.hp,
    player.status,
    player.wins,
    player.losses,
    player.damage,
  );
}

function buildPlayer(pid, hero, team, attack, defense) {
  const bonusAttack = hero === "blade" ? 2 : 0;
  const bonusDefense = hero === "guard" ? 2 : 0;
  const bonusHp = hero === "scout" ? 10 : 0;
  const effectiveAttack = attack + bonusAttack;
  const armor = defense + bonusDefense;
  const maxHp = 100 + defense * 5 + bonusHp;
  return createPlayer(hero, team, effectiveAttack, armor, maxHp, pid, maxHp);
}

module.exports = {
  ACTIVE,
  DOWN,
  HEROES,
  MAX_DAMAGE,
  TEAMS,
  buildPlayer,
  cloneCounters,
  clonePlayer,
  createCounters,
  createPlayer,
  playerScore,
};
