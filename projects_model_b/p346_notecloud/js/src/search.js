"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

const FILTER_KEYS = ["nb", "tag", "minw", "maxw", "pinned", "sort", "top"];

function checkTag(value) {
  if (!domain.TAG_RE.test(value)) {
    throw new lexer.ProtocolError("VALUE");
  }
  return value;
}

function collect(reg, nbId, tag, minw, maxw, pinned) {
  const kept = [];
  for (const note of reg.notesIn(nbId)) {
    if (tag !== null && !note.tags.includes(tag)) {
      continue;
    }
    if (note.words < minw || note.words > maxw) {
      continue;
    }
    if (pinned >= 0 && note.pinned !== pinned) {
      continue;
    }
    kept.push(note);
  }
  return kept;
}

function compareTitle(left, right) {
  if (left.title < right.title) {
    return -1;
  }
  if (left.title > right.title) {
    return 1;
  }
  return left.id - right.id;
}

function orderNotes(notes, mode) {
  const rows = notes.slice();
  if (mode === "id") {
    rows.sort((left, right) => left.id - right.id);
  } else if (mode === "title") {
    rows.sort(compareTitle);
  } else {
    rows.sort((left, right) => (right.words - left.words) || compareTitle(left, right));
  }
  return rows;
}

function evaluateFilter(reg, params) {
  lexer.rejectUnknown(params, FILTER_KEYS);
  if (params.nb === undefined) {
    throw new lexer.ProtocolError("ARGS");
  }
  const nbId = lexer.decodeInt(params.nb);
  const minw = lexer.intParam(params, "minw", FILTER_KEYS, 0);
  const maxw = lexer.intParam(params, "maxw", FILTER_KEYS, domain.WORDS_MAX);
  const pinned = lexer.intParam(params, "pinned", FILTER_KEYS, -1);
  const top = lexer.intParam(params, "top", FILTER_KEYS, 0);
  const sort = params.sort === undefined ? "words" : params.sort;
  if (reg.notebook(nbId) === undefined) {
    throw new lexer.ProtocolError("NO_NB");
  }
  const tag = params.tag === undefined ? null : checkTag(params.tag);
  if (!domain.SORT_KEYS.includes(sort)) {
    throw new lexer.ProtocolError("VALUE");
  }
  domain.checkWords(minw);
  domain.checkWords(maxw);
  if (minw > maxw) {
    throw new lexer.ProtocolError("ARGS");
  }
  if (pinned < -1 || pinned > 1) {
    throw new lexer.ProtocolError("VALUE");
  }
  if (top < 0 || top > 200) {
    throw new lexer.ProtocolError("VALUE");
  }
  let rows = orderNotes(collect(reg, nbId, tag, minw, maxw, pinned), sort);
  if (top > 0) {
    rows = rows.slice(0, top);
  }
  const lines = [`OK FILTER ${rows.length}`];
  for (const note of rows) {
    lines.push(domain.noteRow(note));
  }
  return lines;
}

module.exports = { evaluateFilter, collect, orderNotes, checkTag, FILTER_KEYS };
