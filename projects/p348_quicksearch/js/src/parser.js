"use strict";

function trim(text) {
  return text.replace(/^[ \t\r\n]+/, "").replace(/[ \t\r\n]+$/, "");
}

function tokenize(line) {
  const tokens = [];
  let buf = "";
  let inQuote = false;
  let escaped = false;
  for (const ch of line) {
    if (escaped) {
      buf += ch;
      escaped = false;
    } else if (inQuote && ch === "\\") {
      escaped = true;
    } else if (ch === '"') {
      inQuote = !inQuote;
    } else if (!inQuote && (ch === " " || ch === "\t" || ch === "\r")) {
      if (buf.length > 0) {
        tokens.push(buf);
        buf = "";
      }
    } else {
      buf += ch;
    }
  }
  if (escaped || inQuote) {
    return null;
  }
  if (buf.length > 0) {
    tokens.push(buf);
  }
  return tokens;
}

function isAsciiDigits(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseInteger(text) {
  if (text.length === 0) {
    return null;
  }
  let start = 0;
  let sign = 1;
  if (text[0] === "+" || text[0] === "-") {
    if (text[0] === "-") {
      sign = -1;
    }
    start = 1;
  }
  const body = text.slice(start);
  if (!isAsciiDigits(body)) {
    return null;
  }
  return sign * Number(body);
}

function parseUnsigned(text) {
  if (!isAsciiDigits(text)) {
    return null;
  }
  return Number(text);
}

function textField(text, limit) {
  const value = trim(text);
  if (value.length === 0 || value.length > limit) {
    return null;
  }
  return value;
}

module.exports = { trim, tokenize, isAsciiDigits, parseInteger, parseUnsigned, textField };
