"use strict";

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parseArgs(tokens) {
  const args = {};
  const seen = {};
  for (const token of tokens) {
    if ((token.match(/=/g) || []).length !== 1) return null;
    const pos = token.indexOf("=");
    const key = token.slice(0, pos);
    const value = token.slice(pos + 1);
    if (!key || !value || seen[key]) return null;
    if (!/^[a-z][a-z_]*$/.test(key)) return null;
    seen[key] = true;
    args[key] = value;
  }
  return args;
}

function only(args, allowed) {
  return Object.keys(args).every((key) => allowed.includes(key));
}

function isInt(text) {
  return /^[-+]?[0-9]+$/.test(text);
}

function toInt(text) {
  return isInt(text) ? parseInt(text, 10) : null;
}

function bounded(text, low, high) {
  const value = toInt(text);
  return value === null || value < low || value > high ? null : value;
}

function isIdentifier(text) {
  return typeof text === "string" && /^[A-Za-z][A-Za-z0-9]{0,15}$/.test(text);
}

function csvIds(text) {
  const parts = text.split(",");
  if (parts.length < 1 || parts.length > 8) return null;
  if (new Set(parts).size !== parts.length) return null;
  if (!parts.every(isIdentifier)) return null;
  return parts;
}

module.exports = { tokenize, parseArgs, only, isInt, toInt, bounded, isIdentifier, csvIds };
