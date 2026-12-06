"use strict";

const { LANGS } = require("./parser");

class Note {
  constructor(ident, title, lang, topic, score, lines) {
    this.id = ident;
    this.title = title;
    this.lang = lang;
    this.topic = topic;
    this.score = score;
    this.lines = lines;
  }

  render() {
    return `NOTE ${this.id} ${this.title} ${this.lang} ${this.topic} ${this.score} ${this.lines}`;
  }
}

class Store {
  constructor(capacity = 1000) {
    this.notes = new Map();
    this.capacity = capacity;
  }

  has(ident) {
    return this.notes.has(ident);
  }

  get(ident) {
    return this.notes.get(ident);
  }

  count() {
    return this.notes.size;
  }

  add(note) {
    if (this.has(note.id)) {
      return "EXISTS";
    }
    if (this.notes.size >= this.capacity) {
      return "CAPACITY";
    }
    this.notes.set(note.id, note);
    return null;
  }

  remove(ident) {
    if (!this.has(ident)) {
      return null;
    }
    const note = this.notes.get(ident);
    this.notes.delete(ident);
    return note;
  }

  ordered() {
    const result = [];
    for (const key of Array.from(this.notes.keys()).sort()) {
      result.push(this.notes.get(key));
    }
    return result;
  }

  languageCounts() {
    const counts = {};
    for (const lang of LANGS) {
      counts[lang] = 0;
    }
    for (const note of this.notes.values()) {
      if (Object.prototype.hasOwnProperty.call(counts, note.lang)) {
        counts[note.lang] += 1;
      }
    }
    return counts;
  }
}

module.exports = { Note, Store };
