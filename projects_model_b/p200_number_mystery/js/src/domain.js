"use strict";

const LEVEL_MIN = 1;
const LEVEL_MAX = 5;
const VALUE_MIN = -9999;
const VALUE_MAX = 9999;
const TOP_MIN = 1;
const TOP_MAX = 256;
const STEP_MAX = 8;
const TARGET_BASE = 300;
const TARGET_PER_LEVEL = 100;

function createEntry(ident, value) {
  if (!Number.isInteger(ident) || ident < 1 || value < VALUE_MIN || value > VALUE_MAX) {
    return null;
  }
  return { ident, value };
}

function targetFor(level) {
  return TARGET_BASE + TARGET_PER_LEVEL * level;
}

function normalizeMode(text) {
  const mode = text.toLowerCase();
  return mode === "asc" || mode === "desc" ? mode : null;
}

function direction(mode) {
  return mode === "asc" ? 1 : -1;
}

function applyRule(value, level, mode) {
  return value + direction(mode) * level;
}

function floorDiv(numerator, denominator) {
  if (denominator <= 0) {
    throw new Error("positive denominator required");
  }
  if (numerator >= 0) {
    return Math.floor(numerator / denominator);
  }
  return -Math.floor((-numerator + denominator - 1) / denominator);
}

module.exports = {
  LEVEL_MIN, LEVEL_MAX, VALUE_MIN, VALUE_MAX, TOP_MIN, TOP_MAX, STEP_MAX,
  TARGET_BASE, TARGET_PER_LEVEL,
  createEntry, targetFor, normalizeMode, direction, applyRule, floorDiv,
};
