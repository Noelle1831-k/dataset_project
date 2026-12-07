"use strict";

const SLUG = /^[a-z0-9][a-z0-9_-]{0,23}$/;

function isSlug(value) {
  return typeof value === "string" && SLUG.test(value);
}

function parseInteger(value, low, high) {
  if (typeof value !== "string" || !/^\d+$/.test(value)) {
    return null;
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    return null;
  }
  return number;
}

function parseFields(parts) {
  const fields = {};
  for (const token of parts) {
    const at = token.indexOf("=");
    if (at <= 0 || at !== token.lastIndexOf("=") || at === token.length - 1) {
      return null;
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return null;
    }
    fields[key] = value;
  }
  return fields;
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: null, fields: null, error: null };
  }
  const fields = parseFields(parts.slice(1));
  if (fields === null) {
    return { command: parts[0].toUpperCase(), fields: null, error: "SYNTAX" };
  }
  return { command: parts[0].toUpperCase(), fields, error: null };
}

module.exports = { isSlug, parseInteger, parseLine };
