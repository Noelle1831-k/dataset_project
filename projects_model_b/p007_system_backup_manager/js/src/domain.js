"use strict";

const { LexError, VALID_MODES, isValidId, isValidTarget } = require("./lexer");

const MODE_FULL = "FULL";
const MODE_INCR = "INCR";
const DEFAULT_RATIO = { FULL: 9000, INCR: 3000 };
const SIZE_MAX = 1000000;
const RATIO_MAX = 10000;

function normalizeMode(value) {
  const mode = value.toUpperCase();
  if (!VALID_MODES.includes(mode)) {
    throw new LexError("BAD_MODE");
  }
  return mode;
}

function defaultRatio(mode) {
  return DEFAULT_RATIO[mode];
}

function createArchive(ident, target, mode, size, ratio) {
  if (!isValidId(ident)) {
    throw new LexError("BAD_ID");
  }
  if (!isValidTarget(target)) {
    throw new LexError("BAD_TARGET");
  }
  const normalized = normalizeMode(mode);
  if (size < 0 || size > SIZE_MAX) {
    throw new LexError("RANGE");
  }
  let effectiveRatio = ratio;
  if (effectiveRatio === undefined) {
    effectiveRatio = defaultRatio(normalized);
  }
  if (effectiveRatio < 0 || effectiveRatio > RATIO_MAX) {
    throw new LexError("RANGE");
  }
  return {
    ident,
    target,
    mode: normalized,
    size,
    ratio: effectiveRatio,
  };
}

function effectiveMb(archive) {
  return Math.floor((archive.size * archive.ratio) / 10000);
}

function cloneArchive(archive) {
  return {
    ident: archive.ident,
    target: archive.target,
    mode: archive.mode,
    size: archive.size,
    ratio: archive.ratio,
  };
}

function restoreCost(archive) {
  return Math.floor((effectiveMb(archive) * 3) / 2) + 7;
}

function restoreStatus(cost, budget) {
  if (budget === undefined || budget === null || budget >= cost) {
    return { status: "FULL", remaining: 0 };
  }
  if (budget <= 0) {
    return { status: "BLOCKED", remaining: cost };
  }
  return { status: "PARTIAL", remaining: cost - budget };
}

module.exports = {
  MODE_FULL,
  MODE_INCR,
  DEFAULT_RATIO,
  SIZE_MAX,
  RATIO_MAX,
  normalizeMode,
  defaultRatio,
  createArchive,
  effectiveMb,
  cloneArchive,
  restoreCost,
  restoreStatus,
};
