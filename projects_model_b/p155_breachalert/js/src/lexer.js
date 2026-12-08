"use strict";
// Protocol tokenizer and strict scalar decoders.

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseIntStrict(text) {
  if (typeof text !== "string" || text.length === 0) return undefined;
  let index = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    sign = text[0] === "-" ? -1 : 1;
    index = 1;
  }
  if (index >= text.length) return undefined;
  let value = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) return undefined;
    value = value * 10 + (code - 48);
    index += 1;
  }
  return sign * value;
}

function isAlnumToken(text, maximum) {
  if (typeof text !== "string" || text.length < 1 || text.length > maximum) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower)) return false;
  }
  return true;
}

function parseAssignment(token) {
  const position = token.indexOf("=");
  if (position <= 0 || position === token.length - 1) return undefined;
  return { key: token.slice(0, position), value: token.slice(position + 1) };
}

function parseFilter(token) {
  const operators = [">=", "<=", ">", "<", "="];
  for (let i = 0; i < operators.length; i += 1) {
    const operator = operators[i];
    const position = token.indexOf(operator);
    if (position > 0) {
      const key = token.slice(0, position);
      const value = token.slice(position + operator.length);
      if (key.length > 0 && value.length > 0) return { key, operator, value };
    }
  }
  return undefined;
}

module.exports = {
  tokenize,
  parseIntStrict,
  isAlnumToken,
  parseAssignment,
  parseFilter,
};
