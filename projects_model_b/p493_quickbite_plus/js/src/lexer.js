"use strict";

const MAX_LINE = 512;
const MAX_FIELDS = 16;

function decodeInt(text, low, high) {
  if (typeof text !== "string" || text.length === 0) return null;
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 15 || !/^[0-9]+$/.test(body)) return null;
  const value = Number.parseInt(body, 10) * sign;
  if (value < low || value > high) return null;
  return value;
}

function decodeToken(text, low = 1, high = 20) {
  if (typeof text !== "string" || text.length < low || text.length > high) return null;
  const lowered = text.toLowerCase();
  if (!/^[a-z][a-z0-9_-]*$/.test(lowered)) return null;
  return lowered;
}

function decodeKey(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > 24) return null;
  const lowered = text.toLowerCase();
  if (!/^[a-z][a-z_]*$/.test(lowered)) return null;
  return lowered;
}

function parseLine(raw) {
  const line = raw.trim();
  if (line.length > MAX_LINE) return null;
  const fields = line.split(/\s+/);
  if (fields.length === 0 || fields.length > MAX_FIELDS) return null;
  const command = fields[0].toUpperCase();
  if (!/^[A-Z_]+$/.test(command)) return null;
  const pairs = {};
  for (let index = 1; index < fields.length; index += 1) {
    const field = fields[index];
    const pieces = field.split("=");
    if (pieces.length !== 2 || pieces[1] === "") return null;
    const key = decodeKey(pieces[0]);
    if (key === null || Object.prototype.hasOwnProperty.call(pairs, key)) return null;
    pairs[key] = pieces[1];
  }
  return { command, pairs };
}

function onlyKeys(pairs, allowed) {
  return Object.keys(pairs).every((key) => allowed.includes(key));
}

function requireKeys(pairs, required) {
  return required.every((key) => Object.prototype.hasOwnProperty.call(pairs, key));
}

module.exports = { decodeInt, decodeToken, parseLine, onlyKeys, requireKeys };
