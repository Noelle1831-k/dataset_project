"use strict";

const INSTRUMENTS = ["drum", "bass", "keys", "lead", "pad"];
const MAX_STEPS = 32;
const MAX_BEATS = 256;

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntToken(token, lo, hi) {
  if (token === undefined || token === null) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  if (value < lo || value > hi) {
    return null;
  }
  return value;
}

function validId(token) {
  return /^[A-Za-z0-9_-]{1,16}$/.test(token);
}

function validInstrument(token) {
  return INSTRUMENTS.indexOf(token.toLowerCase()) >= 0;
}

function parsePattern(token) {
  const parts = token.split(",");
  if (parts.length < 1 || parts.length > MAX_STEPS) {
    return null;
  }
  const steps = [];
  let beats = 0;
  for (const part of parts) {
    const pieces = part.split(":");
    if (pieces.length !== 2) {
      return null;
    }
    const pitch = parseIntToken(pieces[0], 0, 127);
    const length = parseIntToken(pieces[1], 1, 8);
    if (pitch === null || length === null) {
      return null;
    }
    steps.push({ pitch, length });
    beats += length;
  }
  if (beats > MAX_BEATS) {
    return null;
  }
  return { steps, beats };
}

function parseActive(token) {
  return parseIntToken(token, 0, 1);
}

module.exports = {
  INSTRUMENTS,
  MAX_STEPS,
  MAX_BEATS,
  splitLine,
  parseIntToken,
  validId,
  validInstrument,
  parsePattern,
  parseActive,
};
