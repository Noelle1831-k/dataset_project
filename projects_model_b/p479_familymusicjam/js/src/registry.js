"use strict";

// Indexed track repository kept as an id map plus instrument tallies.

const { cloneTrack } = require("./domain");

function createRegistry() {
  const tracks = new Map();
  const counts = new Map();

  function bump(instrument, delta) {
    counts.set(instrument, (counts.get(instrument) || 0) + delta);
  }

  function size() {
    return tracks.size;
  }

  function isEmpty() {
    return tracks.size === 0;
  }

  function has(id) {
    return tracks.has(id);
  }

  function lookup(id) {
    const track = tracks.get(id);
    if (track === undefined) {
      return null;
    }
    return track;
  }

  function insert(track) {
    tracks.set(track.id, track);
    bump(track.instrument, 1);
  }

  function remove(id) {
    const track = tracks.get(id);
    tracks.delete(id);
    bump(track.instrument, -1);
    return track;
  }

  function allTracks() {
    return Array.from(tracks.values());
  }

  function distinctInstruments() {
    let seen = 0;
    counts.forEach((count) => {
      if (count > 0) {
        seen += 1;
      }
    });
    return seen;
  }

  function snapshot() {
    const state = new Map();
    tracks.forEach((track, id) => {
      state.set(id, track);
    });
    return state;
  }

  function restore(state) {
    tracks.clear();
    counts.clear();
    state.forEach((track, id) => {
      tracks.set(id, cloneTrack(track));
      bump(track.instrument, 1);
    });
  }

  return { size, isEmpty, has, lookup, insert, remove, allTracks, distinctInstruments, snapshot, restore };
}

module.exports = { createRegistry };
