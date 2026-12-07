"use strict";

const STYLES = ["blade", "shuriken", "chain"];
const MOVES = ["strike", "guard", "feint", "shuriken"];
const STATUS_READY = "ready";
const STATUS_DUELING = "dueling";
const STATUS_DEFEATED = "defeated";
const STATUSES = [STATUS_READY, STATUS_DUELING, STATUS_DEFEATED];
const MAX_NINJAS = 64;
const JOURNAL_LIMIT = 100;
const FATIGUE_TICK = 12;

function makeNinja(id, hp, atk, dfn, spd, style) {
  return {
    id: id,
    maxHp: hp,
    hp: hp,
    atk: atk,
    dfn: dfn,
    spd: spd,
    style: style,
    status: STATUS_READY,
    guard: 0,
    wins: 0
  };
}

function cloneNinja(ninja) {
  return {
    id: ninja.id, maxHp: ninja.maxHp, hp: ninja.hp, atk: ninja.atk,
    dfn: ninja.dfn, spd: ninja.spd, style: ninja.style,
    status: ninja.status, guard: ninja.guard, wins: ninja.wins
  };
}

function pctHp(ninja) {
  return Math.floor(ninja.hp * 100 / ninja.maxHp);
}

function scoreOf(ninja) {
  return ninja.atk * 3 + ninja.dfn * 2 + ninja.spd * 2 +
    Math.floor(ninja.hp / 10) + ninja.wins * 50;
}

function styleBeats(attackerStyle, defenderStyle) {
  return (attackerStyle === "blade" && defenderStyle === "chain") ||
    (attackerStyle === "chain" && defenderStyle === "shuriken") ||
    (attackerStyle === "shuriken" && defenderStyle === "blade");
}

function validNinja(ninja) {
  return ninja.hp >= 1 && ninja.hp <= 9999 && ninja.atk >= 1 && ninja.atk <= 999 &&
    ninja.dfn >= 0 && ninja.dfn <= 999 && ninja.spd >= 0 && ninja.spd <= 999 &&
    STYLES.includes(ninja.style);
}

module.exports = {
  STYLES, MOVES, STATUS_READY, STATUS_DUELING, STATUS_DEFEATED, STATUSES,
  MAX_NINJAS, JOURNAL_LIMIT, FATIGUE_TICK,
  makeNinja, cloneNinja, pctHp, scoreOf, styleBeats, validNinja
};
