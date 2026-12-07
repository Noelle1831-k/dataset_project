"use strict";

const { DomainError, buildTrack, computeProfile, KEYS } = require("./domain");
const { rejectUnknown, readInt, readToken, toPairs, validateId } = require("./lexer");

const MUTABLE_FIELDS = ["tempo", "key", "instr", "harm", "loud"];
const REGISTER_KEYS = ["id", "tempo", "key", "instr", "harm", "loud"];
const UPDATE_KEYS = ["id", "tempo", "key", "instr", "harm", "loud"];
const REMOVE_KEYS = ["id"];
const ROLLBACK_KEYS = ["steps"];

function createOps(registry, journal) {
  function readIdent(pairs) {
    if (!("id" in pairs) || !validateId(pairs.id)) {
      return { ok: false, value: "" };
    }
    return { ok: true, value: pairs.id };
  }

  function register(tokens) {
    const pairs = toPairs(tokens);
    if (pairs === null || !rejectUnknown(pairs, REGISTER_KEYS)) {
      return ["ERR SYNTAX"];
    }
    const ident = readIdent(pairs);
    if (!ident.ok) {
      return ["ERR ARG"];
    }
    const tempo = readInt(pairs, "tempo", 200, 3000, true);
    const key = readToken(pairs, "key", KEYS, true);
    const instr = readInt(pairs, "instr", 0, 10000, true);
    const harm = readInt(pairs, "harm", 0, 10000, true);
    const loud = readInt(pairs, "loud", 0, 10000, true);
    if (!tempo.ok || !key.ok || !instr.ok || !harm.ok || !loud.ok) {
      return ["ERR ARG"];
    }
    let track;
    try {
      track = buildTrack(ident.value, tempo.value, key.value, instr.value, harm.value, loud.value);
    } catch (error) {
      if (error instanceof DomainError) {
        return [error.code];
      }
      return ["ERR ARG"];
    }
    const status = registry.add(track);
    if (status === "DUP") {
      return ["ERR DUP"];
    }
    if (status === "LIMIT") {
      return ["ERR LIMIT"];
    }
    journal.push("REGISTER", ident.value, track);
    const profile = computeProfile(track);
    return ["OK REGISTER " + ident.value + " " + profile.descriptor + " score=" + profile.score];
  }

  function update(tokens) {
    const pairs = toPairs(tokens);
    if (pairs === null || !rejectUnknown(pairs, UPDATE_KEYS)) {
      return ["ERR SYNTAX"];
    }
    const ident = readIdent(pairs);
    if (!ident.ok) {
      return ["ERR ARG"];
    }
    const present = MUTABLE_FIELDS.filter((field) => field in pairs);
    if (present.length === 0) {
      return ["ERR ARG"];
    }
    const tempo = readInt(pairs, "tempo", 200, 3000, false);
    const key = readToken(pairs, "key", KEYS, false);
    const instr = readInt(pairs, "instr", 0, 10000, false);
    const harm = readInt(pairs, "harm", 0, 10000, false);
    const loud = readInt(pairs, "loud", 0, 10000, false);
    if (!tempo.ok || !key.ok || !instr.ok || !harm.ok || !loud.ok) {
      return ["ERR ARG"];
    }
    const track = registry.get(ident.value);
    if (track === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const nextTempo = "tempo" in pairs ? tempo.value : track.tempo;
    const nextKey = "key" in pairs ? key.value : track.key;
    const nextInstr = "instr" in pairs ? instr.value : track.instr;
    const nextHarm = "harm" in pairs ? harm.value : track.harm;
    const nextLoud = "loud" in pairs ? loud.value : track.loud;
    let fresh;
    try {
      fresh = buildTrack(ident.value, nextTempo, nextKey, nextInstr, nextHarm, nextLoud);
    } catch (error) {
      return [error instanceof DomainError ? error.code : "ERR ARG"];
    }
    journal.push("UPDATE", ident.value, track);
    registry.put(fresh);
    const profile = computeProfile(fresh);
    return ["OK UPDATE " + ident.value + " " + profile.descriptor + " score=" + profile.score];
  }

  function remove(tokens) {
    const pairs = toPairs(tokens);
    if (pairs === null || !rejectUnknown(pairs, REMOVE_KEYS)) {
      return ["ERR SYNTAX"];
    }
    const ident = readIdent(pairs);
    if (!ident.ok) {
      return ["ERR ARG"];
    }
    const track = registry.get(ident.value);
    if (track === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.push("REMOVE", ident.value, track);
    registry.remove(ident.value);
    return ["OK REMOVE " + ident.value];
  }

  function rollback(tokens) {
    const pairs = toPairs(tokens);
    if (pairs === null || !rejectUnknown(pairs, ROLLBACK_KEYS)) {
      return ["ERR SYNTAX"];
    }
    const steps = readInt(pairs, "steps", 1, 64, false);
    if (!steps.ok) {
      return ["ERR ARG"];
    }
    const count = "steps" in pairs ? steps.value : 1;
    if (journal.isEmpty()) {
      return ["ERR EMPTY"];
    }
    let applied = 0;
    while (applied < count) {
      const entry = journal.pop();
      if (entry === undefined) {
        break;
      }
      if (entry.kind === "REGISTER") {
        registry.remove(entry.id);
      } else {
        registry.put(entry.snapshot);
      }
      registry.noteRollback();
      applied += 1;
    }
    return ["OK ROLLBACK applied=" + applied + " remaining=" + journal.size()];
  }

  return { register, update, remove, rollback };
}

module.exports = { MUTABLE_FIELDS, createOps };
