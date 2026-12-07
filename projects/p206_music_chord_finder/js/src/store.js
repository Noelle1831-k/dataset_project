"use strict";

const MAX_SONGS = 50;
const MAX_CHORDS = 128;

function createStore() {
  return { songs: [], history: [] };
}

function createSong(songId, key, tempo) {
  return { id: songId, key: key, tempo: tempo, chords: [] };
}

function findSong(store, songId) {
  for (let i = 0; i < store.songs.length; i += 1) {
    if (store.songs[i].id === songId) {
      return store.songs[i];
    }
  }
  return null;
}

function songCount(store) {
  return store.songs.length;
}

function chordStart(song, position) {
  let total = 1;
  let index = 1;
  while (index < position && index <= song.chords.length) {
    total += song.chords[index - 1].beats;
    index += 1;
  }
  return total;
}

function appendChord(song, root, quality, beats) {
  const chord = { root: root, quality: quality, beats: beats };
  song.chords.push(chord);
  const position = song.chords.length;
  return { position: position, start: chordStart(song, position) };
}

function removeChord(song, position) {
  if (position < 1 || position > song.chords.length) {
    return null;
  }
  const chord = song.chords[position - 1];
  song.chords.splice(position - 1, 1);
  return chord;
}

function insertChord(song, position, chord) {
  if (position < 1 || position > song.chords.length + 1) {
    return false;
  }
  song.chords.splice(position - 1, 0, {
    root: chord.root,
    quality: chord.quality,
    beats: chord.beats,
  });
  return true;
}

function totalBeats(song) {
  let total = 0;
  for (let i = 0; i < song.chords.length; i += 1) {
    total += song.chords[i].beats;
  }
  return total;
}

function distinctRootCount(song) {
  const roots = {};
  for (let i = 0; i < song.chords.length; i += 1) {
    roots[song.chords[i].root] = true;
  }
  return Object.keys(roots).length;
}

function findPosition(song, position) {
  if (position < 1 || position > song.chords.length) {
    return null;
  }
  return song.chords[position - 1];
}

module.exports = {
  MAX_SONGS,
  MAX_CHORDS,
  createStore,
  createSong,
  findSong,
  songCount,
  chordStart,
  appendChord,
  removeChord,
  insertChord,
  totalBeats,
  distinctRootCount,
  findPosition,
};
