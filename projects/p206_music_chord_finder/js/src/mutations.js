"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function cmdSong(state, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.isIdentifier(songId)) {
    return "ERR ID";
  }
  const key = parser.parseIntStrict(args[1]);
  const tempo = parser.parseIntStrict(args[2]);
  if (key === null || tempo === null) {
    return "ERR TYPE";
  }
  if (!parser.inRange(key, 0, 11)) {
    return "ERR KEY";
  }
  if (!parser.inRange(tempo, 40, 240)) {
    return "ERR TEMPO";
  }
  if (store.findSong(state, songId) !== null) {
    return "ERR DUP_ID";
  }
  if (store.songCount(state) >= store.MAX_SONGS) {
    return "ERR CAPACITY";
  }
  state.songs.push(store.createSong(songId, key, tempo));
  history.recordSong(state, songId);
  return "OK SONG " + songId;
}

function cmdAdd(state, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.isIdentifier(songId)) {
    return "ERR ID";
  }
  const root = parser.parseIntStrict(args[1]);
  const beats = parser.parseIntStrict(args[3]);
  if (root === null || beats === null) {
    return "ERR TYPE";
  }
  if (!parser.inRange(root, 0, 11)) {
    return "ERR ROOT";
  }
  const quality = args[2];
  if (parser.qualityIndex(quality) < 0) {
    return "ERR QUALITY";
  }
  if (!parser.inRange(beats, 1, 8)) {
    return "ERR BEATS";
  }
  const song = store.findSong(state, songId);
  if (song === null) {
    return "ERR NO_SONG";
  }
  if (song.chords.length >= store.MAX_CHORDS) {
    return "ERR CAPACITY";
  }
  const added = store.appendChord(song, root, quality, beats);
  history.recordAdd(state, songId);
  return "OK ADD " + songId + " " + added.position + " " + added.start;
}

function cmdDel(state, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.isIdentifier(songId)) {
    return "ERR ID";
  }
  const position = parser.parseIntStrict(args[1]);
  if (position === null) {
    return "ERR TYPE";
  }
  const song = store.findSong(state, songId);
  if (song === null) {
    return "ERR NO_SONG";
  }
  const chord = store.findPosition(song, position);
  if (chord === null) {
    return "ERR INDEX";
  }
  const removed = store.removeChord(song, position);
  history.recordDel(state, songId, position, removed);
  return "OK DEL " + songId + " " + position + " " + removed.root + " " +
    removed.quality + " " + removed.beats;
}

module.exports = { cmdSong, cmdAdd, cmdDel };
