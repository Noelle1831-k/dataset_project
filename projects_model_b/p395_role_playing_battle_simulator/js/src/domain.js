"use strict";

const ROLES = Object.freeze({ warrior: 20, mage: 30, rogue: 10, cleric: 5 });
const SKILLS = Object.freeze(["strike", "heavy", "guard", "heal"]);
const SIDES = Object.freeze(["A", "B"]);
const MAX_ENERGY = 100;

function validIdentifier(text) {
  return typeof text === "string" && /^[A-Za-z0-9_]{1,16}$/.test(text);
}

function makeUnit(uid, side, role, hp, atk, defense, spd) {
  return { uid, side, role, hp, maxHp: hp, atk, defense, spd, energy: 0, guard: 0 };
}

function cloneUnit(unit) {
  return { ...unit };
}

function isDown(unit) {
  return unit.hp <= 0;
}

function label(unit) {
  if (isDown(unit)) return "DOWN";
  return unit.guard ? "GUARD" : "ACTIVE";
}

function roleBonus(unit) {
  return ROLES[unit.role] || 0;
}

function effectivePower(unit, skill) {
  const base = Math.floor(unit.atk * (100 + roleBonus(unit)) / 100);
  return Math.floor(base * (skill === "heavy" ? 180 : 100) / 100);
}

function applyDamage(target, raw) {
  let damage = Math.max(1, Math.floor(raw * 100 / (100 + target.defense)));
  if (target.guard) {
    damage = Math.max(1, Math.floor(damage / 2));
    target.guard = 0;
  }
  target.hp = Math.max(0, target.hp - damage);
  return damage;
}

function applyHeal(target, amount) {
  const before = target.hp;
  target.hp = Math.min(target.maxHp, target.hp + amount);
  return target.hp - before;
}

module.exports = { ROLES, SKILLS, SIDES, MAX_ENERGY, validIdentifier, makeUnit, cloneUnit, isDown, label, roleBonus, effectivePower, applyDamage, applyHeal };
