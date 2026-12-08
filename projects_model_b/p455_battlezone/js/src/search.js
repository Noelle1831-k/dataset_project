"use strict";

function filterTanks(tanks, kind, aliveOnly) {
  const rows = [];
  for (const tank of tanks) {
    if (aliveOnly && !tank.alive) continue;
    if (kind !== null && tank.kind !== kind) continue;
    rows.push(tank);
  }
  rows.sort((left, right) => (left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0));
  return rows;
}

function rankCompare(left, right) {
  if (left.kills !== right.kills) return right.kills - left.kills;
  if (left.score !== right.score) return right.score - left.score;
  if (left.hp !== right.hp) return right.hp - left.hp;
  if (left.ident === right.ident) return 0;
  return left.ident < right.ident ? -1 : 1;
}

function rankTanks(tanks, top) {
  const ordered = tanks.slice().sort(rankCompare);
  return ordered.slice(0, top);
}

function rangeBetween(left, right) {
  return Math.abs(left.x - right.x) + Math.abs(left.y - right.y);
}

module.exports = { filterTanks, rankCompare, rankTanks, rangeBetween };
