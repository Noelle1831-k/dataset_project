"use strict";

const { GENRES, MOODS, DomainError } = require("./domain");
const { enforceKeys, readInt, textField } = require("./lexer");
const { compareText } = require("./registry");

const SORTS = ["id", "bpm", "rating", "duration", "title"];

function parseFilter(fields) {
  enforceKeys(fields, ["genre", "mood", "min_rating", "max_bpm", "sort", "order", "limit"]);
  const predicate = {};
  if (Object.prototype.hasOwnProperty.call(fields, "genre")) {
    predicate.genre = textField(fields, "genre");
    if (!GENRES.includes(predicate.genre)) throw new DomainError("BAD_ARG");
  }
  if (Object.prototype.hasOwnProperty.call(fields, "mood")) {
    predicate.mood = textField(fields, "mood");
    if (!MOODS.includes(predicate.mood)) throw new DomainError("BAD_ARG");
  }
  if (Object.prototype.hasOwnProperty.call(fields, "min_rating")) {
    predicate.minRating = readInt(fields, "min_rating", 0, 100, null, true);
  }
  if (Object.prototype.hasOwnProperty.call(fields, "max_bpm")) {
    predicate.maxBpm = readInt(fields, "max_bpm", 40, 200, null, true);
  }
  predicate.sort = Object.prototype.hasOwnProperty.call(fields, "sort") ? fields.sort : "id";
  if (!SORTS.includes(predicate.sort)) throw new DomainError("BAD_ARG");
  predicate.order = Object.prototype.hasOwnProperty.call(fields, "order") ? fields.order : "asc";
  if (!["asc", "desc"].includes(predicate.order)) throw new DomainError("BAD_ARG");
  predicate.limit = Object.prototype.hasOwnProperty.call(fields, "limit")
    ? readInt(fields, "limit", 1, 1000, null, true) : null;
  return predicate;
}

function matches(song, predicate) {
  if (predicate.genre !== undefined && song.genre !== predicate.genre) return false;
  if (predicate.mood !== undefined && song.mood !== predicate.mood) return false;
  if (predicate.minRating !== undefined && song.rating < predicate.minRating) return false;
  if (predicate.maxBpm !== undefined && song.bpm > predicate.maxBpm) return false;
  return true;
}

function compareSongs(left, right, predicate) {
  let compared;
  if (predicate.sort === "title" || predicate.sort === "id") {
    compared = compareText(left[predicate.sort], right[predicate.sort]);
  } else {
    compared = left[predicate.sort] - right[predicate.sort];
  }
  if (predicate.order === "desc") compared = -compared;
  if (compared !== 0) return compared;
  return compareText(left.id, right.id);
}

function runFilter(registry, fields) {
  const predicate = parseFilter(fields);
  let songs = registry.allSongs().filter((song) => matches(song, predicate));
  songs.sort((left, right) => compareSongs(left, right, predicate));
  if (predicate.limit !== null) songs = songs.slice(0, predicate.limit);
  const lines = ["FILTER count=" + songs.length];
  for (const song of songs) lines.push("SONG " + song.row());
  return lines;
}

function buildPlaylist(registry, fields) {
  enforceKeys(fields, ["mood", "genre", "minutes"], ["mood", "genre", "minutes"]);
  const mood = textField(fields, "mood");
  const genre = textField(fields, "genre");
  if (mood !== "ANY" && !MOODS.includes(mood)) throw new DomainError("BAD_ARG");
  if (genre !== "ANY" && !GENRES.includes(genre)) throw new DomainError("BAD_ARG");
  const minutes = readInt(fields, "minutes", 1, 600, null, true);
  const budget = minutes * 60;
  const candidates = [];
  for (const song of registry.allSongs()) {
    if (mood !== "ANY" && song.mood !== mood) continue;
    if (genre !== "ANY" && song.genre !== genre) continue;
    candidates.push({ density: Math.floor(song.score() * 1000 / song.duration), song });
  }
  candidates.sort((left, right) => {
    if (left.density !== right.density) return right.density - left.density;
    if (left.song.score() !== right.song.score()) return right.song.score() - left.song.score();
    if (left.song.duration !== right.song.duration) return left.song.duration - right.song.duration;
    return compareText(left.song.id, right.song.id);
  });
  const chosen = [];
  let used = 0;
  for (const candidate of candidates) {
    if (used + candidate.song.duration > budget) continue;
    chosen.push(candidate.song);
    used += candidate.song.duration;
  }
  let totalScore = 0;
  for (const song of chosen) totalScore += song.score();
  const lines = [`PLAYLIST count=${chosen.length} total_duration=${used} total_score=${totalScore}`];
  chosen.forEach((song, index) => {
    lines.push(`PICK ${index + 1} ${song.id} ${song.title} ${song.duration} ${song.score()}`);
  });
  return lines;
}

module.exports = { SORTS, parseFilter, matches, runFilter, buildPlaylist };
