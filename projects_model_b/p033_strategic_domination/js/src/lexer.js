"use strict";
const KEY_RE = /^[a-z_]{1,16}$/;
const ID_RE = /^[a-z0-9_-]{1,16}$/;
const FACTION_RE = /^[A-Za-z0-9_-]{1,16}$/;
class ParseError extends Error {
  constructor(code) { super(code); this.code = code; }
}
function decodeInt(raw) {
  if (!raw || raw === "-" || raw === "+" || raw.length > 12) throw new ParseError("ARG");
  const start = raw[0] === "-" ? 1 : 0;
  if (start === raw.length || !/^[0-9]+$/.test(raw.slice(start))) throw new ParseError("ARG");
  return Number(raw);
}
function tokenize(line) {
  const text = line.trim();
  if (text.length > 512) throw new ParseError("SYNTAX");
  const words = text.split(/\s+/).filter(Boolean);
  if (!words.length || words[0].includes("=") || !/^[A-Za-z]+$/.test(words[0])) throw new ParseError("SYNTAX");
  const verb = words[0].toUpperCase();
  const pairs = Object.create(null);
  for (let index = 1; index < words.length; index += 1) {
    const word = words[index];
    if ((word.match(/=/g) || []).length !== 1) throw new ParseError("SYNTAX");
    const [key, value] = word.split("=");
    if (!KEY_RE.test(key) || !value) throw new ParseError("ARG");
    if (key in pairs) throw new ParseError("ARG");
    if (Object.keys(pairs).length >= 12) throw new ParseError("ARG");
    pairs[key] = value;
  }
  return { verb, pairs };
}
module.exports = { ParseError, decodeInt, tokenize, ID_RE, FACTION_RE };
