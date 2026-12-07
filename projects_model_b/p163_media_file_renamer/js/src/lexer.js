"use strict";
// Line tokenizer and typed numeric/token decoders.
const KINDS = ["audio", "image", "video"];
const MAX_SIZE = 1000000000;

function tokenize(line) {
  const text = line.trim();
  return text ? text.split(/\s+/) : [];
}

function parseFields(tokens) {
  const fields = {};
  for (let index = 0; index < tokens.length; index += 1) {
    const token = tokens[index];
    const parts = token.split("=");
    if (parts.length !== 2 || !parts[0] || !parts[1]) {
      return { fields: null, error: "SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(fields, parts[0])) {
      return { fields: null, error: "ARG" };
    }
    fields[parts[0]] = parts[1];
  }
  return { fields, error: null };
}

function parseNumberToken(raw, low, high) {
  if (typeof raw !== "string" || raw.length === 0) {
    return { value: null, error: "NUM" };
  }
  const negative = raw[0] === "-";
  const digits = negative ? raw.slice(1) : raw;
  if (!/^[0-9]+$/.test(digits) || digits.length > 12) {
    return { value: null, error: "NUM" };
  }
  let value = Number(digits);
  if (negative) {
    value = -value;
  }
  if (value < low || value > high) {
    return { value: null, error: "NUM" };
  }
  return { value, error: null };
}

function parseEnum(raw, allowed) {
  return allowed.includes(raw)
    ? { value: raw, error: null }
    : { value: null, error: "VALUE" };
}

function charsOk(raw, allowed) {
  for (let index = 0; index < raw.length; index += 1) {
    if (!allowed.includes(raw[index])) {
      return false;
    }
  }
  return true;
}

function parseId(raw) {
  if (!raw || raw.length > 16 || !/^[a-z0-9_]+$/.test(raw)) {
    return { value: null, error: "VALUE" };
  }
  return { value: raw, error: null };
}

function parseFolder(raw) {
  if (!raw || raw.length > 30 || raw === "all" ||
      !charsOk(raw, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
    return { value: null, error: "VALUE" };
  }
  return { value: raw, error: null };
}

function parseSize(raw) {
  return parseNumberToken(raw, 0, MAX_SIZE);
}

module.exports = {
  KINDS,
  MAX_SIZE,
  tokenize,
  parseFields,
  parseNumberToken,
  parseEnum,
  charsOk,
  parseId,
  parseFolder,
  parseSize
};
