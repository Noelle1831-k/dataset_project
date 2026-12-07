"use strict";

// Line tokenizer plus chord, identifier and integer argument parsers.

const ROMANS = ["I", "II", "III", "IV", "V", "VI", "VII"];
const KEYS = ["C", "Db", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"];
const MODES = ["major", "minor"];
const EXTS = ["", "7", "9", "6", "sus4", "dim", "aug"];
const EXTS_ADD = [0, 30, 55, 10, 20, 40, 50];
const BASS_MAX = 3;
const MAX_ID_LEN = 16;
const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

function parseInteger(tok) {
  if (!tok || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok[0] === "-") {
    start = 1;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(tok);
}

function validId(tok) {
  if (!tok || tok.length > MAX_ID_LEN) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    if (ID_CHARS.indexOf(tok[i]) < 0) {
      return false;
    }
  }
  return true;
}

function parseKey(tok) {
  return KEYS.indexOf(tok) >= 0 ? tok : null;
}

function parseMode(tok) {
  return MODES.indexOf(tok) >= 0 ? tok : null;
}

function parseChord(tok) {
  if (!tok) {
    return null;
  }
  let body = tok;
  let bass = 0;
  const slash = tok.indexOf("/");
  if (slash >= 0) {
    body = tok.slice(0, slash);
    bass = parseInteger(tok.slice(slash + 1));
    if (bass === null || bass < 1 || bass > BASS_MAX) {
      return null;
    }
  }
  let roman = null;
  let minor = false;
  for (let i = 6; i >= 0; i -= 1) {
    const upper = ROMANS[i];
    if (body.startsWith(upper)) {
      roman = upper;
      minor = false;
      break;
    }
    const lower = upper.toLowerCase();
    if (body.startsWith(lower)) {
      roman = lower;
      minor = true;
      break;
    }
  }
  if (roman === null) {
    return null;
  }
  const rest = body.slice(roman.length);
  let ext = -1;
  for (let k = 0; k < EXTS.length; k += 1) {
    if (rest === EXTS[k]) {
      ext = k;
      break;
    }
  }
  if (ext < 0) {
    return null;
  }
  if (ext === 5) {
    minor = true;
  }
  const deg = ROMANS.indexOf(roman.toUpperCase());
  return { deg: deg, minor: minor, ext: ext, bass: bass };
}

function renderChord(ch) {
  let roman = ROMANS[ch.deg];
  if (ch.minor) {
    roman = roman.toLowerCase();
  }
  let text = roman + EXTS[ch.ext];
  if (ch.bass > 0) {
    text = text + "/" + String(ch.bass);
  }
  return text;
}

function splitChords(tok) {
  if (!tok) {
    return null;
  }
  const out = [];
  const parts = tok.split(",");
  for (let i = 0; i < parts.length; i += 1) {
    const ch = parseChord(parts[i]);
    if (ch === null) {
      return null;
    }
    out.push(ch);
  }
  if (out.length === 0) {
    return null;
  }
  return out;
}

module.exports = {
  ROMANS: ROMANS,
  KEYS: KEYS,
  MODES: MODES,
  EXTS: EXTS,
  EXTS_ADD: EXTS_ADD,
  BASS_MAX: BASS_MAX,
  parseInteger: parseInteger,
  validId: validId,
  parseKey: parseKey,
  parseMode: parseMode,
  parseChord: parseChord,
  renderChord: renderChord,
  splitChords: splitChords,
};
