"use strict";

const SIDES = ["blue", "red"];
const KINDS = ["infantry", "cavalry", "artillery"];
const STATUS_ACTIVE = "active";
const STATUS_DEAD = "dead";
const MAX_UNITS = 64;
const MOVE_LIMITS = { infantry: 2, cavalry: 4, artillery: 1 };

function validSide(side) {
  return SIDES.includes(side);
}

function validKind(kind) {
  return KINDS.includes(kind);
}

function validStatus(status) {
  return status === STATUS_ACTIVE || status === STATUS_DEAD;
}

function opposite(side) {
  return side === "blue" ? "red" : "blue";
}

function moveLimit(kind) {
  return Object.prototype.hasOwnProperty.call(MOVE_LIMITS, kind)
    ? MOVE_LIMITS[kind] : 0;
}

function manhattan(ax, ay, bx, by) {
  return Math.abs(ax - bx) + Math.abs(ay - by);
}

function createUnit(id, side, kind, x, y, hp, atk, range) {
  if (!validSide(side) || !validKind(kind)) return null;
  if (hp < 1 || hp > 999 || atk < 1 || atk > 999 ||
      range < 1 || range > 20) return null;
  return {
    id: id, side: side, kind: kind, x: x, y: y, hp: hp,
    atk: atk, range: range, status: STATUS_ACTIVE
  };
}

function cloneUnit(unit) {
  return Object.assign({}, unit);
}

function isActive(unit) {
  return unit.status === STATUS_ACTIVE;
}

function renderUnit(unit) {
  return `UNIT id=${unit.id} side=${unit.side} kind=${unit.kind} ` +
    `x=${unit.x} y=${unit.y} hp=${unit.hp} atk=${unit.atk} ` +
    `range=${unit.range} status=${unit.status}`;
}

function damageFor(attacker, distance) {
  return Math.max(1, attacker.atk - distance);
}

module.exports = {
  SIDES, KINDS, STATUS_ACTIVE, STATUS_DEAD, MAX_UNITS,
  validSide, validKind, validStatus, opposite, moveLimit,
  manhattan, createUnit, cloneUnit, isActive, renderUnit, damageFor
};
