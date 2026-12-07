"use strict";

const parser = require("./parser");

const MAX_STYLES = 32;
const MAX_BUFFERS = 64;
const MAX_LINES = 400;

class Style {
  constructor(sid, indent, maxWidth, brace) {
    this.sid = sid;
    this.indent = indent;
    this.maxWidth = maxWidth;
    this.brace = brace;
  }
}

class Buffer {
  constructor(bid, sid, lang) {
    this.bid = bid;
    this.sid = sid;
    this.lang = lang;
    this.lines = [];
    this.rev = 0;
    this.stack = [];
  }
}

class Engine {
  constructor() {
    this.styles = new Map();
    this.buffers = new Map();
  }
}

function defineStyle(e, sid, indent, maxWidth, brace) {
  if (!parser.validId(sid)) {
    return [false, "BAD_ID"];
  }
  if (!parser.validBrace(brace)) {
    return [false, "BAD_BRACE"];
  }
  if (indent < 1 || indent > 8 || maxWidth < 20 || maxWidth > 200) {
    return [false, "RANGE"];
  }
  if (e.styles.has(sid)) {
    return [false, "DUP_STYLE"];
  }
  if (e.styles.size >= MAX_STYLES) {
    return [false, "LIMIT"];
  }
  e.styles.set(sid, new Style(sid, indent, maxWidth, brace));
  return [true, ""];
}

function loadBuffer(e, bid, sid, lang) {
  if (!parser.validId(bid)) {
    return [false, "BAD_ID"];
  }
  if (!parser.validLang(lang)) {
    return [false, "BAD_LANG"];
  }
  if (e.buffers.size >= MAX_BUFFERS) {
    return [false, "LIMIT"];
  }
  if (e.buffers.has(bid)) {
    return [false, "DUP_BUF"];
  }
  const style = e.styles.get(sid);
  if (style === undefined) {
    return [false, "NO_STYLE"];
  }
  e.buffers.set(bid, new Buffer(bid, style.sid, lang));
  return [true, ""];
}

function getBuffer(e, bid) {
  return e.buffers.get(bid);
}

function getStyle(e, sid) {
  return e.styles.get(sid);
}

function styleOf(e, b) {
  return e.styles.get(b.sid);
}

function sortedIds(e) {
  return Array.from(e.buffers.keys()).sort();
}

function totalChars(b) {
  let total = 0;
  for (const line of b.lines) {
    total += line.length;
  }
  return total;
}

module.exports = {
  MAX_STYLES,
  MAX_BUFFERS,
  MAX_LINES,
  Style,
  Buffer,
  Engine,
  defineStyle,
  loadBuffer,
  getBuffer,
  getStyle,
  styleOf,
  sortedIds,
  totalChars,
};
