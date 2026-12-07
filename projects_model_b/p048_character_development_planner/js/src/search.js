"use strict";

const domain = require("./domain");
const lex = require("./lexer");

const FILTER_KEYS = ["ROLE", "MINLVL", "MAXLVL", "MINPOWER"];
const RANK_KEYS = ["METRIC", "K"];
const METRICS = ["power", "attr", "skill", "level"];
const MAX_POWER_ARG = 10000;

function measure(character, metric) {
  if (metric === "power") {
    return character.power();
  }
  if (metric === "attr") {
    return character.attr;
  }
  if (metric === "skill") {
    return character.skill;
  }
  if (metric === "level") {
    return character.lvl;
  }
  return lex.fail("BAD_METRIC");
}

function applyFilter(registry, fields) {
  lex.requireKeys(fields, FILTER_KEYS);
  const has = (key) => Object.prototype.hasOwnProperty.call(fields, key);
  const role = has("ROLE") ? lex.readEnum(fields, "ROLE", domain.ROLES, "BAD_ROLE") : null;
  const low = lex.readInt(fields, "MINLVL", domain.LIMITS.levelLow, domain.LIMITS.levelHigh, {
    required: false,
    default: domain.LIMITS.levelLow,
  });
  const high = lex.readInt(fields, "MAXLVL", domain.LIMITS.levelLow, domain.LIMITS.levelHigh, {
    required: false,
    default: domain.LIMITS.levelHigh,
  });
  const floor = lex.readInt(fields, "MINPOWER", 0, MAX_POWER_ARG, { required: false, default: 0 });
  if (low > high) {
    return lex.fail("RANGE");
  }
  const rows = registry.ordered().filter((hero) => {
    if (role !== null && hero.role !== role) {
      return false;
    }
    if (hero.lvl < low || hero.lvl > high) {
      return false;
    }
    return hero.power() >= floor;
  });
  return { role, rows };
}

function rankTop(registry, fields) {
  lex.requireKeys(fields, RANK_KEYS);
  const metric = lex.readEnum(fields, "METRIC", METRICS, "BAD_METRIC");
  const limit = lex.readInt(fields, "K", 1, 20, { required: false, default: 3 });
  const pairs = Array.from(registry.items.values()).map((hero) => ({
    id: hero.cid,
    value: measure(hero, metric),
  }));
  pairs.sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return { metric, ranked: pairs.slice(0, limit), total: pairs.length };
}

function scanWindow(rows, low, high) {
  return rows.filter((hero) => hero.power() >= low && hero.power() <= high).length;
}

function firstMissing(rows, metric, limit) {
  for (const hero of rows) {
    if (measure(hero, metric) < limit) {
      return hero.cid;
    }
  }
  return null;
}

module.exports = { measure, applyFilter, rankTop, scanWindow, firstMissing };
