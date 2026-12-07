"use strict";

const { cloneTrack } = require("./domain");

function createRegistry() {
  const tracks = new Map();

  function count() {
    return tracks.size;
  }

  function exists(id) {
    return tracks.has(id);
  }

  function add(track) {
    tracks.set(track.id, track);
  }

  function get(id) {
    return tracks.get(id);
  }

  function remove(id) {
    const track = tracks.get(id);
    if (track === undefined) {
      return undefined;
    }
    tracks.delete(id);
    return track;
  }

  function allTracks() {
    const ids = Array.from(tracks.keys()).sort((left, right) => (left < right ? -1 : 1));
    return ids.map((id) => tracks.get(id));
  }

  function snapshot() {
    const copy = new Map();
    for (const [id, track] of tracks.entries()) {
      copy.set(id, cloneTrack(track));
    }
    return copy;
  }

  function restore(saved) {
    tracks.clear();
    for (const [id, track] of saved.entries()) {
      tracks.set(id, cloneTrack(track));
    }
  }

  function aggregate() {
    const totals = {
      tracks: 0, notes: 0, harmony: 0, tension: 0,
      score: 0, totalInterval: 0, minNote: 127, maxNote: 0,
    };
    for (const track of tracks.values()) {
      totals.tracks += 1;
      totals.notes += track.notes.length;
      totals.harmony += track.harmony.length;
      totals.tension += track.tension;
      totals.score += track.score;
      totals.totalInterval += track.totalInterval;
      for (const note of track.harmony) {
        totals.minNote = Math.min(totals.minNote, note);
        totals.maxNote = Math.max(totals.maxNote, note);
      }
    }
    return totals;
  }

  return { count, exists, add, get, remove, allTracks, snapshot, restore, aggregate };
}

module.exports = { createRegistry };
