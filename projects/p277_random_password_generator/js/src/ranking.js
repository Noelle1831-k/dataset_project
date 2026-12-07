"use strict";

const { poolSize } = require("./store");

function floorLog2(value) {
  let bits = 0;
  let current = value;
  while (current > 1) {
    current = Math.floor(current / 2);
    bits += 1;
  }
  return bits;
}

function capacity(profile) {
  const size = poolSize(profile.classes, profile.noambig);
  const bits = floorLog2(size);
  return profile.length * bits + bits;
}

function ranked(store, limit) {
  const entries = store.profiles.slice();
  entries.sort((left, right) => {
    const difference = capacity(right) - capacity(left);
    if (difference !== 0) {
      return difference;
    }
    if (left.name < right.name) {
      return -1;
    }
    if (left.name > right.name) {
      return 1;
    }
    return 0;
  });
  const result = [];
  for (let index = 0; index < entries.length; index += 1) {
    if (result.length >= limit) {
      break;
    }
    result.push(entries[index]);
  }
  return result;
}

module.exports = { floorLog2, capacity, ranked };
