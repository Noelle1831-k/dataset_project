'use strict';

const { cloneSong } = require('./domain');

function createRegistry() {
  const songs = Object.create(null);

  function ids() {
    return Object.keys(songs).sort();
  }

  function add(song) {
    if (song.sid in songs) {
      throw new Error('DUP_ID');
    }
    songs[song.sid] = song;
  }

  function get(sid) {
    return songs[sid];
  }

  function remove(sid) {
    if (!(sid in songs)) {
      return false;
    }
    delete songs[sid];
    return true;
  }

  function count() {
    return Object.keys(songs).length;
  }

  function values() {
    return ids().map((sid) => songs[sid]);
  }

  function snapshot() {
    const clone = createRegistry();
    ids().forEach((sid) => {
      clone.add(cloneSong(songs[sid]));
    });
    return clone;
  }

  function restore(other) {
    Object.keys(songs).forEach((sid) => {
      delete songs[sid];
    });
    Object.keys(other.songs).forEach((sid) => {
      songs[sid] = other.songs[sid];
    });
    return count();
  }

  return { songs, ids, add, get, remove, count, values, snapshot, restore };
}

module.exports = { createRegistry };
