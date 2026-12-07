"use strict";
const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const MODES = ["fastest", "shortest", "balanced"];

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function commandOf(parts) {
  if (!parts.length) return { verb: null, args: [] };
  return { verb: parts[0].toUpperCase(), args: parts.slice(1) };
}

function decodeId(text) {
  if (typeof text !== "string" || !ID_RE.test(text)) throw new Error("SYNTAX");
  return text;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !/^-?[0-9]+$/.test(text)) throw new Error("SYNTAX");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new Error("ARG");
  return value;
}

function parseKv(args, allowed) {
  const out = {};
  for (const token of args) {
    const split = token.indexOf("=");
    if (split < 1) throw new Error("SYNTAX");
    const key = token.slice(0, split), value = token.slice(split + 1);
    if (!allowed.includes(key) || Object.prototype.hasOwnProperty.call(out, key)) {
      throw new Error("ARG");
    }
    out[key] = value;
  }
  return out;
}

function required(kv, names) {
  return names.map((name) => {
    if (!Object.prototype.hasOwnProperty.call(kv, name)) throw new Error("ARG");
    return kv[name];
  });
}

function decodeMode(text) {
  if (!MODES.includes(text)) throw new Error("ARG");
  return text;
}

module.exports = { tokenize, commandOf, decodeId, decodeInt, parseKv, required, decodeMode };
