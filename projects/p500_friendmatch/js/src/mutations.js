"use strict";
const {
  normalizeCity, parseId, parseInteger, parseInterests, parseWord,
} = require("./parser");
const { MAX_PROFILES } = require("./store");

function addProfile(store, history, args) {
  if (args.length !== 5) {
    return "ERR ARG";
  }
  const profileId = parseId(args[0]);
  const name = parseWord(args[1]);
  const age = parseInteger(args[2]);
  const city = normalizeCity(args[3]);
  const interests = parseInterests(args[4]);
  if (profileId === null) {
    return "ERR ID";
  }
  if (name === null) {
    return "ERR NAME";
  }
  if (age === null || age < 18 || age > 99) {
    return "ERR AGE";
  }
  if (city === null) {
    return "ERR CITY";
  }
  if (interests === null) {
    return "ERR INTERESTS";
  }
  if (store.exists(profileId)) {
    return "ERR EXISTS";
  }
  if (store.count() >= MAX_PROFILES) {
    return "ERR CAPACITY";
  }
  history.record("ADD " + profileId, store.snapshot());
  store.put({ id: profileId, name, age, city, interests });
  return "OK ADD " + profileId;
}

function updateProfile(store, history, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const profileId = parseId(args[0]);
  const field = args[1].toLowerCase();
  if (profileId === null) {
    return "ERR ID";
  }
  if (!["name", "age", "city", "interests"].includes(field)) {
    return "ERR FIELD";
  }
  const profile = store.get(profileId);
  if (profile === undefined) {
    return "ERR NO_USER";
  }
  let value = null;
  if (field === "name") {
    value = parseWord(args[2]);
    if (value === null) {
      return "ERR NAME";
    }
  } else if (field === "city") {
    value = normalizeCity(args[2]);
    if (value === null) {
      return "ERR CITY";
    }
  } else if (field === "age") {
    value = parseInteger(args[2]);
    if (value === null || value < 18 || value > 99) {
      return "ERR AGE";
    }
  } else {
    value = parseInterests(args[2]);
    if (value === null) {
      return "ERR INTERESTS";
    }
  }
  history.record("UPDATE " + profileId + " " + field, store.snapshot());
  profile[field] = value;
  return "OK UPDATE " + profileId;
}

function deleteProfile(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const profileId = parseId(args[0]);
  if (profileId === null) {
    return "ERR ID";
  }
  if (!store.exists(profileId)) {
    return "ERR NO_USER";
  }
  history.record("DELETE " + profileId, store.snapshot());
  store.remove(profileId);
  return "OK DELETE " + profileId;
}

module.exports = { addProfile, updateProfile, deleteProfile };
