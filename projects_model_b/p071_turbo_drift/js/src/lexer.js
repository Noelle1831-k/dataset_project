"use strict";
class LexError extends Error {
  constructor(code) { super(code); this.code = code; }
}
function decodeInt(text) {
  if (typeof text !== "string" || !/^-?\d+$/.test(text)) throw new LexError("BAD_ARG");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -2000000000 || value > 2000000000) {
    throw new LexError("BAD_ARG");
  }
  return value;
}
function decodeText(text, maxLen = 16) {
  if (typeof text !== "string" || text.length === 0 || text.length > maxLen) {
    throw new LexError("BAD_ARG");
  }
  if (!/^[A-Za-z0-9_-]+$/.test(text)) throw new LexError("BAD_ARG");
  return text;
}
function tokenizeLine(line) {
  const stripped = line.trim();
  if (!stripped) return null;
  const parts = stripped.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) throw new LexError("SYNTAX");
  const fields = {};
  for (const token of parts.slice(1)) {
    if ((token.match(/=/g) || []).length !== 1) throw new LexError("SYNTAX");
    const at = token.indexOf("=");
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (!key || !/^[a-z_]+$/.test(key) || !value) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("SYNTAX");
    fields[key] = value;
  }
  return { command, fields };
}
function requireKeys(fields, required, optional = []) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new LexError("BAD_ARG");
  }
  for (const key of Object.keys(fields)) {
    if (!required.includes(key) && !optional.includes(key)) throw new LexError("BAD_ARG");
  }
  return true;
}
module.exports = { LexError, decodeInt, decodeText, tokenizeLine, requireKeys };
