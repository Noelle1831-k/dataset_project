"use strict";

const MAX_LINE = 512;
const VERBS = new Set(["INIT", "REGISTER", "ACT", "ROLLBACK", "FILTER", "REPORT", "EXIT", "QUIT"]);

function parseRequest(line) {
  const text = line.trim();
  if (text.length === 0) return { verb: "", pairs: {}, error: null };
  if (text.length > MAX_LINE) return { verb: "", pairs: {}, error: "ERR SYNTAX" };
  const parts = text.split(/\s+/);
  const verb = parts[0].toUpperCase();
  if (!VERBS.has(verb)) return { verb, pairs: {}, error: "ERR CMD" };
  const pairs = {};
  for (let i = 1; i < parts.length; i += 1) {
    const chunk = parts[i];
    const at = chunk.indexOf("=");
    if (at <= 0 || at === chunk.length - 1) return { verb, pairs: {}, error: "ERR SYNTAX" };
    const key = chunk.slice(0, at);
    const value = chunk.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      return { verb, pairs: {}, error: "ERR SYNTAX" };
    }
    pairs[key] = value;
  }
  return { verb, pairs, error: null };
}

function parseInteger(raw, low, high) {
  if (raw === undefined || raw === null || raw === "") return { value: null, error: "ERR ARG" };
  let body = raw;
  if (body[0] === "+" || body[0] === "-") body = body.slice(1);
  if (body.length === 0 || !/^[0-9]+$/.test(body)) return { value: null, error: "ERR ARG" };
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) return { value: null, error: "ERR ARG" };
  if (value < low || value > high) return { value: null, error: "ERR BOUNDS" };
  return { value, error: null };
}

function parseIdentifier(raw) {
  if (raw === undefined || raw === null) return { value: null, error: "ERR ARG" };
  if (raw.length < 1 || raw.length > 12 || !/^[A-Za-z0-9_]+$/.test(raw)) {
    return { value: null, error: "ERR ARG" };
  }
  return { value: raw, error: null };
}

function unknownKeys(pairs, allowed) {
  return Object.keys(pairs).some((key) => !allowed.has(key));
}

function missingKeys(pairs, required) {
  return [...required].some((key) => !Object.prototype.hasOwnProperty.call(pairs, key));
}

module.exports = { parseRequest, parseInteger, parseIdentifier, unknownKeys, missingKeys };
