"use strict";

const parser = require("./parser");

function matches(text, keyword) {
  if (keyword === null) {
    return true;
  }
  return text.indexOf(keyword) >= 0;
}

function show(store, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR ARGS"];
  }
  const songId = args[0];
  if (!parser.validId(songId)) {
    return ["ERR ID"];
  }
  const song = store.find(songId);
  if (song === undefined) {
    return ["ERR NO_SONG"];
  }
  let keyword = null;
  if (args.length === 2) {
    keyword = parser.normalizeToken(args[1]);
    if (keyword.length === 0) {
      return ["ERR TEXT"];
    }
  }
  const output = ["SONG " + song.songId + " " + song.genre + " " + String(song.lines.length)];
  let shown = 0;
  for (let index = 0; index < song.lines.length; index += 1) {
    const text = song.lines[index];
    if (matches(text, keyword)) {
      output.push("LINE " + String(index + 1) + " " + text);
      shown += 1;
    }
  }
  output.push("END " + String(shown) + " " + String(song.lines.length));
  return output;
}

module.exports = { matches, show };
