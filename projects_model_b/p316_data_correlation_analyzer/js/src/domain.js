// Domain vocabulary, entity builders and classification policy.
const lexer = require("./lexer");

const MAX_OBS = 400;
const MAX_VARS = 6;
const MAX_K = 10;
const JOURNAL_LIMIT = 100;

const STRONG_BP = 8000;
const MODERATE_BP = 5000;
const WEAK_BP = 2000;

const DIR_POS = "POS";
const DIR_NEG = "NEG";
const DIR_ZERO = "ZERO";

const CLASS_STRONG = "STRONG";
const CLASS_MODERATE = "MODERATE";
const CLASS_WEAK = "WEAK";
const CLASS_NONE = "NONE";

function buildObservation(oidRaw, pairs) {
  const oid = lexer.parseId(oidRaw);
  const names = Object.keys(pairs);
  if (names.length === 0) {
    throw lexer.makeError("EMPTY", "fields");
  }
  if (names.length > MAX_VARS) {
    throw lexer.makeError("CAP", "vars");
  }
  const values = {};
  for (const name of names) {
    const varName = lexer.parseVar(name);
    values[varName] = lexer.parseIntBounded(pairs[name], lexer.MIN_INT, lexer.MAX_INT);
  }
  return { id: oid, values };
}

function validatePatch(pairs) {
  const names = Object.keys(pairs);
  if (names.length === 0) {
    throw lexer.makeError("EMPTY", "fields");
  }
  if (names.length > MAX_VARS) {
    throw lexer.makeError("CAP", "vars");
  }
  const patch = {};
  for (const name of names) {
    const varName = lexer.parseVar(name);
    patch[varName] = lexer.parseIntBounded(pairs[name], lexer.MIN_INT, lexer.MAX_INT);
  }
  return patch;
}

function magnitude(rBp) {
  return rBp >= 0 ? rBp : -rBp;
}

function direction(rBp) {
  if (rBp > 0) {
    return DIR_POS;
  }
  if (rBp < 0) {
    return DIR_NEG;
  }
  return DIR_ZERO;
}

function classify(rBp) {
  const mag = magnitude(rBp);
  if (mag >= STRONG_BP) {
    return CLASS_STRONG;
  }
  if (mag >= MODERATE_BP) {
    return CLASS_MODERATE;
  }
  if (mag >= WEAK_BP) {
    return CLASS_WEAK;
  }
  return CLASS_NONE;
}

module.exports = {
  MAX_OBS,
  MAX_VARS,
  MAX_K,
  JOURNAL_LIMIT,
  STRONG_BP,
  MODERATE_BP,
  WEAK_BP,
  DIR_POS,
  DIR_NEG,
  DIR_ZERO,
  CLASS_STRONG,
  CLASS_MODERATE,
  CLASS_WEAK,
  CLASS_NONE,
  buildObservation,
  validatePatch,
  magnitude,
  direction,
  classify,
};
