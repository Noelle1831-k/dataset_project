"use strict";

const LANGS = ["py", "js", "cpp", "c"];
const GRADES = ["CLEAN", "WARN", "COMPLEX", "RAW"];
const CODE_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789{}();=+-*/%<>!&|.,:_'\"[]#?";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) throw new ProtocolError("SYNTAX");
  const command = parts[0].toUpperCase();
  const params = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const split = token.indexOf("=");
    if (split <= 0 || split === token.length - 1) throw new ProtocolError("SYNTAX");
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (Object.prototype.hasOwnProperty.call(params, key)) throw new ProtocolError("SYNTAX");
    params[key] = value;
  }
  return { command, params };
}

function requireKeys(params, allowed, required = []) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) throw new ProtocolError("SYNTAX");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(params, key)) throw new ProtocolError("SYNTAX");
  }
  return params;
}

function parseInteger(value, minimum, maximum) {
  if (typeof value !== "string" || !value || !/^[0-9]+$/.test(value)) {
    throw new ProtocolError("ARG");
  }
  if (value.length > 12) throw new ProtocolError("RANGE");
  const number = parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < minimum || number > maximum) {
    throw new ProtocolError("RANGE");
  }
  return number;
}

function parseId(value) {
  if (!value || value.length > 16 || !/^[A-Za-z0-9_-]+$/.test(value)) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function parseLang(value) {
  const lang = value.toLowerCase();
  if (!LANGS.includes(lang)) throw new ProtocolError("ARG");
  return lang;
}

function parseCode(value) {
  if (!value || value.length > 160) throw new ProtocolError("ARG");
  for (const character of value) {
    if (!CODE_CHARS.includes(character)) throw new ProtocolError("ARG");
  }
  return value;
}

module.exports = {
  LANGS, GRADES, ProtocolError, parseLine, requireKeys,
  parseInteger, parseId, parseLang, parseCode,
};
