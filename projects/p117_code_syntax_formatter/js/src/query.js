"use strict";

const parser = require("./parser");
const store = require("./store");

function selectLang(e, lang) {
  const items = [];
  const ids = store.sortedIds(e);
  for (const bid of ids) {
    const b = store.getBuffer(e, bid);
    if (lang === "*" || b.lang === lang) {
      items.push(b);
    }
  }
  return items;
}

function validFilter(lang) {
  if (lang === "*") {
    return true;
  }
  return parser.validLang(lang);
}

function stylesInUse(e) {
  const ids = new Set();
  for (const b of e.buffers.values()) {
    ids.add(b.sid);
  }
  return Array.from(ids).sort();
}

function lineMatches(b, needle) {
  let hits = 0;
  let i = 0;
  while (i < b.lines.length) {
    if (b.lines[i].includes(needle)) {
      hits += 1;
    }
    i += 1;
  }
  return hits;
}

function revisionSpan(e) {
  let total = 0;
  for (const b of e.buffers.values()) {
    total += b.rev;
  }
  return total;
}

module.exports = { selectLang, validFilter, stylesInUse, lineMatches, revisionSpan };
