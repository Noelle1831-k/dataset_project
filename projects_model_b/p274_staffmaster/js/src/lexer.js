"use strict";
// Strict whitespace tokenizer and integer decoders.
const ID_RE = /^[a-z0-9_]+$/;
const TASK_RE = /^[a-z0-9_]+$/;
const INTEGER_RE = /^[+-]?[0-9]+$/;

function splitLine(line) {
  const text = line.trim();
  if (!text) return null;
  if (text.length > 240) return { error: "ERR SYNTAX" };
  const raw = text.split(/\s+/);
  const kv = {};
  const keys = [];
  for (let i = 1; i < raw.length; i += 1) {
    const item = raw[i];
    const at = item.indexOf("=");
    if (at < 1 || at !== item.lastIndexOf("=") || at === item.length - 1) {
      return { error: "ERR SYNTAX" };
    }
    const key = item.slice(0, at).toLowerCase();
    const value = item.slice(at + 1);
    if (!ID_RE.test(key) || Object.prototype.hasOwnProperty.call(kv, key)) {
      return { error: "ERR SYNTAX" };
    }
    kv[key] = value;
    keys.push(key);
  }
  return { command: raw[0].toUpperCase(), kv, keys };
}

function asInt(value, low, high) {
  if (typeof value !== "string" || value.length === 0 || value.length > 12) return null;
  if (!INTEGER_RE.test(value)) return null;
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) return null;
  return number;
}

function asId(value, low = 8, high = 32) {
  if (typeof value !== "string" || value.length < low || value.length > high) return null;
  return ID_RE.test(value) ? value : null;
}

function asTask(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > 24) return null;
  return TASK_RE.test(value) ? value : null;
}

function asRole(value) {
  return value === "engineer" || value === "sales" || value === "support" ? value : null;
}

function onlyKeys(token, allowed) {
  return token.keys.every((key) => allowed.includes(key));
}

function requireKeys(token, required) {
  return required.every((key) => Object.prototype.hasOwnProperty.call(token.kv, key));
}

module.exports = { splitLine, asInt, asId, asTask, asRole, onlyKeys, requireKeys };
