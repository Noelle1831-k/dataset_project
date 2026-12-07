"use strict";

const MAX_HEROES = 32;
const MAX_DEPTH = 40;
const MAX_SNAPSHOTS = 64;
const HP_FLOOR = 1;
const CLASSES = ["WARRIOR", "ROGUE", "MAGE"];
const CLASS_BASE_HP = { WARRIOR: 46, ROGUE: 38, MAGE: 32 };
const CLASS_BASE_ATTACK = { WARRIOR: 10, ROGUE: 8, MAGE: 12 };

function isClass(raw) {
  // Enum membership test for playable classes.
  return CLASSES.indexOf(raw) >= 0;
}

function buildHero(hid, name, klass) {
  // Fresh level-zero hero with class-derived base HP.
  const hp = CLASS_BASE_HP[klass];
  return {
    hid,
    name,
    klass,
    hp,
    maxhp: hp,
    gold: 0,
    depth: 0,
    score: 0,
  };
}

function snapshotOf(hero) {
  // Flatten to primitives so journal frames never alias live heroes.
  return [hero.hid, hero.name, hero.klass, hero.hp, hero.maxhp,
    hero.gold, hero.depth, hero.score];
}

function restoreHero(row) {
  // Rebuild a hero object from a flattened frame row.
  return {
    hid: row[0],
    name: row[1],
    klass: row[2],
    hp: row[3],
    maxhp: row[4],
    gold: row[5],
    depth: row[6],
    score: row[7],
  };
}

function classBase(klass) {
  // Attack contribution granted by the class.
  return CLASS_BASE_ATTACK[klass];
}

function monsterPower(depth, hid) {
  // Deterministic monster strength derived from depth and hero id.
  return 12 + depth * 4 + (hid % 5) * 2;
}

function attackValue(hero, power) {
  // Hero attack roll: class base + declared power + HP bonus.
  return classBase(hero.klass) + power + Math.floor(hero.hp / 10);
}

function clampHp(hp) {
  // Combat never kills a hero permanently.
  return hp > HP_FLOOR ? hp : HP_FLOOR;
}

function heroLine(hero) {
  // Canonical HERO row for REPORT mode=state.
  return "HERO id=" + hero.hid + " name=" + hero.name + " class=" + hero.klass
    + " hp=" + hero.hp + " gold=" + hero.gold + " depth=" + hero.depth
    + " score=" + hero.score;
}

function matchLine(hero) {
  // Canonical MATCH row for REPORT mode=filter.
  return "MATCH id=" + hero.hid + " name=" + hero.name + " class=" + hero.klass
    + " hp=" + hero.hp + " gold=" + hero.gold + " score=" + hero.score;
}

module.exports = {
  MAX_HEROES,
  MAX_DEPTH,
  MAX_SNAPSHOTS,
  HP_FLOOR,
  CLASSES,
  CLASS_BASE_HP,
  CLASS_BASE_ATTACK,
  isClass,
  buildHero,
  snapshotOf,
  restoreHero,
  classBase,
  monsterPower,
  attackValue,
  clampHp,
  heroLine,
  matchLine,
};
