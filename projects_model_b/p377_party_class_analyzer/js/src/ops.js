"use strict";

const {
  FIELDS,
  ROLES,
  buildMember,
  memberLine,
  normalizeClass,
  readField,
  totalOf,
  withStat,
} = require("./domain");
const { decodeInt, parsePairs } = require("./lexer");
const { filterMembers, bestParty, PARTY_MIN_SIZE, PARTY_MAX_SIZE } = require("./search");
const { reportLine } = require("./metrics");

const STAT_LOW = 0;
const STAT_HIGH = 100;
const STEP_LIMIT = 64;

const REGISTER_KEYS = new Set(["id", "class", "atk", "def", "sup"]);
const UPDATE_KEYS = new Set(["id", "field", "value"]);
const REMOVE_KEYS = new Set(["id"]);
const ROLLBACK_KEYS = new Set(["steps"]);
const PARTY_KEYS = new Set(["size", "min_atk", "min_sup"]);
const FILTER_KEYS = new Set(["class", "role", "min_atk", "max_atk"]);

function exactKeys(pairs, keys) {
  const names = Object.keys(pairs);
  if (names.length !== keys.size) {
    return false;
  }
  return names.every((name) => keys.has(name));
}

function createEngine(registry, journal) {
  function doRegister(tokens) {
    const parsed = parsePairs(tokens, REGISTER_KEYS);
    if (!parsed.ok) {
      return ["ERR " + parsed.error];
    }
    if (!exactKeys(parsed.pairs, REGISTER_KEYS)) {
      return ["ERR BAD_ARG"];
    }
    const pairs = parsed.pairs;
    const atk = decodeInt(pairs.atk, STAT_LOW, STAT_HIGH);
    const guard = decodeInt(pairs.def, STAT_LOW, STAT_HIGH);
    const sup = decodeInt(pairs.sup, STAT_LOW, STAT_HIGH);
    const built = buildMember(pairs.id, pairs.class, atk, guard, sup);
    if (!built.ok) {
      return ["ERR " + built.error];
    }
    const error = registry.add(built.member);
    if (error !== null) {
      return ["ERR " + error];
    }
    journal.record("REGISTER", null, built.member);
    return ["OK REGISTER id=" + built.member.ident + " total=" + totalOf(built.member)];
  }

  function doUpdate(tokens) {
    const parsed = parsePairs(tokens, UPDATE_KEYS);
    if (!parsed.ok) {
      return ["ERR " + parsed.error];
    }
    if (!exactKeys(parsed.pairs, UPDATE_KEYS)) {
      return ["ERR BAD_ARG"];
    }
    const pairs = parsed.pairs;
    const field = pairs.field.toLowerCase();
    if (!FIELDS.includes(field)) {
      return ["ERR BAD_ARG"];
    }
    const member = registry.get(pairs.id);
    if (member === null) {
      return ["ERR NOT_FOUND"];
    }
    let value;
    if (field === "class") {
      value = normalizeClass(pairs.value);
      if (value === null) {
        return ["ERR BAD_VALUE"];
      }
    } else {
      value = decodeInt(pairs.value, STAT_LOW, STAT_HIGH);
      if (value === null) {
        return ["ERR BAD_ARG"];
      }
    }
    const updated = withStat(member, field, value);
    if (readField(updated, field) === readField(member, field)) {
      return ["OK UPDATE id=" + member.ident + " field=" + field + " value=" + value];
    }
    registry.replace(updated);
    journal.record("UPDATE", member, updated);
    return ["OK UPDATE id=" + updated.ident + " field=" + field + " value=" + value];
  }

  function doRemove(tokens) {
    const parsed = parsePairs(tokens, REMOVE_KEYS);
    if (!parsed.ok) {
      return ["ERR " + parsed.error];
    }
    if (!exactKeys(parsed.pairs, REMOVE_KEYS)) {
      return ["ERR BAD_ARG"];
    }
    const member = registry.remove(parsed.pairs.id);
    if (member === null) {
      return ["ERR NOT_FOUND"];
    }
    journal.record("REMOVE", member, null);
    return ["OK REMOVE id=" + member.ident + " total=" + registry.size()];
  }

  function doRollback(tokens) {
    const parsed = parsePairs(tokens, ROLLBACK_KEYS);
    if (!parsed.ok) {
      return ["ERR " + parsed.error];
    }
    let steps = 1;
    if (Object.prototype.hasOwnProperty.call(parsed.pairs, "steps")) {
      steps = decodeInt(parsed.pairs.steps, 1, STEP_LIMIT);
      if (steps === null) {
        return ["ERR BAD_ARG"];
      }
    }
    if (journal.isEmpty()) {
      return ["ERR JOURNAL_EMPTY"];
    }
    const undone = journal.undo(registry, steps);
    return [
      "ROLLBACK undone=" + undone.done + " depth=" + journal.depth() + " last=" + undone.last,
    ];
  }

  function doParty(tokens) {
    const parsed = parsePairs(tokens, PARTY_KEYS);
    if (!parsed.ok) {
      return ["ERR " + parsed.error];
    }
    if (!Object.prototype.hasOwnProperty.call(parsed.pairs, "size")) {
      return ["ERR BAD_ARG"];
    }
    const size = decodeInt(parsed.pairs.size, PARTY_MIN_SIZE, PARTY_MAX_SIZE);
    if (size === null) {
      return ["ERR BAD_ARG"];
    }
    let minAtk = null;
    if (Object.prototype.hasOwnProperty.call(parsed.pairs, "min_atk")) {
      minAtk = decodeInt(parsed.pairs.min_atk, STAT_LOW, STAT_HIGH);
      if (minAtk === null) {
        return ["ERR BAD_ARG"];
      }
    }
    let minSup = null;
    if (Object.prototype.hasOwnProperty.call(parsed.pairs, "min_sup")) {
      minSup = decodeInt(parsed.pairs.min_sup, STAT_LOW, STAT_HIGH);
      if (minSup === null) {
        return ["ERR BAD_ARG"];
      }
    }
    let candidates = filterMembers(registry.members(), null, null, minAtk, null);
    if (minSup !== null) {
      candidates = candidates.filter((member) => member.sup >= minSup);
    }
    const picked = bestParty(candidates, size);
    if (picked.error !== null) {
      return ["ERR " + picked.error];
    }
    return ["OK PARTY size=" + size + " score=" + picked.score + " ids=" + picked.ids.join(",")];
  }

  function doFilter(tokens) {
    const parsed = parsePairs(tokens, FILTER_KEYS);
    if (!parsed.ok) {
      return ["ERR " + parsed.error];
    }
    const pairs = parsed.pairs;
    let klass = null;
    if (Object.prototype.hasOwnProperty.call(pairs, "class")) {
      klass = normalizeClass(pairs.class);
      if (klass === null) {
        return ["ERR BAD_VALUE"];
      }
    }
    let role = null;
    if (Object.prototype.hasOwnProperty.call(pairs, "role")) {
      role = pairs.role.toLowerCase();
      if (!ROLES.includes(role)) {
        return ["ERR BAD_VALUE"];
      }
    }
    let low = null;
    let high = null;
    if (Object.prototype.hasOwnProperty.call(pairs, "min_atk")) {
      low = decodeInt(pairs.min_atk, STAT_LOW, STAT_HIGH);
      if (low === null) {
        return ["ERR BAD_ARG"];
      }
    }
    if (Object.prototype.hasOwnProperty.call(pairs, "max_atk")) {
      high = decodeInt(pairs.max_atk, STAT_LOW, STAT_HIGH);
      if (high === null) {
        return ["ERR BAD_ARG"];
      }
    }
    if (low !== null && high !== null && low > high) {
      return ["ERR BAD_ARG"];
    }
    const selected = filterMembers(registry.members(), klass, role, low, high);
    const lines = ["FILTER count=" + selected.length];
    for (const member of selected) {
      lines.push(memberLine(member));
    }
    return lines;
  }

  function execute(command, tokens) {
    if (command === "REGISTER") {
      return { lines: doRegister(tokens), stop: false };
    }
    if (command === "UPDATE") {
      return { lines: doUpdate(tokens), stop: false };
    }
    if (command === "REMOVE") {
      return { lines: doRemove(tokens), stop: false };
    }
    if (command === "ROLLBACK") {
      return { lines: doRollback(tokens), stop: false };
    }
    if (command === "PARTY") {
      return { lines: doParty(tokens), stop: false };
    }
    if (command === "FILTER") {
      return { lines: doFilter(tokens), stop: false };
    }
    if (command === "REPORT") {
      if (tokens.length > 0) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      return { lines: [reportLine(registry)], stop: false };
    }
    if (command === "EXIT" || command === "QUIT") {
      return { lines: ["BYE"], stop: true };
    }
    return { lines: ["ERR UNKNOWN_COMMAND"], stop: false };
  }

  return { execute };
}

module.exports = { createEngine };
