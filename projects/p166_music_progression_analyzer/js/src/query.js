"use strict";

const parser = require("./parser");
const storeModule = require("./store");

const ROMAN_MAJOR = ["I", "bII", "II", "bIII", "III", "IV", "bV", "V", "bVI", "VI", "bVII", "VII"];
const ROMAN_MINOR = ["I", "bII", "II", "III", "#III", "IV", "#IV", "V", "VI", "#VI", "VII", "#VII"];
const LOWER_QUALITIES = [1, 2, 5];

function chordTension(pc, qual, keyRoot, mode) {
  const scale = mode === "maj" ? storeModule.MAJOR_SCALE : storeModule.MINOR_SCALE;
  const offset = ((pc - keyRoot) % 12 + 12) % 12;
  const base = storeModule.QUALITY_TENSION[qual];
  let diatonic = false;
  for (let i = 0; i < scale.length; i += 1) {
    if (scale[i] === offset) {
      diatonic = true;
      break;
    }
  }
  return diatonic ? base : base + 2;
}

function romanNumeral(pc, keyRoot, mode, qual) {
  const offset = ((pc - keyRoot) % 12 + 12) % 12;
  const table = mode === "maj" ? ROMAN_MAJOR : ROMAN_MINOR;
  const label = table[offset];
  if (LOWER_QUALITIES.indexOf(qual) >= 0) {
    return label.toLowerCase();
  }
  return label;
}

function chordRows(track, lo, hi) {
  const start = lo === undefined ? 0 : lo;
  const end = hi === undefined ? track.length() - 1 : hi;
  const rows = [];
  let index = start;
  while (index <= end) {
    if (index < 0 || index >= track.length()) {
      index += 1;
      continue;
    }
    const chord = track.chords[index];
    const tension = chordTension(chord.pc, chord.qual, track.root, track.mode);
    rows.push(
      "CHORD " + index + " " + parser.canonicalChord(chord) + " " +
      romanNumeral(chord.pc, track.root, track.mode, chord.qual) + " " + tension
    );
    index += 1;
  }
  return rows;
}

function intervalPattern(chords) {
  if (chords.length < 3) {
    return [0, 0, 0];
  }
  const deltas = [];
  for (let i = 0; i < chords.length - 1; i += 1) {
    deltas.push((chords[i + 1].pc - chords[i].pc + 12) % 12);
  }
  const counts = new Map();
  const keys = [];
  for (let i = 0; i < deltas.length - 1; i += 1) {
    const key = deltas[i] * 100 + deltas[i + 1];
    if (!counts.has(key)) {
      counts.set(key, 0);
      keys.push({ a: deltas[i], b: deltas[i + 1], key: key });
    }
    counts.set(key, counts.get(key) + 1);
  }
  keys.sort(function (left, right) {
    if (left.a !== right.a) {
      return left.a - right.a;
    }
    return left.b - right.b;
  });
  let best = [0, 0, 0];
  for (let i = 0; i < keys.length; i += 1) {
    const tally = counts.get(keys[i].key);
    if (tally > best[0]) {
      best = [tally, keys[i].a, keys[i].b];
    }
  }
  return best;
}

module.exports = {
  ROMAN_MAJOR: ROMAN_MAJOR,
  ROMAN_MINOR: ROMAN_MINOR,
  chordTension: chordTension,
  romanNumeral: romanNumeral,
  chordRows: chordRows,
  intervalPattern: intervalPattern,
};
