"use strict";

const MAX_LINE = 240;
const BLANK = "blank";

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return { command: BLANK, error: null, fields: {} };
  }
  if (text.length > MAX_LINE) {
    return { command: null, error: "SYNTAX", fields: {} };
  }
  const parts = text.split(/\s+/);
  if (!/^[A-Za-z]+$/.test(parts[0])) {
    return { command: null, error: "SYNTAX", fields: {} };
  }
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    if (part.split("=").length !== 2) {
      return { command: null, error: "SYNTAX", fields: {} };
    }
    const splitAt = part.indexOf("=");
    const key = part.slice(0, splitAt);
    const value = part.slice(splitAt + 1);
    if (!/^[A-Za-z]+$/.test(key) || value.length === 0 || Object.hasOwn(fields, key)) {
      return { command: null, error: "SYNTAX", fields: {} };
    }
    fields[key.toLowerCase()] = value;
  }
  return { command: parts[0].toUpperCase(), error: null, fields };
}

function decodeInt(text) {
  if (typeof text !== "string" || text.length === 0 || !/^-?[0-9]+$/.test(text)) {
    return null;
  }
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (body.length > 9 || (text.startsWith("-") && body === "0")) {
    return null;
  }
  return Number(text);
}

function decodeWord(text, limit = 16) {
  if (typeof text !== "string" || text.length === 0 || text.length > limit) {
    return null;
  }
  if (!/^[A-Za-z_][A-Za-z0-9_]*$/.test(text)) {
    return null;
  }
  return text;
}

function requireKeys(fields, required, optional = []) {
  const keys = Object.keys(fields);
  if (!required.every((key) => keys.includes(key))) {
    return "ARG";
  }
  const allowed = required.concat(optional);
  if (keys.some((key) => !allowed.includes(key))) {
    return "ARG";
  }
  return null;
}

module.exports = { BLANK, parseLine, decodeInt, decodeWord, requireKeys };
