"use strict";

const MAX_INT_DIGITS = 19;

function parseLine(line) {
  const text = String(line).trim();
  if (!text) {
    return { command: "", params: {}, error: null };
  }
  const parts = text.split(/[ \t\r\n]+/);
  const command = parts[0].toUpperCase();
  if (command.indexOf("=") >= 0) {
    return { command: null, params: null, error: "ERR SYNTAX" };
  }
  const params = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equalAt = token.indexOf("=");
    if (equalAt <= 0 || equalAt !== token.lastIndexOf("=")) {
      return { command: null, params: null, error: "ERR SYNTAX" };
    }
    const key = token.slice(0, equalAt).toLowerCase();
    const value = token.slice(equalAt + 1);
    if (!key || !value || !/^[A-Za-z0-9_]+$/.test(key)) {
      return { command: null, params: null, error: "ERR SYNTAX" };
    }
    if (Object.prototype.hasOwnProperty.call(params, key)) {
      return { command: null, params: null, error: "ERR SYNTAX" };
    }
    params[key] = value;
  }
  return { command, params, error: null };
}

function ensureKeys(params, allowed) {
  const keys = Object.keys(params);
  for (let index = 0; index < keys.length; index += 1) {
    if (!allowed.includes(keys[index])) {
      return "ERR ARG";
    }
  }
  return null;
}

function parseIntStrict(raw) {
  if (typeof raw !== "string" || !/^-?[0-9]+$/.test(raw)) {
    return null;
  }
  const body = raw[0] === "-" ? raw.slice(1) : raw;
  if (!body || body.length > MAX_INT_DIGITS) {
    return null;
  }
  const value = Number(raw);
  return Number.isSafeInteger(value) ? value : null;
}

function readInt(params, key, options) {
  const settings = options || {};
  if (!Object.prototype.hasOwnProperty.call(params, key)) {
    if (settings.required) {
      return { value: null, error: "ERR ARG" };
    }
    return {
      value: settings.defaultValue === undefined ? null : settings.defaultValue,
      error: null,
    };
  }
  const value = parseIntStrict(params[key]);
  if (value === null) {
    return { value: null, error: "ERR TYPE" };
  }
  if (settings.minimum !== undefined && value < settings.minimum) {
    return { value: null, error: "ERR BOUNDS" };
  }
  if (settings.maximum !== undefined && value > settings.maximum) {
    return { value: null, error: "ERR BOUNDS" };
  }
  return { value, error: null };
}

function readChoice(params, key, allowed, fallback) {
  if (!Object.prototype.hasOwnProperty.call(params, key)) {
    return { value: fallback, error: null };
  }
  const value = params[key];
  if (!allowed.includes(value)) {
    return { value: null, error: "ERR ARG" };
  }
  return { value, error: null };
}

module.exports = { parseLine, ensureKeys, parseIntStrict, readInt, readChoice };
