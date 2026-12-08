"use strict";

const domain = require("./domain");
const journal = require("./journal");
const lexer = require("./lexer");

const CREATE_KEYS = new Set(["id", "len", "upper", "lower", "digits", "symbols", "ambiguous", "seed"]);
const UPDATE_KEYS = new Set(["id", "len", "upper", "lower", "digits", "symbols", "ambiguous", "seed"]);

function createEngine(registry, log) {
  function commit(kind, recipe, before) {
    registry.put(recipe);
    const revision = registry.getRevision() + 1;
    log.record(kind, recipe.rid, before, registry.getRevision());
    registry.setRevision(revision);
    return revision;
  }

  function create(values) {
    lexer.rejectUnknown(values, CREATE_KEYS);
    const recipe = domain.buildRecipe(values);
    if (registry.exists(recipe.rid)) throw lexer.makeError("E_DUPLICATE", "id already exists");
    const revision = commit("create", recipe, null);
    return ["OK CREATE id=" + recipe.rid + " rev=" + revision];
  }

  function update(values) {
    lexer.rejectUnknown(values, UPDATE_KEYS);
    const rid = lexer.parseId(values, "id", true);
    const current = registry.get(rid);
    if (current === undefined) throw lexer.makeError("E_NOT_FOUND", "unknown id");
    const changed = Array.from(UPDATE_KEYS).filter((key) =>
      key !== "id" && Object.prototype.hasOwnProperty.call(values, key));
    if (changed.length === 0) throw lexer.makeError("E_ARG", "update needs a policy field");
    const before = domain.cloneRecipe(current);
    const length = lexer.parseInteger(values, "len", 4, 128, current.length, false);
    const upper = lexer.parseBool(values, "upper", false, current.upper);
    const lower = lexer.parseBool(values, "lower", false, current.lower);
    const digits = lexer.parseBool(values, "digits", false, current.digits);
    const symbols = lexer.parseBool(values, "symbols", false, current.symbols);
    const ambiguous = lexer.parseBool(values, "ambiguous", false, current.ambiguous);
    const seed = lexer.parseInteger(values, "seed", 1, 2147483647, current.seed, false);
    domain.validatePolicy(length, upper, lower, digits, symbols);
    current.length = length;
    current.upper = upper;
    current.lower = lower;
    current.digits = digits;
    current.symbols = symbols;
    current.ambiguous = ambiguous;
    current.seed = seed;
    domain.invalidate(current);
    const revision = commit("update", current, before);
    return ["OK UPDATE id=" + rid + " rev=" + revision + " version=" + current.version];
  }

  function remove(values) {
    lexer.rejectUnknown(values, new Set(["id"]));
    const rid = lexer.parseId(values, "id", true);
    const current = registry.get(rid);
    if (current === undefined) throw lexer.makeError("E_NOT_FOUND", "unknown id");
    const before = domain.cloneRecipe(current);
    registry.remove(rid);
    const revision = registry.getRevision() + 1;
    log.record("remove", rid, before, registry.getRevision());
    registry.setRevision(revision);
    return ["OK REMOVE id=" + rid + " rev=" + revision];
  }

  function generate(values) {
    lexer.rejectUnknown(values, new Set(["id"]));
    const rid = lexer.parseId(values, "id", true);
    const recipe = registry.get(rid);
    if (recipe === undefined) throw lexer.makeError("E_NOT_FOUND", "unknown id");
    const before = domain.cloneRecipe(recipe);
    recipe.password = materialize(recipe);
    recipe.generated = true;
    recipe.entropy = recipe.length * Math.max(1, domain.ilog2(domain.poolSize(recipe)));
    recipe.score = domain.signedScore(recipe);
    recipe.version += 1;
    const revision = commit("generate", recipe, before);
    return ["PASSWORD id=" + rid + " value=" + recipe.password +
      " len=" + recipe.length + " entropy=" + recipe.entropy +
      " score=" + recipe.score + " rev=" + revision + " version=" + recipe.version];
  }

  return { create, update, remove, generate, commit };
}

function xorshift32(input) {
  let state = input >>> 0;
  state = (state ^ ((state << 13) >>> 0)) >>> 0;
  state = (state ^ (state >>> 17)) >>> 0;
  state = (state ^ ((state << 5) >>> 0)) >>> 0;
  return state >>> 0;
}

function materialize(recipe) {
  const pools = [];
  for (const [, alphabet] of domain.enabledPools(recipe)) {
    pools.push(domain.cleanAlphabet(alphabet, recipe.ambiguous));
  }
  const chars = [];
  let state = recipe.seed >>> 0;
  for (const pool of pools) {
    state = xorshift32(state);
    chars.push(pool[state % pool.length]);
  }
  while (chars.length < recipe.length) {
    state = xorshift32(state);
    const pool = pools[state % pools.length];
    const index = state % pool.length;
    chars.push(pool[index]);
  }
  for (let pos = chars.length - 1; pos > 0; pos -= 1) {
    state = xorshift32(state);
    const swap = state % (pos + 1);
    const saved = chars[pos];
    chars[pos] = chars[swap];
    chars[swap] = saved;
  }
  return chars.join("");
}

module.exports = { createEngine, xorshift32, materialize };
