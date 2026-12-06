"use strict";

const { Verb } = require("./store");
const { TENSES, PERSONS, findIndex } = require("./parser");

function addVerb(store, vid, lang, inf, group, stem) {
  if (store.has(vid)) {
    return { err: "ERR DUP", entry: null };
  }
  const verb = new Verb(vid, lang, inf, group, stem);
  store.put(verb);
  return { err: null, entry: { op: "ADD", id: vid, prev: null } };
}

function setField(store, vid, key, value) {
  const verb = store.get(vid);
  if (verb === null) {
    return { err: "ERR NOTFOUND", entry: null };
  }
  const prev = verb.clone();
  if (key === "stem") {
    verb.stem = value;
  } else if (key === "inf") {
    verb.inf = value;
  } else if (key === "group") {
    verb.group = value;
  } else {
    return { err: "ERR KEY", entry: null };
  }
  return { err: null, entry: { op: "SET", id: vid, prev: prev } };
}

function setOverride(store, vid, tense, person, form) {
  const verb = store.get(vid);
  if (verb === null) {
    return { err: "ERR NOTFOUND", entry: null };
  }
  const ti = findIndex(tense, TENSES);
  const pi = findIndex(person, PERSONS);
  const slot = ti * 6 + pi;
  if (slot < 0 || slot >= verb.ovr.length) {
    return { err: "ERR ARG", entry: null };
  }
  const prev = verb.clone();
  verb.ovr[slot] = form;
  return { err: null, entry: { op: "OVR", id: vid, prev: prev } };
}

function clearOverride(store, vid, tense, person) {
  const verb = store.get(vid);
  if (verb === null) {
    return { err: "ERR NOTFOUND", entry: null };
  }
  const prev = verb.clone();
  verb.ovr[findIndex(tense, TENSES) * 6 + findIndex(person, PERSONS)] = "";
  return { err: null, entry: { op: "OVR", id: vid, prev: prev } };
}

function deleteVerb(store, vid) {
  const verb = store.get(vid);
  if (verb === null) {
    return { err: "ERR NOTFOUND", entry: null };
  }
  const prev = verb.clone();
  store.remove(vid);
  return { err: null, entry: { op: "DEL", id: vid, prev: prev } };
}

module.exports = {
  addVerb, setField, setOverride, clearOverride, deleteVerb,
};
