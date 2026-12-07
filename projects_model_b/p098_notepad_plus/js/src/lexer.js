"use strict";
const MAX_TEXT = 240;
const MAX_TITLE = 24;
const MAX_ID = 12;

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function parseLine(line) {
  const parts = tokenize(line);
  if (parts.length === 0) {
    return { ok: false, verb: null, fields: {}, code: "SYNTAX" };
  }
  const verb = parts[0].toUpperCase();
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const at = token.indexOf("=");
    if (at <= 0) {
      return { ok: false, verb: null, fields: {}, code: "SYNTAX" };
    }
    const key = token.slice(0, at);
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      return { ok: false, verb: null, fields: {}, code: "SYNTAX" };
    }
    fields[key] = token.slice(at + 1);
  }
  return { ok: true, verb, fields, code: null };
}

function parseInteger(value, low, high) {
  if (value === undefined || value === null || value === "") {
    return null;
  }
  let text = String(value);
  let sign = 1;
  if (text[0] === "-") {
    sign = -1;
    text = text.slice(1);
  }
  if (text.length === 0) {
    return null;
  }
  for (const ch of text) {
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const number = sign * Number(text);
  if (!Number.isSafeInteger(number) || number < low || number > high) {
    return null;
  }
  return number;
}

function cleanKeys(fields, allowed) {
  return Object.keys(fields).every((key) => allowed.has(key));
}

function requireFields(fields, names) {
  return names.every((name) => fields[name] !== undefined && fields[name] !== "");
}

function decodeText(raw) {
  return raw.replace(/~/g, "\n").replace(/_/g, " ");
}

function textTokenOk(raw) {
  if (decodeText(raw).length > MAX_TEXT) {
    return false;
  }
  for (const ch of raw) {
    const code = ch.codePointAt(0);
    if (code < 32 || code > 126) {
      return false;
    }
  }
  return true;
}

function isAsciiAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isAsciiDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function themeOk(value) {
  return ["light", "dark", "solar", "mono"].includes(value);
}

function statusOk(value) {
  return value === "active" || value === "archived";
}

function idOk(value) {
  if (value.length < 1 || value.length > MAX_ID || !isAsciiAlpha(value[0])) {
    return false;
  }
  for (const ch of value) {
    if (!isAsciiAlpha(ch) && !isAsciiDigit(ch) && ch !== "_") {
      return false;
    }
  }
  return true;
}

function titleOk(value) {
  if (value.length < 1 || value.length > MAX_TITLE) {
    return false;
  }
  for (const ch of value) {
    if (!isAsciiAlpha(ch) && !isAsciiDigit(ch) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

module.exports = {
  MAX_TEXT, MAX_TITLE, MAX_ID, tokenize, parseLine, parseInteger, cleanKeys,
  requireFields, decodeText, textTokenOk, themeOk, statusOk, idOk, titleOk,
};
