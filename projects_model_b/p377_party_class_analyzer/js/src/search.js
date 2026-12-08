"use strict";

const PARTY_MIN_SIZE = 1;
const PARTY_MAX_SIZE = 4;

function inRange(value, low, high) {
  if (low !== null && value < low) {
    return false;
  }
  if (high !== null && value > high) {
    return false;
  }
  return true;
}

function filterMembers(members, klass, role, minAtk, maxAtk) {
  const selected = [];
  for (const member of members) {
    if (klass !== null && member.klass !== klass) {
      continue;
    }
    if (role !== null && member.role !== role) {
      continue;
    }
    if (!inRange(member.atk, minAtk, maxAtk)) {
      continue;
    }
    selected.push(member);
  }
  return selected;
}

function partyScore(members) {
  const count = members.length;
  if (count === 0) {
    return 0;
  }
  let off = 0;
  let guard = 0;
  let sup = 0;
  const classes = new Set();
  const roles = new Set();
  for (const member of members) {
    off += member.atk;
    guard += member.def;
    sup += member.sup;
    classes.add(member.klass);
    roles.add(member.role);
  }
  const total = off + guard + sup;
  const highest = Math.max(off, guard, sup);
  const lowest = Math.min(off, guard, sup);
  const balance = highest > 0 ? Math.floor((lowest * 1000) / highest) : 0;
  const synergy = classes.size * 12;
  const coverage = roles.size === 3 ? 40 : 0;
  return Math.floor(total / count) + Math.floor(balance / 10) + synergy + coverage;
}

function bestParty(members, size) {
  // Ascending id combinations; ties keep the first (lexicographically smallest).
  if (size < PARTY_MIN_SIZE || size > PARTY_MAX_SIZE) {
    return { ids: null, score: 0, error: "PARTY_SIZE" };
  }
  if (members.length < size) {
    return { ids: null, score: 0, error: "PARTY_SIZE" };
  }
  let bestIds = null;
  let bestScore = -1;
  const chosen = [];

  const visit = (start) => {
    if (chosen.length === size) {
      const score = partyScore(chosen);
      if (score > bestScore) {
        bestScore = score;
        bestIds = chosen.map((member) => member.ident);
      }
      return;
    }
    const need = size - chosen.length;
    const limit = members.length - need + 1;
    for (let index = start; index < limit; index += 1) {
      chosen.push(members[index]);
      visit(index + 1);
      chosen.pop();
    }
  };

  visit(0);
  return { ids: bestIds, score: bestScore, error: null };
}

module.exports = {
  PARTY_MIN_SIZE,
  PARTY_MAX_SIZE,
  inRange,
  filterMembers,
  partyScore,
  bestParty,
};
