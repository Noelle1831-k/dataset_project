"use strict";

// Line tokenizer and strict token validators for the NoteSync+ protocol.

function tokenize(line) {
  const fields = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t") {
      if (current !== "") {
        fields.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current !== "") {
    fields.push(current);
  }
  return fields;
}

function isAsciiDigits(text) {
  if (text === undefined || text === null || text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (ch < "0" || ch > "9") {
      return false;
    }
  }
  return true;
}

function parseUint(text, limit) {
  if (!isAsciiDigits(text)) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < text.length; i += 1) {
    value = value * 10 + (text.charCodeAt(i) - 48);
    if (value > limit) {
      return null;
    }
  }
  return value;
}

function validToken(text, limit) {
  if (text === undefined || text === null) {
    return false;
  }
  if (text.length === 0 || text.length > limit) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code <= 32 || code > 126) {
      return false;
    }
  }
  return true;
}

function validIdent(text, limit) {
  if (!validToken(text, limit)) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    const isLower = ch >= "a" && ch <= "z";
    const isUpper = ch >= "A" && ch <= "Z";
    const isDigit = ch >= "0" && ch <= "9";
    if (!(isLower || isUpper || isDigit || ch === "_" || ch === "-")) {
      return false;
    }
  }
  return true;
}

function parseCommand(fields) {
  if (fields.length === 0) {
    return { verb: "", args: [] };
  }
  return { verb: fields[0].toUpperCase(), args: fields.slice(1) };
}

module.exports = {
  tokenize,
  isAsciiDigits,
  parseUint,
  validToken,
  validIdent,
  parseCommand,
};
