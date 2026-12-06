"use strict";

const { LANGS } = require("./parser");

const CAPACITY = 512;

class Snippet {
  constructor(id, lang, tags, bodyLines, title) {
    this.id = id;
    this.lang = lang;
    this.tags = tags.slice();
    this.body = bodyLines.slice();
    this.title = title;
    this.revs = 1;
  }

  lineCount() {
    return this.body.length;
  }

  tagCount() {
    return this.tags.length;
  }

  charCount() {
    let total = 0;
    for (const line of this.body) {
      total += line.length;
    }
    return total;
  }

  score() {
    let total = this.lineCount() * 10;
    total += this.tagCount() * 4;
    total += Math.floor(this.charCount() / 8);
    return total;
  }

  snapshot() {
    return {
      id: this.id,
      lang: this.lang,
      tags: this.tags.slice(),
      body: this.body.slice(),
      title: this.title,
      revs: this.revs,
    };
  }
}

class Store {
  constructor() {
    this.items = {};
    this.order = [];
    this.byLang = {};
    for (const lang of LANGS) {
      this.byLang[lang] = [];
    }
  }

  count() {
    return this.order.length;
  }

  isFull() {
    return this.order.length >= CAPACITY;
  }

  has(id) {
    return Object.prototype.hasOwnProperty.call(this.items, id);
  }

  get(id) {
    if (!this.has(id)) {
      return null;
    }
    return this.items[id];
  }

  put(snippet) {
    if (!this.has(snippet.id)) {
      this.order.push(snippet.id);
      this.byLang[snippet.lang].push(snippet.id);
    }
    this.items[snippet.id] = snippet;
  }

  remove(id) {
    const item = this.get(id);
    if (item === null) {
      return null;
    }
    delete this.items[id];
    const pos = this.order.indexOf(id);
    if (pos >= 0) {
      this.order.splice(pos, 1);
    }
    const bucket = this.byLang[item.lang];
    const spot = bucket.indexOf(id);
    if (spot >= 0) {
      bucket.splice(spot, 1);
    }
    return item;
  }

  ids() {
    return this.order.slice();
  }

  distinctLangs() {
    const found = [];
    for (const lang of LANGS) {
      if (this.byLang[lang].length > 0) {
        found.push(lang);
      }
    }
    return found;
  }

  totalLines() {
    let total = 0;
    for (const id of this.order) {
      total += this.items[id].lineCount();
    }
    return total;
  }

  reindex(snippet, oldLang) {
    if (oldLang === snippet.lang) {
      return;
    }
    const old = this.byLang[oldLang];
    if (old !== undefined) {
      const spot = old.indexOf(snippet.id);
      if (spot >= 0) {
        old.splice(spot, 1);
      }
    }
    this.byLang[snippet.lang].push(snippet.id);
  }
}

module.exports = { CAPACITY: CAPACITY, Snippet: Snippet, Store: Store };
