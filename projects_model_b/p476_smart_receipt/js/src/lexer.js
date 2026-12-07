"use strict";

const CATEGORIES = ["FOOD", "TRAVEL", "OFFICE", "UTILITY", "OTHER"];
const SORTS = ["id", "amount", "date", "merchant"];
const ORDERS = ["asc", "desc"];
const MAX_FIELDS = 12;

class InputError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(line) {
  const parts = line.trim().length === 0 ? [] : line.trim().split(/\s+/);
  if (parts.length > MAX_FIELDS) {
    throw new InputError("BAD_ARG");
  }
  const fields = Object.create(null);
  for (const part of parts) {
    const marker = part.indexOf("=");
    if (marker < 0 || marker !== part.lastIndexOf("=")) {
      throw new InputError("SYNTAX");
    }
    const key = part.slice(0, marker);
    const value = part.slice(marker + 1);
    if (!key || !value || fields[key] !== undefined) {
      throw new InputError("SYNTAX");
    }
    fields[key] = value;
  }
  return fields;
}

function checkFields(fields, required, allowed) {
  for (const key of required) {
    if (fields[key] === undefined) {
      throw new InputError("BAD_ARG");
    }
  }
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) {
      throw new InputError("BAD_ARG");
    }
  }
}

function parseIntStrict(value, low, high) {
  if (typeof value !== "string" || !/^[0-9]+$/.test(value)) {
    throw new InputError("BAD_ARG");
  }
  const number = Number.parseInt(value, 10);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    throw new InputError("BAD_ARG");
  }
  return number;
}

function validDate(number) {
  const year = Math.floor(number / 10000);
  const month = Math.floor(number / 100) % 100;
  const day = number % 100;
  if (month < 1 || month > 12 || day < 1) {
    return false;
  }
  const lengths = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
  let limit = lengths[month - 1];
  if (month === 2 && (year % 400 === 0 || (year % 4 === 0 && year % 100 !== 0))) {
    limit = 29;
  }
  return day <= limit;
}

function validateId(value) {
  if (!value || value.length > 12 || !/^[A-Za-z0-9_]+$/.test(value)) {
    throw new InputError("BAD_ARG");
  }
  return value;
}

function validateMerchant(value) {
  if (!value || value.length > 24) {
    throw new InputError("BAD_ARG");
  }
  for (const char of value) {
    const code = char.charCodeAt(0);
    if (code < 33 || code > 126) {
      throw new InputError("BAD_ARG");
    }
  }
  return value;
}

function parseCategory(value) {
  if (!CATEGORIES.includes(value)) {
    throw new InputError("BAD_ARG");
  }
  return value;
}

function parseSort(value) {
  if (!SORTS.includes(value)) {
    throw new InputError("BAD_ARG");
  }
  return value;
}

function parseOrder(value) {
  if (!ORDERS.includes(value)) {
    throw new InputError("BAD_ARG");
  }
  return value;
}

module.exports = {
  CATEGORIES, SORTS, ORDERS, MAX_FIELDS, InputError,
  tokenize, checkFields, parseIntStrict, validDate,
  validateId, validateMerchant, parseCategory, parseSort, parseOrder,
};
