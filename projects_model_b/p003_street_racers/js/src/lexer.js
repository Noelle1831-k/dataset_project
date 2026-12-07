"use strict";

const MAX_TOKEN_LEN = 32;

function tokenize(raw) {
  const text = String(raw).trim();
  if (!text) return { command: null, args: null, error: "BLANK" };
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    return { command: null, args: null, error: "SYNTAX" };
  }
  const args = {};
  for (const part of parts.slice(1)) {
    const at = part.indexOf("=");
    if (at < 0 || part.indexOf("=", at + 1) >= 0) {
      return { command: null, args: null, error: "SYNTAX" };
    }
    const key = part.slice(0, at).toLowerCase();
    const value = part.slice(at + 1);
    if (!key || !value || key.length > MAX_TOKEN_LEN || value.length > MAX_TOKEN_LEN) {
      return { command: null, args: null, error: "SYNTAX" };
    }
    if (!/^[a-z0-9]+$/.test(key) || Object.prototype.hasOwnProperty.call(args, key)) {
      return { command: null, args: null, error: "SYNTAX" };
    }
    args[key] = value;
  }
  return { command, args, error: null };
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^-?\d+$/.test(text)) return null;
  if (text.replace("-", "").length > 6) return null;
  const value = Number(text);
  if (!Number.isFinite(value) || value < low || value > high) return null;
  return value;
}

function parseName(text) {
  if (typeof text !== "string" || !text || text.length > 20) return null;
  return /^[A-Za-z0-9_-]+$/.test(text) ? text : null;
}

function decodeChoice(text, choices, fallback = null) {
  if (text === undefined) return fallback;
  const value = String(text).toLowerCase();
  return choices.includes(value) ? value : null;
}

function rejectExtra(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) return true;
  }
  return false;
}

module.exports = { tokenize, parseInteger, parseName, decodeChoice, rejectExtra };
