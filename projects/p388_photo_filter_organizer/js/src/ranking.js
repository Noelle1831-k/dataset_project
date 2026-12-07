"use strict";

function strengthComponent(item) {
  return item.strength * 2;
}

function tagComponent(item) {
  return item.tags.length * 7;
}

function preferenceComponent(item) {
  return item.favorite * 25;
}

function filterScore(item) {
  return strengthComponent(item) + tagComponent(item) +
    preferenceComponent(item) + item.name.length;
}

function rankFilters(store, limit, category) {
  const chosen = [];
  for (let idx = 0; idx < store.length; idx += 1) {
    const item = store[idx];
    if (category === "*" || item.category === category) {
      chosen.push(item);
    }
  }
  chosen.sort((left, right) => {
    const delta = filterScore(right) - filterScore(left);
    if (delta !== 0) {
      return delta;
    }
    return left.id - right.id;
  });
  const count = Math.min(limit, chosen.length);
  const lines = ["RANKED " + count];
  for (let idx = 0; idx < count; idx += 1) {
    const item = chosen[idx];
    lines.push(item.id + " " + filterScore(item));
  }
  return lines;
}

module.exports = {
  strengthComponent,
  tagComponent,
  preferenceComponent,
  filterScore,
  rankFilters,
};
