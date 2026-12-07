"use strict";
/* Line tokenizer plus integer, identifier and caption-text validation. */

const ID_MAX = 16;
const LANG_MIN = 2;
const LANG_MAX = 3;
const TEXT_MAX = 200;
const WORD_MAX = 40;
const DUR_MIN = 1000;
const DUR_MAX = 36000000;
const BASE_MIN = 0;
const BASE_MAX = 10000;
const SEG_MIN_MS = 100;
const INT_LIMIT = 1000000000000;
const ID_RE = /^[A-Za-z0-9][A-Za-z0-9_]{0,15}$/;
const LANG_RE = /^[a-z]{2,3}$/;
const WORD_RE = /^[A-Za-z0-9']{1,24}$/;

function tokenize(line) {
  const stripped = line.trim();
  if (!stripped) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parse_int(tok) {
  if (!tok || !/^[+-]?[0-9]+$/.test(tok)) {
    return null;
  }
  let body = tok;
  let sign = 1;
  if (tok[0] === "-") {
    sign = -1;
    body = tok.slice(1);
  } else if (tok[0] === "+") {
    body = tok.slice(1);
  }
  if (!body) {
    return null;
  }
  const value = parseInt(body, 10) * sign;
  if (value > INT_LIMIT || value < -INT_LIMIT) {
    return null;
  }
  return value;
}

function parse_ranged(tok, lo, hi) {
  const value = parse_int(tok);
  if (value === null || value < lo || value > hi) {
    return null;
  }
  return value;
}

function valid_id(tok) {
  return Boolean(tok) && ID_RE.test(tok);
}

function valid_lang(tok) {
  return Boolean(tok) && LANG_RE.test(tok);
}

function valid_word(tok) {
  return Boolean(tok) && WORD_RE.test(tok);
}

function parse_words(tokens) {
  if (!tokens.length || tokens.length > WORD_MAX) {
    return null;
  }
  const parts = [];
  let total = 0;
  for (let i = 0; i < tokens.length; i += 1) {
    const tok = tokens[i];
    if (!valid_word(tok)) {
      return null;
    }
    total += tok.length;
    parts.push(tok);
  }
  total += parts.length - 1;
  if (total > TEXT_MAX) {
    return null;
  }
  return parts.join(" ");
}

function parse_selector(tok) {
  if (tok === "*") {
    return "*";
  }
  if (valid_lang(tok)) {
    return tok;
  }
  return null;
}

module.exports = {
  ID_MAX, LANG_MIN, LANG_MAX, TEXT_MAX, WORD_MAX, DUR_MIN, DUR_MAX,
  BASE_MIN, BASE_MAX, SEG_MIN_MS, INT_LIMIT, tokenize, parse_int,
  parse_ranged, valid_id, valid_lang, valid_word, parse_words,
  parse_selector,
};
