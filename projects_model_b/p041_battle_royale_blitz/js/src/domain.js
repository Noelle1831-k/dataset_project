"use strict";

const { LexError, decodeInt, decodeText } = require("./lexer");

const ID_RE = /^[a-z0-9_]{2,12}$/;
const WEAPONS = {
  pistol: { range: 20, damage: 18 },
  smg: { range: 30, damage: 14 },
  rifle: { range: 60, damage: 26 },
  sniper: { range: 100, damage: 40 },
};
const TEAMS = ["alpha", "beta", "solo"];
const STATUSES = ["alive", "dead", "all"];

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createPlayer(fields) {
  return {
    id: fields.id,
    team: fields.team,
    weapon: fields.weapon,
    hp: fields.hp,
    armor: fields.armor,
    x: fields.x,
    y: fields.y,
    kits: fields.kits,
    kills: fields.kills || 0,
    deaths: fields.deaths || 0,
  };
}

function playerStatus(player) {
  return player.hp > 0 ? "alive" : "dead";
}

function playerInZone(player, radius) {
  return player.x * player.x + player.y * player.y <= radius * radius;
}

function playerScore(player, radius) {
  const bonus = playerInZone(player, radius) ? 40 : 0;
  return player.kills * 100 + player.hp * 2 + player.armor * 3 + player.kits * 5 + bonus;
}

function playerDistance(left, right) {
  return Math.abs(left.x - right.x) + Math.abs(left.y - right.y);
}

function snapshotPlayer(player) {
  return Object.assign({}, player);
}

function restorePlayer(row) {
  return createPlayer(row);
}

function buildPlayer(args, size) {
  const id = decodeText(args, "id", null, true);
  if (!ID_RE.test(id)) throw new DomainError("ARG");
  const hp = decodeInt(args, "hp", 100);
  const armor = decodeInt(args, "armor", 0);
  const kits = decodeInt(args, "kits", 1);
  const x = decodeInt(args, "x", 0);
  const y = decodeInt(args, "y", 0);
  const weapon = decodeText(args, "weapon", "pistol");
  const team = decodeText(args, "team", "solo");
  if (hp < 1 || hp > 150 || armor < 0 || armor > 100) throw new DomainError("ARG");
  if (kits < 0 || kits > 10 || Math.abs(x) > size || Math.abs(y) > size) throw new DomainError("ARG");
  if (!WEAPONS[weapon] || !TEAMS.includes(team)) throw new DomainError("ARG");
  return createPlayer({ id, team, weapon, hp, armor, x, y, kits, kills: 0, deaths: 0 });
}

module.exports = {
  LexError, DomainError, WEAPONS, TEAMS, STATUSES, createPlayer, playerStatus,
  playerInZone, playerScore, playerDistance, snapshotPlayer, restorePlayer, buildPlayer,
};
