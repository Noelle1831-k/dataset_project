"use strict";

const { MAX_SONGS, MAX_TITLE, MAX_WORDS, parseLyrics, validId } = require("./parser");
const { Song } = require("./store");

function countWords(lines) {
  let total = 0;
  for (const line of lines) {
    total += line.length;
  }
  return total;
}

function doLoad(store, history, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const sid = args[0];
  const title = args[1];
  const lyrics = args[2];
  if (!validId(sid)) {
    return ["ERR ID"];
  }
  if (store.has(sid)) {
    return ["ERR DUP"];
  }
  if (title.length > MAX_TITLE) {
    return ["ERR ARGS"];
  }
  const lines = parseLyrics(lyrics);
  if (lines.length === 0) {
    return ["ERR EMPTY"];
  }
  const total = countWords(lines);
  if (total > MAX_WORDS) {
    return ["ERR RANGE"];
  }
  if (store.size() >= MAX_SONGS) {
    return ["ERR RANGE"];
  }
  history.push(store);
  const song = new Song(sid, title, lines);
  if (!store.put(song)) {
    history.drop();
    return ["ERR RANGE"];
  }
  return ["OK LOAD " + sid + " " + total];
}

function doAppend(store, history, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const sid = args[0];
  const lyrics = args[1];
  if (!validId(sid)) {
    return ["ERR ID"];
  }
  const song = store.get(sid);
  if (song === null) {
    return ["ERR NOTFOUND"];
  }
  const lines = parseLyrics(lyrics);
  if (lines.length === 0) {
    return ["ERR EMPTY"];
  }
  if (song.words() + countWords(lines) > MAX_WORDS) {
    return ["ERR RANGE"];
  }
  history.push(store);
  for (const line of lines) {
    song.lines.push(line.slice());
  }
  return ["OK APPEND " + sid + " " + song.words()];
}

function doUpdate(store, history, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const sid = args[0];
  const title = args[1];
  const lyrics = args[2];
  if (!validId(sid)) {
    return ["ERR ID"];
  }
  if (title.length > MAX_TITLE) {
    return ["ERR ARGS"];
  }
  const song = store.get(sid);
  if (song === null) {
    return ["ERR NOTFOUND"];
  }
  const lines = parseLyrics(lyrics);
  if (lines.length === 0) {
    return ["ERR EMPTY"];
  }
  const total = countWords(lines);
  if (total > MAX_WORDS) {
    return ["ERR RANGE"];
  }
  history.push(store);
  song.title = title;
  song.lines = lines.map((line) => line.slice());
  return ["OK UPDATE " + sid + " " + total];
}

function doDelete(store, history, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const sid = args[0];
  if (!validId(sid)) {
    return ["ERR ID"];
  }
  if (!store.has(sid)) {
    return ["ERR NOTFOUND"];
  }
  history.push(store);
  store.remove(sid);
  return ["OK DEL " + sid];
}

module.exports = { doLoad, doAppend, doUpdate, doDelete };
