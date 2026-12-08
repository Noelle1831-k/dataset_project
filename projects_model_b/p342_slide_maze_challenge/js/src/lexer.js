"use strict";

class InputError extends Error {
  constructor(code, detail) {
    super(detail || code);
    this.code = code;
  }
}

function tokenize(rawLine) {
  // Split a protocol line into an upper-case verb and key/value options.
  const text = rawLine.trim();
  if (!text) {
    return null;
  }
  const pieces = text.split(/\s+/);
  const command = pieces[0].toUpperCase();
  const options = {};
  for (const piece of pieces.slice(1)) {
    const eq = piece.indexOf("=");
    if (eq < 0) {
      throw new InputError("SYNTAX", piece);
    }
    const key = piece.slice(0, eq);
    const value = piece.slice(eq + 1);
    if (!key || Object.prototype.hasOwnProperty.call(options, key) || value === "") {
      throw new InputError("SYNTAX", piece);
    }
    options[key] = value;
  }
  return { command, options };
}

function requireKeys(options, required, allowed) {
  // Reject unknown keys first, then report missing mandatory keys.
  for (const key of Object.keys(options)) {
    if (!allowed.includes(key)) {
      throw new InputError("SYNTAX", key);
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(options, key)) {
      throw new InputError("ARG", key);
    }
  }
}

function parseUint(text, low, high, name) {
  // Accept ASCII digits only so signs and whitespace cannot leak through.
  if (!text) {
    throw new InputError("ARG", name || "value");
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text.charCodeAt(i);
    if (ch < 48 || ch > 57) {
      throw new InputError("ARG", name || "value");
    }
  }
  const value = Number.parseInt(text, 10);
  if (value < low || value > high) {
    throw new InputError("ARG", name || "value");
  }
  return value;
}

function parseCoord(text) {
  // Decode one x:y atom, rejecting extra separators.
  const parts = text.split(":");
  if (parts.length !== 2) {
    throw new InputError("ARG", "coord");
  }
  return [parseUint(parts[0], 0, 11, "x"), parseUint(parts[1], 0, 11, "y")];
}

function parseCoordList(text) {
  // Empty lists are legal; any empty atom inside a list is not.
  if (text === "") {
    return [];
  }
  return text.split(",").map((atom) => {
    if (!atom) {
      throw new InputError("ARG", "coord");
    }
    return parseCoord(atom);
  });
}

module.exports = { InputError, tokenize, requireKeys, parseUint, parseCoord, parseCoordList };
