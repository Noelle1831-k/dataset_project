"use strict";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const LANGS = ["en", "es", "fr", "de"];
const MAX_TEXT = 120;
const MAX_DIGITS = 12;

function tokenize(line) {
  const stripped = line.trim();
  if (!stripped) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parse_int(token) {
  if (!token) {
    return null;
  }
  let body = token;
  if (body[0] === "-") {
    body = body.slice(1);
  }
  if (!body || body.length > MAX_DIGITS) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return Number(token);
}

function parse_index(token) {
  const value = parse_int(token);
  if (value === null) {
    return null;
  }
  if (value < 0 || value > 255) {
    return null;
  }
  return value;
}

function valid_id(token) {
  if (!token || token.length > 16) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    if (ID_CHARS.indexOf(token[i]) < 0) {
      return false;
    }
  }
  return true;
}

function valid_lang(token) {
  for (let i = 0; i < LANGS.length; i += 1) {
    if (LANGS[i] === token) {
      return true;
    }
  }
  return false;
}

function valid_text(text) {
  if (!text || text.length > MAX_TEXT) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 32 || code > 126) {
      return false;
    }
    if (text[i] === "|") {
      return false;
    }
  }
  return true;
}

function parse_text(tokens, start) {
  if (start >= tokens.length) {
    return null;
  }
  const text = tokens.slice(start).join(" ");
  if (!valid_text(text)) {
    return null;
  }
  return text;
}

module.exports = {
  ID_CHARS,
  LANGS,
  MAX_TEXT,
  MAX_DIGITS,
  tokenize,
  parse_int,
  parse_index,
  valid_id,
  valid_lang,
  valid_text,
  parse_text
};
