"use strict";

const {
  LexError, decodeId, decodeInt, decodeKind, decodeWord, requireKeys,
} = require("./lexer");

const KIND_ORDER = ["STAR", "PLANET", "GALAXY", "NEBULA", "CLUSTER"];
const RA_MIN = 0;
const RA_MAX = 35999;
const DEC_MIN = -9000;
const DEC_MAX = 9000;
const MAG_MIN = -500;
const MAG_MAX = 600;
const VISIBLE_MAG = 60;
const PLANET_MAG_LO = -50;
const PLANET_MAG_HI = 120;
const OUTLIER_DELTA = 250;
const REGISTER_KEYS = ["id", "name", "kind", "ra", "dec", "mag"];
const UPDATE_FIELDS = ["name", "kind", "ra", "dec", "mag"];

function checkInvariants(ent) {
  if (ent.ra < RA_MIN || ent.ra > RA_MAX) {
    throw new LexError("RANGE");
  }
  if (ent.dec < DEC_MIN || ent.dec > DEC_MAX) {
    throw new LexError("RANGE");
  }
  if (ent.mag < MAG_MIN || ent.mag > MAG_MAX) {
    throw new LexError("RANGE");
  }
  if (ent.kind === "PLANET" && (ent.mag < PLANET_MAG_LO || ent.mag > PLANET_MAG_HI)) {
    throw new LexError("POLICY");
  }
  return ent;
}

function buildEntity(pairs) {
  requireKeys(pairs, REGISTER_KEYS);
  const ent = {
    oid: decodeId(pairs.id),
    name: decodeWord(pairs.name),
    kind: decodeKind(pairs.kind),
    ra: decodeInt(pairs.ra, RA_MIN, RA_MAX),
    dec: decodeInt(pairs.dec, DEC_MIN, DEC_MAX),
    mag: decodeInt(pairs.mag, MAG_MIN, MAG_MAX),
  };
  return checkInvariants(ent);
}

function decodeField(field, raw) {
  if (field === "name") {
    return decodeWord(raw);
  }
  if (field === "kind") {
    return decodeKind(raw);
  }
  if (field === "ra") {
    return decodeInt(raw, RA_MIN, RA_MAX);
  }
  if (field === "dec") {
    return decodeInt(raw, DEC_MIN, DEC_MAX);
  }
  if (field === "mag") {
    return decodeInt(raw, MAG_MIN, MAG_MAX);
  }
  throw new LexError("ARG");
}

function applyField(ent, field, value) {
  const clone = {
    oid: ent.oid, name: ent.name, kind: ent.kind, ra: ent.ra, dec: ent.dec, mag: ent.mag,
  };
  if (UPDATE_FIELDS.indexOf(field) === -1) {
    throw new LexError("ARG");
  }
  clone[field] = value;
  return checkInvariants(clone);
}

function isVisible(ent) {
  return ent.mag <= VISIBLE_MAG;
}

function renderRow(ent) {
  return "ROW id=" + ent.oid + " name=" + ent.name + " kind=" + ent.kind
    + " ra=" + ent.ra + " dec=" + ent.dec + " mag=" + ent.mag;
}

function emptyCounts() {
  const counts = {};
  for (const kind of KIND_ORDER) {
    counts[kind] = 0;
  }
  return counts;
}

module.exports = {
  KIND_ORDER, RA_MIN, RA_MAX, DEC_MIN, DEC_MAX, MAG_MIN, MAG_MAX,
  VISIBLE_MAG, OUTLIER_DELTA, REGISTER_KEYS, UPDATE_FIELDS,
  checkInvariants, buildEntity, decodeField, applyField, isVisible,
  renderRow, emptyCounts,
};
