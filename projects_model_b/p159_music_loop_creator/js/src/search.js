'use strict';

const { densityBp, energy, hits } = require('./domain');

/** Compare ASCII identifiers without locale sensitivity. */
function compareId(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

/** Predicate scan over instrument plus inclusive tempo bounds. */
function scanLoops(registry, instrument, tempoMin, tempoMax) {
  const selected = [];
  for (const loop of registry.all()) {
    if (instrument !== 'all' && loop.instrument !== instrument) continue;
    if (loop.tempo < tempoMin || loop.tempo > tempoMax) continue;
    selected.push(loop);
  }
  return selected;
}

/** Multi-key comparator with deterministic secondary and id tie-breaks. */
function compareLoops(mode) {
  return (left, right) => {
    if (mode === 'tempo') return left.tempo - right.tempo || compareId(left, right);
    if (mode === 'density') {
      return densityBp(right) - densityBp(left) || energy(right) - energy(left) || compareId(left, right);
    }
    if (mode === 'energy') {
      return energy(right) - energy(left) || densityBp(right) - densityBp(left) || compareId(left, right);
    }
    if (mode === 'hits') return hits(right) - hits(left) || compareId(left, right);
    return compareId(left, right);
  };
}

/** Rank the predicate result and take the first top entries. */
function selectLoops(registry, instrument, tempoMin, tempoMax, mode, top) {
  const matches = scanLoops(registry, instrument, tempoMin, tempoMax);
  matches.sort(compareLoops(mode));
  return matches.slice(0, top);
}

module.exports = { scanLoops, compareLoops, selectLoops };
