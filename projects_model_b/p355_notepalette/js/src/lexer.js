"use strict";

function lexError(message) {
  const error = new Error(message);
  error.name = "LexError";
  return error;
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || (parts.length === 1 && parts[0] === "")) return null;
  const verb = parts[0].toUpperCase();
  const opts = {};
  for (let i = 1; i < parts.length; i += 1) {
    const item = parts[i];
    const at = item.indexOf("=");
    if (at <= 0 || at === item.length - 1) throw lexError("equals");
    const key = item.slice(0, at);
    const value = item.slice(at + 1);
    if (!/^[a-z]+$/.test(key) || Object.prototype.hasOwnProperty.call(opts, key)) {
      throw lexError("key");
    }
    opts[key] = value;
  }
  return { verb, opts };
}

function parseUint(text, low = 0, high = 1000000000) {
  if (!/^[0-9]+$/.test(text)) throw lexError("uint");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw lexError("bounds");
  return value;
}

function parseHex(text) {
  if (!/^[0-9A-Fa-f]{6}$/.test(text)) throw lexError("hex");
  return text.toUpperCase();
}

function parseEnum(text, allowed) {
  if (!allowed.includes(text)) throw lexError("enum");
  return text;
}

function checkKeys(opts, required, optional = []) {
  const allowed = required.concat(optional);
  const keys = Object.keys(opts);
  if (keys.some((key) => !allowed.includes(key))) throw lexError("unknown key");
  if (required.some((key) => !Object.prototype.hasOwnProperty.call(opts, key))) {
    throw lexError("missing key");
  }
}

function parseWord(text, maximum) {
  if (!text || text.length > maximum || !/^[A-Za-z0-9_-]+$/.test(text)) throw lexError("word");
  return text;
}

module.exports = { lexError, tokenize, parseUint, parseHex, parseEnum, checkKeys, parseWord };
