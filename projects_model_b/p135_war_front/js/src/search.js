"use strict";

const { DESTROYED, RESERVE, DEPLOYED, powerOf } = require("./domain");
const {
  fail, decodeFront, decodeId, decodeKind, decodePairs, decodeUint,
} = require("./lexer");

const STATUSES = [RESERVE, DEPLOYED, DESTROYED];
const ALLOWED_KEYS = ["kind", "front", "min_power", "max_power", "status", "id"];

function buildCriteria(tokens) {
  const pairs = decodePairs(tokens);
  const criteria = {};
  for (const key of Object.keys(pairs)) {
    const value = pairs[key];
    if (!ALLOWED_KEYS.includes(key)) {
      throw fail("BAD_FILTER");
    }
    if (key === "kind") {
      criteria.kind = decodeKind(value);
    } else if (key === "front") {
      criteria.front = decodeFront(value);
    } else if (key === "status") {
      if (!STATUSES.includes(value)) {
        throw fail("BAD_FILTER");
      }
      criteria.status = value;
    } else if (key === "id") {
      criteria.id = decodeId(value);
    } else {
      criteria[key] = decodeUint(value, 0, 20000);
    }
  }
  if (criteria.min_power !== undefined && criteria.max_power !== undefined) {
    if (criteria.min_power > criteria.max_power) {
      throw fail("BAD_FILTER");
    }
  }
  return criteria;
}

function matches(unit, criteria) {
  if (criteria.id !== undefined && unit.uid !== criteria.id) {
    return false;
  }
  if (criteria.kind !== undefined && unit.kind !== criteria.kind) {
    return false;
  }
  if (criteria.status !== undefined && unit.status !== criteria.status) {
    return false;
  }
  if (criteria.front !== undefined && unit.front !== criteria.front) {
    return false;
  }
  const power = powerOf(unit);
  if (criteria.min_power !== undefined && power < criteria.min_power) {
    return false;
  }
  if (criteria.max_power !== undefined && power > criteria.max_power) {
    return false;
  }
  return true;
}

function compareUnits(left, right) {
  const lp = powerOf(left);
  const rp = powerOf(right);
  if (lp !== rp) {
    return rp - lp;
  }
  if (left.uid === right.uid) {
    return 0;
  }
  return left.uid < right.uid ? -1 : 1;
}

function filterUnits(reg, criteria) {
  const selected = reg.ordered().filter((unit) => matches(unit, criteria));
  selected.sort(compareUnits);
  return selected;
}

function topUnits(reg, count) {
  const candidates = reg.ordered().filter((unit) => unit.status !== DESTROYED);
  candidates.sort(compareUnits);
  return candidates.slice(0, count);
}

module.exports = { buildCriteria, matches, compareUnits, filterUnits, topUnits };
