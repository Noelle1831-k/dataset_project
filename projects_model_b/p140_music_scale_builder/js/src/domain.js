// Music-domain entities and invariant helpers.
"use strict";

const NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
const PITCH_MIN = 0;
const PITCH_MAX = 127;
const OCTAVE_MIN = 1;
const OCTAVE_MAX = 8;
const PITCH_CAPACITY = 64;

function noteLabel(pitch) {
  return NOTE_NAMES[pitch % 12];
}

function createScale(sid, name, root, octaves) {
  return { sid, name, root, octaves, pitches: new Map(), version: 1 };
}

function makeScale(sid, name, root, octaves) {
  if (typeof sid !== "string" || sid.length < 1 || sid.length > 16) {
    return null;
  }
  if (typeof name !== "string" || name.length < 1 || name.length > 24) {
    return null;
  }
  if (!Number.isInteger(root) || root < PITCH_MIN || root > PITCH_MAX) {
    return null;
  }
  if (!Number.isInteger(octaves) || octaves < OCTAVE_MIN || octaves > OCTAVE_MAX) {
    return null;
  }
  return createScale(sid, name, root, octaves);
}

function scaleSpan(scale) {
  if (scale.pitches.size === 0) {
    return 0;
  }
  const keys = Array.from(scale.pitches.keys());
  return Math.max(...keys) - Math.min(...keys);
}

function snapshotScale(scale) {
  return Array.from(scale.pitches.entries()).sort((left, right) => left[0] - right[0]);
}

function restoreScale(scale, snapshot) {
  scale.pitches = new Map(snapshot);
  scale.version += 1;
}

function canAdd(scale, pitch) {
  return !scale.pitches.has(pitch) && scale.pitches.size < PITCH_CAPACITY;
}

module.exports = {
  NOTE_NAMES, PITCH_MIN, PITCH_MAX, OCTAVE_MIN, OCTAVE_MAX, PITCH_CAPACITY,
  noteLabel, createScale, makeScale, scaleSpan, snapshotScale, restoreScale, canAdd,
};
