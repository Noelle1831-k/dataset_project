"use strict";

const ROLES = ["TANK", "DPS", "HEALER", "SUPPORT"];
const MIN_PARTY_SIZE = 3;
const MAX_PARTY_SIZE = 5;
const ROLE_BONUS = 300;
const SIZE_BONUS = 100;
const MAX_SCORE = 10000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function normalizeRole(raw) {
  const role = raw.toUpperCase();
  if (!ROLES.includes(role)) {
    throw new DomainError("ERR BAD_ROLE");
  }
  return role;
}

function makeHero(heroId, role, power, synergy, registeredStep) {
  if (power < 0 || power > MAX_SCORE || synergy < 0 || synergy > MAX_SCORE) {
    throw new DomainError("ERR BOUNDS");
  }
  return {
    heroId,
    role: normalizeRole(role),
    power,
    synergy,
    registeredStep,
  };
}

function makeParty(partyId, members, formedStep) {
  if (members.length < MIN_PARTY_SIZE || members.length > MAX_PARTY_SIZE) {
    throw new DomainError("ERR PARTY_SIZE");
  }
  if (new Set(members).size !== members.length) {
    throw new DomainError("ERR MEMBER_DUP");
  }
  return { partyId, members: members.slice(), formedStep };
}

function clampScore(value) {
  return Math.max(0, Math.min(MAX_SCORE, value));
}

module.exports = {
  ROLES,
  MAX_SCORE,
  DomainError,
  normalizeRole,
  makeHero,
  makeParty,
  clampScore,
};
