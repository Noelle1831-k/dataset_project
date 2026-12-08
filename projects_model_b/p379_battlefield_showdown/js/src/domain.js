"use strict";

const TEAMS = ["ALPHA", "BETA"];
const WEAPONS = ["RIFLE", "SMG", "SNIPER", "SHOTGUN"];
const TACTICS = ["ASSAULT", "COVER", "FLANK"];
const ZONE_NAMES = ["ALPHA", "BRAVO", "CHARLIE"];
const STATUS_ACTIVE = "ACTIVE";
const STATUS_DOWN = "DOWN";

const WEAPON_BASE = { RIFLE: 240, SMG: 180, SNIPER: 320, SHOTGUN: 280 };
const WEAPON_RATE = { RIFLE: 15, SMG: 18, SNIPER: 10, SHOTGUN: 13 };
const TACTIC_BPS = { ASSAULT: 10000, COVER: 7500, FLANK: 11500 };

function createUnit(callsign, team, weapon, hp, armor) {
  if (!TEAMS.includes(team) || !WEAPONS.includes(weapon)) {
    return null;
  }
  if (hp < 100 || hp > 1000 || armor < 0 || armor > 80) {
    return null;
  }
  return {
    callsign, team, weapon, hp, maxHp: hp, armor,
    damage: 0, kills: 0, status: STATUS_ACTIVE, lastZone: "-"
  };
}

function cloneUnit(unit) {
  return {
    callsign: unit.callsign,
    team: unit.team,
    weapon: unit.weapon,
    hp: unit.hp,
    maxHp: unit.maxHp,
    armor: unit.armor,
    damage: unit.damage,
    kills: unit.kills,
    status: unit.status,
    lastZone: unit.lastZone
  };
}

function unitScore(unit) {
  const bonus = unit.status === STATUS_ACTIVE ? 100 : 0;
  return unit.damage + unit.kills * 100 + bonus;
}

function initialZone() {
  return { pressure: 0, holder: "NONE" };
}

function cloneZones(zones) {
  const copied = {};
  for (const name of ZONE_NAMES) {
    copied[name] = { pressure: zones[name].pressure, holder: zones[name].holder };
  }
  return copied;
}

function zoneHolder(pressure) {
  if (pressure >= 60) {
    return "ALPHA";
  }
  if (pressure <= -60) {
    return "BETA";
  }
  return "NONE";
}

module.exports = {
  TEAMS, WEAPONS, TACTICS, ZONE_NAMES, STATUS_ACTIVE, STATUS_DOWN,
  WEAPON_BASE, WEAPON_RATE, TACTIC_BPS,
  createUnit, cloneUnit, unitScore, initialZone, cloneZones, zoneHolder
};
