"use strict";

const IDENTITY_RE = /^[A-Za-z0-9_-]{1,16}$/;
const INTEGER_RE = /^-?[0-9]+$/;

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  const fields = Object.create(null);
  const name = parts[0].toUpperCase();
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const pieces = token.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1]) {
      throw new ProtocolError("SYNTAX");
    }
    const key = pieces[0].toLowerCase();
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new ProtocolError("SYNTAX");
    }
    fields[key] = pieces[1];
  }
  return {
    name,
    fields,
    get(key, fallback) {
      return Object.prototype.hasOwnProperty.call(fields, key)
        ? fields[key] : fallback;
    },
    require(keys) {
      for (const key of keys) {
        if (!Object.prototype.hasOwnProperty.call(fields, key)) {
          throw new ProtocolError("BAD_ARG");
        }
      }
    },
    only(allowed) {
      for (const key of Object.keys(fields)) {
        if (!allowed.includes(key)) {
          throw new ProtocolError("BAD_ARG");
        }
      }
    },
  };
}

function decodeInt(text) {
  if (typeof text !== "string" || !INTEGER_RE.test(text)) {
    return null;
  }
  const digits = text.startsWith("-") ? text.slice(1) : text;
  if (digits.length > 9) {
    return null;
  }
  const value = parseInt(text, 10);
  return value === 0 ? 0 : value;
}

function validIdentity(text) {
  return typeof text === "string" && IDENTITY_RE.test(text);
}

module.exports = { ProtocolError, parseLine, decodeInt, validIdentity };
