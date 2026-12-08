"use strict";

const { validId } = require("./lexer");

const MAX_MEMBERS = 32;
const STAT_MIN = 0;
const STAT_MAX = 100;

const CLASS_ROLES = {
  WARRIOR: "tank",
  PALADIN: "tank",
  PRIEST: "heal",
  MAGE: "dps",
  ROGUE: "dps",
  RANGER: "dps",
};

const CLASSES = Object.keys(CLASS_ROLES);
const ROLES = ["tank", "heal", "dps"];
const FIELDS = ["class", "atk", "def", "sup"];

function normalizeClass(text) {
  if (typeof text !== "string") {
    return null;
  }
  const upper = text.toUpperCase();
  return Object.prototype.hasOwnProperty.call(CLASS_ROLES, upper) ? upper : null;
}

function roleOf(klass) {
  return CLASS_ROLES[klass];
}

function totalOf(member) {
  return member.atk + member.def + member.sup;
}

function makeMember(ident, klass, atk, guard, sup) {
  // Role is derived data so UPDATE class keeps it consistent.
  return { ident, klass, role: roleOf(klass), atk, def: guard, sup };
}

function buildMember(ident, klass, atk, guard, sup) {
  if (!validId(ident)) {
    return { ok: false, error: "BAD_ARG", member: null };
  }
  const name = normalizeClass(klass);
  if (name === null) {
    return { ok: false, error: "BAD_VALUE", member: null };
  }
  if (atk === null || guard === null || sup === null) {
    return { ok: false, error: "BAD_ARG", member: null };
  }
  if (atk < STAT_MIN || guard < STAT_MIN || sup < STAT_MIN) {
    return { ok: false, error: "BAD_VALUE", member: null };
  }
  if (atk > STAT_MAX || guard > STAT_MAX || sup > STAT_MAX) {
    return { ok: false, error: "BAD_VALUE", member: null };
  }
  return { ok: true, error: null, member: makeMember(ident, name, atk, guard, sup) };
}

function withStat(member, field, value) {
  if (field === "class") {
    return makeMember(member.ident, value, member.atk, member.def, member.sup);
  }
  if (field === "atk") {
    return makeMember(member.ident, member.klass, value, member.def, member.sup);
  }
  if (field === "def") {
    return makeMember(member.ident, member.klass, member.atk, value, member.sup);
  }
  return makeMember(member.ident, member.klass, member.atk, member.def, value);
}

function readField(member, field) {
  if (field === "class") {
    return member.klass;
  }
  if (field === "atk") {
    return member.atk;
  }
  if (field === "def") {
    return member.def;
  }
  return member.sup;
}

function memberLine(member) {
  return [
    "MEMBER",
    "id=" + member.ident,
    "class=" + member.klass,
    "role=" + member.role,
    "atk=" + member.atk,
    "def=" + member.def,
    "sup=" + member.sup,
    "total=" + totalOf(member),
  ].join(" ");
}

module.exports = {
  MAX_MEMBERS,
  STAT_MIN,
  STAT_MAX,
  CLASSES,
  ROLES,
  FIELDS,
  normalizeClass,
  roleOf,
  totalOf,
  makeMember,
  buildMember,
  withStat,
  readField,
  memberLine,
};
