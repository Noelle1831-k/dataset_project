"use strict";

const FIELDS = ["bpm", "pitch", "gain", "dur"];
const BPM_MIN = 40;
const BPM_MAX = 300;
const PITCH_MIN = -24;
const PITCH_MAX = 24;
const GAIN_MAX = 10000;
const DUR_MIN = 100;
const DUR_MAX = 3600000;

function splitTokens(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isInteger(value)) {
    return null;
  }
  if (value < -2147483648 || value > 2147483647) {
    return null;
  }
  return value;
}

function validId(token) {
  if (typeof token !== "string") {
    return false;
  }
  return /^[a-z0-9_]{1,16}$/.test(token);
}

function validField(field) {
  return FIELDS.indexOf(field) >= 0;
}

function fieldBounds(field) {
  if (field === "bpm") {
    return [BPM_MIN, BPM_MAX];
  }
  if (field === "pitch") {
    return [PITCH_MIN, PITCH_MAX];
  }
  if (field === "gain") {
    return [0, GAIN_MAX];
  }
  if (field === "dur") {
    return [DUR_MIN, DUR_MAX];
  }
  return null;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

module.exports = {
  FIELDS,
  splitTokens,
  parseInteger,
  validId,
  validField,
  fieldBounds,
  inRange,
};
