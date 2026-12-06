"use strict";

const { intIn, validWord } = require("./parser");
const { getPlaylist, getSong } = require("./store");

function songScore(song) {
  return song.energy * 3 + song.pop * 2 + Math.floor(song.dur / 60);
}

function songLine(song) {
  return (
    "SONG " +
    song.id +
    " " +
    song.title +
    " " +
    song.genre +
    " " +
    song.mood +
    " " +
    song.energy +
    " " +
    song.dur +
    " " +
    song.pop +
    " " +
    songScore(song)
  );
}

function cmdList(store, args) {
  if (args.length !== 5) {
    return "ERR ARGS";
  }
  const genre = args[1];
  const mood = args[2];
  if (genre !== "any" && !validWord(genre)) {
    return "ERR ARGS";
  }
  if (mood !== "any" && !validWord(mood)) {
    return "ERR ARGS";
  }
  const low = intIn(args[3], 0, 100);
  const high = intIn(args[4], 0, 100);
  if (low === null || high === null) {
    return "ERR VALUE";
  }
  if (low > high) {
    return "ERR RANGE";
  }
  const matches = [];
  for (const song of store.songs.values()) {
    if (genre !== "any" && song.genre !== genre) {
      continue;
    }
    if (mood !== "any" && song.mood !== mood) {
      continue;
    }
    if (song.energy < low || song.energy > high) {
      continue;
    }
    matches.push(song);
  }
  matches.sort((left, right) => (left.id < right.id ? -1 : 1));
  const lines = ["LIST " + matches.length];
  for (const song of matches) {
    lines.push(songLine(song));
  }
  lines.push("END");
  return lines.join("\n");
}

function cmdShow(store, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const pid = args[1];
  const playlist = getPlaylist(store, pid);
  if (playlist === undefined) {
    return "ERR NOTFOUND";
  }
  const lines = [
    "PLAYLIST " +
      playlist.id +
      " " +
      playlist.name +
      " " +
      playlist.tracks.length,
  ];
  let rank = 1;
  for (const sid of playlist.tracks) {
    const song = getSong(store, sid);
    if (song === undefined) {
      continue;
    }
    lines.push(
      "TRACK " +
        rank +
        " " +
        song.id +
        " " +
        song.title +
        " " +
        song.genre +
        " " +
        song.mood +
        " " +
        song.energy +
        " " +
        song.dur +
        " " +
        song.pop +
        " " +
        songScore(song)
    );
    rank += 1;
  }
  lines.push("END");
  return lines.join("\n");
}

module.exports = { songScore, songLine, cmdList, cmdShow };
