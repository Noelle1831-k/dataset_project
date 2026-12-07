class LexError extends Error {
  constructor(code) { super(code); this.code = code; }
}

function normalizeCommand(raw) {
  if (raw === undefined || raw.length === 0 || raw.length > 16) throw new LexError("SYNTAX");
  return raw.toUpperCase();
}

function splitTokens(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") throw new LexError("SYNTAX");
  return { command: normalizeCommand(parts[0]), tokens: parts.slice(1) };
}

function decodeInt(raw, low, high) {
  if (raw === undefined || raw.length === 0 || raw.length > 12) throw new LexError("BAD_ARG");
  if (!/^[-+]?[0-9]+$/.test(raw)) throw new LexError("BAD_ARG");
  const body = raw.replace(/^[-+]/g, "");
  if (body.length === 0 || (body.length > 1 && body[0] === "0")) throw new LexError("BAD_ARG");
  const value = Number(raw);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw new LexError("BAD_ARG");
  return value;
}

function decodeId(raw) {
  if (raw === undefined || raw.length < 1 || raw.length > 24 || !/^[A-Za-z0-9_-]+$/.test(raw)) throw new LexError("BAD_ARG");
  return raw;
}

function decodeName(raw) {
  if (raw === undefined || raw.length < 1 || raw.length > 32 || !/^[A-Za-z0-9_./:-]+$/.test(raw)) throw new LexError("BAD_ARG");
  return raw;
}

function parsePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) throw new LexError("SYNTAX");
    const key = token.slice(0, at);
    if (pairs[key] !== undefined) throw new LexError("SYNTAX");
    pairs[key] = token.slice(at + 1);
  }
  return pairs;
}

function requireKeys(pairs, required) {
  const actual = Object.keys(pairs);
  if (actual.length !== required.length) throw new LexError("BAD_ARG");
  for (const key of required) if (pairs[key] === undefined) throw new LexError("BAD_ARG");
  return pairs;
}

function allowKeys(pairs, required, optional) {
  const actual = Object.keys(pairs);
  for (const key of required) if (pairs[key] === undefined) throw new LexError("BAD_ARG");
  for (const key of actual) if (!required.includes(key) && !optional.includes(key)) throw new LexError("BAD_ARG");
  return pairs;
}

module.exports = { LexError, normalizeCommand, splitTokens, decodeInt, decodeId, decodeName, parsePairs, requireKeys, allowKeys };
