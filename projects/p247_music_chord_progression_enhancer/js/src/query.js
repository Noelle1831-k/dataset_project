"use strict";

// Harmonic lookups, function predicates and the SHOW range scan.

const parser = require("./parser");

const BASE_MAJOR = [0, 20, 15, 10, 25, 5, 35];
const BASE_MINOR = [0, 30, 15, 12, 25, 8, 35];
const DIATONIC_MAJOR = [false, true, true, false, false, true, true];
const DIATONIC_MINOR = [true, true, false, true, true, false, false];
const FUNCS = ["TONIC", "SUBDOMINANT", "DOMINANT"];

function baseTable(mode) {
  return mode === "major" ? BASE_MAJOR : BASE_MINOR;
}

function diatonicMinor(mode, deg) {
  if (deg < 0 || deg > 6) {
    return false;
  }
  const table = mode === "major" ? DIATONIC_MAJOR : DIATONIC_MINOR;
  return table[deg];
}

function funcClass(deg) {
  if (deg === 0 || deg === 2 || deg === 5) {
    return "TONIC";
  }
  if (deg === 1 || deg === 3) {
    return "SUBDOMINANT";
  }
  return "DOMINANT";
}

function chordTension(ch, mode) {
  const base = baseTable(mode);
  let total = base[ch.deg] + parser.EXTS_ADD[ch.ext] + ch.bass * 12;
  if (ch.minor !== diatonicMinor(mode, ch.deg)) {
    total += 8;
  }
  return total;
}

function progressionTension(prog) {
  let total = 0;
  const table = baseTable(prog.mode);
  for (let i = 0; i < prog.chords.length; i += 1) {
    const ch = prog.chords[i];
    total += table[ch.deg] + parser.EXTS_ADD[ch.ext] + ch.bass * 12;
    if (ch.minor !== diatonicMinor(prog.mode, ch.deg)) {
      total += 8;
    }
  }
  return total;
}

function opShow(store, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR SYNTAX"];
  }
  const pid = args[0];
  if (!parser.validId(pid)) {
    return ["ERR ID"];
  }
  const prog = store.get(pid);
  if (prog === null) {
    return ["ERR NO_PROGRESSION"];
  }
  let want = null;
  if (args.length === 2) {
    want = args[1];
    if (FUNCS.indexOf(want) < 0) {
      return ["ERR ARG"];
    }
  }
  const chords = prog.chords;
  const lines = ["SHOW " + pid + " " + String(chords.length)];
  let pos = 0;
  for (let i = 0; i < chords.length; i += 1) {
    const ch = chords[i];
    pos += 1;
    const tag = funcClass(ch.deg);
    if (want !== null && tag !== want) {
      continue;
    }
    const body = parser.renderChord(ch) + " " + tag + " " + String(chordTension(ch, prog.mode));
    lines.push("CHORD " + String(pos) + " " + body);
  }
  return lines;
}

module.exports = {
  BASE_MAJOR: BASE_MAJOR,
  BASE_MINOR: BASE_MINOR,
  FUNCS: FUNCS,
  baseTable: baseTable,
  diatonicMinor: diatonicMinor,
  funcClass: funcClass,
  chordTension: chordTension,
  progressionTension: progressionTension,
  opShow: opShow,
};
