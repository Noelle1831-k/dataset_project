"use strict";

function createRegistry() {
  const tracks = new Map();
  let operations = 0;

  function add(track) {
    if (tracks.has(track.id)) {
      return false;
    }
    tracks.set(track.id, track);
    operations += 1;
    return true;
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
    operations += 1;
    return track;
  }

  function replace(track) {
    if (!tracks.has(track.id)) {
      return false;
    }
    tracks.set(track.id, track);
    operations += 1;
    return true;
  }

  function putBack(track) {
    tracks.set(track.id, track);
  }

  function all() {
    return Array.from(tracks.values()).sort((left, right) =>
      left.id < right.id ? -1 : left.id > right.id ? 1 : 0);
  }

  function count() {
    return tracks.size;
  }

  function operationCount() {
    return operations;
  }

  return { add, get, remove, replace, putBack, tracks: all, count, operationCount };
}

module.exports = { createRegistry };
