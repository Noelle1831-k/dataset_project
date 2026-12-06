"use strict";

const query = require("./query");

function statsLine(store, bid) {
  if (store.getBook(bid) === undefined) {
    return ["ERR NO_BOOK"];
  }
  const notes = store.notesOf(bid);
  const count = notes.length;
  let total = 0;
  for (let i = 0; i < count; i += 1) {
    total += notes[i].words;
  }
  let avg = 0;
  if (count > 0) {
    avg = Math.floor(total / count);
  }
  const words = [];
  for (let i = 0; i < count; i += 1) {
    words.push(notes[i].words);
  }
  words.sort((left, right) => left - right);
  let median = 0;
  if (count > 0) {
    median = words[Math.floor((count - 1) / 2)];
  }
  const span = query.chapterSpan(notes);
  const tags = query.distinctTags(notes);
  return ["STATS " + String(count) + " " + String(total) + " " + String(avg) + " " +
    String(median) + " " + String(span) + " " + String(tags)];
}

function summaryRow(store) {
  const books = store.bookCount();
  const notes = store.noteCount();
  let total = 0;
  for (let i = 0; i < store.noteOrder.length; i += 1) {
    total += store.notes.get(store.noteOrder[i]).words;
  }
  let avg = 0;
  if (notes > 0) {
    avg = Math.floor(total / notes);
  }
  return { books: books, notes: notes, total: total, avg: avg };
}

module.exports = { statsLine, summaryRow };
