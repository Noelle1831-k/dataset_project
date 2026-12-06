"use strict";

const NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
const LETTER_PITCH = { C: 0, D: 2, E: 4, F: 5, G: 7, A: 9, B: 11 };

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  let start = 0;
  if (token[0] === "-" || token[0] === "+") {
    start = 1;
  }
  if (start === token.length) {
    return null;
  }
  for (let index = start; index < token.length; index += 1) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  let value = 0;
  for (let index = start; index < token.length; index += 1) {
    value = value * 10 + (token.charCodeAt(index) - 48);
  }
  if (token[0] === "-") {
    value = -value;
  }
  return value;
}

function parsePositive(token) {
  const value = parseInteger(token);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

function parsePitch(token) {
  const numeric = parseInteger(token);
  if (numeric !== null) {
    if (numeric < 0 || numeric > 11) {
      return null;
    }
    return numeric;
  }
  if (token === null || token.length < 1 || token.length > 2) {
    return null;
  }
  const letter = token[0].toUpperCase();
  if (!Object.prototype.hasOwnProperty.call(LETTER_PITCH, letter)) {
    return null;
  }
  let base = LETTER_PITCH[letter];
  if (token.length === 2) {
    const accidental = token[1];
    if (accidental === "#") {
      base += 1;
    } else if (accidental === "b" || accidental === "B") {
      base -= 1;
    } else {
      return null;
    }
  }
  return ((base % 12) + 12) % 12;
}

function parseNotes(tokens, minimum = 1, maximum = 12) {
  if (tokens.length < minimum || tokens.length > maximum) {
    return null;
  }
  const notes = [];
  for (const token of tokens) {
    const pitch = parsePitch(token);
    if (pitch === null) {
      return null;
    }
    notes.push(pitch);
  }
  return notes;
}

function pitchName(pitch) {
  if (pitch < 0 || pitch > 11) {
    return "?";
  }
  return NOTE_NAMES[pitch];
}

module.exports = { parseInteger, parsePositive, parsePitch, parseNotes, pitchName };
