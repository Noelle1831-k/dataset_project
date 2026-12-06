"use strict";

const MAX_INT = 2147483647;

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";
const NAME_CHARS = ID_CHARS + "-";
const TAG_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_";

function splitTokens(line) {
  const out = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (cur !== "") {
        out.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur !== "") {
    out.push(cur);
  }
  return out;
}

function parseInteger(text) {
  if (text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    return null;
  }
  if (body.length === 0 || body.length > 10) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = sign * Number(body);
  if (value < -MAX_INT || value > MAX_INT) {
    return null;
  }
  return value;
}

function inCharset(text, allowed, low, high) {
  if (text.length < low || text.length > high) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (!allowed.includes(text[i])) {
      return false;
    }
  }
  return true;
}

function validId(text) {
  return inCharset(text, ID_CHARS, 1, 12);
}

function validName(text) {
  return inCharset(text, NAME_CHARS, 1, 16);
}

function validTag(text) {
  return inCharset(text, TAG_CHARS, 1, 10);
}

function validMode(text) {
  return text === "delivery" || text === "pickup";
}

module.exports = { splitTokens, parseInteger, inCharset, validId, validName, validTag, validMode };
