"use strict";

const MAX_ID_LENGTH = 32;
const MAX_INT_DIGITS = 9;
const ID_BODY = /^[A-Za-z0-9_-]+$/;
const UINT_BODY = /^[0-9]+$/;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function decodeUInt(text) {
  if (!text || text.length > MAX_INT_DIGITS || !UINT_BODY.test(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  return Number.isSafeInteger(value) ? value : null;
}

function decodeId(text) {
  if (!text || text.length > MAX_ID_LENGTH || !ID_BODY.test(text)) {
    return null;
  }
  return text;
}

function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const cut = token.indexOf("=");
    if (cut <= 0 || cut === token.length - 1) {
      return { fields: null, error: "SYNTAX" };
    }
    const key = token.slice(0, cut);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: null, error: "SYNTAX" };
    }
    fields[key] = token.slice(cut + 1);
  }
  return { fields, error: null };
}

function onlyKeys(fields, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) {
      return false;
    }
  }
  return required.every((key) => Object.prototype.hasOwnProperty.call(fields, key));
}

module.exports = { tokenize, decodeUInt, decodeId, parseFields, onlyKeys };
