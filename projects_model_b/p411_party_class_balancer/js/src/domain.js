"use strict";

// Domain constants, entity construction and balancing score rules.
const ROLE_ORDER = Object.freeze(["TANK", "HEAL", "DPS", "SUPPORT"]);
const ROLE_MEMBER = new Set(ROLE_ORDER);
const MAX_POWER = 100;
const MAX_SYNERGY = 100;
const MIN_COST = 1;
const MAX_COST = 999;
const MAX_BUDGET = 4000;

function isRole(value) {
  return ROLE_MEMBER.has(value);
}

function roleIndex(role) {
  const index = ROLE_ORDER.indexOf(role);
  return index < 0 ? ROLE_ORDER.length : index;
}

function scoreOf(entry) {
  return 2 * entry.power + entry.synergy;
}

function cloneEntry(entry) {
  return {
    id: entry.id,
    role: entry.role,
    power: entry.power,
    synergy: entry.synergy,
    cost: entry.cost,
  };
}

function buildEntry(id, role, power, synergy, cost) {
  return { id, role, power, synergy, cost };
}

function invariantsHold(entry) {
  return isRole(entry.role)
    && entry.power >= 0 && entry.power <= MAX_POWER
    && entry.synergy >= 0 && entry.synergy <= MAX_SYNERGY
    && entry.cost >= MIN_COST && entry.cost <= MAX_COST;
}

module.exports = {
  ROLE_ORDER, MAX_POWER, MAX_SYNERGY, MIN_COST, MAX_COST, MAX_BUDGET,
  isRole, roleIndex, scoreOf, cloneEntry, buildEntry, invariantsHold,
};
