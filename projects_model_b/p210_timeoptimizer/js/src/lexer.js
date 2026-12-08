"use strict";

const MAX_ID_LEN = 16;

function decodeId(text) {
  if (typeof text !== "string" || text.length === 0 || text.length > MAX_ID_LEN) {
    return null;
  }
  return /^[A-Za-z0-9_]+$/.test(text) ? text : null;
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !/^[0-9]+$/.test(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function decodeFlag(text) {
  if (text === "0") return 0;
  if (text === "1") return 1;
  return null;
}

function decodeDeps(text) {
  if (text === "-") return [];
  if (typeof text !== "string" || text.length === 0) return null;
  const parts = text.split(",");
  if (parts.length > 8) return null;
  const out = [];
  for (const part of parts) {
    const ident = decodeId(part);
    if (ident === null || out.includes(ident)) return null;
    out.push(ident);
  }
  return out;
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") return null;
  const cmd = parts[0].toUpperCase();
  const values = {};
  for (const token of parts.slice(1)) {
    const eq = token.indexOf("=");
    if (eq <= 0 || eq !== token.lastIndexOf("=") || eq === token.length - 1) {
      return { cmd: "", values: {}, error: "SYNTAX" };
    }
    const key = token.slice(0, eq).toLowerCase();
    const value = token.slice(eq + 1);
    if (Object.prototype.hasOwnProperty.call(values, key)) {
      return { cmd: "", values: {}, error: "SYNTAX" };
    }
    values[key] = value;
  }
  return { cmd, values, error: null };
}

module.exports = { decodeId, decodeInt, decodeFlag, decodeDeps, parseLine };
