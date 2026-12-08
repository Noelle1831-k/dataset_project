"use strict";

function asciiWord(text) {
  if (!text) return false;
  for (const ch of text) {
    if (!((ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z"))) return false;
  }
  return true;
}

function asciiKey(text) {
  if (!text || !(text[0] >= "a" && text[0] <= "z")) return false;
  for (const ch of text) {
    if (!((ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_")) return false;
  }
  return true;
}

function parseUint(value) {
  if (!value || !/^[0-9]+$/.test(value)) return undefined;
  const number = parseInt(value, 10);
  return number <= 1000000000 ? number : undefined;
}

function parseLine(line) {
  const stripped = line.trim();
  if (!stripped) return null;
  const parts = stripped.split(/\s+/);
  if (!asciiWord(parts[0])) return { command: "", params: {}, error: "SYNTAX" };
  const command = parts[0].toUpperCase();
  const params = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals < 1 || equals !== token.lastIndexOf("=")) {
      return { command, params, error: "SYNTAX" };
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (!asciiKey(key) || !value || key in params) {
      return { command, params, error: "SYNTAX" };
    }
    params[key] = value;
  }
  return { command, params, error: null };
}

function hasKeys(parsed, required, optional = []) {
  if (parsed.error) return false;
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(parsed.params)) {
    if (!allowed.has(key)) return false;
  }
  return required.every((key) => key in parsed.params);
}

module.exports = { parseLine, parseUint, hasKeys };
