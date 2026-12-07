"use strict";

const {
  MAX_FILES, MAX_RISK, MAX_SIZE, MAX_JOURNAL, STATUS_INFECTED,
  baseStatus, makeRecord, statusOf,
} = require("./domain");
const { parseId, parseMode, parsePath, parseUint } = require("./lexer");

const FIELDS = ["size", "risk", "path", "quarantine"];
const ATTRIBUTES = { size: "sizeKb", risk: "risk", path: "path", quarantine: "quarantine" };

function fail(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function pass(line) {
  return { ok: true, lines: [line] };
}

function createEngine(registry, journal) {
  function decode(field, token) {
    if (field === "path") {
      const path = parsePath(token);
      return path === null ? null : { value: path, shown: path };
    }
    if (field === "size") {
      const sizeKb = parseUint(token, 1, MAX_SIZE);
      return sizeKb === null ? null : { value: sizeKb, shown: String(sizeKb) };
    }
    if (field === "risk") {
      const risk = parseUint(token, 0, MAX_RISK);
      return risk === null ? null : { value: risk, shown: String(risk) };
    }
    const flag = parseUint(token, 0, 1);
    return flag === null ? null : { value: flag, shown: String(flag) };
  }

  function register(args) {
    if (args.length !== 4) return fail("SYNTAX");
    const rid = parseId(args[0]);
    const path = parsePath(args[1]);
    if (rid === null || path === null) return fail("ARG");
    const sizeKb = parseUint(args[2], 1, MAX_SIZE);
    const risk = parseUint(args[3], 0, MAX_RISK);
    if (sizeKb === null || risk === null) return fail("BOUNDS");
    if (registry.has(rid)) return fail("DUP");
    if (registry.size() >= MAX_FILES) return fail("LIMIT");
    const record = makeRecord(rid, path, sizeKb, risk);
    journal.record(registry.snapshot());
    registry.insert(record);
    return pass("OK REGISTER " + rid + " " + statusOf(record));
  }

  function remove(args) {
    if (args.length !== 1) return fail("SYNTAX");
    const rid = parseId(args[0]);
    if (rid === null) return fail("ARG");
    if (!registry.has(rid)) return fail("NOTFOUND");
    journal.record(registry.snapshot());
    registry.remove(rid);
    return pass("OK REMOVE " + rid);
  }

  function update(args) {
    if (args.length !== 3) return fail("SYNTAX");
    const rid = parseId(args[0]);
    const field = parseMode(args[1], FIELDS);
    if (rid === null || field === null) return fail("ARG");
    const record = registry.get(rid);
    if (record === undefined) return fail("NOTFOUND");
    const decoded = decode(field, args[2]);
    if (decoded === null) {
      const numeric = field === "size" || field === "risk" || field === "quarantine";
      return fail(numeric ? "BOUNDS" : "ARG");
    }
    const attr = ATTRIBUTES[field];
    if (field === "quarantine" && decoded.value === 1 && baseStatus(record.risk) !== STATUS_INFECTED) {
      return fail("QUARANTINE");
    }
    if (record[attr] === decoded.value) return fail("NOCHANGE");
    journal.record(registry.snapshot());
    record[attr] = decoded.value;
    return pass("OK UPDATE " + rid + " " + field + " " + decoded.shown + " " + statusOf(record));
  }

  function rollback(args) {
    if (args.length !== 1) return fail("SYNTAX");
    const steps = parseUint(args[0], 1, MAX_JOURNAL);
    if (steps === null) return fail("BOUNDS");
    if (steps > journal.depth()) return fail("JOURNAL");
    journal.restoreInto(registry, steps);
    return pass(journal.describe(steps, registry.size()));
  }

  function execute(verb, args) {
    if (verb === "REGISTER") return register(args);
    if (verb === "UPDATE") return update(args);
    if (verb === "REMOVE") return remove(args);
    if (verb === "ROLLBACK") return rollback(args);
    return fail("UNKNOWN");
  }

  return { register, remove, update, rollback, execute };
}

module.exports = { createEngine };
