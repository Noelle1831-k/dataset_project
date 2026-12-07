"use strict";

const { EngineError } = require("./lexer");

const NOTES = {
  C: 0, "C#": 1, DB: 1, D: 2, "D#": 3, EB: 3, E: 4, F: 5,
  "F#": 6, GB: 6, G: 7, "G#": 8, AB: 8, A: 9, "A#": 10, BB: 10, B: 11,
};
const QUALITY_WEIGHTS = {
  maj: 0, min: 1, "7": 2, maj7: 2, min7: 2, dim: 4, aug: 5,
};
const QUALITY_ORDER = ["maj", "min", "dim", "aug", "7", "maj7", "min7"];
const MOVEMENT = [0, 4, 3, 1, 2, 1, 4, 0, 3, 1, 2, 4];

function noteName(raw) {
  if (raw.length !== 1 && raw.length !== 2) throw new EngineError("BAD_ARG");
  const letter = raw[0].toUpperCase();
  if (!"ABCDEFG".includes(letter)) throw new EngineError("BAD_ARG");
  let name = letter;
  if (raw.length === 2) {
    if (raw[1] !== "#" && raw[1] !== "b") throw new EngineError("BAD_ARG");
    name += raw[1];
  }
  const pitch = NOTES[name.toUpperCase()];
  if (pitch === undefined) throw new EngineError("BAD_ARG");
  return { name, pitch };
}

function chordText(chord) {
  return chord.root + ":" + chord.quality;
}

function progressionText(chords) {
  return chords.map(chordText).join(",");
}

function parseChords(raw) {
  const pieces = raw.split(",");
  if (pieces.length < 1 || pieces.length > 16 || pieces.some((item) => !item)) {
    throw new EngineError("BAD_ARG");
  }
  const chords = [];
  for (const piece of pieces) {
    const parts = piece.split(":");
    if (parts.length > 2) throw new EngineError("BAD_ARG");
    const rootText = parts[0];
    const quality = parts.length === 2 ? parts[1] : "maj";
    const note = noteName(rootText);
    if (QUALITY_WEIGHTS[quality] === undefined) throw new EngineError("BAD_ARG");
    chords.push(Object.freeze({ root: note.name, pitch: note.pitch, quality }));
  }
  return chords;
}

function validId(ident) {
  if (!ident || ident.length > 24) return false;
  const first = ident.charCodeAt(0);
  if (!((first >= 65 && first <= 90) || (first >= 97 && first <= 122))) return false;
  for (let index = 1; index < ident.length; index += 1) {
    const code = ident.charCodeAt(index);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95 || code === 45)) return false;
  }
  return true;
}

function buildTrack(ident, keyRaw, mode, chords) {
  if (!validId(ident)) throw new EngineError("BAD_ARG");
  const key = noteName(keyRaw).name;
  if (mode !== "major" && mode !== "minor") throw new EngineError("BAD_ARG");
  let tension = 0;
  for (const chord of chords) tension += QUALITY_WEIGHTS[chord.quality];
  for (let index = 1; index < chords.length; index += 1) {
    const interval = (chords[index].pitch - chords[index - 1].pitch + 12) % 12;
    tension += MOVEMENT[interval];
  }
  const length = chords.length;
  const complexity = Math.min(10000, Math.floor(tension * 1000 / length));
  const roots = new Set(chords.map((chord) => chord.pitch));
  const density = Math.floor(roots.size * 10000 / length);
  return Object.freeze({
    ident, key, mode, chords: Object.freeze(chords), length, tension, complexity, density,
  });
}

module.exports = {
  buildTrack, chordText, noteName, parseChords, progressionText, validId,
  QUALITY_ORDER, QUALITY_WEIGHTS, MOVEMENT, NOTES,
};
