"use strict";

const NOTE_BASE = { C: 0, D: 2, E: 4, F: 5, G: 7, A: 9, B: 11 };
const NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];
const QUALITY_NAMES = ["maj", "min", "dim", "aug", "dom7", "min7", "maj7"];
const MODES = ["maj", "min"];

function tokenize(line) {
  const parts = line.split(/\s+/);
  const tokens = [];
  for (let i = 0; i < parts.length; i += 1) {
    if (parts[i].length > 0) {
      tokens.push(parts[i]);
    }
  }
  return tokens;
}

function parseIntStrict(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 12) {
    return null;
  }
  let text = token;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    if (text[0] === "-") {
      sign = -1;
    }
    text = text.slice(1);
  }
  if (text.length === 0) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
  }
  return sign * value;
}

function validId(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 16 || token === "ALL") {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    const alpha = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z");
    const digit = ch >= "0" && ch <= "9";
    if (!alpha && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parseNote(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 2) {
    return -1;
  }
  const letter = token[0];
  if (!Object.prototype.hasOwnProperty.call(NOTE_BASE, letter)) {
    return -1;
  }
  let pc = NOTE_BASE[letter];
  if (token.length === 2) {
    const accidental = token[1];
    if (accidental === "#") {
      pc += 1;
    } else if (accidental === "b") {
      pc -= 1;
    } else {
      return -1;
    }
  }
  return ((pc % 12) + 12) % 12;
}

function noteName(pc) {
  return NOTE_NAMES[((pc % 12) + 12) % 12];
}

function parseChord(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  const first = token.indexOf(":");
  if (first >= 0 && token.indexOf(":", first + 1) >= 0) {
    return null;
  }
  let note = token;
  let quality = "maj";
  if (first >= 0) {
    note = token.slice(0, first);
    quality = token.slice(first + 1);
  }
  const qual = QUALITY_NAMES.indexOf(quality);
  if (qual < 0) {
    return null;
  }
  const pc = parseNote(note);
  if (pc < 0) {
    return null;
  }
  return { pc: pc, qual: qual };
}

function canonicalChord(chord) {
  return noteName(chord.pc) + ":" + QUALITY_NAMES[chord.qual];
}

module.exports = {
  NOTE_BASE: NOTE_BASE,
  NOTE_NAMES: NOTE_NAMES,
  QUALITY_NAMES: QUALITY_NAMES,
  MODES: MODES,
  tokenize: tokenize,
  parseIntStrict: parseIntStrict,
  validId: validId,
  parseNote: parseNote,
  noteName: noteName,
  parseChord: parseChord,
  canonicalChord: canonicalChord,
};
