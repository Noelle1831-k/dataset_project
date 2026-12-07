"use strict";

const MAX_ID = 1000000000;
const MAX_CENTS = 1000000000;
const MAX_STEPS = 1000;
const MAX_FILTER_LIMIT = 500;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(text) {
  if (!text) {
    return undefined;
  }
  const negative = text.charAt(0) === "-";
  const body = negative ? text.slice(1) : text;
  if (!/^[0-9]+$/.test(body) || body.length > 12) {
    return undefined;
  }
  const value = Number(body);
  if (!Number.isSafeInteger(value)) {
    return undefined;
  }
  return negative ? -value : value;
}

function validPeriod(text) {
  if (!/^[0-9]{4}-[0-9]{2}$/.test(text)) {
    return false;
  }
  const year = Number(text.slice(0, 4));
  const month = Number(text.slice(5, 7));
  return year >= 2000 && year <= 2100 && month >= 1 && month <= 12;
}

function normalizeCategory(text) {
  if (!/^[A-Za-z][A-Za-z0-9_-]{0,23}$/.test(text)) {
    return undefined;
  }
  return text.toLowerCase();
}

function inRange(value, low, high) {
  return value !== undefined && low <= value && value <= high;
}

function parseFilterOptions(tokens) {
  const options = {};
  const allowed = ["category", "min", "max", "sort", "order", "limit"];
  for (const token of tokens) {
    const split = token.indexOf("=");
    if (split < 0) {
      return { options: null, bad: "SYNTAX" };
    }
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!allowed.includes(key) || Object.prototype.hasOwnProperty.call(options, key) || !value) {
      return { options: null, bad: key || "SYNTAX" };
    }
    if (key === "category") {
      const category = normalizeCategory(value);
      if (category === undefined) {
        return { options: null, bad: "category" };
      }
      options[key] = category;
    } else if (key === "min" || key === "max" || key === "limit") {
      const number = parseInteger(value);
      if (number === undefined) {
        return { options: null, bad: key };
      }
      options[key] = number;
    } else if (key === "sort") {
      if (!["id", "amount", "day"].includes(value)) {
        return { options: null, bad: "sort" };
      }
      options[key] = value;
    } else {
      if (!["asc", "desc"].includes(value)) {
        return { options: null, bad: "order" };
      }
      options[key] = value;
    }
  }
  return { options, bad: null };
}

module.exports = {
  MAX_ID,
  MAX_CENTS,
  MAX_STEPS,
  MAX_FILTER_LIMIT,
  tokenize,
  parseInteger,
  validPeriod,
  normalizeCategory,
  inRange,
  parseFilterOptions,
};
