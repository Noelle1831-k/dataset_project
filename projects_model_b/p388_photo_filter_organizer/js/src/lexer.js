"use strict";

const STYLES = ["WARM", "COOL", "MONO", "VINTAGE", "NEON"];
const STYLE_SET = new Set(STYLES);
const MAX_ID = 64;
const MAX_TEXT = 96;
const MAX_TAGS = 8;

function createLexError(code) {
  // Build a plain error object carrying the protocol error code.
  const err = new Error(code);
  err.code = code;
  return err;
}

function splitWords(line) {
  // Collapse arbitrary whitespace into a list of non-empty words.
  const words = [];
  let current = "";
  for (const ch of line) {
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (current.length > 0) {
        words.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    words.push(current);
  }
  return words;
}

function parseLine(line) {
  // Tokenize one raw line into a verb plus a key=value field map.
  const words = splitWords(line);
  if (words.length === 0) {
    throw createLexError("BAD_SYNTAX");
  }
  const verb = words[0].toUpperCase();
  if (!/^[A-Z]+$/.test(verb)) {
    throw createLexError("BAD_SYNTAX");
  }
  const fields = {};
  for (let index = 1; index < words.length; index += 1) {
    const word = words[index];
    const eq = word.indexOf("=");
    if (eq <= 0 || eq === word.length - 1) {
      throw createLexError("BAD_SYNTAX");
    }
    const key = word.slice(0, eq).toLowerCase();
    const value = word.slice(eq + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw createLexError("BAD_SYNTAX");
    }
    fields[key] = value;
  }
  return { verb, fields };
}

function decodeInt(raw, lo, hi) {
  // Decode a strictly formatted base-10 integer inside an inclusive band.
  if (!/^[+-]?[0-9]+$/.test(raw)) {
    throw createLexError("BAD_SYNTAX");
  }
  const value = parseInt(raw, 10);
  if (!Number.isSafeInteger(value) || value < lo || value > hi) {
    throw createLexError("BAD_RANGE");
  }
  return value;
}

function decodeText(raw, allowDash) {
  // Decode a printable ASCII token, optionally treating "-" as empty.
  if (raw.length > MAX_TEXT) {
    throw createLexError("BAD_SYNTAX");
  }
  for (let index = 0; index < raw.length; index += 1) {
    const code = raw.charCodeAt(index);
    if (code < 33 || code > 126) {
      throw createLexError("BAD_SYNTAX");
    }
  }
  if (raw === "-") {
    if (allowDash) {
      return "";
    }
    throw createLexError("EMPTY_FIELD");
  }
  return raw;
}

function decodeStyle(raw) {
  // Decode a style token into its canonical uppercase enum name.
  const token = raw.toUpperCase();
  if (!STYLE_SET.has(token)) {
    throw createLexError("BAD_STYLE");
  }
  return token;
}

function decodeTags(raw) {
  // Decode a comma separated tag list into lowercase unique tokens.
  if (raw === "-") {
    return [];
  }
  const parts = raw.split(",");
  if (parts.length > MAX_TAGS) {
    throw createLexError("BAD_TAGS");
  }
  const tags = [];
  for (const part of parts) {
    if (part.length === 0) {
      throw createLexError("BAD_TAGS");
    }
    const tag = part.toLowerCase();
    if (!/^[a-z0-9]+$/.test(tag) || tag.length > 24) {
      throw createLexError("BAD_TAGS");
    }
    if (!tags.includes(tag)) {
      tags.push(tag);
    }
  }
  return tags;
}

module.exports = {
  STYLES,
  MAX_ID,
  createLexError,
  splitWords,
  parseLine,
  decodeInt,
  decodeText,
  decodeStyle,
  decodeTags
};
