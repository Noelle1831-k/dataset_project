"use strict";

const { FIELDS, LIMITS, LANGS, classify, efficiency, createRecord, cloneRecord } = require("./domain");
const { TokenError, decodeInt, requireField, requireChoice } = require("./lexer");

function rejectExtra(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new TokenError("BAD_ARG");
  }
}

function createEngine(registry, journal) {
  function fail(code) {
    return { ok: false, code, lines: [] };
  }

  function safe(handler) {
    return function wrapped(fields) {
      try {
        return { ok: true, code: null, lines: handler(fields) };
      } catch (err) {
        if (err instanceof TokenError) return fail(err.code);
        return fail("BAD_ARG");
      }
    };
  }

  const register = safe((fields) => {
    rejectExtra(fields, ["id", "lang", "time", "space", "loops", "depth"]);
    const rid = decodeInt(requireField(fields, "id"), LIMITS.id[0], LIMITS.id[1]);
    const lang = requireChoice(fields, "lang", LANGS);
    const time = decodeInt(requireField(fields, "time"), LIMITS.time[0], LIMITS.time[1]);
    const space = decodeInt(requireField(fields, "space"), LIMITS.space[0], LIMITS.space[1]);
    const loops = decodeInt(requireField(fields, "loops"), LIMITS.loops[0], LIMITS.loops[1]);
    const depth = decodeInt(requireField(fields, "depth"), LIMITS.depth[0], LIMITS.depth[1]);
    if (registry.contains(rid)) throw new TokenError("DUPLICATE");
    const record = createRecord(rid, lang, time, space, loops, depth, registry.nextSeq());
    registry.add(record);
    journal.push("REGISTER", rid, null, record);
    registry.bump();
    return ["OK REGISTER " + rid + " eff=" + efficiency(record) +
      " class=" + classify(record.time) + " seq=" + record.seq];
  });

  const update = safe((fields) => {
    rejectExtra(fields, ["id", "field", "value"]);
    const rid = decodeInt(requireField(fields, "id"), LIMITS.id[0], LIMITS.id[1]);
    const name = requireField(fields, "field").toLowerCase();
    if (!FIELDS.includes(name)) throw new TokenError("IMMUTABLE");
    const record = registry.get(rid);
    if (record === null) throw new TokenError("NOT_FOUND");
    const value = decodeInt(requireField(fields, "value"), LIMITS[name][0], LIMITS[name][1]);
    const before = cloneRecord(record);
    record[name] = value;
    journal.push("UPDATE", rid, before, record);
    registry.bump();
    return ["OK UPDATE " + rid + " " + name + "=" + value + " eff=" + efficiency(record)];
  });

  const remove = safe((fields) => {
    rejectExtra(fields, ["id"]);
    const rid = decodeInt(requireField(fields, "id"), LIMITS.id[0], LIMITS.id[1]);
    const record = registry.get(rid);
    if (record === null) throw new TokenError("NOT_FOUND");
    const before = cloneRecord(record);
    registry.remove(rid);
    journal.push("REMOVE", rid, before, null);
    registry.bump();
    return ["OK REMOVE " + rid];
  });

  const rollback = safe((fields) => {
    rejectExtra(fields, ["n"]);
    const limit = decodeInt(requireField(fields, "n"), 1, 1000);
    if (journal.depth() === 0) throw new TokenError("JOURNAL_EMPTY");
    const undone = journal.rollback(registry, limit);
    return ["OK ROLLBACK undone=" + undone + " size=" + journal.depth()];
  });

  return { register, update, remove, rollback };
}

module.exports = { createEngine };
