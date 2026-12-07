const { allHits } = require("./store");

function matchesSound(hit, sound) {
  return sound === "*" || hit.sound === sound;
}

function inRange(hit, low, high) {
  return hit.step >= low && hit.step <= high;
}

function compareHits(left, right) {
  if (left.step !== right.step) {
    return left.step - right.step;
  }
  if (left.vel !== right.vel) {
    return right.vel - left.vel;
  }
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function filterHits(state, sound) {
  return allHits(state)
    .filter((hit) => matchesSound(hit, sound))
    .map((hit) => ({ ...hit }));
}

function queryHits(state, sound, low, high) {
  const selected = filterHits(state, sound)
    .filter((hit) => inRange(hit, low, high));
  selected.sort(compareHits);
  return selected;
}

function countSteps(state, sound, low, high) {
  let count = 0;
  for (const hit of filterHits(state, sound)) {
    if (inRange(hit, low, high)) {
      count += 1;
    }
  }
  return count;
}

module.exports = { matchesSound, inRange, filterHits, queryHits, countSteps };
