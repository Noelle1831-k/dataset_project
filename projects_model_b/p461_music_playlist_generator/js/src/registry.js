"use strict";

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const songs = new Map();
  function put(song) {
    const previous = songs.get(song.id);
    songs.set(song.id, song);
    return previous === undefined ? null : previous;
  }
  function get(songId) {
    const found = songs.get(songId);
    return found === undefined ? null : found;
  }
  function remove(songId) {
    const found = songs.get(songId);
    if (found === undefined) return null;
    songs.delete(songId);
    return found;
  }
  function contains(songId) {
    return songs.has(songId);
  }
  function allSongs() {
    return Array.from(songs.values()).sort((left, right) => compareText(left.id, right.id));
  }
  function size() {
    return songs.size;
  }
  function totals() {
    let duration = 0;
    let rating = 0;
    for (const song of songs.values()) {
      duration += song.duration;
      rating += song.rating;
    }
    return { duration, rating };
  }
  return { put, get, remove, contains, allSongs, size, totals };
}

module.exports = { compareText, createRegistry };
