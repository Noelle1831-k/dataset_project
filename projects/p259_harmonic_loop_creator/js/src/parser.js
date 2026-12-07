"use strict";

const ROOTS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"];

const QUALITIES = {
  maj: [0, 4, 7],
  min: [0, 3, 7],
  dom7: [0, 4, 7, 10],
  maj7: [0, 4, 7, 11],
  min7: [0, 3, 7, 10],
  sus2: [0, 2, 7],
  sus4: [0, 5, 7],
  dim: [0, 3, 6],
  aug: [0, 4, 8],
};

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(token, low, high) {
  if (token === undefined || token === null || token.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(token) {
  if (token === undefined || token === null) {
    return false;
  }
  return /^[A-Za-z0-9_]{1,12}$/.test(token);
}

function parseRoot(token) {
  const text = token.toUpperCase();
  for (let index = 0; index < ROOTS.length; index += 1) {
    if (ROOTS[index] === text) {
      return index;
    }
  }
  return null;
}

function parseQuality(token) {
  const text = token.toLowerCase();
  if (!Object.prototype.hasOwnProperty.call(QUALITIES, text)) {
    return null;
  }
  return text;
}

function noteName(root, shift) {
  return ROOTS[(root + shift) % 12];
}

module.exports = {
  ROOTS,
  QUALITIES,
  tokenize,
  parseInteger,
  validId,
  parseRoot,
  parseQuality,
  noteName,
};
