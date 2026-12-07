"use strict";

const { ProtocolError, textArg, intArg, allowedArg } = require("./lexer");

const GENRES = ["pop", "rock", "folk", "rap", "jazz"];
const THEMES = ["love", "loss", "hope", "city", "nature", "time"];
const MAX_LINES = 20;
const MAX_WORDS = 12;
const MAX_CHARS = 420;

function parseLyrics(raw) {
  if (!raw || raw.length > MAX_CHARS) {
    throw new ProtocolError("ARG");
  }
  const rawLines = raw.split("/");
  if (!rawLines.length || rawLines.length > MAX_LINES) {
    throw new ProtocolError("ARG");
  }
  const lines = [];
  for (const rawLine of rawLines) {
    if (!rawLine) {
      throw new ProtocolError("ARG");
    }
    const rawWords = rawLine.split("+");
    if (rawWords.length > MAX_WORDS) {
      throw new ProtocolError("ARG");
    }
    const words = [];
    for (const rawWord of rawWords) {
      const word = rawWord.toLowerCase();
      if (!word || word.length > 16 || !/^[A-Za-z']+$/.test(word)) {
        throw new ProtocolError("ARG");
      }
      words.push(word);
    }
    lines.push(words);
  }
  return lines;
}

function makeSong(fields, base = null) {
  let sid;
  let title;
  let artist;
  let genre;
  let bpm;
  let theme;
  let lyrics;
  if (base === null) {
    sid = textArg(fields, "id", true, 20);
    title = textArg(fields, "title");
    artist = textArg(fields, "artist");
    genre = allowedArg(fields, "genre", GENRES);
    bpm = intArg(fields, "bpm", 40, 220);
    theme = allowedArg(fields, "theme", THEMES);
    lyrics = parseLyrics(fields.lyrics || "");
  } else {
    sid = base.sid;
    title = fields.title === undefined ? base.title : textArg(fields, "title");
    artist = fields.artist === undefined ? base.artist : textArg(fields, "artist");
    genre = fields.genre === undefined ? base.genre : allowedArg(fields, "genre", GENRES);
    bpm = fields.bpm === undefined ? base.bpm : intArg(fields, "bpm", 40, 220);
    theme = fields.theme === undefined ? base.theme : allowedArg(fields, "theme", THEMES);
    lyrics = fields.lyrics === undefined ? base.lines : parseLyrics(fields.lyrics);
  }
  return { sid, title, artist, genre, bpm, theme, lines: lyrics };
}

function cloneSong(song) {
  return { ...song, lines: song.lines.map((line) => line.slice()) };
}

function songWords(song) {
  const result = [];
  for (const line of song.lines) {
    for (const word of line) {
      result.push(word);
    }
  }
  return result;
}

module.exports = { GENRES, THEMES, parseLyrics, makeSong, cloneSong, songWords };
