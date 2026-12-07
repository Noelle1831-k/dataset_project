"use strict";

const { fail } = require("./lexer");

const FIELDS = Object.freeze([
  "PHYSICS", "CHEMISTRY", "BIOLOGY", "ASTRONOMY", "ECOLOGY", "NEUROSCIENCE",
]);
const FIELD_SET = new Set(FIELDS);
const SORTS = Object.freeze(["score", "id", "depth", "difficulty"]);
const ID_PATTERN = /^[A-Za-z0-9][A-Za-z0-9_-]{0,15}$/;
const TITLE_PATTERN = /^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/;

function computeScore(depth, difficulty) {
  return 150 + depth * 30 + (100 - difficulty) * 2;
}

function normalizeId(raw) {
  if (typeof raw !== "string" || !ID_PATTERN.test(raw)) fail("BAD_ARG");
  return raw.toUpperCase();
}

function normalizeTitle(raw) {
  if (typeof raw !== "string" || !TITLE_PATTERN.test(raw)) fail("BAD_ARG");
  return raw;
}

function normalizeField(raw) {
  if (typeof raw !== "string") fail("FIELD");
  const field = raw.toUpperCase();
  if (!FIELD_SET.has(field)) fail("FIELD");
  return field;
}

function decodeDifficulty(raw) {
  if (typeof raw !== "string" || !/^[1-9][0-9]*$/.test(raw)) fail("BAD_ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < 1 || value > 100) fail("BAD_ARG");
  return value;
}

function decodeDepth(raw) {
  if (typeof raw !== "string" || !/^[1-9][0-9]*$/.test(raw)) fail("BAD_ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < 1 || value > 8) fail("BAD_ARG");
  return value;
}

function makeConcept(rawId, rawField, rawDifficulty, rawDepth, rawTitle, seq) {
  const conceptId = normalizeId(rawId);
  const fieldName = normalizeField(rawField);
  const difficulty = decodeDifficulty(rawDifficulty);
  const depth = decodeDepth(rawDepth);
  const title = normalizeTitle(rawTitle);
  return Object.freeze({
    conceptId, fieldName, difficulty, depth, title, seq,
    score: computeScore(depth, difficulty),
  });
}

function withUpdates(concept, pairs) {
  if (Object.keys(pairs).length === 0) fail("ARGS");
  const fieldName = Object.prototype.hasOwnProperty.call(pairs, "field")
    ? normalizeField(pairs.field) : concept.fieldName;
  const difficulty = Object.prototype.hasOwnProperty.call(pairs, "difficulty")
    ? decodeDifficulty(pairs.difficulty) : concept.difficulty;
  const depth = Object.prototype.hasOwnProperty.call(pairs, "depth")
    ? decodeDepth(pairs.depth) : concept.depth;
  const title = Object.prototype.hasOwnProperty.call(pairs, "title")
    ? normalizeTitle(pairs.title) : concept.title;
  return Object.freeze({
    conceptId: concept.conceptId, fieldName, difficulty, depth, title,
    seq: concept.seq, score: computeScore(depth, difficulty),
  });
}

module.exports = {
  FIELDS, FIELD_SET, SORTS, computeScore, normalizeId, normalizeTitle,
  normalizeField, decodeDifficulty, decodeDepth, makeConcept, withUpdates,
};
