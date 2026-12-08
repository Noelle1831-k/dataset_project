"use strict";

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function decodeFields(tokens) {
  if (tokens.length === 0) throw new InputError("SYNTAX");
  const command = tokens[0].toUpperCase();
  const fields = {};
  for (const token of tokens.slice(1)) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) throw new InputError("SYNTAX");
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new InputError("SYNTAX");
    fields[key] = value;
  }
  return { command, fields };
}

function decodeInt(value, low, high) {
  if (typeof value !== "string" || !/^[0-9]+$/.test(value)) throw new InputError("ARG");
  const number = parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) throw new InputError("BOUNDS");
  return number;
}

function requireAll(fields, names) {
  const actual = Object.keys(fields).sort();
  const wanted = names.slice().sort();
  if (actual.length !== wanted.length || actual.some((key, i) => key !== wanted[i])) throw new InputError("ARG");
  return names.map((name) => fields[name]);
}

function optionalFields(fields, names) {
  const allowed = new Set(names);
  for (const key of Object.keys(fields)) if (!allowed.has(key)) throw new InputError("ARG");
  return fields;
}

module.exports = { InputError, tokenize, decodeFields, decodeInt, requireAll, optionalFields };
