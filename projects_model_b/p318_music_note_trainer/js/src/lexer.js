"use strict";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
const DIGITS = "0123456789";
const MAX_ID_LEN = 12;

function fail(code) {
  const err = new Error(code);
  err.code = code;
  return err;
}

function tokenize(line) {
  if (!line) {
    return [];
  }
  return line.split(/\s+/).filter((part) => part.length > 0);
}

function splitKv(raw) {
  const at = raw.indexOf("=");
  if (at < 0) {
    throw fail("SYNTAX");
  }
  const key = raw.slice(0, at).toLowerCase();
  const value = raw.slice(at + 1);
  if (!key || !value) {
    throw fail("SYNTAX");
  }
  return { key, value };
}

function parseArgs(tokens, required, optional) {
  const extra = optional || [];
  const allowed = required.concat(extra);
  const args = {};
  for (const raw of tokens) {
    const pair = splitKv(raw);
    if (allowed.indexOf(pair.key) < 0 || Object.prototype.hasOwnProperty.call(args, pair.key)) {
      throw fail("SYNTAX");
    }
    args[pair.key] = pair.value;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw fail("SYNTAX");
    }
  }
  return args;
}

function decodeInt(raw, low, high) {
  let sign = 1;
  let body = raw;
  if (body.slice(0, 1) === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (!body) {
    throw fail("ARG");
  }
  for (let i = 0; i < body.length; i += 1) {
    if (DIGITS.indexOf(body[i]) < 0) {
      throw fail("ARG");
    }
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    throw fail("ARG");
  }
  return value;
}

function decodeId(raw) {
  if (raw.length < 1 || raw.length > MAX_ID_LEN) {
    throw fail("ARG");
  }
  for (let i = 0; i < raw.length; i += 1) {
    if (ID_CHARS.indexOf(raw[i]) < 0) {
      throw fail("ARG");
    }
  }
  return raw;
}

module.exports = { tokenize, parseArgs, decodeInt, decodeId, fail };
