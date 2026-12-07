"use strict";

class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || text.length === 0) {
    throw new ProtocolError("BAD_ARG");
  }
  let body = text;
  if (body[0] === "+") body = body.slice(1);
  if (body.length === 0 || body[0] === "-" || !/^\d+$/.test(body)) {
    throw new ProtocolError("BAD_ARG");
  }
  const value = Number(body);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ProtocolError("BAD_ARG");
  }
  return value;
}

function decodeEnum(text, allowed) {
  if (typeof text !== "string") throw new ProtocolError("BAD_ARG");
  const value = text.toLowerCase();
  if (!allowed.includes(value)) throw new ProtocolError("BAD_ARG");
  return value;
}

function decodeWord(text, maximum) {
  if (typeof text !== "string" || text.length < 1 || text.length > maximum) {
    throw new ProtocolError("BAD_ARG");
  }
  for (const char of text) {
    const alpha = (char >= "a" && char <= "z") || (char >= "A" && char <= "Z");
    const digit = char >= "0" && char <= "9";
    if (!(alpha || digit || char === "_" || char === "-")) {
      throw new ProtocolError("BAD_ARG");
    }
  }
  return text;
}

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") return null;
  if (stripped.length > 1024) throw new ProtocolError("SYNTAX");
  const parts = stripped.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(command)) throw new ProtocolError("SYNTAX");
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    if (!token.includes("=")) throw new ProtocolError("SYNTAX");
    const split = token.indexOf("=");
    const key = token.slice(0, split).toLowerCase();
    const value = token.slice(split + 1);
    if (!key || !/^[a-z]+$/.test(key) || value === "") {
      throw new ProtocolError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ProtocolError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireKeys(args, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) throw new ProtocolError("SYNTAX");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new ProtocolError("BAD_ARG");
    }
  }
}

module.exports = { ProtocolError, decodeInt, decodeEnum, decodeWord, tokenize, requireKeys };
