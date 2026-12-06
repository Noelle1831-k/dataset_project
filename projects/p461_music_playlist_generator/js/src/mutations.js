"use strict";

const { record } = require("./history");
const { intIn, validId, validWord } = require("./parser");
const {
  MAX_PLAYLISTS,
  addPlaylist,
  addSong,
  getPlaylist,
  getSong,
  makePlaylist,
  makeSong,
  removeSong,
} = require("./store");
const { rankSongs } = require("./ranking");

const WORD_FIELDS = ["title", "genre", "mood"];
const NUM_FIELDS = {
  energy: [0, 100],
  dur: [1, 3600],
  pop: [0, 100],
};

function cmdAdd(store, args) {
  if (args.length !== 8) {
    return "ERR ARGS";
  }
  const sid = args[1];
  if (!validId(sid)) {
    return "ERR ID";
  }
  const title = args[2];
  const genre = args[3];
  const mood = args[4];
  if (!validWord(title) || !validWord(genre) || !validWord(mood)) {
    return "ERR ARGS";
  }
  const energy = intIn(args[5], 0, 100);
  const dur = intIn(args[6], 1, 3600);
  const pop = intIn(args[7], 0, 100);
  if (energy === null || dur === null || pop === null) {
    return "ERR VALUE";
  }
  if (getSong(store, sid) !== undefined) {
    return "ERR DUP";
  }
  const song = makeSong(sid, title, genre, mood, energy, dur, pop);
  if (!addSong(store, song)) {
    return "ERR FULL";
  }
  record(store, { op: "ADD", id: sid });
  return "OK ADD " + sid;
}

function cmdUpd(store, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const sid = args[1];
  const field = args[2];
  const raw = args[3];
  if (!validId(sid)) {
    return "ERR ID";
  }
  const song = getSong(store, sid);
  if (song === undefined) {
    return "ERR NOTFOUND";
  }
  let kind = "word";
  let value = raw;
  if (WORD_FIELDS.indexOf(field) >= 0) {
    if (!validWord(raw)) {
      return "ERR VALUE";
    }
  } else if (Object.hasOwn(NUM_FIELDS, field)) {
    const limits = NUM_FIELDS[field];
    value = intIn(raw, limits[0], limits[1]);
    if (value === null) {
      return "ERR VALUE";
    }
    kind = "num";
  } else {
    return "ERR FIELD";
  }
  const old = song[field];
  song[field] = value;
  record(store, { op: "UPD", id: sid, field, old, kind });
  return "OK UPD " + sid + " " + field;
}

function cmdDel(store, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const sid = args[1];
  if (!validId(sid)) {
    return "ERR ID";
  }
  const removed = removeSong(store, sid);
  if (removed === null) {
    return "ERR NOTFOUND";
  }
  record(store, {
    op: "DEL",
    id: sid,
    song: removed.song,
    placements: removed.placements,
  });
  return "OK DEL " + sid;
}

function cmdGen(store, args) {
  if (args.length !== 6) {
    return "ERR ARGS";
  }
  const pid = args[1];
  const name = args[2];
  if (!validId(pid)) {
    return "ERR ID";
  }
  if (!validWord(name)) {
    return "ERR ARGS";
  }
  const mood = args[3];
  const genre = args[4];
  if (mood !== "any" && !validWord(mood)) {
    return "ERR ARGS";
  }
  if (genre !== "any" && !validWord(genre)) {
    return "ERR ARGS";
  }
  const count = intIn(args[5], 1, 50);
  if (count === null) {
    return "ERR VALUE";
  }
  if (getPlaylist(store, pid) !== undefined) {
    return "ERR DUP";
  }
  if (store.playlists.size >= MAX_PLAYLISTS) {
    return "ERR FULL";
  }
  const pool = rankSongs(Array.from(store.songs.values()), mood, genre);
  if (pool.length === 0) {
    return "ERR EMPTY";
  }
  const chosen = pool.slice(0, count).map((song) => song.id);
  const playlist = makePlaylist(pid, name, mood, genre);
  playlist.tracks = chosen;
  if (!addPlaylist(store, playlist)) {
    return "ERR FULL";
  }
  record(store, { op: "GEN", pid });
  return "OK GEN " + pid + " " + chosen.length;
}

module.exports = { cmdAdd, cmdUpd, cmdDel, cmdGen };
