"use strict";

const SORT_KEYS = ["ID", "HP", "DAMAGE", "KILLS", "ARMOR", "SCORE"];

function compareCallsign(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function matches(unit, team, status, weapon, minHp) {
  if (team !== null && unit.team !== team) {
    return false;
  }
  if (status !== null && unit.status !== status) {
    return false;
  }
  if (weapon !== null && unit.weapon !== weapon) {
    return false;
  }
  if (minHp !== null && unit.hp < minHp) {
    return false;
  }
  return true;
}

function filterUnits(units, team = null, status = null, weapon = null, minHp = null) {
  return units.filter((unit) => matches(unit, team, status, weapon, minHp));
}

function sortValue(unit, key) {
  if (key === "HP") {
    return unit.hp;
  }
  if (key === "DAMAGE") {
    return unit.damage;
  }
  if (key === "KILLS") {
    return unit.kills;
  }
  if (key === "ARMOR") {
    return unit.armor;
  }
  if (key === "SCORE") {
    return unit.damage + unit.kills * 100 + (unit.status === "ACTIVE" ? 100 : 0);
  }
  return unit.callsign;
}

function sortUnits(units, key = "ID", descending = false) {
  const copied = units.slice();
  copied.sort((left, right) => {
    if (key === "ID") {
      const order = compareCallsign(left.callsign, right.callsign);
      return descending ? -order : order;
    }
    const leftValue = sortValue(left, key);
    const rightValue = sortValue(right, key);
    if (leftValue !== rightValue) {
      return descending ? rightValue - leftValue : leftValue - rightValue;
    }
    return compareCallsign(left.callsign, right.callsign);
  });
  return copied;
}

function rankUnits(units, metric = "DAMAGE", limit = 5) {
  const key = SORT_KEYS.includes(metric) ? metric : "DAMAGE";
  const copied = units.slice();
  copied.sort((left, right) => {
    const leftValue = sortValue(left, key);
    const rightValue = sortValue(right, key);
    if (leftValue !== rightValue) {
      return rightValue - leftValue;
    }
    return compareCallsign(left.callsign, right.callsign);
  });
  return copied.slice(0, limit);
}

function metricValue(unit, metric) {
  const key = SORT_KEYS.includes(metric) ? metric : "DAMAGE";
  return sortValue(unit, key);
}

module.exports = { SORT_KEYS, compareCallsign, filterUnits, sortUnits, rankUnits, metricValue };
