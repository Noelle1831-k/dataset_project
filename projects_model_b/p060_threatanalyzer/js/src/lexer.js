"use strict";

function fail(code) {
  const error = new Error(code);
  error.code = code;
  throw error;
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter(Boolean);
}

function splitFields(tokens) {
  const out = {};
  for (const token of tokens) {
    if (token.split("=").length !== 2) fail("syntax");
    const [key, value] = token.split("=");
    if (!key || !value || Object.prototype.hasOwnProperty.call(out, key)) fail("syntax");
    out[key] = value;
  }
  return out;
}

function parseInteger(text, low, high) {
  if (!/^-?\d+$/.test(text)) fail("value");
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) fail("value");
  return value;
}

function parseId(text) {
  if (!/^T\d{1,6}$/.test(text)) fail("value");
  return text;
}

function comparison(token) {
  const match = token.match(/^([a-z]+)(>=|<=|>|<|=)(.+)$/);
  if (!match) fail("syntax");
  return { key: match[1], op: match[2], value: match[3] };
}

module.exports = { fail, tokenize, splitFields, parseInteger, parseId, comparison };
