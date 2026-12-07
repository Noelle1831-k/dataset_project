"use strict";

const CMD_RE = /^[A-Z][A-Z_]{1,15}$/;
const KEY_RE = /^[a-z][a-z0-9_]{0,15}$/;
const ID_RE = /^[A-Za-z0-9_-]{1,32}$/;
const INT_RE = /^-?[0-9]{1,6}$/;

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeLine(line) {
  const stripped = line.trim();
  if (!stripped) throw new LexError("SYNTAX");
  const parts = stripped.split(/\s+/);
  const command = parts[0];
  if (!CMD_RE.test(command)) throw new LexError("SYNTAX");
  const fields = {};
  for (const part of parts.slice(1)) {
    const split = part.indexOf("=");
    if (split < 0) throw new LexError("SYNTAX");
    const key = part.slice(0, split);
    const value = part.slice(split + 1);
    if (!KEY_RE.test(key) || !value || Object.hasOwn(fields, key)) {
      throw new LexError("SYNTAX");
    }
    fields[key] = value;
  }
  return { command, fields };
}

function parseInteger(value, name) {
  if (typeof value !== "string" || !INT_RE.test(value)) {
    throw new LexError("ARG");
  }
  const number = Number(value);
  if (number < -999999 || number > 999999) throw new LexError("ARG");
  return number;
}

function parseId(value) {
  if (typeof value !== "string" || !ID_RE.test(value)) throw new LexError("ARG");
  return value;
}

function parseKind(value) {
  if (!["box", "text", "image"].includes(value)) throw new LexError("ARG");
  return value;
}

function parseTarget(value) {
  if (value === "all") return { scope: "all", operand: null };
  const split = value.indexOf(":");
  if (split < 1) throw new LexError("ARG");
  const prefix = value.slice(0, split);
  const operand = value.slice(split + 1);
  if (prefix === "kind") return { scope: "kind", operand: parseKind(operand) };
  if (prefix === "id") return { scope: "id", operand: parseId(operand) };
  throw new LexError("ARG");
}

function checkKeys(fields, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(fields)) if (!allowed.has(key)) throw new LexError("ARG");
  for (const key of required) if (!Object.hasOwn(fields, key)) throw new LexError("ARG");
}

module.exports = {
  LexError, decodeLine, parseInteger, parseId, parseKind, parseTarget, checkKeys,
};
