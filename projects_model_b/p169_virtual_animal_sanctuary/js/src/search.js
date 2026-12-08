"use strict";

const { scoreOf } = require("./domain");

function has(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key);
}

function matches(animal, args) {
  if (has(args, "species") && animal.species !== args.species) {
    return false;
  }
  if (has(args, "habitat") && animal.habitat !== args.habitat) {
    return false;
  }
  if (has(args, "status") && animal.status !== args.status) {
    return false;
  }
  if (has(args, "min_wellness") && animal.wellness < args.min_wellness) {
    return false;
  }
  return true;
}

function byIdent(left, right) {
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function filterResidents(registry, args) {
  const selected = registry.all().filter((animal) => matches(animal, args));
  selected.sort(byIdent);
  return selected;
}

function rankResidents(registry, top) {
  const ranked = registry.all().slice();
  ranked.sort((left, right) => {
    const delta = scoreOf(right) - scoreOf(left);
    if (delta !== 0) {
      return delta;
    }
    return byIdent(left, right);
  });
  if (top < ranked.length) {
    return ranked.slice(0, top);
  }
  return ranked;
}

module.exports = { matches, filterResidents, rankResidents };
