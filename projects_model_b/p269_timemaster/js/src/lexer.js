"use strict";

class ParseFault extends Error {
  constructor(code = "SYNTAX") {
    super(code);
    this.code = code;
  }
}

function decodeInt(text) {
  if (typeof text !== "string" || text.length === 0) {
    throw new ParseFault("ARG");
  }
  let sign = 1;
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0) throw new ParseFault("ARG");
  let value = 0;
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) throw new ParseFault("ARG");
    value = value * 10 + (code - 48);
    if (value > 1000000000) throw new ParseFault("ARG");
  }
  return sign * value;
}

function parseLine(raw) {
  const line = raw.trim();
  if (line.length === 0) return null;
  const parts = line.split(/\s+/);
  if (parts.length > 9) throw new ParseFault("SYNTAX");
  const verb = parts[0];
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const equals = token.indexOf("=");
    if (equals <= 0 || equals === token.length - 1) {
      throw new ParseFault(token.includes("=") ? "ARG" : "SYNTAX");
    }
    const key = token.slice(0, equals);
    const value = token.slice(equals + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ParseFault("ARG");
    }
    args[key] = value;
  }
  return { verb, args };
}

function requireKeys(args, allowed, required = []) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) throw new ParseFault("ARG");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ParseFault("ARG");
    }
  }
}

module.exports = { ParseFault, decodeInt, parseLine, requireKeys };
