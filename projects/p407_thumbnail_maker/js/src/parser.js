"use strict";

function splitLine(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function validId(text) {
  if (text.length < 1 || text.length > 15) {
    return false;
  }
  for (const ch of text) {
    const ok = (ch >= "A" && ch <= "Z") || (ch >= "a" && ch <= "z")
      || (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function parseUint(text, low, high) {
  if (!/^[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function parseColor(text) {
  if (text.length !== 7 || text[0] !== "#" || !/^#[0-9A-Fa-f]{6}$/.test(text)) {
    return null;
  }
  return [
    parseInt(text.slice(1, 3), 16),
    parseInt(text.slice(3, 5), 16),
    parseInt(text.slice(5, 7), 16),
  ];
}

function parseKind(text) {
  return text === "text" || text === "shape" ? text : null;
}

function parseFormat(text) {
  return text === "png" || text === "jpg" || text === "webp" ? text : null;
}

function parseFilter(text) {
  const names = ["grayscale", "warm", "cool", "bright", "contrast", "vintage"];
  return names.includes(text) ? text : null;
}

function parseLabel(text) {
  if (text === undefined || text === null || text.length < 1 || text.length > 16) {
    return null;
  }
  for (const ch of text) {
    const code = ch.charCodeAt(0);
    if (code < 33 || code > 126) {
      return null;
    }
  }
  return text;
}

function parseNumber(text) {
  return /^[0-9]+$/.test(text) ? Number(text) : null;
}

module.exports = {
  splitLine, validId, parseUint, parseColor, parseKind,
  parseFormat, parseFilter, parseLabel, parseNumber,
};
