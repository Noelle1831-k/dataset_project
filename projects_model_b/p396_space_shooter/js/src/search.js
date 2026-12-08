"use strict";

const { decodeInt, requireKeys } = require("./lexer");
const { ACTIVE, ENEMY_TYPES, validKind, validStatus } = require("./domain");

function selectedEnemies(registry, kind, status, minhp) {
  return registry.ordered().filter((enemy) => {
    if (kind !== undefined && enemy.kind !== kind) return false;
    if (status !== undefined && enemy.status !== status) return false;
    if (enemy.hp < minhp) return false;
    return true;
  });
}

function renderEnemies(registry, fields) {
  const bad = requireKeys(fields, ["mode"], ["type", "status", "minhp"]);
  if (bad) return [`ERR ${bad}`];
  const kind = fields.type;
  const status = fields.status;
  if (kind !== undefined && !validKind(kind)) return ["ERR TYPE"];
  if (status !== undefined && !validStatus(status)) return ["ERR TYPE"];
  let minhp = 0;
  if (fields.minhp !== undefined) {
    minhp = decodeInt(fields.minhp);
    if (minhp === null) return ["ERR TYPE"];
    if (minhp < 0 || minhp > 500) return ["ERR RANGE"];
  }
  return selectedEnemies(registry, kind, status, minhp).map((enemy) => {
    return `ENEMY id=${enemy.ident} type=${enemy.kind} x=${enemy.x} y=${enemy.y} ` +
      `hp=${enemy.hp} maxhp=${enemy.maxHp} status=${enemy.status}`;
  });
}

function renderTop(registry, fields) {
  const bad = requireKeys(fields, ["mode", "k"]);
  if (bad) return [`ERR ${bad}`];
  const k = decodeInt(fields.k);
  if (k === null) return ["ERR TYPE"];
  if (k < 1 || k > 10) return ["ERR RANGE"];
  const rows = Object.values(registry.enemies).filter((enemy) => enemy.status === ACTIVE);
  rows.sort((left, right) => {
    if (left.hp !== right.hp) return right.hp - left.hp;
    const rankGap = ENEMY_TYPES[right.kind].rank - ENEMY_TYPES[left.kind].rank;
    if (rankGap !== 0) return rankGap;
    if (left.ident < right.ident) return -1;
    if (left.ident > right.ident) return 1;
    return 0;
  });
  return rows.slice(0, k).map((enemy, index) => {
    return `TOP rank=${index + 1} id=${enemy.ident} type=${enemy.kind} hp=${enemy.hp}`;
  });
}

module.exports = { selectedEnemies, renderEnemies, renderTop };
