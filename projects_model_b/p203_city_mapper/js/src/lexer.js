"use strict";
// Tokenizer and strict scalar decoding for the line protocol.
const { CityError, TEXT_PATTERN } = require("./domain");
const MAX_FIELDS = 12;
const MAX_COMMAND = 16;

function isKey(text) {
  return /^[a-z][a-z0-9_]{0,13}$/.test(text);
}

function isValue(text) {
  return TEXT_PATTERN.test(text);
}

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) return null;
  const parts = text.split(/\s+/);
  const command = parts[0];
  if (command.length > MAX_COMMAND || !/^[A-Z]+$/.test(command)) {
    throw new CityError("SYNTAX");
  }
  if (parts.length > MAX_FIELDS + 1) throw new CityError("SYNTAX");
  const params = {};
  for (const part of parts.slice(1)) {
    const marker = part.indexOf("=");
    if (marker <= 0 || marker === part.length - 1) throw new CityError("SYNTAX");
    const key = part.slice(0, marker);
    const value = part.slice(marker + 1);
    if (!isKey(key) || !isValue(value) || Object.hasOwn(params, key)) {
      throw new CityError("SYNTAX");
    }
    params[key] = value;
  }
  return { command, params };
}

function ensureKeys(params, allowed) {
  for (const key of Object.keys(params)) {
    if (!allowed.has(key)) throw new CityError("SYNTAX");
  }
}

function requireText(params, key) {
  if (!Object.hasOwn(params, key)) throw new CityError("ARG");
  return params[key];
}

function optionalText(params, key, fallback) {
  return Object.hasOwn(params, key) ? params[key] : fallback;
}

function decodeInt(params, key, required = true, fallback = undefined) {
  if (!Object.hasOwn(params, key)) {
    if (required) throw new CityError("ARG");
    return fallback;
  }
  const raw = params[key];
  if (!/^-?\d{1,15}$/.test(raw)) throw new CityError("ARG");
  const parsed = Number(raw);
  if (!Number.isSafeInteger(parsed)) throw new CityError("ARG");
  return parsed;
}

module.exports = {
  MAX_FIELDS, isKey, isValue, parseLine, ensureKeys,
  requireText, optionalText, decodeInt
};
