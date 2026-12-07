/* Line tokenizer and strict scalar decoders for NoteFlow. */
"use strict";

const { FlowError } = require("./domain");

const MAX_ID = 24;
const MAX_TITLE = 48;
const MAX_TOKEN = 96;

function tokenize(raw) {
  const text = raw.trim();
  if (text.length === 0) return [];
  const parts = text.split(/\s+/);
  if (parts.length > 12) throw new FlowError("BAD_SYNTAX");
  for (const part of parts) {
    if (part.length > MAX_TOKEN) throw new FlowError("BAD_SYNTAX");
    for (let index = 0; index < part.length; index += 1) {
      const code = part.charCodeAt(index);
      if (code < 33 || code > 126) throw new FlowError("BAD_SYNTAX");
    }
  }
  return parts;
}

function parseId(value) {
  if (!/^[A-Za-z0-9][A-Za-z0-9_-]{0,23}$/.test(value)) {
    throw new FlowError("BAD_ID");
  }
  return value;
}

function parseText(value, code = "BAD_VALUE") {
  if (value.length < 1 || value.length > MAX_TITLE) throw new FlowError(code);
  for (let index = 0; index < value.length; index += 1) {
    const char = value[index];
    const numeric = value.charCodeAt(index);
    if (numeric < 33 || numeric > 126 || char === "=") throw new FlowError(code);
  }
  return value;
}

function parseInteger(value, minimum = null, maximum = null) {
  if (value.length === 0) throw new FlowError("BAD_VALUE");
  let index = 0;
  let sign = 1;
  if (value[0] === "+" || value[0] === "-") {
    sign = value[0] === "-" ? -1 : 1;
    index = 1;
  }
  if (index >= value.length) throw new FlowError("BAD_VALUE");
  let total = 0;
  while (index < value.length) {
    const code = value.charCodeAt(index);
    if (code < 48 || code > 57) throw new FlowError("BAD_VALUE");
    total = total * 10 + (code - 48);
    if (total > 1000000000) throw new FlowError("BAD_VALUE");
    index += 1;
  }
  const number = sign * total;
  if (minimum !== null && number < minimum) throw new FlowError("BAD_VALUE");
  if (maximum !== null && number > maximum) throw new FlowError("BAD_VALUE");
  return number;
}

function splitPair(token) {
  const at = token.indexOf("=");
  if (at < 0) throw new FlowError("BAD_SYNTAX");
  const key = token.slice(0, at);
  const value = token.slice(at + 1);
  if (!key || !value || !/^[a-z][a-z_]*$/.test(key)) throw new FlowError("BAD_SYNTAX");
  return [key, value];
}

module.exports = { tokenize, parseId, parseText, parseInteger, splitPair };
