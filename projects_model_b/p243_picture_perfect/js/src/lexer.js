"use strict";
// Line tokenizer and typed decoders shared by every command handler.

const UNSET = Symbol("unset");
const MAX_DIGITS = 9;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return null;
  }
  const name = parts[0].toUpperCase();
  const args = {};
  for (const token of parts.slice(1)) {
    if (!token.includes("=")) {
      return null;
    }
    const at = token.indexOf("=");
    const key = token.slice(0, at).trim().toLowerCase();
    const value = token.slice(at + 1);
    if (key === "" || Object.prototype.hasOwnProperty.call(args, key)) {
      return null;
    }
    args[key] = value;
  }
  return { name, args, raw: line.trim() };
}

function decodeInt(text, lo, hi) {
  if (text === undefined || text === null) {
    return null;
  }
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (body.length === 0 || body.length > MAX_DIGITS || !/^[0-9]+$/.test(body)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < lo || value > hi) {
    return null;
  }
  return value;
}

function readInt(cmd, key, lo, hi, fallback = UNSET) {
  if (!Object.prototype.hasOwnProperty.call(cmd.args, key)) {
    if (fallback === UNSET) {
      return { value: null, code: "MISSING_ARG" };
    }
    return { value: fallback, code: null };
  }
  const value = decodeInt(cmd.args[key], lo, hi);
  if (value === null) {
    return { value: null, code: "BAD_ARG" };
  }
  return { value, code: null };
}

function readChoice(cmd, key, allowed, fallback = UNSET) {
  if (!Object.prototype.hasOwnProperty.call(cmd.args, key)) {
    if (fallback === UNSET) {
      return { value: null, code: "MISSING_ARG" };
    }
    return { value: fallback, code: null };
  }
  const value = cmd.args[key].toLowerCase();
  if (!allowed.includes(value)) {
    return { value: null, code: "BAD_ARG" };
  }
  return { value, code: null };
}

function readEdges(cmd, key) {
  if (!Object.prototype.hasOwnProperty.call(cmd.args, key)) {
    return { value: null, code: "MISSING_ARG" };
  }
  const fields = cmd.args[key].split(",");
  if (fields.length !== 4) {
    return { value: null, code: "BAD_ARG" };
  }
  const codes = [];
  for (const field of fields) {
    const value = decodeInt(field, 0, 9);
    if (value === null) {
      return { value: null, code: "BAD_ARG" };
    }
    codes.push(value);
  }
  return { value: codes, code: null };
}

function strayKey(cmd, allowed) {
  return Object.keys(cmd.args).some((key) => !allowed.includes(key));
}

module.exports = { UNSET, tokenize, decodeInt, readInt, readChoice, readEdges, strayKey };
