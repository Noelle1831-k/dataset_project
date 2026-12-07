"use strict";

const ROLES = ["COWBOY", "OUTLAW", "CIVILIAN"];
const MODES = ["DUEL", "RAID"];
const WEAPONS = {
  REVOLVER: [1, 16, 30, 1, 12, 6],
  SHOTGUN: [2, 26, 20, 1, 8, 3],
  RIFLE: [1, 20, 42, 4, 20, 10],
};

function toInt(text) {
  if (!text) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start === text.length) {
    return null;
  }
  for (let index = start; index < text.length; index += 1) {
    const ch = text[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(text);
}

function bounded(text, low, high) {
  const value = toInt(text);
  if (value === null || value < low || value > high) {
    return null;
  }
  return value;
}

function parseRole(text) {
  return ROLES.includes(text) ? text : null;
}

function parseMode(text) {
  return MODES.includes(text) ? text : null;
}

function parseWeapon(text) {
  return Object.prototype.hasOwnProperty.call(WEAPONS, text) ? text : null;
}

function weaponStats(name) {
  return WEAPONS[name];
}

module.exports = {
  ROLES,
  MODES,
  WEAPONS,
  toInt,
  bounded,
  parseRole,
  parseMode,
  parseWeapon,
  weaponStats,
};
