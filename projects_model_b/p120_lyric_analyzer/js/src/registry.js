"use strict";

function createRegistry(capacity = 256) {
  const songs = new Map();

  function get(sid) {
    return songs.has(sid) ? songs.get(sid) : null;
  }

  function has(sid) {
    return songs.has(sid);
  }

  function put(song) {
    songs.set(song.sid, song);
  }

  function remove(sid) {
    return songs.delete(sid);
  }

  function count() {
    return songs.size;
  }

  function full() {
    return songs.size >= capacity;
  }

  function ordered() {
    const result = [];
    for (const song of songs.values()) {
      result.push(song);
    }
    result.sort((left, right) => (left.sid < right.sid ? -1 : left.sid > right.sid ? 1 : 0));
    return result;
  }

  function genreCount(genre) {
    let total = 0;
    for (const song of songs.values()) {
      if (song.genre === genre) {
        total += 1;
      }
    }
    return total;
  }

  return { get, has, put, remove, count, full, ordered, genreCount };
}

module.exports = { createRegistry };
