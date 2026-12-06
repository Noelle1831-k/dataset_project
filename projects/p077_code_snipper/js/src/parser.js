"use strict";

const LANGS = ["py", "js", "cpp", "c", "go", "rs", "java", "sh"];
const MAX_ID_LEN = 16;
const MAX_TAGS = 8;
const MAX_TAG_LEN = 12;
const MAX_BODY_LINES = 40;
const MAX_BODY_CHARS = 400;
const MAX_TITLE_LEN = 32;
const WS = /\s/;

function tokenize(line) {
  return line.split(WS).filter((token) => token.length > 0);
}

function takeFields(line, count) {
  const head = [];
  let idx = 0;
  const size = line.length;
  while (head.length < count) {
    while (idx < size && WS.test(line.charAt(idx))) {
      idx += 1;
    }
    if (idx >= size) {
      break;
    }
    const start = idx;
    while (idx < size && !WS.test(line.charAt(idx))) {
      idx += 1;
    }
    head.push(line.slice(start, idx));
  }
  return { head: head, rest: line.slice(idx).trim() };
}

function parseIntStrict(text, low, high) {
  if (text === undefined || text === null) {
    return null;
  }
  let body = text.trim();
  if (!body) {
    return null;
  }
  if (body.charAt(0) === "+") {
    body = body.slice(1);
  } else if (body.charAt(0) === "-") {
    return null;
  }
  if (!/^[0-9]+$/.test(body) || body.length > 9) {
    return null;
  }
  const value = parseInt(body, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  if (!text || text.length > MAX_ID_LEN) {
    return false;
  }
  return /^[a-z][a-z0-9_-]*$/.test(text);
}

function validLang(text) {
  return LANGS.indexOf(text) >= 0;
}

function parseTags(text) {
  if (text === "-") {
    return [];
  }
  if (!text) {
    return null;
  }
  const raw = text.split(",");
  if (raw.length > MAX_TAGS) {
    return null;
  }
  const seen = [];
  for (const item of raw) {
    if (!item || item.length > MAX_TAG_LEN || !/^[a-z0-9_-]+$/.test(item)) {
      return null;
    }
    if (seen.indexOf(item) >= 0) {
      return null;
    }
    seen.push(item);
  }
  return seen;
}

function validTitle(text) {
  if (!text || text.length > MAX_TITLE_LEN) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function renderTitle(text) {
  return text.replace(/_/g, " ");
}

function decodeBody(text) {
  if (!text || text.length > MAX_BODY_CHARS) {
    return null;
  }
  const lines = text.split("~");
  if (lines.length < 1 || lines.length > MAX_BODY_LINES) {
    return null;
  }
  for (const line of lines) {
    if (line.length > 120) {
      return null;
    }
    for (let i = 0; i < line.length; i += 1) {
      const code = line.charCodeAt(i);
      if ((code < 32 && code !== 9) || code > 126) {
        return null;
      }
    }
  }
  return lines;
}

module.exports = {
  LANGS: LANGS,
  tokenize: tokenize,
  takeFields: takeFields,
  parseIntStrict: parseIntStrict,
  validId: validId,
  validLang: validLang,
  parseTags: parseTags,
  validTitle: validTitle,
  renderTitle: renderTitle,
  decodeBody: decodeBody,
};
