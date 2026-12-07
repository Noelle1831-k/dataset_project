"use strict";

const { STRUCTURE_INDEX, structureScore } = require("./domain");

const SORT_MODES = ["score", "level", "id"];

function resolveKind(raw) {
  if (raw === undefined) {
    return [null, null];
  }
  const kind = STRUCTURE_INDEX[raw];
  if (kind === undefined) {
    return [null, "BAD_TYPE"];
  }
  return [kind, null];
}

function filterStructures(items, kind, minlevel) {
  const selected = [];
  for (let index = 0; index < items.length; index += 1) {
    const item = items[index];
    if (kind !== null && item.kind !== kind) {
      continue;
    }
    if (item.level < minlevel) {
      continue;
    }
    selected.push(item);
  }
  return selected;
}

function sortStructures(items, mode) {
  const ordered = items.slice();
  if (mode === "id") {
    ordered.sort((left, right) => left.sid - right.sid);
  } else if (mode === "level") {
    ordered.sort(
      (left, right) =>
        right.level - left.level ||
        structureScore(right) - structureScore(left) ||
        left.sid - right.sid
    );
  } else {
    ordered.sort(
      (left, right) =>
        structureScore(right) - structureScore(left) ||
        right.level - left.level ||
        left.sid - right.sid
    );
  }
  return ordered;
}

function topK(items, limit) {
  if (limit === null || limit === undefined || limit <= 0) {
    return items.slice();
  }
  return items.slice(0, limit);
}

function validSort(raw) {
  return raw === undefined || SORT_MODES.includes(raw);
}

module.exports = {
  SORT_MODES,
  resolveKind,
  filterStructures,
  sortStructures,
  topK,
  validSort,
};
