"use strict";

const {
  LexError, decodeInt, decodeName, requireKeys
} = require("./lexer");
const {
  MAX_KEYS, MAX_TRACKS, createKeyframe, createTrack
} = require("./domain");

const MUTATIONS = ["REGISTER", "KEYFRAME", "REMOVE", "ROLLBACK"];

function createOperations(registry, journal) {
  function register(args) {
    const track = createTrack(args);
    if (registry.find(track.name) !== undefined) {
      throw new LexError("DUPLICATE");
    }
    if (registry.count() >= MAX_TRACKS) {
      throw new LexError("LIMIT");
    }
    journal.record(registry);
    registry.add(track);
    return [`OK REGISTERED track=${track.name} fps=${track.fps} duration=${track.duration}`];
  }

  function keyframe(args) {
    requireKeys(args, ["track", "frame", "value", "easing"],
      ["track", "frame", "value", "easing"]);
    const track = registry.find(decodeName(args.track));
    if (track === undefined) {
      throw new LexError("NOT_FOUND");
    }
    const key = createKeyframe(args, track);
    if (track.keys.length >= MAX_KEYS) {
      throw new LexError("LIMIT");
    }
    journal.record(registry);
    registry.addKey(track, key);
    return [`OK KEYFRAME track=${track.name} frame=${key.frame} value=${key.value} ` +
      `easing=${key.easing} count=${track.keys.length}`];
  }

  function remove(args) {
    requireKeys(args, ["track", "frame"], ["track", "frame"]);
    const track = registry.find(decodeName(args.track));
    if (track === undefined) {
      throw new LexError("NOT_FOUND");
    }
    const frame = decodeInt(args.frame, 0, track.duration);
    if (!track.keys.some((key) => key.frame === frame)) {
      throw new LexError("NOT_FOUND");
    }
    journal.record(registry);
    registry.removeKey(track, frame);
    return [`OK REMOVED track=${track.name} frame=${frame} count=${track.keys.length}`];
  }

  function rollback(args) {
    requireKeys(args, ["n"], ["n"]);
    const n = decodeInt(args.n, 1, journal.capacity());
    if (!journal.rollback(n, registry)) {
      throw new LexError("ROLLBACK");
    }
    return [`OK ROLLBACK n=${n} tracks=${registry.count()}`];
  }

  function execute(command, args) {
    if (command === "REGISTER") {
      return register(args);
    }
    if (command === "KEYFRAME") {
      return keyframe(args);
    }
    if (command === "REMOVE") {
      return remove(args);
    }
    if (command === "ROLLBACK") {
      return rollback(args);
    }
    throw new LexError("UNKNOWN");
  }

  return { execute };
}

module.exports = { createOperations, MUTATIONS };
