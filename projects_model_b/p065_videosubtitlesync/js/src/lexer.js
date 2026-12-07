// Strict whitespace tokenization and integer decoding for the sync protocol.
const MAX_INT_DIGITS = 12;
const MAX_VALUE_LEN = 64;
const ID_RE = /^[A-Za-z0-9_-]{1,32}$/;
const KEY_RE = /^[a-z0-9_]{1,32}$/;
const LANG_RE = /^[a-z]{2,6}$/;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") {
    return { ok: true, command: "", pairs: [] };
  }
  const command = parts[0];
  if (!/^[A-Z]+$/.test(command) || parts.length > 17) {
    return { ok: false, error: "SYNTAX" };
  }
  const pairs = [];
  const seen = new Set();
  for (const raw of parts.slice(1)) {
    const pieces = raw.split("=");
    if (pieces.length !== 2 || !pieces[0] || !pieces[1] || !KEY_RE.test(pieces[0])) {
      return { ok: false, error: "SYNTAX" };
    }
    if (raw.length > MAX_VALUE_LEN) {
      return { ok: false, error: "RANGE" };
    }
    if (seen.has(pieces[0])) {
      return { ok: false, error: "DUP_ARG" };
    }
    seen.add(pieces[0]);
    pairs.push({ key: pieces[0], value: pieces[1] });
  }
  return { ok: true, command, pairs };
}

function decodeInt(text, low, high) {
  if (!text) {
    return { ok: false, error: "TYPE" };
  }
  let sign = 1;
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") sign = -1;
    body = body.slice(1);
  }
  if (!body || !/^[0-9]+$/.test(body)) {
    return { ok: false, error: "TYPE" };
  }
  if (body.length > MAX_INT_DIGITS) {
    return { ok: false, error: "RANGE" };
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    return { ok: false, error: "RANGE" };
  }
  return { ok: true, value };
}

function decodeId(text) {
  return ID_RE.test(text) ? { ok: true, value: text } : { ok: false, error: "TYPE" };
}

function decodeLang(text) {
  return LANG_RE.test(text) ? { ok: true, value: text } : { ok: false, error: "TYPE" };
}

module.exports = { tokenize, decodeInt, decodeId, decodeLang };
