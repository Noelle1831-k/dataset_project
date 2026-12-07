"use strict";

const ID_RE = /^[A-Za-z][A-Za-z0-9_]{0,11}$/;
const INT_RE = /^(?:-[0-9]+|[0-9]+)$/;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseKeyvals(tokens) {
  const fields = Object.create(null);
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const split = token.indexOf("=");
    if (split < 1 || split === token.length - 1) return null;
    const key = token.slice(0, split);
    if (Object.prototype.hasOwnProperty.call(fields, key)) return null;
    fields[key] = token.slice(split + 1);
  }
  return fields;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !INT_RE.test(text)) return null;
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function validIdentifier(text) {
  return typeof text === "string" && ID_RE.test(text);
}

function hasField(fields, key) {
  return fields !== null && Object.prototype.hasOwnProperty.call(fields, key);
}

function keysAre(fields, required, optional = []) {
  if (fields === null) return false;
  const names = Object.keys(fields);
  for (const key of required) if (!hasField(fields, key)) return false;
  for (const key of names) {
    if (!required.includes(key) && !optional.includes(key)) return false;
  }
  return true;
}

module.exports = { tokenize, parseKeyvals, decodeInt, validIdentifier, hasField, keysAre };
