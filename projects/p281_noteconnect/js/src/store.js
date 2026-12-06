"use strict";

const MAX_NOTES = 200;
const MAX_LINKS = 4000;

class Note {
  constructor(id, title, tag, score) {
    this.id = id;
    this.title = title;
    this.tag = tag;
    this.score = score;
    this.nbrs = [];
  }
}

class Store {
  constructor() {
    this.notes = [];
    this.linkCount = 0;
  }

  find(id) {
    for (const note of this.notes) {
      if (note.id === id) {
        return note;
      }
    }
    return undefined;
  }

  size() {
    return this.notes.length;
  }

  addNote(id, title, tag, score) {
    if (this.notes.length >= MAX_NOTES) {
      return false;
    }
    this.notes.push(new Note(id, title, tag, score));
    return true;
  }

  removeNote(id) {
    const note = this.find(id);
    if (note === undefined) {
      return null;
    }
    const removed = note.nbrs.slice();
    for (const otherId of removed) {
      const other = this.find(otherId);
      if (other !== undefined) {
        const position = other.nbrs.indexOf(id);
        if (position >= 0) {
          other.nbrs.splice(position, 1);
        }
      }
    }
    this.linkCount -= removed.length;
    const index = this.notes.indexOf(note);
    this.notes.splice(index, 1);
    return removed;
  }

  hasLink(first, second) {
    const one = this.find(first);
    return one !== undefined && one.nbrs.includes(second);
  }

  addLink(first, second) {
    if (first === second || this.linkCount >= MAX_LINKS) {
      return false;
    }
    const one = this.find(first);
    const two = this.find(second);
    if (one === undefined || two === undefined || one.nbrs.includes(second)) {
      return false;
    }
    one.nbrs.push(second);
    one.nbrs.sort((a, b) => a - b);
    two.nbrs.push(first);
    two.nbrs.sort((a, b) => a - b);
    this.linkCount += 1;
    return true;
  }

  removeLink(first, second) {
    const one = this.find(first);
    const two = this.find(second);
    if (one === undefined || two === undefined || !one.nbrs.includes(second)) {
      return false;
    }
    one.nbrs.splice(one.nbrs.indexOf(second), 1);
    two.nbrs.splice(two.nbrs.indexOf(first), 1);
    this.linkCount -= 1;
    return true;
  }

  degree(id) {
    const note = this.find(id);
    return note === undefined ? 0 : note.nbrs.length;
  }

  allNotes() {
    return this.notes.slice();
  }
}

module.exports = { MAX_NOTES, MAX_LINKS, Note, Store };
