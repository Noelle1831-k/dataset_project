"use strict";

const lexer = require("./lexer");

const ORBIT_MIN = 0;
const ORBIT_MAX = 100000;
const MASS_MIN = 1;
const MASS_MAX = 1000000;
const HAZARD_MIN = 0;
const HAZARD_MAX = 100;
const TIER_A = 75;
const TIER_B = 40;
const TIER_C = 15;
const MUTABLE_FIELDS = ["name", "kind", "orbit", "mass", "hazard"];

function bodyTier(hazard) {
  if (hazard >= TIER_A) {
    return "A";
  }
  if (hazard >= TIER_B) {
    return "B";
  }
  if (hazard >= TIER_C) {
    return "C";
  }
  return "D";
}

function bodyScore(body) {
  let orbitPart = Math.floor(body.orbit / 100);
  if (orbitPart > 1000) {
    orbitPart = 1000;
  }
  return body.hazard * 100 + Math.floor(body.mass / 1000) + orbitPart;
}

function createBody(bodyId, name, kind, orbit, mass, hazard) {
  const body = {
    bodyId: bodyId,
    name: name,
    kind: kind,
    orbit: orbit,
    mass: mass,
    hazard: hazard,
    tier: () => bodyTier(hazard),
    score: () => bodyScore(body),
    row: () => "ROW " + [bodyId, kind, orbit, mass, hazard].join(" "),
    line: () => "BODY " + [bodyId, kind, orbit, mass, hazard, bodyTier(hazard)].join(" "),
    copyWith: (field, value) => createBody(
      bodyId,
      field === "name" ? value : name,
      field === "kind" ? value : kind,
      field === "orbit" ? value : orbit,
      field === "mass" ? value : mass,
      field === "hazard" ? value : hazard
    )
  };
  return body;
}

function buildBody(args) {
  if (args.length !== 6) {
    throw new lexer.ProtocolError("ERR SYNTAX");
  }
  return createBody(
    lexer.decodeId(args[0]),
    lexer.decodeName(args[1]),
    lexer.decodeKind(args[2]),
    lexer.decodeInt(args[3], ORBIT_MIN, ORBIT_MAX),
    lexer.decodeInt(args[4], MASS_MIN, MASS_MAX),
    lexer.decodeInt(args[5], HAZARD_MIN, HAZARD_MAX)
  );
}

function decodeField(field) {
  if (!MUTABLE_FIELDS.includes(field)) {
    throw new lexer.ProtocolError("ERR BAD_FIELD");
  }
  return field;
}

function decodeFieldValue(field, raw) {
  if (field === "name") {
    return lexer.decodeName(raw);
  }
  if (field === "kind") {
    return lexer.decodeKind(raw);
  }
  if (field === "orbit") {
    return lexer.decodeInt(raw, ORBIT_MIN, ORBIT_MAX);
  }
  if (field === "mass") {
    return lexer.decodeInt(raw, MASS_MIN, MASS_MAX);
  }
  return lexer.decodeInt(raw, HAZARD_MIN, HAZARD_MAX);
}

module.exports = { createBody, buildBody, decodeField, decodeFieldValue, bodyTier };
