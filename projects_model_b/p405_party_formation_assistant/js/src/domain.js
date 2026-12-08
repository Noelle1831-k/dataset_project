// Domain entities, role constants and invariant checks.
const ROLE_ORDER = ["TANK", "HEALER", "DPS", "SUPPORT"];
const POWER_MIN = 0;
const POWER_MAX = 1000;
const TIER_MIN = 1;
const TIER_MAX = 5;
const MAX_MEMBERS = 5;
const MAX_CHARS = 256;
const MAX_PARTIES = 128;

function createCharacter(cid, role, power, synergy, tier) {
  return { cid, role, power, synergy, tier, active: true };
}

function createParty(pid, members) {
  return { pid, members: members.slice(), active: true };
}

function statInRange(value) {
  return value >= POWER_MIN && value <= POWER_MAX;
}

function tierInRange(value) {
  return value >= TIER_MIN && value <= TIER_MAX;
}

function buildCharacter(cid, role, power, synergy, tier) {
  if (!ROLE_ORDER.includes(role)) {
    return null;
  }
  if (!statInRange(power) || !statInRange(synergy) || !tierInRange(tier)) {
    return null;
  }
  return createCharacter(cid, role, power, synergy, tier);
}

function buildParty(pid, members) {
  if (members.length < 1 || members.length > MAX_MEMBERS) {
    return null;
  }
  const seen = new Set();
  for (let i = 0; i < members.length; i += 1) {
    if (seen.has(members[i])) {
      return null;
    }
    seen.add(members[i]);
  }
  return createParty(pid, members);
}

module.exports = { ROLE_ORDER, POWER_MIN, POWER_MAX, TIER_MIN, TIER_MAX, MAX_MEMBERS, MAX_CHARS, MAX_PARTIES, createCharacter, createParty, statInRange, tierInRange, buildCharacter, buildParty };
