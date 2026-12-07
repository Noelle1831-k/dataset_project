"use strict";

const INT_LIMIT = 1000000000000;
const NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
const ID_CHARS = NAME_CHARS + "_-";
const CELL_CHARS = ID_CHARS + ".:@";

function splitWords(line) {
  const parts = line.split(/\s+/);
  const out = [];
  for (let index = 0; index < parts.length; index += 1) {
    if (parts[index].length > 0) out.push(parts[index]);
  }
  return out;
}

function charsAllowed(text, maxLen, alphabet) {
  if (text === undefined || text === null) return false;
  if (text.length === 0 || text.length > maxLen) return false;
  for (let index = 0; index < text.length; index += 1) {
    if (alphabet.indexOf(text[index]) < 0) return false;
  }
  return true;
}

function validCell(text, maxLen) {
  return charsAllowed(text, maxLen, CELL_CHARS);
}

function validIdent(text, maxLen) {
  return charsAllowed(text, maxLen, ID_CHARS);
}

function decodeInt(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return { ok: false, value: 0 };
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 13) return { ok: false, value: 0 };
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) return { ok: false, value: 0 };
  }
  const value = Number(body) * sign;
  if (!Number.isInteger(value) || Math.abs(value) > INT_LIMIT) {
    return { ok: false, value: 0 };
  }
  if (value < low || value > high) return { ok: false, value };
  return { ok: true, value };
}

function splitKv(word) {
  const at = word.indexOf("=");
  if (at < 0) return null;
  const key = word.slice(0, at);
  const value = word.slice(at + 1);
  if (key.length === 0 || value.length === 0) return null;
  return { key: key.toLowerCase(), value };
}

function tokenize(line) {
  const words = splitWords(line);
  const out = { cmd: "", pos: [], kv: {}, err: "" };
  if (words.length === 0) return out;
  out.cmd = words[0].toUpperCase();
  for (let index = 1; index < words.length; index += 1) {
    const pair = splitKv(words[index]);
    if (pair === null) {
      out.pos.push(words[index]);
      continue;
    }
    if (Object.prototype.hasOwnProperty.call(out.kv, pair.key)) {
      out.err = "SYNTAX";
      return out;
    }
    out.kv[pair.key] = pair.value;
  }
  return out;
}

module.exports = { splitWords, validCell, validIdent, decodeInt, splitKv, tokenize };
