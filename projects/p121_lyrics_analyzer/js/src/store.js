"use strict";

const { MAX_SONGS, MAX_WORDS } = require("./parser");

class Song {
  constructor(sid, title, lines) {
    this.sid = sid;
    this.title = title;
    this.lines = lines.map((line) => line.slice());
  }

  words() {
    let total = 0;
    for (const line of this.lines) {
      total += line.length;
    }
    return total;
  }

  flatWords() {
    const flat = [];
    for (const line of this.lines) {
      for (const word of line) {
        flat.push(word);
      }
    }
    return flat;
  }

  letters() {
    let total = 0;
    for (const word of this.flatWords()) {
      for (const ch of word) {
        if (ch >= "a" && ch <= "z") {
          total += 1;
        }
      }
    }
    return total;
  }

  clone() {
    return new Song(this.sid, this.title, this.lines);
  }
}

class Store {
  constructor() {
    this.songs = Object.create(null);
    this.count = 0;
  }

  size() {
    return this.count;
  }

  has(sid) {
    return this.songs[sid] !== undefined;
  }

  get(sid) {
    const song = this.songs[sid];
    if (song === undefined) {
      return null;
    }
    return song;
  }

  put(song) {
    if (!this.has(song.sid) && this.count >= MAX_SONGS) {
      return false;
    }
    if (!this.has(song.sid)) {
      this.count += 1;
    }
    this.songs[song.sid] = song;
    return true;
  }

  remove(sid) {
    if (!this.has(sid)) {
      return false;
    }
    delete this.songs[sid];
    this.count -= 1;
    return true;
  }

  ids() {
    const list = Object.keys(this.songs);
    list.sort();
    return list;
  }

  snapshot() {
    const saved = Object.create(null);
    for (const sid of Object.keys(this.songs)) {
      saved[sid] = this.songs[sid].clone();
    }
    return saved;
  }

  restore(saved) {
    this.songs = Object.create(null);
    this.count = 0;
    for (const sid of Object.keys(saved)) {
      this.songs[sid] = saved[sid].clone();
      this.count += 1;
    }
  }

  wordBudgetLeft() {
    let used = 0;
    for (const sid of Object.keys(this.songs)) {
      used += this.songs[sid].words();
    }
    return MAX_WORDS - used;
  }
}

module.exports = { Song, Store };
