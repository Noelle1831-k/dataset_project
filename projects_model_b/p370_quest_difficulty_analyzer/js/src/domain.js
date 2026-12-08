"use strict";

const LIMITS = {
  tier: [1, 5], enemy: [0, 1000], skills: [0, 20], time: [0, 600],
};
const STAT_FIELDS = ["tier", "enemy", "skills", "time"];

class DomainError extends Error {
  constructor(code, message) {
    super(message);
    this.name = "DomainError";
    this.code = code;
  }
}

function validId(raw) {
  return typeof raw === "string" && /^[a-z][a-z0-9_-]{0,23}$/.test(raw);
}

function requireInt(name, raw) {
  let value;
  if (typeof raw === "number" && Number.isInteger(raw)) {
    value = raw;
  } else if (typeof raw === "string" && /^[0-9]{1,9}$/.test(raw)) {
    value = parseInt(raw, 10);
  } else {
    throw new DomainError("BAD_ARG", `${name} must be an integer`);
  }
  if (value > 1000000) throw new DomainError("BAD_ARG", "integer too large");
  const [low, high] = LIMITS[name];
  if (value < low || value > high) {
    throw new DomainError("RANGE", `${name} outside ${low}..${high}`);
  }
  return value;
}

function createQuest(values) {
  return {
    values: { ...values },
    qid() { return this.values.id; },
    score() {
      const v = this.values;
      const raw = 1000 + (v.tier - 1) * 600 + v.enemy * 4 + v.skills * 260 + v.time * 5;
      return Math.min(raw, 10000);
    },
    band() {
      const score = this.score();
      if (score < 3500) return "easy";
      if (score < 5500) return "moderate";
      if (score < 7500) return "hard";
      return "brutal";
    },
    alert() { return this.score() >= 8000 ? "yes" : "no"; },
    withChanges(changes) { return createQuest({ ...this.values, ...changes }); },
    snapshot() { return { ...this.values }; },
    line() {
      const v = this.values;
      return `QUEST id=${v.id} tier=${v.tier} enemy=${v.enemy} skills=${v.skills} ` +
        `time=${v.time} score=${this.score()} band=${this.band()} alert=${this.alert()}`;
    },
  };
}

function buildQuest(fields, changes = {}) {
  if (!validId(fields.id) && !validId(changes.id)) {
    throw new DomainError("BAD_ARG", "invalid quest id");
  }
  const source = { ...fields, ...changes };
  const values = { id: source.id };
  for (const name of STAT_FIELDS) {
    if (!Object.prototype.hasOwnProperty.call(source, name)) {
      throw new DomainError("BAD_ARG", `missing ${name}`);
    }
    values[name] = requireInt(name, source[name]);
  }
  return createQuest(values);
}

module.exports = { LIMITS, STAT_FIELDS, DomainError, validId, requireInt, createQuest, buildQuest };
