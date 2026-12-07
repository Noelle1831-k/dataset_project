"use strict";

const INT_RE = /^[0-9]+$/;
const NAME_RE = /^[A-Za-z0-9_-]{1,16}$/;

function parseInteger(raw, low, high) {
  if (typeof raw !== "string" || !INT_RE.test(raw)) return null;
  const value = Number(raw);
  if (!Number.isInteger(value) || value < low || value > high) return null;
  return value;
}

function validName(raw) {
  return typeof raw === "string" && NAME_RE.test(raw);
}

function tokenize(line) {
  const bits = line.trim().split(/\s+/).filter(Boolean);
  if (bits.length === 0) return { command: null, fields: {}, error: null };
  const fields = {};
  for (const bit of bits.slice(1)) {
    if (bit.split("=").length !== 2) return { command: null, fields: {}, error: "SYNTAX" };
    const [key, value] = bit.split("=");
    if (!key || !value || Object.prototype.hasOwnProperty.call(fields, key)) {
      return { command: null, fields: {}, error: "SYNTAX" };
    }
    fields[key] = value;
  }
  return { command: bits[0].toUpperCase(), fields, error: null };
}

function decodeId(fields) {
  const value = fields.id;
  return validName(value) ? { value, error: null } : { value: null, error: "ARG" };
}

function decodeCategory(fields) {
  const value = fields.cat;
  return validName(value) ? { value, error: null } : { value: null, error: "ARG" };
}

module.exports = { parseInteger, validName, tokenize, decodeId, decodeCategory };
