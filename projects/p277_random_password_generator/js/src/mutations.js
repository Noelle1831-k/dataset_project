"use strict";

const {
  MAX_PROFILES,
  Profile,
  classPool,
  combinedPool,
} = require("./store");
const { analyzePassword } = require("./analytics");

function addProfile(store, history, name, length, classes, noambig) {
  if (store.find(name) !== null) {
    return "ERR EXISTS";
  }
  if (store.profiles.length >= MAX_PROFILES) {
    return "ERR FULL";
  }
  store.profiles.push(new Profile(name, length, classes, noambig));
  history.record("ADD", name, null);
  return null;
}

function updateProfile(store, history, name, length, classes, noambig) {
  const current = store.find(name);
  if (current === null) {
    return "ERR NOTFOUND";
  }
  const before = current.copy();
  current.length = length;
  current.classes = classes;
  current.noambig = noambig;
  history.record("UPDATE", name, before);
  return null;
}

function deleteProfile(store, history, name) {
  const current = store.find(name);
  if (current === null) {
    return "ERR NOTFOUND";
  }
  const before = current.copy();
  store.remove(name);
  history.record("DEL", name, before);
  return null;
}

function generatePasswords(store, name, count, stats) {
  const profile = store.find(name);
  if (profile === null) {
    return { passwords: null, error: "ERR NOTFOUND" };
  }
  const passwords = [];
  for (let round = 0; round < count; round += 1) {
    const chars = [];
    for (const bit of [1, 2, 4, 8]) {
      const pool = classPool(profile.classes, bit, profile.noambig);
      if (pool.length > 0) {
        chars.push(pool[store.randBelow(pool.length)]);
      }
    }
    const pool = combinedPool(profile.classes, profile.noambig);
    while (chars.length < profile.length) {
      chars.push(pool[store.randBelow(pool.length)]);
    }
    let index = chars.length - 1;
    while (index > 0) {
      const swapAt = store.randBelow(index + 1);
      const temporary = chars[index];
      chars[index] = chars[swapAt];
      chars[swapAt] = temporary;
      index -= 1;
    }
    const password = chars.join("");
    passwords.push(password);
    stats.record(analyzePassword(password));
  }
  return { passwords, error: null };
}

module.exports = {
  addProfile,
  updateProfile,
  deleteProfile,
  generatePasswords,
};
