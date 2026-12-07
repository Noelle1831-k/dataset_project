"use strict";

class ProtocolError extends Error {
  constructor(code, detail = "") {
    super(code);
    this.code = code;
    this.detail = detail;
  }
}

function fail(code, detail = "") {
  throw new ProtocolError(code, detail);
}

function validValue(text) {
  return text.length > 0 && text.length <= 32 && /^[A-Za-z0-9_./-]+$/.test(text);
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) return null;
  const parts = text.split(/\s+/);
  if (parts.length > 9) fail("SYNTAX");
  const command = parts[0];
  if (command.length > 16 || !/^[A-Z]+$/.test(command)) fail("SYNTAX");
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const eq = part.indexOf("=");
    if (eq <= 0 || eq === part.length - 1) fail("SYNTAX");
    const key = part.slice(0, eq);
    const value = part.slice(eq + 1);
    if (!/^[a-z]+$/.test(key) || key.length > 16) fail("SYNTAX");
    if (!validValue(value) || Object.prototype.hasOwnProperty.call(args, key)) fail("SYNTAX");
    args[key] = value;
  }
  return { command, args };
}

function decodeInt(text) {
  if (typeof text !== "string" || text.length === 0) return undefined;
  let sign = 1;
  let start = 0;
  if (text[0] === "-") {
    sign = -1;
    start = 1;
  }
  if (start === text.length) return undefined;
  let value = 0;
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index) - 48;
    if (code < 0 || code > 9) return undefined;
    value = value * 10 + code;
    if (value > 2147483647) return undefined;
  }
  return sign * value;
}

function requireArgs(args, names) {
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(args, name)) fail("ARG", name);
  }
}

function validateTeam(value) {
  if (!value || value.length > 15) fail("ARG", "team");
  return value;
}

function validateLeague(value) {
  if (!value || value.length > 12) fail("ARG", "league");
  return value;
}

module.exports = { ProtocolError, fail, tokenize, decodeInt, requireArgs, validateTeam, validateLeague };
