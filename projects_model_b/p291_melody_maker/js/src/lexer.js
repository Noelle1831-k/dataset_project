"use strict";

const STYLES = ["pop", "jazz", "classical", "rock", "folk", "edm"];
const INSTRUMENTS = ["piano", "guitar", "violin", "flute", "synth", "drums"];
const PITCHES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenizeLine(line) {
  const parts = line.trim().split(/\s+/).filter((part) => part.length > 0);
  if (parts.length === 0) {
    return { command: "", fields: [] };
  }
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    throw new LexError("SYNTAX");
  }
  const fields = [];
  for (const raw of parts.slice(1)) {
    if (!raw.includes("=")) {
      throw new LexError("SYNTAX");
    }
    const cut = raw.indexOf("=");
    const key = raw.slice(0, cut);
    const value = raw.slice(cut + 1);
    if (!/^[A-Za-z][A-Za-z0-9_]*$/.test(key) || value.length === 0) {
      throw new LexError("SYNTAX");
    }
    fields.push({ key: key.toLowerCase(), value });
  }
  return { command, fields };
}

function decodeFields(fields) {
  const mapping = {};
  for (const field of fields) {
    if (Object.prototype.hasOwnProperty.call(mapping, field.key)) {
      throw new LexError("SYNTAX");
    }
    mapping[field.key] = field.value;
  }
  return mapping;
}

function parseIntStrict(mapping, key, required, fallback, low, high) {
  if (!Object.prototype.hasOwnProperty.call(mapping, key)) {
    if (required) {
      throw new LexError("SYNTAX");
    }
    return fallback;
  }
  const text = mapping[key];
  if (!/^[0-9]+$/.test(text)) {
    throw new LexError("SYNTAX");
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) ||
      (low !== null && value < low) || (high !== null && value > high)) {
    throw new LexError("ARG");
  }
  return value;
}

function parseId(mapping) {
  if (!Object.prototype.hasOwnProperty.call(mapping, "id")) {
    throw new LexError("SYNTAX");
  }
  const value = mapping.id;
  if (!/^[A-Za-z][A-Za-z0-9_]*$/.test(value) || value.includes("__") ||
      value.length > 24) {
    throw new LexError(value.length > 24 ? "ARG" : "SYNTAX");
  }
  return value;
}

function decodePitch(text) {
  if (!/^[A-Ga-g](#)?[0-9]$/.test(text)) {
    throw new LexError("ARG");
  }
  const letter = text[0].toUpperCase();
  const accidental = text.length === 3 ? "#" : "";
  const octave = Number.parseInt(text[text.length - 1], 10);
  const pitchClass = PITCHES.indexOf(letter + accidental);
  const midi = (octave + 1) * 12 + pitchClass;
  if (midi < 0 || midi > 127) {
    throw new LexError("ARG");
  }
  return { midi, canonical: letter + accidental + octave };
}

module.exports = { STYLES, INSTRUMENTS, PITCHES, LexError, tokenizeLine,
  decodeFields, parseIntStrict, parseId, decodePitch };
