"use strict";

function createRegistry() {
  let tracks = new Map();
  let revision = 0;

  function add(track) {
    if (tracks.has(track.trackId)) return false;
    tracks.set(track.trackId, track);
    revision += 1;
    return true;
  }

  function put(track) {
    tracks.set(track.trackId, track);
    revision += 1;
    return true;
  }

  function get(trackId) {
    return tracks.get(trackId);
  }

  function remove(trackId) {
    if (!tracks.has(trackId)) return false;
    tracks.delete(trackId);
    revision += 1;
    return true;
  }

  function count() {
    return tracks.size;
  }

  function ids() {
    return Array.from(tracks.keys()).sort();
  }

  function allTracks() {
    return ids().map((trackId) => tracks.get(trackId));
  }

  function snapshot() {
    return new Map(tracks);
  }

  function restore(saved) {
    tracks = new Map(saved);
    revision += 1;
  }

  return {
    add, put, get, remove, count, ids, allTracks, snapshot, restore,
    getRevision: () => revision,
  };
}

module.exports = { createRegistry };
