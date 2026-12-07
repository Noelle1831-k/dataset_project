"use strict";

class Snippet {
  constructor(sid, lang, size, score, uses, tags) {
    this.sid = sid;
    this.lang = lang;
    this.size = size;
    this.score = score;
    this.uses = uses;
    this.tags = tags;
  }

  clone() {
    return new Snippet(this.sid, this.lang, this.size, this.score,
      this.uses, this.tags.slice());
  }
}

class Store {
  constructor() {
    this.items = [];
    this.index = new Map();
  }

  count() {
    return this.items.length;
  }

  find(sid) {
    return this.index.get(sid);
  }

  insert(item) {
    this.items.push(item);
    this.index.set(item.sid, item);
  }

  remove(sid) {
    const item = this.index.get(sid);
    if (item === undefined) {
      return null;
    }
    this.index.delete(sid);
    const pos = this.items.findIndex((row) => row.sid === sid);
    if (pos >= 0) {
      this.items.splice(pos, 1);
    }
    return item;
  }

  all() {
    return this.items;
  }

  snapshot() {
    const copy = new Store();
    for (const item of this.items) {
      copy.insert(item.clone());
    }
    return copy;
  }

  restore(snapshot) {
    this.items = snapshot.items;
    this.index = snapshot.index;
  }

  uniqueLanguages() {
    const seen = new Set();
    for (const item of this.items) {
      seen.add(item.lang);
    }
    return seen.size;
  }

  uniqueTags() {
    const seen = new Set();
    for (const item of this.items) {
      for (const tag of item.tags) {
        seen.add(tag);
      }
    }
    return seen.size;
  }
}

module.exports = { Snippet, Store };
