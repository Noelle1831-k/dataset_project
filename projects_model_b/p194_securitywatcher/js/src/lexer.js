"use strict";

function splitLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { tokens: [], code: "BAD_SYNTAX" };
  }
  const command = parts[0];
  if (!/^[A-Z]+$/.test(command)) {
    return { tokens: [], code: "BAD_SYNTAX" };
  }
  return { tokens: parts, code: null };
}

function parseFields(tokens, allowed) {
  const fields = Object.create(null);
  for (const token of tokens) {
    const pieces = token.split("=");
    if (pieces.length !== 2 || pieces[0] === "" || pieces[1] === "") {
      return { fields: null, code: "BAD_FIELD" };
    }
    const key = pieces[0];
    if (!allowed.has(key)) {
      return { fields: null, code: "BAD_FIELD" };
    }
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { fields: null, code: "DUP_FIELD" };
    }
    fields[key] = pieces[1];
  }
  return { fields, code: null };
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?[0-9]+$/.test(text)) {
    return { value: null, code: "BAD_INT" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return { value: null, code: "BAD_INT" };
  }
  if (value < low || value > high) {
    return { value: null, code: "OUT_OF_RANGE" };
  }
  return { value, code: null };
}

function parseChoice(text, choices) {
  if (!choices.includes(text)) {
    return { value: null, code: "BAD_VALUE" };
  }
  return { value: text, code: null };
}

module.exports = { splitLine, parseFields, parseInteger, parseChoice };
