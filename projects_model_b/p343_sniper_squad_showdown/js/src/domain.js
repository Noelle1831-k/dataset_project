"use strict";

const STATUS_READY = "READY";
const STATUS_DEPLOYED = "DEPLOYED";
const STATUS_KIA = "KIA";

const RIFLE_BONUS = {
  M24: 100,
  AWM: 250,
  SR25: 150,
  TAC50: 400,
};

const VALID_STATUSES = [STATUS_READY, STATUS_DEPLOYED, STATUS_KIA];

const SKILL_POINT_CAP = 4000;
const RANGE_DIVISOR = 25;
const DISTANCE_DIVISOR = 8;
const HIT_FLOOR = 35;
const STEALTH_FLOOR = 20;

function createOperative(oid, rifle, skill, stealth, rng) {
  return {
    oid: oid,
    rifle: rifle,
    skill: skill,
    stealth: stealth,
    range: rng,
    status: STATUS_READY,
    shots: 0,
    hits: 0,
    score: 0,
  };
}

function isReady(operative) {
  return operative.status === STATUS_READY;
}

function isKia(operative) {
  return operative.status === STATUS_KIA;
}

function isValidRifle(rifle) {
  return Object.prototype.hasOwnProperty.call(RIFLE_BONUS, rifle);
}

function rifleBonus(rifle) {
  if (isValidRifle(rifle)) {
    return RIFLE_BONUS[rifle];
  }
  return 0;
}

function buildOperative(fields, ident) {
  const rifle = fields.rifle;
  const skill = fields.skill;
  const stealth = fields.stealth;
  const rng = fields.range;
  if (isValidRifle(rifle) === false) {
    return null;
  }
  if (skill === null || stealth === null || rng === null) {
    return null;
  }
  if (skill < 1 || skill > 100) {
    return null;
  }
  if (stealth < 0 || stealth > 100) {
    return null;
  }
  if (rng < 100 || rng > 2000) {
    return null;
  }
  return createOperative(ident, rifle, skill, stealth, rng);
}

function skillComponent(skill) {
  const scaled = skill * 40;
  if (scaled > SKILL_POINT_CAP) {
    return SKILL_POINT_CAP;
  }
  return scaled;
}

function rangeComponent(rng) {
  return Math.floor(rng / RANGE_DIVISOR);
}

function computePoints(skill, rng, rifle) {
  return skillComponent(skill) + rangeComponent(rng) + rifleBonus(rifle);
}

function engagementIsHit(skill, stealth, operativeRange, distance) {
  const delta = distance - operativeRange;
  const magnitude = delta >= 0 ? delta : -delta;
  const penalty = Math.floor(magnitude / DISTANCE_DIVISOR);
  const effective = skill - penalty;
  if (effective < HIT_FLOOR) {
    return false;
  }
  return stealth >= STEALTH_FLOOR;
}

module.exports = {
  STATUS_READY,
  STATUS_DEPLOYED,
  STATUS_KIA,
  RIFLE_BONUS,
  VALID_STATUSES,
  createOperative,
  isReady,
  isKia,
  isValidRifle,
  rifleBonus,
  buildOperative,
  skillComponent,
  rangeComponent,
  computePoints,
  engagementIsHit,
};
