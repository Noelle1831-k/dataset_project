"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function splitField(token) {
  const at = token.indexOf("=");
  if (at <= 0 || at === token.length - 1) return [undefined, undefined];
  return [token.slice(0, at), token.slice(at + 1)];
}

function decodeFields(tokens, allowed) {
  const fields = {};
  for (const token of tokens) {
    const [key, value] = splitField(token);
    if (key === undefined || !allowed.includes(key)) return null;
    if (Object.prototype.hasOwnProperty.call(fields, key)) return null;
    fields[key] = value;
  }
  return fields;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !/^\d+$/.test(text)) return undefined;
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) return undefined;
  return value;
}

function decodeId(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 24) return undefined;
  if (!/[A-Za-z0-9]/.test(text[0])) return undefined;
  if (!/^[A-Za-z0-9_-]+$/.test(text)) return undefined;
  return text;
}

function decodeChoice(text, choices) {
  if (typeof text !== "string" || !choices.includes(text)) return undefined;
  return text;
}

function requireFields(fields, keys) {
  if (fields === null || fields === undefined) return false;
  for (const key of keys) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) return false;
  }
  return true;
}

module.exports = { tokenize, splitField, decodeFields, decodeInt, decodeId, decodeChoice, requireFields };
