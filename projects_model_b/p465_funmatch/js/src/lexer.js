"use strict";

const MAX_FIELDS = 7;

function protocolError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  const command = parts[0].toUpperCase();
  const fields = Object.create(null);
  if (parts.length - 1 > MAX_FIELDS) {
    throw protocolError("SYNTAX");
  }
  for (let index = 1; index < parts.length; index += 1) {
    const chunk = parts[index];
    const marker = chunk.indexOf("=");
    if (marker < 1) {
      throw protocolError("SYNTAX");
    }
    const key = chunk.slice(0, marker).trim().toLowerCase();
    const value = chunk.slice(marker + 1).trim();
    if (key.length === 0 || value.length === 0 || key in fields) {
      throw protocolError("SYNTAX");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function parseUint(text) {
  if (!/^[0-9]+$/.test(text)) {
    throw protocolError("ARG");
  }
  const value = parseInt(text, 10);
  if (value > 2000000000) {
    throw protocolError("ARG");
  }
  return value;
}

function requireField(fields, key) {
  if (!(key in fields)) {
    throw protocolError("ARG");
  }
  return fields[key];
}

function allowOnly(fields, names) {
  for (const key of Object.keys(fields)) {
    if (!names.includes(key)) {
      throw protocolError("ARG");
    }
  }
}

function lowerValue(fields, key) {
  return requireField(fields, key).toLowerCase();
}

module.exports = {
  allowOnly,
  lowerValue,
  parseUint,
  protocolError,
  requireField,
  tokenize,
};
