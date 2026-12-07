"use strict";

const { CONDS, MAX_TAGS } = require("./store");

const RANK_KEYS = ["VALUE", "QTY", "COND", "NAME"];
const UPDATE_FIELDS = ["QTY", "COND", "FOLDER", "NAME", "TAG"];

class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function fail(code) {
  throw new CliError(code);
}

function words(line) {
  const trimmed = line.trim();
  return trimmed.length ? trimmed.split(/\s+/) : [];
}

function parseInteger(token, low, high) {
  if (!token || !/^\d+$/.test(token) || token.length > 4) {
    fail("ARG");
  }
  const value = Number(token);
  if (value < low || value > high) {
    fail("ARG");
  }
  return value;
}

function parseIdent(token, low, high) {
  if (token.length < low || token.length > high) {
    fail("ARG");
  }
  if (!/^[A-Za-z0-9_]+$/.test(token)) {
    fail("ARG");
  }
  return token.toUpperCase();
}

function parseCondition(token) {
  const cond = token.toUpperCase();
  if (!CONDS.includes(cond)) {
    fail("DOMAIN");
  }
  return cond;
}

function parseTags(arg) {
  if (arg === "-") {
    return [];
  }
  const parts = arg.split(",");
  if (parts.length > MAX_TAGS) {
    fail("LIMIT");
  }
  const tags = [];
  for (const part of parts) {
    const tag = parseIdent(part, 1, 10);
    if (tags.includes(tag)) {
      fail("DUPLICATE");
    }
    tags.push(tag);
  }
  return tags.sort();
}

function parseSearch(args) {
  if (args.length !== 4) {
    fail("SYNTAX");
  }
  const folder = args[0] === "*" ? null : parseIdent(args[0], 1, 12);
  const tag = args[1] === "*" ? null : parseIdent(args[1], 1, 10);
  const minimum = args[2] === "*" ? null : parseCondition(args[2]);
  const minQty = parseInteger(args[3], 0, 99);
  return { folder, tag, minimum, minQty };
}

function parseRank(args) {
  if (args.length !== 2) {
    fail("SYNTAX");
  }
  const count = parseInteger(args[0], 1, 64);
  const key = args[1].toUpperCase();
  if (!RANK_KEYS.includes(key)) {
    fail("DOMAIN");
  }
  return { count, key };
}

function parseUpdate(args) {
  if (args.length !== 3) {
    fail("SYNTAX");
  }
  const id = parseInteger(args[0], 1, 9999);
  const field = args[1].toUpperCase();
  if (!UPDATE_FIELDS.includes(field)) {
    fail("DOMAIN");
  }
  let value = args[2];
  if (field === "QTY") {
    value = parseInteger(value, 0, 99);
  } else if (field === "COND") {
    value = parseCondition(value);
  } else if (field === "FOLDER") {
    value = parseIdent(value, 1, 12);
  } else if (field === "NAME") {
    value = parseIdent(value, 1, 18);
  } else {
    if (value.length < 2 || !"+-".includes(value[0])) {
      fail("ARG");
    }
    value = { sign: value[0], tag: parseIdent(value.slice(1), 1, 10) };
  }
  return { id, field, value };
}

module.exports = {
  CliError,
  fail,
  words,
  parseInteger,
  parseIdent,
  parseCondition,
  parseTags,
  parseSearch,
  parseRank,
  parseUpdate,
};
