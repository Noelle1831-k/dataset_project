"use strict";

const lexer = require("./lexer");

const THEMES = ["adventure", "culture", "cuisine", "nature", "wellness"];
const STATUS_ACTIVE = "active";
const STATUS_PAUSED = "paused";
const STATUSES = [STATUS_ACTIVE, STATUS_PAUSED];
const BP = 10000;
const DURATION_MAX = 100000;
const COST_MAX = 10000000;
const SLOTS_MAX = 10000;
const GUESTS_MAX = 20;
const REGISTER_FIELDS = ["id", "name", "theme", "duration", "cost", "region", "slots"];
const UPDATE_FIELDS = ["cost", "slots", "status", "duration"];

function createExperience(values) {
  // Validate a REGISTER field map and build a fresh catalog entity.
  for (const key of values.keys()) {
    if (!REGISTER_FIELDS.includes(key)) {
      throw lexer.fail("EXTRA_ARG");
    }
  }
  for (const key of REGISTER_FIELDS) {
    if (!values.has(key)) {
      throw lexer.fail("BAD_FIELD");
    }
  }
  const ident = lexer.parseWord(values.get("id"), 1, 32, lexer.ID_ALPHABET, "BAD_ID");
  const name = lexer.parseWord(values.get("name"), 1, 40, lexer.WORD_ALPHABET, "BAD_FIELD");
  const region = lexer.parseWord(values.get("region"), 1, 24, lexer.WORD_ALPHABET, "BAD_FIELD");
  const theme = lexer.parseChoice(values.get("theme"), THEMES, "BAD_THEME");
  const duration = lexer.parseRange(values.get("duration"), 1, DURATION_MAX);
  const cost = lexer.parseRange(values.get("cost"), 0, COST_MAX);
  const slots = lexer.parseRange(values.get("slots"), 0, SLOTS_MAX);
  return {
    ident,
    name,
    theme,
    duration,
    cost,
    region,
    slots,
    status: STATUS_ACTIVE,
    ratingSum: 0,
    ratingCount: 0,
    revenue: 0,
    bookings: 0,
  };
}

function ratingBp(exp) {
  // Average review score in basis points, floored when not exact.
  if (exp.ratingCount === 0) {
    return 0;
  }
  return Math.floor((exp.ratingSum * BP) / exp.ratingCount);
}

function isActive(exp) {
  return exp.status === STATUS_ACTIVE;
}

function applyBooking(exp, guests) {
  // Consume slots, accumulate revenue and return the integer total.
  const total = exp.cost * guests;
  exp.slots -= guests;
  exp.revenue += total;
  exp.bookings += 1;
  return total;
}

function addReview(exp, rating) {
  exp.ratingSum += rating;
  exp.ratingCount += 1;
  return ratingBp(exp);
}

function snapshotOf(exp) {
  // Capture every mutable field for journal replay.
  return [exp.ident, exp.name, exp.theme, exp.duration, exp.cost, exp.region,
    exp.slots, exp.status, exp.ratingSum, exp.ratingCount, exp.revenue, exp.bookings];
}

function restoreExperience(snapshot) {
  return {
    ident: snapshot[0],
    name: snapshot[1],
    theme: snapshot[2],
    duration: snapshot[3],
    cost: snapshot[4],
    region: snapshot[5],
    slots: snapshot[6],
    status: snapshot[7],
    ratingSum: snapshot[8],
    ratingCount: snapshot[9],
    revenue: snapshot[10],
    bookings: snapshot[11],
  };
}

function validateUpdate(key, raw) {
  // Type-check one UPDATE assignment and return its canonical value.
  if (key === "cost") {
    return lexer.parseRange(raw, 0, COST_MAX);
  }
  if (key === "slots") {
    return lexer.parseRange(raw, 0, SLOTS_MAX);
  }
  if (key === "duration") {
    return lexer.parseRange(raw, 1, DURATION_MAX);
  }
  if (key === "status") {
    return lexer.parseChoice(raw, STATUSES, "BAD_STATUS");
  }
  throw lexer.fail("BAD_FIELD");
}

module.exports = {
  THEMES,
  STATUS_ACTIVE,
  STATUS_PAUSED,
  STATUSES,
  BP,
  DURATION_MAX,
  COST_MAX,
  SLOTS_MAX,
  GUESTS_MAX,
  REGISTER_FIELDS,
  UPDATE_FIELDS,
  createExperience,
  ratingBp,
  isActive,
  applyBooking,
  addReview,
  snapshotOf,
  restoreExperience,
  validateUpdate,
};
