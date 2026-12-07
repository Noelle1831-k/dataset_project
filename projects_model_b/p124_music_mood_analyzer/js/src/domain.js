"use strict";

const { validateId } = require("./lexer");

const KEYS = ["C", "D", "E", "F", "G", "A", "B"];
const DESCRIPTORS = ["ENERGETIC", "CALM", "HAPPY", "SAD", "BALANCED"];
const TEMPO_MIN = 200;
const TEMPO_MAX = 3000;
const BP_MIN = 0;
const BP_MAX = 10000;
const CAPACITY = 256;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createTrack(ident, tempo, key, instr, harm, loud) {
  return { ident, tempo, key, instr, harm, loud };
}

function copyTrack(track) {
  return createTrack(track.ident, track.tempo, track.key, track.instr, track.harm, track.loud);
}

function buildTrack(ident, tempo, key, instr, harm, loud) {
  if (!validateId(ident) || !KEYS.includes(key)) {
    throw new DomainError("ERR ARG");
  }
  if (tempo < TEMPO_MIN || tempo > TEMPO_MAX) {
    throw new DomainError("ERR ARG");
  }
  for (const value of [instr, harm, loud]) {
    if (value < BP_MIN || value > BP_MAX) {
      throw new DomainError("ERR ARG");
    }
  }
  return createTrack(ident, tempo, key, instr, harm, loud);
}

function classify(energy, calmness, happiness, valence, instr) {
  if (energy >= 700 && instr >= 5000) {
    return "ENERGETIC";
  }
  if (calmness >= 7000) {
    return "CALM";
  }
  if (happiness >= 5500) {
    return "HAPPY";
  }
  if (valence < 3500) {
    return "SAD";
  }
  return "BALANCED";
}

function computeProfile(track) {
  const energy = Math.floor(track.tempo * 100 / 300);
  const warmth = BP_MAX - track.harm;
  const valence = Math.floor((energy * 6 + warmth * 4) / 10);
  const calmness = Math.floor((BP_MAX - track.instr) / 2) + Math.floor((BP_MAX - track.loud) / 2);
  const happiness = Math.floor((valence + warmth) / 2);
  const descriptor = classify(energy, calmness, happiness, valence, track.instr);
  const score = Math.floor((energy + calmness + happiness) / 3);
  return { energy, warmth, valence, calmness, happiness, descriptor, score };
}

module.exports = {
  KEYS,
  DESCRIPTORS,
  TEMPO_MIN,
  TEMPO_MAX,
  BP_MIN,
  BP_MAX,
  CAPACITY,
  DomainError,
  createTrack,
  copyTrack,
  buildTrack,
  classify,
  computeProfile,
};
