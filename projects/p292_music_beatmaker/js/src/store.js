const MAX_HITS = 128;
const MAX_HISTORY = 128;

function makeState() {
  return {
    bpm: 120,
    swing: 50,
    grid: 4,
    hits: new Map(),
    history: [],
  };
}

function findHit(state, hitId) {
  return state.hits.get(hitId) || null;
}

function putHit(state, hit) {
  if (state.hits.size >= MAX_HITS && !state.hits.has(hit.id)) {
    return false;
  }
  state.hits.set(hit.id, hit);
  return true;
}

function dropHit(state, hitId) {
  return state.hits.delete(hitId);
}

function allHits(state) {
  return Array.from(state.hits.values());
}

function distinctSounds(state) {
  return new Set(allHits(state).map((hit) => hit.sound)).size;
}

function distinctSteps(state) {
  return new Set(allHits(state).map((hit) => hit.step)).size;
}

module.exports = {
  MAX_HITS, MAX_HISTORY, makeState, findHit, putHit, dropHit,
  allHits, distinctSounds, distinctSteps,
};
