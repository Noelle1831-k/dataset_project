"use strict";

const { ProtocolError } = require("./lexer");

const GENRES = Object.freeze(["rock", "pop", "jazz", "electronic", "folk", "hiphop"]);
const STATUSES = Object.freeze(["active", "inactive"]);
const MAX_ARTISTS = 128;

function parseGenre(raw) {
  const genre = String(raw).toLowerCase();
  if (!GENRES.includes(genre)) {
    throw new ProtocolError("ARG");
  }
  return genre;
}

function parseStatus(raw) {
  const status = String(raw).toLowerCase();
  if (!STATUSES.includes(status)) {
    throw new ProtocolError("ARG");
  }
  return status;
}

function createArtist(id, name, genre, fee, draw) {
  if (!/^[A-Za-z0-9_-]{1,20}$/.test(id) || !/^[A-Za-z0-9_-]{1,20}$/.test(name)) {
    throw new ProtocolError("ARG");
  }
  if (fee < 0 || draw < 0) {
    throw new ProtocolError("ARG");
  }
  return { id, name, genre: parseGenre(genre), fee, draw, status: "active" };
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function artistScore(artist) {
  return Math.floor((artist.draw * 1000) / (artist.fee + 1));
}

module.exports = { GENRES, MAX_ARTISTS, parseGenre, parseStatus, createArtist, clamp, artistScore };
