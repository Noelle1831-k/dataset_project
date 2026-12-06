"use strict";

const MAX_SONGS = 100;
const MAX_LINES = 128;
const MAX_WORDS = 64;
const MAX_TEXT = 1024;
const MAX_ID = 24;
const MAX_GENRE = 32;

class Song {
  constructor(songId, genre) {
    this.songId = songId;
    this.genre = genre;
    this.lines = [];
  }
}

class Store {
  constructor() {
    this.songs = new Map();
    this.order = [];
  }

  find(songId) {
    return this.songs.get(songId);
  }

  create(songId, genre) {
    if (this.songs.size >= MAX_SONGS) {
      return null;
    }
    const song = new Song(songId, genre);
    this.songs.set(songId, song);
    this.order.push(songId);
    return song;
  }

  drop(songId) {
    const song = this.songs.get(songId);
    if (song === undefined) {
      return null;
    }
    this.songs.delete(songId);
    const at = this.order.indexOf(songId);
    if (at >= 0) {
      this.order.splice(at, 1);
    }
    return song;
  }

  addLine(song, text) {
    if (song.lines.length >= MAX_LINES) {
      return null;
    }
    song.lines.push(text);
    return song.lines.length;
  }

  lineAt(song, index) {
    if (index < 0 || index >= song.lines.length) {
      return null;
    }
    return song.lines[index];
  }

  setLine(song, index, text) {
    if (index < 0 || index >= song.lines.length) {
      return false;
    }
    song.lines[index] = text;
    return true;
  }

  insertLine(song, index, text) {
    if (song.lines.length >= MAX_LINES || index < 0 || index > song.lines.length) {
      return false;
    }
    song.lines.splice(index, 0, text);
    return true;
  }

  deleteLine(song, index) {
    if (index < 0 || index >= song.lines.length) {
      return null;
    }
    return song.lines.splice(index, 1)[0];
  }

  popLast(song) {
    if (song.lines.length === 0) {
      return null;
    }
    return song.lines.pop();
  }
}

module.exports = {
  MAX_SONGS,
  MAX_LINES,
  MAX_WORDS,
  MAX_TEXT,
  MAX_ID,
  MAX_GENRE,
  Song,
  Store
};
