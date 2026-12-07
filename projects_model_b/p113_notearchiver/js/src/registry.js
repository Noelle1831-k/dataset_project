"use strict";

const domain = require("./domain");

function createRegistry() {
  const notes = new Map();
  const order = [];
  const bookCounts = new Map();

  function track(nid) {
    if (order.indexOf(nid) < 0) {
      order.push(nid);
    }
  }

  function add(note) {
    if (notes.has(note.nid)) {
      return false;
    }
    track(note.nid);
    bookCounts.set(note.book, (bookCounts.get(note.book) || 0) + 1);
    notes.set(note.nid, note);
    return true;
  }

  function put(note) {
    const old = notes.get(note.nid);
    if (old === undefined) {
      track(note.nid);
      bookCounts.set(note.book, (bookCounts.get(note.book) || 0) + 1);
    } else if (old.book !== note.book) {
      bookCounts.set(old.book, (bookCounts.get(old.book) || 0) - 1);
      bookCounts.set(note.book, (bookCounts.get(note.book) || 0) + 1);
    }
    notes.set(note.nid, note);
  }

  function drop(nid) {
    const note = notes.get(nid);
    if (note === undefined) {
      return false;
    }
    notes.delete(nid);
    bookCounts.set(note.book, (bookCounts.get(note.book) || 0) - 1);
    if (order.length > 0 && order[order.length - 1] === nid) {
      order.pop();
    }
    return true;
  }

  function get(nid) {
    return notes.get(nid);
  }

  function has(nid) {
    return notes.has(nid);
  }

  function allNotes() {
    const live = [];
    for (let i = 0; i < order.length; i += 1) {
      const note = notes.get(order[i]);
      if (note !== undefined) {
        live.push(note);
      }
    }
    return live;
  }

  function size() {
    return notes.size;
  }

  function countStatus(status) {
    let total = 0;
    notes.forEach((note) => {
      if (note.status === status) {
        total += 1;
      }
    });
    return total;
  }

  function bookSize(book) {
    return bookCounts.get(book) || 0;
  }

  function summary() {
    return "notes=" + size() + " active=" + countStatus(domain.ACTIVE)
      + " archived=" + countStatus(domain.ARCHIVED) + " books=" + bookCounts.size;
  }

  return { add, put, drop, get, has, allNotes, size, countStatus, bookSize, summary };
}

module.exports = { createRegistry };
