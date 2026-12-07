"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

const REGISTER_KEYS = ["match", "sport", "home", "away"];
const RECORD_KEYS = ["match", "goals", "assists", "minutes"];
const UPDATE_KEYS = ["match", "field", "value", "mode"];
const REMOVE_KEYS = ["match"];

function fail(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function missing(pairs, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      return true;
    }
  }
  return false;
}

function register(reg, jrn, pairs) {
  const bad = lexer.rejectUnknownKeys(pairs, REGISTER_KEYS);
  if (bad) {
    return fail(bad);
  }
  if (missing(pairs, REGISTER_KEYS)) {
    return fail("MISSING_FIELD");
  }
  if (!lexer.validId(pairs.match)) {
    return fail("BAD_ARG");
  }
  const sport = lexer.normalizeWord(pairs.sport);
  const home = lexer.normalizeWord(pairs.home);
  const away = lexer.normalizeWord(pairs.away);
  if (!lexer.validWord(sport) || !lexer.validWord(home) || !lexer.validWord(away)) {
    return fail("BAD_ARG");
  }
  const matchId = lexer.normalizeId(pairs.match);
  if (reg.has(matchId)) {
    return fail("DUPLICATE_ID");
  }
  jrn.push(reg.snapshotOf(matchId));
  reg.add(domain.buildMatch(matchId, sport, home, away));
  return {
    ok: true,
    lines: ["OK REGISTERED " + matchId + " sport=" + sport +
      " home=" + home + " away=" + away],
  };
}

function record(reg, jrn, pairs) {
  const bad = lexer.rejectUnknownKeys(pairs, RECORD_KEYS);
  if (bad) {
    return fail(bad);
  }
  if (missing(pairs, RECORD_KEYS)) {
    return fail("MISSING_FIELD");
  }
  if (!lexer.validId(pairs.match)) {
    return fail("BAD_ARG");
  }
  const values = {};
  for (const field of domain.METRIC_FIELDS) {
    const val = lexer.decodeInt(pairs[field]);
    if (val === null) {
      return fail("BAD_INT");
    }
    if (val < 0 || val > domain.FIELD_LIMITS[field]) {
      return fail("RANGE");
    }
    values[field] = val;
  }
  const matchId = lexer.normalizeId(pairs.match);
  const match = reg.get(matchId);
  if (match === undefined) {
    return fail("NOT_FOUND");
  }
  if (domain.isRecorded(match)) {
    return fail("STATE_CONFLICT");
  }
  jrn.push(reg.snapshotOf(matchId));
  for (const field of domain.METRIC_FIELDS) {
    domain.applyMetric(match, field, values[field]);
  }
  const score = domain.performanceScore(match);
  return {
    ok: true,
    lines: ["OK RECORDED " + matchId + " goals=" + values.goals +
      " assists=" + values.assists + " minutes=" + values.minutes +
      " score=" + score],
  };
}

function update(reg, jrn, pairs) {
  const bad = lexer.rejectUnknownKeys(pairs, UPDATE_KEYS);
  if (bad) {
    return fail(bad);
  }
  if (missing(pairs, ["match", "field", "value"])) {
    return fail("MISSING_FIELD");
  }
  if (!lexer.validId(pairs.match)) {
    return fail("BAD_ARG");
  }
  const field = pairs.field.toLowerCase();
  if (!domain.METRIC_FIELDS.includes(field)) {
    return fail("UNKNOWN_FIELD");
  }
  const value = lexer.decodeInt(pairs.value);
  if (value === null) {
    return fail("BAD_INT");
  }
  const mode = (pairs.mode || "set").toLowerCase();
  if (mode !== "set" && mode !== "delta") {
    return fail("BAD_ARG");
  }
  const matchId = lexer.normalizeId(pairs.match);
  const match = reg.get(matchId);
  if (match === undefined) {
    return fail("NOT_FOUND");
  }
  if (!domain.isRecorded(match)) {
    return fail("STATE_CONFLICT");
  }
  const limit = domain.FIELD_LIMITS[field];
  const newValue = mode === "delta" ? match[field] + value : value;
  if (newValue < 0 || newValue > limit) {
    return fail("RANGE");
  }
  jrn.push(reg.snapshotOf(matchId));
  match[field] = newValue;
  const score = domain.performanceScore(match);
  return {
    ok: true,
    lines: ["OK UPDATED " + matchId + " " + field + "=" + newValue + " score=" + score],
  };
}

function remove(reg, jrn, pairs) {
  const bad = lexer.rejectUnknownKeys(pairs, REMOVE_KEYS);
  if (bad) {
    return fail(bad);
  }
  if (missing(pairs, REMOVE_KEYS)) {
    return fail("MISSING_FIELD");
  }
  if (!lexer.validId(pairs.match)) {
    return fail("BAD_ARG");
  }
  const matchId = lexer.normalizeId(pairs.match);
  if (!reg.has(matchId)) {
    return fail("NOT_FOUND");
  }
  jrn.push(reg.snapshotOf(matchId));
  reg.remove(matchId);
  return { ok: true, lines: ["OK REMOVED " + matchId] };
}

module.exports = { register, record, update, remove };
