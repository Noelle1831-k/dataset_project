"use strict";

const { EngineError, parseInteger, rejectUnknown, requireArgs } = require("./lexer");
const { buildTrack, parseChords } = require("./domain");

const MUTATION_KEYS = new Set(["id", "key", "mode", "chords"]);
const has = (object, key) => Object.prototype.hasOwnProperty.call(object, key);

function sameChords(left, right) {
  if (left.length !== right.length) return false;
  for (let index = 0; index < left.length; index += 1) {
    if (left[index].root !== right[index].root || left[index].quality !== right[index].quality) {
      return false;
    }
  }
  return true;
}

function createOperationEngine(registry, journal) {
  return {
    define(args) {
      rejectUnknown(args, MUTATION_KEYS);
      requireArgs(args, ["id", "key", "mode", "chords"]);
      const chords = parseChords(args.chords);
      const track = buildTrack(args.id, args.key, args.mode, chords);
      if (registry.find(track.ident)) throw new EngineError("DUPLICATE_ID");
      journal.record(registry.snapshot());
      registry.insert(track);
      registry.version += 1;
      return [`DEFINE ok=1 id=${track.ident} version=${registry.version}`];
    },
    update(args) {
      rejectUnknown(args, MUTATION_KEYS);
      requireArgs(args, ["id"]);
      if (!has(args, "key") && !has(args, "mode") && !has(args, "chords")) {
        throw new EngineError("BAD_ARG");
      }
      const old = registry.find(args.id);
      if (!old) throw new EngineError("NOT_FOUND");
      const key = has(args, "key") ? args.key : old.key;
      const mode = has(args, "mode") ? args.mode : old.mode;
      const chords = has(args, "chords") ? parseChords(args.chords) : old.chords;
      const changed = key !== old.key || mode !== old.mode || !sameChords(chords, old.chords);
      if (!changed) {
        return [`UPDATE ok=1 id=${old.ident} changed=0 version=${registry.version}`];
      }
      const fresh = buildTrack(old.ident, key, mode, chords);
      journal.record(registry.snapshot());
      registry.replace(fresh);
      registry.version += 1;
      return [`UPDATE ok=1 id=${fresh.ident} changed=1 version=${registry.version}`];
    },
    remove(args) {
      rejectUnknown(args, new Set(["id"]));
      requireArgs(args, ["id"]);
      if (!registry.find(args.id)) throw new EngineError("NOT_FOUND");
      journal.record(registry.snapshot());
      registry.remove(args.id);
      registry.version += 1;
      return [`REMOVE ok=1 id=${args.id} version=${registry.version}`];
    },
    rollback(args) {
      rejectUnknown(args, new Set(["n"]));
      const steps = parseInteger(has(args, "n") ? args.n : "1", 1, 1000);
      if (!journal.canRollback(steps)) throw new EngineError("NO_HISTORY");
      const state = journal.rollback(registry, steps);
      return [`ROLLBACK ok=1 reverted=${steps} version=${state.version} tracks=${registry.count()}`];
    },
  };
}

module.exports = { createOperationEngine };
