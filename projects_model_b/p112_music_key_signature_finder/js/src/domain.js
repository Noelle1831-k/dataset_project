"use strict";

const PITCH_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
const MAJOR_INTERVALS = [0, 2, 4, 5, 7, 9, 11];
const MINOR_INTERVALS = [0, 2, 3, 5, 7, 8, 10];
const MAJOR_SIGNATURE = {
  C: 0, G: 1, D: 2, A: 3, E: 4, B: 5, "F#": 6, "C#": 7,
  F: -1, Bb: -2, Eb: -3, Ab: -4, Db: -5, Gb: -6, Cb: -7,
};
const MINOR_SIGNATURE = {
  A: 0, E: 1, B: 2, "F#": 3, "C#": 4, "G#": 5, "D#": 6, "A#": 7,
  D: -1, G: -2, C: -3, F: -4, Bb: -5, Eb: -6, Ab: -7,
};

function validateTrack(track) {
  if (!track || !/^[A-Za-z0-9_-]{1,32}$/.test(track.trackId || "")) throw new Error("track id");
  if (!Array.isArray(track.notes) || !track.notes.length || track.notes.length > 64) throw new Error("note count");
  for (const pc of track.notes) {
    if (!Number.isInteger(pc) || pc < 0 || pc > 11) throw new Error("pitch class");
  }
  return track;
}

function buildTrack(trackId, notes) {
  return validateTrack({
    trackId, notes: notes.slice(), analyzed: false, tonic: -1,
    mode: "", confidence: 0, signature: 0,
  });
}

function cloneTrack(track) {
  if (track === undefined || track === null) return null;
  return {
    trackId: track.trackId, notes: track.notes.slice(), analyzed: track.analyzed,
    tonic: track.tonic, mode: track.mode, confidence: track.confidence,
    signature: track.signature,
  };
}

function signatureIndex(tonic, mode) {
  const name = PITCH_NAMES[((tonic % 12) + 12) % 12];
  const table = mode === "major" ? MAJOR_SIGNATURE : MINOR_SIGNATURE;
  const value = table[name];
  return value === undefined ? 0 : value;
}

function formatSignature(index) {
  if (index > 0) return String(index) + "s";
  if (index < 0) return String(-index) + "f";
  return "0";
}

function scaleFor(mode) {
  return mode === "major" ? MAJOR_INTERVALS : MINOR_INTERVALS;
}

module.exports = {
  PITCH_NAMES, MAJOR_INTERVALS, MINOR_INTERVALS, validateTrack, buildTrack,
  cloneTrack, signatureIndex, formatSignature, scaleFor,
};
