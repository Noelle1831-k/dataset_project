"use strict";

function elementArea(item) {
  return item.w * item.h;
}

function rankingKey(item) {
  return [-elementArea(item), item.y, item.x];
}

function compareRanked(first, second) {
  const a = rankingKey(first);
  const b = rankingKey(second);
  if (a[0] !== b[0]) {
    return a[0] - b[0];
  }
  if (a[1] !== b[1]) {
    return a[1] - b[1];
  }
  if (a[2] !== b[2]) {
    return a[2] - b[2];
  }
  if (first.id < second.id) {
    return -1;
  }
  return first.id > second.id ? 1 : 0;
}

function rankElements(items, limit) {
  if (limit <= 0) {
    return [];
  }
  const ordered = items.slice();
  ordered.sort(compareRanked);
  return ordered.slice(0, Math.min(limit, ordered.length));
}

function rankSummary(items, limit) {
  const result = [];
  const selected = rankElements(items, limit);
  for (let index = 0; index < selected.length; index += 1) {
    const item = selected[index];
    result.push([index + 1, item.id, elementArea(item)]);
  }
  return result;
}

module.exports = { elementArea, rankingKey, compareRanked, rankElements, rankSummary };
