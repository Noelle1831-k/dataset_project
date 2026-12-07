"use strict";

// Track entities, instrument metadata and the integer harmony score.

const { isName } = require("./lexer");

const INSTRUMENT_BONUS = { piano: 40, drums: 25, guitar: 30, bass: 20, flute: 35 };
const INSTRUMENT_ORDER = ["piano", "drums", "guitar", "bass", "flute"];
const TEMPO_MIN = 40;
const TEMPO_MAX = 240;
const BARS_MIN = 1;
const BARS_MAX = 64;
const LEVEL_MIN = 1;
const LEVEL_MAX = 5;
const HARMONY_LOW = 60;
const HARMONY_HIGH = 120;
const MUTABLE_FIELDS = ["tempo", "bars", "level"];
const SORT_KEYS = ["score", "tempo", "bars", "id"];

function validInstrument(name) {
  // Case-insensitive lookup returning the canonical instrument name.
  const key = String(name).toLowerCase();
  if (Object.prototype.hasOwnProperty.call(INSTRUMENT_BONUS, key)) {
    return key;
  }
  return null;
}

function createTrack(id, member, instrument, tempo, bars, level) {
  return { id, member, instrument, tempo, bars, level };
}

function cloneTrack(track) {
  return createTrack(track.id, track.member, track.instrument, track.tempo, track.bars, track.level);
}

function trackScore(track) {
  // Skill, length, tempo fit and timbre, all in exact integers.
  let fit = 120 - Math.abs(track.tempo - 90);
  if (fit < 0) {
    fit = 0;
  }
  return track.level * 200 + track.bars * 3 + fit + INSTRUMENT_BONUS[track.instrument];
}

function inHarmonyWindow(track) {
  return track.tempo >= HARMONY_LOW && track.tempo <= HARMONY_HIGH;
}

function buildTrack(id, member, instrument, tempo, bars, level) {
  if (!isName(id) || !isName(member)) {
    return { track: null, error: "BAD_ARG" };
  }
  const canonical = validInstrument(instrument);
  if (canonical === null) {
    return { track: null, error: "BAD_ARG" };
  }
  if (tempo < TEMPO_MIN || tempo > TEMPO_MAX) {
    return { track: null, error: "BAD_ARG" };
  }
  if (bars < BARS_MIN || bars > BARS_MAX) {
    return { track: null, error: "BAD_ARG" };
  }
  if (level < LEVEL_MIN || level > LEVEL_MAX) {
    return { track: null, error: "BAD_ARG" };
  }
  return { track: createTrack(id, member, canonical, tempo, bars, level), error: null };
}

module.exports = {
  INSTRUMENT_BONUS,
  INSTRUMENT_ORDER,
  TEMPO_MIN,
  TEMPO_MAX,
  BARS_MIN,
  BARS_MAX,
  LEVEL_MIN,
  LEVEL_MAX,
  MUTABLE_FIELDS,
  SORT_KEYS,
  validInstrument,
  createTrack,
  cloneTrack,
  trackScore,
  inHarmonyWindow,
  buildTrack,
};
