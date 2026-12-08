"use strict";

const TOKEN_PATTERN = /^[A-Za-z0-9_-]+$/;
const SEARCH_KEYS = new Set([
  "id", "name", "folder", "tag", "cond",
  "minqty", "maxqty", "minvalue", "maxvalue",
  "sort", "order", "limit",
]);
const SORT_KEYS = new Set(["id", "name", "value", "qty", "cond", "score"]);
const ORDERS = new Set(["asc", "desc"]);

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  const trimmed = line.trim();
  return trimmed === "" ? [] : trimmed.split(/\s+/);
}

function decodeToken(token, limit = 31) {
  if (typeof token !== "string" || token.length < 1 || token.length > limit) {
    throw new LexError("ARG");
  }
  if (!TOKEN_PATTERN.test(token)) {
    throw new LexError("ARG");
  }
  return token;
}

function decodeInt(token, low, high) {
  if (typeof token !== "string") {
    throw new LexError("ARG");
  }
  const body = /^[+-]/.test(token) ? token.slice(1) : token;
  if (body === "" || !/^[0-9]+$/.test(body)) {
    throw new LexError("ARG");
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    throw new LexError("RANGE");
  }
  if (value < low || value > high) {
    throw new LexError("RANGE");
  }
  return value;
}

function splitQuery(token) {
  const at = token.indexOf("=");
  if (at < 0) {
    throw new LexError("SYNTAX");
  }
  const key = token.slice(0, at);
  const value = token.slice(at + 1);
  if (!SEARCH_KEYS.has(key) || value === "") {
    throw new LexError("UNKNOWN");
  }
  return { key, value };
}

function parseSearch(tokens) {
  const query = {};
  for (const token of tokens) {
    const { key, value } = splitQuery(token);
    if (Object.prototype.hasOwnProperty.call(query, key)) {
      throw new LexError("ARG");
    }
    if (key === "sort" && !SORT_KEYS.has(value)) {
      throw new LexError("ARG");
    }
    if (key === "order" && !ORDERS.has(value)) {
      throw new LexError("ARG");
    }
    if (["minqty", "maxqty", "minvalue", "maxvalue", "limit"].includes(key)) {
      if (key === "limit") {
        decodeInt(value, 1, 100);
      } else if (key === "minqty" || key === "maxqty") {
        decodeInt(value, 1, 999);
      } else {
        decodeInt(value, 0, 10000);
      }
    }
    if (["id", "name", "folder", "tag"].includes(key)) {
      decodeToken(value);
    }
    query[key] = value;
  }
  const lowQty = Number(query.minqty ?? "1");
  const highQty = Number(query.maxqty ?? "999");
  const lowValue = Number(query.minvalue ?? "0");
  const highValue = Number(query.maxvalue ?? "9999");
  if (lowQty > highQty || lowValue > highValue) {
    throw new LexError("RANGE");
  }
  return query;
}

module.exports = { LexError, splitLine, decodeToken, decodeInt, parseSearch };
