"use strict";

const MAX_PARTS = 11;
const MAX_TOKEN = 64;

function splitLine(line) {
  const text = line.trim();
  if (!text) return [];
  const parts = text.split(/\s+/);
  if (parts.length > MAX_PARTS) return null;
  for (const part of parts) {
    if (part.length > MAX_TOKEN) return null;
  }
  return parts;
}

function decodePairs(parts) {
  const pairs = Object.create(null);
  for (const part of parts) {
    const at = part.indexOf("=");
    if (at <= 0 || at === part.length - 1) return null;
    const key = part.slice(0, at);
    const value = part.slice(at + 1);
    if (!validIdent(key, 16) || key !== key.toLowerCase()) return null;
    if (key in pairs || value === "") return null;
    pairs[key] = value;
  }
  return pairs;
}

function parseInteger(text) {
  if (typeof text !== "string" || !/^[0-9]+$/.test(text)) return null;
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function validIdent(text, maximum) {
  if (!text || text.length > maximum) return false;
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && code !== 45 && code !== 95) return false;
  }
  return true;
}

function inRange(value, low, high) {
  return value !== null && value !== undefined && value >= low && value <= high;
}

function missing(pairs, key) {
  return !(key in pairs) || pairs[key] === "";
}

module.exports = {
  splitLine, decodePairs, parseInteger, validIdent, inRange, missing,
};
