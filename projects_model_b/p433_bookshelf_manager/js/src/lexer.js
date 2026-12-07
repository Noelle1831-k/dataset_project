"use strict";

const INTEGER_RE = /^-?[0-9]+$/;
const WORD_RE = /^[A-Za-z0-9._-]+$/;
const KEY_RE = /^[a-z][a-z0-9_]*$/;

function tokenize(line) {
  if (typeof line !== "string") return [];
  const cleaned = line.trim();
  return cleaned.length === 0 ? [] : cleaned.split(/\s+/);
}

function parseKeyValues(tokens, allowed) {
  const fields = {};
  for (const token of tokens) {
    const equals = token.indexOf("=");
    if (equals <= 0 || equals !== token.lastIndexOf("=") || equals === token.length - 1) {
      return { fields: null, error: "ERR SYNTAX" };
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!KEY_RE.test(key)) {
      return { fields: null, error: "ERR SYNTAX" };
    }
    if (allowed && !Object.prototype.hasOwnProperty.call(allowed, key)) {
      return { fields: null, error: "ERR ARG" };
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: null, error: "ERR SYNTAX" };
    }
    fields[key] = value;
  }
  return { fields, error: null };
}

function parseInteger(value, low, high) {
  if (typeof value !== "string" || !INTEGER_RE.test(value)) {
    return { value: null, error: "ERR ARG" };
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number)) {
    return { value: null, error: "ERR RANGE" };
  }
  if (number < low || number > high) {
    return { value: null, error: "ERR RANGE" };
  }
  return { value: number, error: null };
}

function validWord(value, limit) {
  if (typeof value !== "string" || value.length === 0 || value.length > limit) {
    return "ERR ARG";
  }
  return WORD_RE.test(value) ? null : "ERR ARG";
}

function allowedKeys(names) {
  const set = {};
  for (const name of names) set[name] = true;
  return set;
}

module.exports = { tokenize, parseKeyValues, parseInteger, validWord, allowedKeys };
