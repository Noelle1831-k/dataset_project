"use strict";

const { Building } = require("./store");

const MAX_HISTORY = 32;

function snapshot(kingdom, label) {
  const rows = [];
  for (const building of kingdom.buildings) {
    rows.push([
      building.name,
      building.kind,
      building.level,
      building.invGold,
      building.invFood,
      building.invStone,
    ]);
  }
  return {
    label,
    tick: kingdom.tick,
    gold: kingdom.gold,
    food: kingdom.food,
    stone: kingdom.stone,
    prestige: kingdom.prestige,
    defense: kingdom.defense,
    army: kingdom.army,
    rows,
  };
}

function capture(kingdom, label) {
  kingdom.history.push(snapshot(kingdom, label));
  while (kingdom.history.length > MAX_HISTORY) {
    kingdom.history.shift();
  }
}

function dropLast(kingdom) {
  if (kingdom.history.length > 0) {
    kingdom.history.pop();
  }
}

function restore(kingdom, snap) {
  kingdom.tick = snap.tick;
  kingdom.gold = snap.gold;
  kingdom.food = snap.food;
  kingdom.stone = snap.stone;
  kingdom.prestige = snap.prestige;
  kingdom.defense = snap.defense;
  kingdom.army = snap.army;
  kingdom.buildings = [];
  for (const row of snap.rows) {
    kingdom.buildings.push(new Building(row[0], row[1], row[2], row[3], row[4], row[5]));
  }
}

function undo(kingdom) {
  if (kingdom.history.length === 0) {
    return null;
  }
  const snap = kingdom.history.pop();
  restore(kingdom, snap);
  return snap.label;
}

function depth(kingdom) {
  return kingdom.history.length;
}

module.exports = { MAX_HISTORY, snapshot, capture, dropLast, restore, undo, depth };
