"use strict";

const { classesText } = require("./parser");

function matches(profile, mode) {
  if (mode === "all") {
    return true;
  }
  if (mode === "clean") {
    return profile.noambig === 1;
  }
  let bit = 0;
  if (mode === "u") {
    bit = 1;
  } else if (mode === "l") {
    bit = 2;
  } else if (mode === "d") {
    bit = 4;
  } else if (mode === "s") {
    bit = 8;
  }
  return bit !== 0 && (profile.classes & bit) !== 0;
}

function compareName(left, right) {
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function filtered(store, mode) {
  const selected = [];
  for (let index = 0; index < store.profiles.length; index += 1) {
    const profile = store.profiles[index];
    if (matches(profile, mode)) {
      selected.push(profile);
    }
  }
  selected.sort(compareName);
  return selected;
}

function formatItem(profile) {
  return "ITEM " + profile.name + " " + profile.length + " " +
    classesText(profile.classes) + " " + profile.noambig;
}

module.exports = { matches, compareName, filtered, formatItem };
