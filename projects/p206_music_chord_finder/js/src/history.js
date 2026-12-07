"use strict";

const { findSong, insertChord } = require("./store");

const MAX_HISTORY = 64;

function pushHistory(store, entry) {
  if (store.history.length >= MAX_HISTORY) {
    store.history.shift();
  }
  store.history.push(entry);
}

function recordSong(store, songId) {
  pushHistory(store, { kind: "song", id: songId });
}

function recordAdd(store, songId) {
  pushHistory(store, { kind: "add", id: songId });
}

function recordDel(store, songId, position, chord) {
  pushHistory(store, {
    kind: "del",
    id: songId,
    position: position,
    chord: { root: chord.root, quality: chord.quality, beats: chord.beats },
  });
}

function undoSong(store, songId) {
  for (let i = 0; i < store.songs.length; i += 1) {
    if (store.songs[i].id === songId) {
      store.songs.splice(i, 1);
      return true;
    }
  }
  return false;
}

function cmdUndo(store, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  if (store.history.length === 0) {
    return "ERR EMPTY_HISTORY";
  }
  const entry = store.history.pop();
  const song = findSong(store, entry.id);
  if (song === null) {
    return "ERR NO_SONG";
  }
  if (entry.kind === "song") {
    if (!undoSong(store, entry.id)) {
      return "ERR NO_SONG";
    }
    return "UNDO SONG " + entry.id;
  }
  if (entry.kind === "add") {
    if (song.chords.length === 0) {
      return "ERR INDEX";
    }
    song.chords.pop();
    return "UNDO ADD " + entry.id;
  }
  if (entry.kind === "del") {
    if (!insertChord(song, entry.position, entry.chord)) {
      return "ERR CAPACITY";
    }
    return "UNDO DEL " + entry.id;
  }
  return "ERR HISTORY";
}

module.exports = { MAX_HISTORY, pushHistory, recordSong, recordAdd, recordDel, cmdUndo };
