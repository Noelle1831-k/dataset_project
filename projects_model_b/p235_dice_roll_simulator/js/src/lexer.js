"use strict";

const MAX_KEY = 24;

function isAsciiAlpha(text) {
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!upper && !lower) {
      return false;
    }
  }
  return true;
}

function tokenize(line) {
  const text = line.trim();
  if (text.length === 0) {
    return { error: "ERR SYNTAX" };
  }
  const parts = text.split(/\s+/);
  const cmd = parts[0].toUpperCase();
  const args = [];
  for (let i = 1; i < parts.length; i += 1) {
    const raw = parts[i];
    const eq = raw.indexOf("=");
    if (eq !== raw.lastIndexOf("=") || eq < 0) {
      return { error: "ERR SYNTAX" };
    }
    const key = raw.slice(0, eq);
    const value = raw.slice(eq + 1);
    if (key.length === 0 || value.length === 0 || key.length > MAX_KEY) {
      return { error: "ERR SYNTAX" };
    }
    if (!isAsciiAlpha(key)) {
      return { error: "ERR SYNTAX" };
    }
    args.push({ key: key.toLowerCase(), raw: value });
  }
  const seen = Object.create(null);
  for (const arg of args) {
    if (seen[arg.key]) {
      return { error: "ERR ARG" };
    }
    seen[arg.key] = true;
  }
  return { cmd, args };
}

function decodeUint(raw, lo, hi) {
  if (raw.length === 0) {
    return { error: "ERR SYNTAX" };
  }
  for (let i = 0; i < raw.length; i += 1) {
    if (raw[i] < "0" || raw[i] > "9") {
      return { error: "ERR SYNTAX" };
    }
  }
  const value = parseInt(raw, 10);
  if (value < lo || value > hi) {
    return { error: "ERR RANGE" };
  }
  return { value };
}

function collect(args, spec, defaults) {
  const values = Object.assign({}, defaults);
  for (const arg of args) {
    if (!Object.prototype.hasOwnProperty.call(spec, arg.key)) {
      return { error: "ERR ARG" };
    }
    const range = spec[arg.key];
    const decoded = decodeUint(arg.raw, range[0], range[1]);
    if (decoded.error) {
      return { error: decoded.error };
    }
    values[arg.key] = decoded.value;
  }
  return { values };
}

function rejectKeys(args, allowed) {
  for (const arg of args) {
    if (allowed.indexOf(arg.key) < 0) {
      return "ERR ARG";
    }
  }
  return undefined;
}

module.exports = { MAX_KEY, tokenize, decodeUint, collect, rejectKeys };
