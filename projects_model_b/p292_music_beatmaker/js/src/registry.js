"use strict";

const { InputError } = require("./lexer");
const { SOUNDS, clonePattern } = require("./domain");

function createRegistry() {
  const patterns = new Map();
  const bySound = new Map(SOUNDS.map((sound) => [sound, []]));
  let mutations = 0;
  let placements = 0;

  function add(pattern) {
    if (patterns.has(pattern.ident)) throw new InputError("EXISTS", "pattern already defined");
    patterns.set(pattern.ident, pattern);
    bySound.get(pattern.sound).push(pattern.ident);
  }

  function get(ident) {
    const pattern = patterns.get(ident);
    if (pattern === undefined) throw new InputError("NOT_FOUND", "unknown pattern");
    return pattern;
  }

  function has(ident) {
    return patterns.has(ident);
  }

  function all() {
    return Array.from(patterns.values()).sort((left, right) =>
      left.ident < right.ident ? -1 : (left.ident > right.ident ? 1 : 0));
  }

  function sound(name) {
    const ids = (bySound.get(name) || []).slice().sort();
    return ids.map((ident) => patterns.get(ident));
  }

  function recordChange() { mutations += 1; }
  function recordPlacement() { placements += 1; }

  function aggregate() {
    let hits = 0;
    let velocitySum = 0;
    for (const pattern of all()) {
      hits += pattern.hits();
      velocitySum += pattern.velocitySum();
    }
    return { patterns: patterns.size, hits, velocitySum, mutations, placements };
  }

  return { add, get, has, all, sound, recordChange, recordPlacement, aggregate };
}

function snapshotRegistry(repo) {
  const copy = createRegistry();
  for (const pattern of repo.all()) copy.add(clonePattern(pattern));
  const totals = repo.aggregate();
  for (let index = 0; index < totals.mutations; index += 1) copy.recordChange();
  for (let index = 0; index < totals.placements; index += 1) copy.recordPlacement();
  return copy;
}

module.exports = { createRegistry, snapshotRegistry };
