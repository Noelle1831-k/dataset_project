"use strict";

const GENRES = ["pop", "rock", "hiphop", "jazz", "electronic", "classical"];
const MOODS = ["happy", "sad", "energetic", "calm", "focus"];
const FIELDS = ["id", "title", "artist", "genre", "mood", "bpm", "duration", "energy", "rating"];

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function validIdentifier(value) {
  return /^[A-Za-z0-9_-]{1,24}$/.test(value);
}

function validLabel(value) {
  if (value.length < 1 || value.length > 32) return false;
  for (const char of value) {
    if ("|= \t".includes(char)) return false;
  }
  return true;
}

function createSong(values) {
  const song = {};
  for (const field of FIELDS) song[field] = values[field];
  song.score = function score() {
    const gap = Math.abs(this.bpm - 120);
    return this.rating * 3 + this.energy + (100 - gap);
  };
  song.row = function row() {
    return [this.id, this.title, this.artist, this.genre, this.mood,
      this.bpm, this.duration, this.energy, this.rating].join(" ");
  };
  return song;
}

function checkedSong(values) {
  if (!validIdentifier(values.id)) throw new DomainError("BAD_ARG");
  if (!validLabel(values.title) || !validLabel(values.artist)) throw new DomainError("BAD_ARG");
  if (!GENRES.includes(values.genre) || !MOODS.includes(values.mood)) throw new DomainError("BAD_ARG");
  if (values.bpm < 40 || values.bpm > 200) throw new DomainError("BAD_ARG");
  if (values.duration < 10 || values.duration > 600) throw new DomainError("BAD_ARG");
  if (values.energy < 0 || values.energy > 100) throw new DomainError("BAD_ARG");
  if (values.rating < 0 || values.rating > 100) throw new DomainError("BAD_ARG");
  return createSong(values);
}

function editSong(song, field, value) {
  if (field === "title" || field === "artist") {
    if (!validLabel(value)) throw new DomainError("BAD_ARG");
  } else if (field === "genre" && !GENRES.includes(value)) {
    throw new DomainError("BAD_ARG");
  } else if (field === "mood" && !MOODS.includes(value)) {
    throw new DomainError("BAD_ARG");
  } else if (field === "bpm" && (value < 40 || value > 200)) {
    throw new DomainError("BAD_ARG");
  } else if (field === "duration" && (value < 10 || value > 600)) {
    throw new DomainError("BAD_ARG");
  } else if ((field === "energy" || field === "rating") && (value < 0 || value > 100)) {
    throw new DomainError("BAD_ARG");
  }
  const values = {};
  for (const key of FIELDS) values[key] = song[key];
  values[field] = value;
  return createSong(values);
}

module.exports = { GENRES, MOODS, FIELDS, DomainError, validIdentifier, validLabel, createSong, checkedSong, editSong };
