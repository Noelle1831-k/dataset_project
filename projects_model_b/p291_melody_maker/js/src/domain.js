"use strict";

const { INSTRUMENTS, STYLES, LexError, decodePitch } = require("./lexer");

function normalizeStyle(text) {
  const style = text.toLowerCase();
  if (!STYLES.includes(style)) {
    throw new LexError("ARG");
  }
  return style;
}

function normalizeInstrument(text) {
  const instrument = text.toLowerCase();
  if (!INSTRUMENTS.includes(instrument)) {
    throw new LexError("ARG");
  }
  return instrument;
}

function buildTrack(ident, style, instrument, tempo) {
  return { ident, style: normalizeStyle(style),
    instrument: normalizeInstrument(instrument), tempo, notes: [] };
}

function buildNote(name, duration, velocity) {
  const decoded = decodePitch(name);
  return { name: decoded.canonical, midi: decoded.midi,
    dur: duration, vel: velocity };
}

function trackBeats(track) {
  let total = 0;
  for (const note of track.notes) {
    total += note.dur;
  }
  return total;
}

function trackVelocity(track) {
  let total = 0;
  for (const note of track.notes) {
    total += note.vel;
  }
  return total;
}

function pitchBounds(track) {
  if (track.notes.length === 0) {
    return { low: -1, high: -1 };
  }
  let low = track.notes[0].midi;
  let high = low;
  for (let index = 1; index < track.notes.length; index += 1) {
    const pitch = track.notes[index].midi;
    if (pitch < low) low = pitch;
    if (pitch > high) high = pitch;
  }
  return { low, high };
}

function cloneTrack(track) {
  return { ident: track.ident, style: track.style,
    instrument: track.instrument, tempo: track.tempo,
    notes: track.notes.map((note) => ({ ...note })) };
}

module.exports = { normalizeStyle, normalizeInstrument, buildTrack, buildNote,
  trackBeats, trackVelocity, pitchBounds, cloneTrack };
