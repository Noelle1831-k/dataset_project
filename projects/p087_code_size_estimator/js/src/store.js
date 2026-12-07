"use strict";

const { MAX_FILES } = require("./parser");

function copyEntry(entry) {
  return {
    id: entry.id,
    lang: entry.lang,
    kind: entry.kind,
    loc: entry.loc,
    blank: entry.blank,
    comment: entry.comment,
    cplx: entry.cplx,
  };
}

function makeEntry(fid, lang, kind, loc, blank, comment, cplx) {
  return { id: fid, lang, kind, loc, blank, comment, cplx };
}

function codeLines(entry) {
  return entry.loc - entry.blank - entry.comment;
}

function validEntry(entry) {
  if (!entry.id) {
    return false;
  }
  if (entry.loc < 1 || entry.blank < 0 || entry.comment < 0) {
    return false;
  }
  if (entry.blank + entry.comment > entry.loc) {
    return false;
  }
  if (entry.cplx < 0) {
    return false;
  }
  return true;
}

class Store {
  constructor() {
    this.files = new Map();
    this.revision = 0;
  }

  size() {
    return this.files.size;
  }

  has(fid) {
    return this.files.has(fid);
  }

  get(fid) {
    return this.files.get(fid);
  }

  put(entry) {
    if (!this.files.has(entry.id) && this.files.size >= MAX_FILES) {
      return false;
    }
    this.files.set(entry.id, entry);
    this.revision += 1;
    return true;
  }

  remove(fid) {
    if (!this.files.has(fid)) {
      return false;
    }
    this.files.delete(fid);
    this.revision += 1;
    return true;
  }

  allEntries() {
    const ids = Array.from(this.files.keys()).sort();
    const out = [];
    for (const fid of ids) {
      out.push(this.files.get(fid));
    }
    return out;
  }

  snapshot() {
    return this.allEntries().map(copyEntry);
  }

  restore(snap) {
    this.files.clear();
    for (const entry of snap) {
      this.files.set(entry.id, copyEntry(entry));
    }
    this.revision += 1;
  }
}

module.exports = { Store, makeEntry, codeLines, validEntry, copyEntry };
