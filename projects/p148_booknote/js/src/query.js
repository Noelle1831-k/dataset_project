"use strict";

const parser = require("./parser");

function listNotes(store, bid) {
  const book = store.getBook(bid);
  if (book === undefined) {
    return ["ERR NO_BOOK"];
  }
  const notes = store.notesOf(bid);
  notes.sort((left, right) => {
    if (left.chapter !== right.chapter) {
      return left.chapter - right.chapter;
    }
    if (left.nid < right.nid) {
      return -1;
    }
    if (left.nid > right.nid) {
      return 1;
    }
    return 0;
  });
  const out = [];
  for (let i = 0; i < notes.length; i += 1) {
    const note = notes[i];
    out.push("NOTE " + note.nid + " " + String(note.chapter) + " " + note.kind + " " +
      String(note.words) + " " + note.tag);
  }
  out.push("END " + String(notes.length));
  return out;
}

function matchPrefix(tag, prefix) {
  if (prefix.length > tag.length) {
    return false;
  }
  let index = 0;
  while (index < prefix.length) {
    if (tag[index] !== prefix[index]) {
      return false;
    }
    index += 1;
  }
  return true;
}

function searchNotes(store, bid, prefix) {
  const book = store.getBook(bid);
  if (book === undefined) {
    return ["ERR NO_BOOK"];
  }
  const hits = [];
  const notes = store.notesOf(bid);
  for (let i = 0; i < notes.length; i += 1) {
    if (matchPrefix(notes[i].tag, prefix)) {
      hits.push(notes[i]);
    }
  }
  hits.sort((left, right) => {
    const leftScore = parser.noteScore(left.chapter, left.kind, left.words);
    const rightScore = parser.noteScore(right.chapter, right.kind, right.words);
    if (leftScore !== rightScore) {
      return rightScore - leftScore;
    }
    if (left.nid < right.nid) {
      return -1;
    }
    if (left.nid > right.nid) {
      return 1;
    }
    return 0;
  });
  const out = [];
  for (let i = 0; i < hits.length; i += 1) {
    const score = parser.noteScore(hits[i].chapter, hits[i].kind, hits[i].words);
    out.push("MATCH " + hits[i].nid + " " + String(score));
  }
  out.push("END " + String(hits.length));
  return out;
}

function distinctTags(notes) {
  const seen = new Set();
  for (let i = 0; i < notes.length; i += 1) {
    seen.add(notes[i].tag);
  }
  return seen.size;
}

function chapterSpan(notes) {
  let top = 0;
  for (let i = 0; i < notes.length; i += 1) {
    if (notes[i].chapter > top) {
      top = notes[i].chapter;
    }
  }
  return top;
}

module.exports = { listNotes, matchPrefix, searchNotes, distinctTags, chapterSpan };
