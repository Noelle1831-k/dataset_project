"use strict";

const parser = require("./parser");
const { MAX_LINES, MAX_TEXT, MAX_GENRE } = require("./store");

function create(store, history, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.validId(songId)) {
    return "ERR ID";
  }
  const genre = parser.normalizeToken(args[1]);
  if (genre.length === 0) {
    return "ERR ARGS";
  }
  if (genre.length > MAX_GENRE) {
    return "ERR LIMIT";
  }
  if (store.find(songId) !== undefined) {
    return "ERR EXISTS";
  }
  const song = store.create(songId, genre);
  if (song === null) {
    return "ERR LIMIT";
  }
  history.record("CREATE", songId);
  return "OK CREATE " + songId + " " + genre;
}

function add(store, history, args) {
  if (args.length < 2) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.validId(songId)) {
    return "ERR ID";
  }
  const song = store.find(songId);
  if (song === undefined) {
    return "ERR NO_SONG";
  }
  const words = parser.normalizeWords(args.slice(1));
  if (words.length === 0) {
    return "ERR TEXT";
  }
  const text = parser.joinWords(words);
  if (text.length > MAX_TEXT || song.lines.length >= MAX_LINES) {
    return "ERR LIMIT";
  }
  const number = store.addLine(song, text);
  history.record("ADD", songId);
  return "OK ADD " + songId + " " + String(number) + " " + String(words.length);
}

function update(store, history, args) {
  if (args.length < 3) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.validId(songId)) {
    return "ERR ID";
  }
  const song = store.find(songId);
  if (song === undefined) {
    return "ERR NO_SONG";
  }
  const number = parser.positiveInt(args[1]);
  if (number === null || number > song.lines.length) {
    return "ERR LINE";
  }
  const words = parser.normalizeWords(args.slice(2));
  if (words.length === 0) {
    return "ERR TEXT";
  }
  const text = parser.joinWords(words);
  if (text.length > MAX_TEXT) {
    return "ERR LIMIT";
  }
  const index = number - 1;
  const oldText = song.lines[index];
  store.setLine(song, index, text);
  history.record("SET", songId, index, oldText);
  return "OK SET " + songId + " " + String(number) + " " + String(words.length);
}

function remove(store, history, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.validId(songId)) {
    return "ERR ID";
  }
  const song = store.find(songId);
  if (song === undefined) {
    return "ERR NO_SONG";
  }
  const number = parser.positiveInt(args[1]);
  if (number === null || number > song.lines.length) {
    return "ERR LINE";
  }
  const index = number - 1;
  const oldText = store.deleteLine(song, index);
  history.record("DEL", songId, index, oldText);
  return "OK DEL " + songId + " " + String(number) + " " + String(song.lines.length);
}

module.exports = { create, add, update, remove };
