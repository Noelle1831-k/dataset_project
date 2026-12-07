"use strict";

class CliError extends Error {
  constructor(code, detail = "") {
    super(code);
    this.code = code;
    this.detail = String(detail);
  }
}

function fail(code, detail = "") {
  throw new CliError(code, detail);
}

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseIdent(token) {
  if (!/^[A-Za-z0-9_.:-]{1,24}$/.test(token)) {
    fail("ID", token);
  }
  return token;
}

function parseUnsigned(token, low, high, name) {
  if (!/^[0-9]+$/.test(token)) {
    fail("ARGS", name + "=" + token);
  }
  const canonical = token.replace(/^0+/, "") || "0";
  if (canonical.length > 5) {
    fail("RANGE", name + "=" + canonical);
  }
  const value = Number(canonical);
  if (value < low || value > high) {
    fail("RANGE", name + "=" + canonical);
  }
  return value;
}

function parseDeps(token) {
  if (token === "-") {
    return [];
  }
  const parts = token.split(",");
  if (parts.length === 0 || parts.some((part) => part.length === 0)) {
    fail("ARGS", "deps=" + token);
  }
  const seen = new Set();
  const result = [];
  for (const part of parts) {
    const ident = parseIdent(part);
    if (seen.has(ident)) {
      fail("DUP_DEP", ident);
    }
    seen.add(ident);
    result.push(ident);
  }
  return result;
}

function parseOptions(tokens, allowed) {
  const options = {};
  for (const token of tokens) {
    const marker = token.indexOf("=");
    if (marker < 0) {
      fail("ARGS", "option=" + token);
    }
    const key = token.slice(0, marker);
    const value = token.slice(marker + 1);
    if (!allowed.includes(key)) {
      fail("OPT", key);
    }
    if (Object.prototype.hasOwnProperty.call(options, key)) {
      fail("DUP_OPT", key);
    }
    if (value.length === 0) {
      fail("ARGS", key + "=");
    }
    options[key] = value;
  }
  return options;
}

module.exports = { CliError, fail, tokenize, parseIdent, parseUnsigned, parseDeps, parseOptions };
