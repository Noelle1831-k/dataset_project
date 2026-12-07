"use strict";

const CATEGORIES = new Set(["greet", "dine", "transit", "shop", "help"]);
const GOALS = new Set(["travel", "study", "work", "daily"]);

function isWord(value, limit = 12) {
  if (value === undefined || value === null) return false;
  if (value.length < 1 || value.length > limit) return false;
  for (const ch of value) {
    if (!/^[A-Za-z0-9]$/.test(ch)) return false;
  }
  return true;
}

function parseInteger(value) {
  const text = String(value ?? "");
  if (!/^-[0-9]{1,9}$/.test(text) && !/^[0-9]{1,9}$/.test(text)) return null;
  const number = Number(text);
  return Number.isSafeInteger(number) ? number : null;
}

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function requireFields(fields, allowed, required) {
  if (fields === null || typeof fields !== "object") return "ARG";
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) return "ARG";
  }
  for (const key of required) {
    if (!hasField(fields, key)) return "ARG";
  }
  return null;
}

function decode(raw) {
  const parts = raw.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") return { command: null, fields: null, error: null };
  const command = parts[0];
  const fields = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const split = token.indexOf("=");
    if (split < 0 || split !== token.lastIndexOf("=")) {
      return { command, fields: null, error: "SYNTAX" };
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (key === "" || value === "") return { command, fields: null, error: "ARG" };
    if (hasField(fields, key)) return { command, fields: null, error: "ARG" };
    fields[key] = value;
  }
  return { command, fields, error: null };
}

module.exports = { CATEGORIES, GOALS, isWord, parseInteger, requireFields, hasField, decode };
