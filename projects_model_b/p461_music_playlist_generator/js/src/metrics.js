"use strict";

const { GENRES, MOODS, DomainError } = require("./domain");
const { enforceKeys, textField } = require("./lexer");

function readScope(fields) {
  enforceKeys(fields, ["genre", "mood"]);
  const scope = {};
  if (Object.prototype.hasOwnProperty.call(fields, "genre")) {
    scope.genre = textField(fields, "genre");
    if (!GENRES.includes(scope.genre)) throw new DomainError("BAD_ARG");
  }
  if (Object.prototype.hasOwnProperty.call(fields, "mood")) {
    scope.mood = textField(fields, "mood");
    if (!MOODS.includes(scope.mood)) throw new DomainError("BAD_ARG");
  }
  return scope;
}

function topName(counts) {
  const names = Object.keys(counts);
  if (names.length === 0) return "none";
  let best = names[0];
  for (const name of names.slice(1)) {
    if (counts[name] > counts[best] || (counts[name] === counts[best] && name < best)) {
      best = name;
    }
  }
  return best;
}

function evaluateMetrics(registry, fields) {
  const scope = readScope(fields);
  const songs = registry.allSongs().filter((song) => {
    if (scope.genre !== undefined && song.genre !== scope.genre) return false;
    if (scope.mood !== undefined && song.mood !== scope.mood) return false;
    return true;
  });
  if (songs.length === 0) throw new DomainError("EMPTY");
  const durations = songs.map((song) => song.duration).sort((a, b) => a - b);
  const ratings = songs.map((song) => song.rating).sort((a, b) => a - b);
  const count = songs.length;
  const durationSum = durations.reduce((total, value) => total + value, 0);
  const ratingSum = ratings.reduce((total, value) => total + value, 0);
  const meanDuration = Math.floor(durationSum / count);
  const avgRating = Math.floor(ratingSum / count);
  const medianDuration = count % 2 === 1
    ? durations[Math.floor(count / 2)]
    : Math.floor((durations[count / 2 - 1] + durations[count / 2]) / 2);
  const p90Index = Math.floor((9 * count + 9) / 10) - 1;
  const p90Rating = ratings[p90Index];
  let outliers = 0;
  for (const value of ratings) {
    if (value > avgRating + 15) outliers += 1;
  }
  const genreCounts = {};
  const moodCounts = {};
  for (const song of songs) {
    genreCounts[song.genre] = (genreCounts[song.genre] || 0) + 1;
    moodCounts[song.mood] = (moodCounts[song.mood] || 0) + 1;
  }
  return `REPORT count=${count} duration=${durationSum} mean_duration=${meanDuration} ` +
    `median_duration=${medianDuration} p90_rating=${p90Rating} avg_rating=${avgRating} ` +
    `outliers=${outliers} top_genre=${topName(genreCounts)} top_mood=${topName(moodCounts)}`;
}

module.exports = { readScope, topName, evaluateMetrics };
