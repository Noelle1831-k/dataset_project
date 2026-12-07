"use strict";

const { joinTags } = require("./parser");
const { filterScore } = require("./ranking");

function matches(item, category, tag, low, high) {
  if (category !== "*" && item.category !== category) {
    return false;
  }
  if (tag !== "*" && !item.tags.includes(tag)) {
    return false;
  }
  return low <= item.strength && item.strength <= high;
}

function formatFilter(item) {
  const tagText = joinTags(item.tags);
  return "FILTER " + item.id + " " + item.name + " " + item.category + " " +
    tagText + " " + item.strength + " " + item.favorite + " " + filterScore(item);
}

function listFilters(store, category, tag, low, high) {
  const chosen = [];
  for (let idx = 0; idx < store.length; idx += 1) {
    const item = store[idx];
    if (matches(item, category, tag, low, high)) {
      chosen.push(item);
    }
  }
  chosen.sort((left, right) => left.id - right.id);
  const lines = ["COUNT " + chosen.length];
  for (let idx = 0; idx < chosen.length; idx += 1) {
    lines.push(formatFilter(chosen[idx]));
  }
  return lines;
}

function getFilter(store, fid) {
  for (let idx = 0; idx < store.length; idx += 1) {
    if (store[idx].id === fid) {
      return formatFilter(store[idx]);
    }
  }
  return null;
}

module.exports = {
  matches,
  formatFilter,
  listFilters,
  getFilter,
};
