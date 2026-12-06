"use strict";

const ID_RE = /^[A-Za-z0-9_.\-]{1,32}$/;
const TAG_RE = /^[a-z][a-z0-9_]{0,15}$/;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(tok) {
  if (tok === undefined) {
    return null;
  }
  if (!/^[-+]?[0-9]+$/.test(tok)) {
    return null;
  }
  const val = parseInt(tok, 10);
  if (!Number.isSafeInteger(val)) {
    return null;
  }
  return val;
}

function isId(tok) {
  if (typeof tok !== "string") {
    return false;
  }
  return ID_RE.test(tok);
}

function isTag(tok) {
  if (typeof tok !== "string") {
    return false;
  }
  return TAG_RE.test(tok);
}

module.exports = { tokenize, parseIntStrict, isId, isTag };
