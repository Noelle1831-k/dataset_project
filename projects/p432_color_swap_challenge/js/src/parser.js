"use strict";

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseIntToken(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  const text = String(token);
  let body = text;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = sign * Number(body);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseCommand(parts) {
  if (parts.length === 0) {
    return { command: null, args: [] };
  }
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

function exactly(args, count) {
  return args.length === count;
}

function parseMany(args) {
  const values = [];
  for (let i = 0; i < args.length; i += 1) {
    const value = parseIntToken(args[i]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

module.exports = { tokenize, parseIntToken, parseCommand, exactly, parseMany };
