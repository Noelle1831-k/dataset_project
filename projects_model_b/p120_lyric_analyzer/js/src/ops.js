"use strict";

const { ProtocolError, textArg, intArg, rejectUnknown } = require("./lexer");
const { makeSong } = require("./domain");

const REGISTER_FIELDS = ["id", "title", "artist", "genre", "bpm", "theme", "lyrics"];
const UPDATE_FIELDS = ["id", "title", "artist", "genre", "bpm", "theme", "lyrics"];

function createOperations(registry, journal) {
  function register(fields) {
    rejectUnknown(fields, REGISTER_FIELDS);
    const song = makeSong(fields);
    if (registry.has(song.sid)) {
      throw new ProtocolError("DUPLICATE");
    }
    if (registry.full()) {
      throw new ProtocolError("LIMIT");
    }
    journal.record(null, song.sid);
    registry.put(song);
    return ["OK REGISTER id=" + song.sid];
  }

  function update(fields) {
    rejectUnknown(fields, UPDATE_FIELDS);
    const sid = textArg(fields, "id", true, 20);
    if (Object.keys(fields).length === 1) {
      throw new ProtocolError("ARG");
    }
    const old = registry.get(sid);
    if (old === null) {
      throw new ProtocolError("NOT_FOUND");
    }
    const song = makeSong(fields, old);
    journal.record(old, sid);
    registry.put(song);
    return ["OK UPDATE id=" + sid];
  }

  function remove(fields) {
    rejectUnknown(fields, ["id"]);
    const sid = textArg(fields, "id", true, 20);
    const old = registry.get(sid);
    if (old === null) {
      throw new ProtocolError("NOT_FOUND");
    }
    journal.record(old, sid);
    registry.remove(sid);
    return ["OK REMOVE id=" + sid];
  }

  function rollback(fields) {
    rejectUnknown(fields, ["steps"]);
    const steps = intArg(fields, "steps", 1, 64);
    const result = journal.rollback(registry, steps);
    return ["OK ROLLBACK restored=" + result.restored + " remaining=" + result.remaining];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
