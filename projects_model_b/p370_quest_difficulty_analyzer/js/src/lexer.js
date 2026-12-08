"use strict";

class LineSyntaxError extends Error {
  constructor(message) {
    super(message);
    this.name = "LineSyntaxError";
  }
}

function splitLine(line) {
  const text = line.trim();
  if (!text) return [];
  const parts = text.split(/\s+/);
  if (parts.length > 16) throw new LineSyntaxError("too many tokens");
  return parts;
}

function parseFields(tokens) {
  const fields = {};
  let count = 0;
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) throw new LineSyntaxError("bad assignment");
    const key = token.slice(0, at);
    const raw = token.slice(at + 1);
    if (!/^[a-z]{1,15}$/.test(key)) throw new LineSyntaxError("bad key");
    if (Object.prototype.hasOwnProperty.call(fields, key) || count >= 8) {
      throw new LineSyntaxError("duplicate or excess field");
    }
    fields[key] = raw;
    count += 1;
  }
  return fields;
}

function decodeCommand(line) {
  const tokens = splitLine(line);
  if (tokens.length === 0) return { command: "", fields: {} };
  const command = tokens[0];
  if (!/^[A-Z]{1,15}$/.test(command)) throw new LineSyntaxError("bad command");
  return { command, fields: parseFields(tokens.slice(1)) };
}

module.exports = { LineSyntaxError, splitLine, parseFields, decodeCommand };
