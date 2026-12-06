"use strict";

const { CATEGORIES } = require("./parser");

const MAX_PHRASES = 4096;

class Record {
  constructor(pid, cat, level, text, mastery) {
    this.id = pid;
    this.cat = cat;
    this.level = level;
    this.text = text;
    this.mastery = mastery;
  }

  image() {
    return [this.id, this.cat, this.level, this.text, this.mastery];
  }

  cost() {
    return this.level * 20 + this.text.length;
  }

  line() {
    return this.id + " " + this.cat + " " + this.level + " " + this.mastery + " " + this.text;
  }
}

function compareIds(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

class Store {
  constructor() {
    this.records = new Map();
    this.attempts = 0;
  }

  size() {
    return this.records.size;
  }

  full() {
    return this.records.size >= MAX_PHRASES;
  }

  has(pid) {
    return this.records.has(pid);
  }

  get(pid) {
    return this.records.get(pid);
  }

  put(pid, rec) {
    this.records.set(pid, rec);
  }

  drop(pid) {
    if (this.records.has(pid)) {
      this.records.delete(pid);
      return true;
    }
    return false;
  }

  idsSorted() {
    const keys = [];
    for (const pid of this.records.keys()) {
      keys.push(pid);
    }
    keys.sort(compareIds);
    return keys;
  }

  clear() {
    this.records = new Map();
    this.attempts = 0;
    return true;
  }
}

function makeRecord(pid, cat, level, text, mastery) {
  return new Record(pid, cat, level, text, mastery);
}

function restore(store, pid, image) {
  if (image === null) {
    store.drop(pid);
    return;
  }
  const rec = new Record(image[0], image[1], image[2], image[3], image[4]);
  store.put(pid, rec);
}

function categoryCounts(store) {
  const counts = [];
  for (let i = 0; i < CATEGORIES.length; i += 1) {
    counts.push(0);
  }
  const ids = store.idsSorted();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    const slot = CATEGORIES.indexOf(rec.cat);
    counts[slot] += 1;
  }
  return counts;
}

module.exports = {
  Record,
  Store,
  MAX_PHRASES,
  compareIds,
  makeRecord,
  restore,
  categoryCounts,
};
