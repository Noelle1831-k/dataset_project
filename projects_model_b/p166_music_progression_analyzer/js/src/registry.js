"use strict";

const { EngineError } = require("./lexer");

function createRegistry() {
  const state = { tracks: Object.create(null), version: 0 };
  return {
    get version() { return state.version; },
    set version(value) { state.version = value; },
    find(ident) { return state.tracks[ident]; },
    insert(track) {
      if (state.tracks[track.ident]) throw new EngineError("DUPLICATE_ID");
      state.tracks[track.ident] = track;
    },
    replace(track) {
      if (!state.tracks[track.ident]) throw new EngineError("NOT_FOUND");
      state.tracks[track.ident] = track;
    },
    remove(ident) {
      if (!state.tracks[ident]) throw new EngineError("NOT_FOUND");
      const removed = state.tracks[ident];
      delete state.tracks[ident];
      return removed;
    },
    count() { return Object.keys(state.tracks).length; },
    values() {
      return Object.keys(state.tracks).sort().map((key) => state.tracks[key]);
    },
    snapshot() {
      return { version: state.version, tracks: Object.assign(Object.create(null), state.tracks) };
    },
    restore(snapshot) {
      state.version = snapshot.version;
      state.tracks = Object.assign(Object.create(null), snapshot.tracks);
    },
    counters() {
      let major = 0;
      let minor = 0;
      for (const track of Object.values(state.tracks)) {
        if (track.mode === "major") major += 1;
        else minor += 1;
      }
      return { major, minor };
    },
  };
}

module.exports = { createRegistry };
