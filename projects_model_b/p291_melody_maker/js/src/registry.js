"use strict";

const { trackBeats } = require("./domain");

function createRegistry() {
  const tracks = new Map();

  function create(track) {
    tracks.set(track.ident, track);
    return track;
  }

  function get(ident) {
    return tracks.get(ident);
  }

  function replace(track) {
    tracks.set(track.ident, track);
  }

  function exists(ident) {
    return tracks.has(ident);
  }

  function size() {
    return tracks.size;
  }

  function ordered() {
    return Array.from(tracks.keys()).sort().map((key) => tracks.get(key));
  }

  function noteTotal() {
    let total = 0;
    for (const track of tracks.values()) total += track.notes.length;
    return total;
  }

  function beatTotal() {
    let total = 0;
    for (const track of tracks.values()) total += trackBeats(track);
    return total;
  }

  function styleCounts() {
    const counts = {};
    for (const track of tracks.values()) {
      counts[track.style] = (counts[track.style] || 0) + 1;
    }
    return counts;
  }

  return { create, get, replace, exists, size, ordered, noteTotal,
    beatTotal, styleCounts };
}

module.exports = { createRegistry };
