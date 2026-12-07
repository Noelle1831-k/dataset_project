"use strict";

const { CAPACITY } = require("./domain");

function createRegistry() {
  const tracks = Object.create(null);
  let registeredTotal = 0;
  let removedTotal = 0;
  let rollbackTotal = 0;

  function liveCount() {
    return Object.keys(tracks).length;
  }

  function has(ident) {
    return ident in tracks;
  }

  function get(ident) {
    return has(ident) ? tracks[ident] : undefined;
  }

  function add(track) {
    if (has(track.ident)) {
      return "DUP";
    }
    if (liveCount() >= CAPACITY) {
      return "LIMIT";
    }
    tracks[track.ident] = track;
    registeredTotal += 1;
    return "OK";
  }

  function put(track) {
    tracks[track.ident] = track;
  }

  function remove(ident) {
    if (!has(ident)) {
      return undefined;
    }
    const track = tracks[ident];
    delete tracks[ident];
    removedTotal += 1;
    return track;
  }

  function sortedTracks() {
    const ids = Object.keys(tracks).sort((left, right) => (left < right ? -1 : left > right ? 1 : 0));
    return ids.map((ident) => tracks[ident]);
  }

  function stats() {
    return { registeredTotal, removedTotal, rollbackTotal };
  }

  function noteRollback() {
    rollbackTotal += 1;
  }

  return { liveCount, has, get, add, put, remove, sortedTracks, stats, noteRollback };
}

module.exports = { createRegistry };
