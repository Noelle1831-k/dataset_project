"use strict";

const { parseIdentifier, parseInteger, parseName, fail } = require("./lexer");

const KINDS = Object.freeze(["STAR", "PLANET", "GALAXY", "NEBULA"]);
const LIMITS = Object.freeze({ magnitude: [0, 3000], ra: [0, 35999], dec: [-9000, 9000] });
const FIELDS = Object.freeze(["kind", "magnitude", "ra", "dec", "constellation"]);

function validKind(text) {
  const kind = String(text).toUpperCase();
  if (!KINDS.includes(kind)) fail("BAD_VALUE");
  return kind;
}

function makeObject(fields) {
  if (fields.length !== 6) fail("SYNTAX");
  return {
    id: parseIdentifier(fields[0]),
    kind: validKind(fields[1]),
    magnitude: parseInteger(fields[2], 0, 3000),
    ra: parseInteger(fields[3], 0, 35999),
    dec: parseInteger(fields[4], -9000, 9000),
    constellation: parseName(fields[5], true, 20),
  };
}

function decodeField(key, raw) {
  if (key === "kind") return validKind(raw);
  if (key === "constellation") return parseName(raw, true, 20);
  if (Object.prototype.hasOwnProperty.call(LIMITS, key)) {
    const [low, high] = LIMITS[key];
    return parseInteger(raw, low, high);
  }
  return fail("BAD_FIELD");
}

function applyFields(object, changes) {
  if (changes.length === 0) fail("SYNTAX");
  const normalized = {};
  for (const [key, raw] of changes) {
    if (!FIELDS.includes(key)) fail("BAD_FIELD");
    normalized[key] = decodeField(key, raw);
  }
  return { ...object, ...normalized };
}

module.exports = { KINDS, LIMITS, FIELDS, validKind, makeObject, decodeField, applyFields };
