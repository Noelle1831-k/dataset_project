"use strict";

function compareNames(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function sortKey(game, idx) {
  const emp = game.empires[idx];
  return {
    terr: game.ownedCount(idx),
    troops: game.ownedTroops(idx),
    gold: emp.gold,
    name: emp.name,
  };
}

function compareEntries(a, b) {
  if (a.terr !== b.terr) {
    return b.terr - a.terr;
  }
  if (a.troops !== b.troops) {
    return b.troops - a.troops;
  }
  if (a.gold !== b.gold) {
    return b.gold - a.gold;
  }
  return compareNames(a.name, b.name);
}

function rank(game, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  if (!game.ready) {
    return ["ERR INIT"];
  }
  const entries = [];
  for (let idx = 0; idx < game.empires.length; idx += 1) {
    const key = sortKey(game, idx);
    entries.push(key);
  }
  entries.sort(compareEntries);
  const lines = [`RANK ${entries.length}`];
  for (let pos = 0; pos < entries.length; pos += 1) {
    const entry = entries[pos];
    lines.push(`R ${pos + 1} ${entry.name} ${entry.terr} ${entry.troops} ${entry.gold}`);
  }
  return lines;
}

module.exports = { rank, sortKey, compareEntries };
