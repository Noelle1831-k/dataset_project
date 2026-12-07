"use strict";

const store = require("./store");

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function betterCandidate(candidate, leader) {
  if (candidate.value !== leader.value) {
    return candidate.value > leader.value;
  }
  if (candidate.weight !== leader.weight) {
    return candidate.weight < leader.weight;
  }
  return candidate.id < leader.id;
}

function bestCollected(state) {
  let best = null;
  for (let index = 0; index < store.TREASURES.length; index += 1) {
    if (!state.collected[index]) {
      continue;
    }
    if (best === null || betterCandidate(store.TREASURES[index], store.TREASURES[best])) {
      best = index;
    }
  }
  return best;
}

function statsCommand(state) {
  const values = [];
  let weightSum = 0;
  let valueSum = 0;
  for (let index = 0; index < store.TREASURES.length; index += 1) {
    if (state.collected[index]) {
      const item = store.TREASURES[index];
      values.push(item.value);
      valueSum += item.value;
      weightSum += item.weight;
    }
  }
  const count = values.length;
  const meanValue = count === 0 ? 0 : Math.floor(valueSum / count);
  const middleValue = medianValue(values);
  const best = bestCollected(state);
  const bestId = best === null ? "NONE" : store.TREASURES[best].id;
  console.log(`STATS actions=${state.ops} undos=${state.undos} dives=${state.dives} scans=${state.scans} collected=${count} value=${valueSum} weight=${weightSum} mean=${meanValue} median=${middleValue} top=${bestId} sites=${store.visitedCount(state)} oxygen=${state.oxygen}`);
}

module.exports = { medianValue, statsCommand };
