"use strict";

const lexer = require("./lexer");

const UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const LOWER = "abcdefghijklmnopqrstuvwxyz";
const DIGITS = "0123456789";
const SYMBOLS = "!@#$%^&*()-_=+[]{};:,.?/";
const AMBIGUOUS = new Set(["O", "0", "o", "I", "l", "1", "|", "2", "Z", "5", "S", "8", "B"]);

function buildRecipe(values) {
  const rid = lexer.parseId(values, "id", true);
  const length = lexer.parseInteger(values, "len", 4, 128, undefined, true);
  const upper = lexer.parseBool(values, "upper", true, undefined);
  const lower = lexer.parseBool(values, "lower", true, undefined);
  const digits = lexer.parseBool(values, "digits", true, undefined);
  const symbols = lexer.parseBool(values, "symbols", true, undefined);
  const ambiguous = lexer.parseBool(values, "ambiguous", true, undefined);
  const seed = lexer.parseInteger(values, "seed", 1, 2147483647, undefined, true);
  validatePolicy(length, upper, lower, digits, symbols);
  return {
    rid, length, upper, lower, digits, symbols, ambiguous, seed,
    version: 1, generated: false, password: "", score: 0, entropy: 0,
  };
}

function validatePolicy(length, upper, lower, digits, symbols) {
  const classes = upper + lower + digits + symbols;
  if (classes === 0) throw lexer.makeError("E_ARG", "at least one class must be enabled");
  if (length < classes) throw lexer.makeError("E_RANGE", "length cannot cover enabled classes");
}

function classCount(recipe) {
  return recipe.upper + recipe.lower + recipe.digits + recipe.symbols;
}

function enabledPools(recipe) {
  const pools = [];
  if (recipe.upper) pools.push(["upper", UPPER]);
  if (recipe.lower) pools.push(["lower", LOWER]);
  if (recipe.digits) pools.push(["digits", DIGITS]);
  if (recipe.symbols) pools.push(["symbols", SYMBOLS]);
  return pools;
}

function cleanAlphabet(text, ambiguous) {
  if (!ambiguous) return text;
  let output = "";
  for (const ch of text) {
    if (!AMBIGUOUS.has(ch)) output += ch;
  }
  return output;
}

function poolSize(recipe) {
  let total = 0;
  for (const [, text] of enabledPools(recipe)) {
    total += cleanAlphabet(text, recipe.ambiguous).length;
  }
  return total;
}

function ilog2(value) {
  let current = value;
  let bits = 0;
  while (current > 1) {
    current = Math.floor(current / 2);
    bits += 1;
  }
  return bits;
}

function cloneRecipe(recipe) {
  return { ...recipe };
}

function signedScore(recipe) {
  if (!recipe.generated) return 0;
  const entropy = recipe.length * Math.max(1, ilog2(poolSize(recipe)));
  return entropy + 100 * classCount(recipe) +
    (recipe.symbols ? 25 : 0) + (recipe.digits ? 10 : 0);
}

function invalidate(recipe) {
  recipe.generated = false;
  recipe.password = "";
  recipe.score = 0;
  recipe.entropy = 0;
  recipe.version += 1;
}

module.exports = {
  UPPER, LOWER, DIGITS, SYMBOLS, AMBIGUOUS,
  buildRecipe, validatePolicy, classCount, enabledPools, cleanAlphabet,
  poolSize, ilog2, cloneRecipe, signedScore, invalidate,
};
