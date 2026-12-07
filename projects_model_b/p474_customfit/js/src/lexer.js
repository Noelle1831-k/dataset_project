"use strict";

const MAX_LINE = 512;

function tokenizeLine(text) {
  const line = text.trim();
  if (!line) {
    return { kind: "blank", command: "", args: {}, code: "" };
  }
  if (line.length > MAX_LINE) {
    return { kind: "error", command: "", args: {}, code: "SYNTAX" };
  }
  const parts = line.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Za-z]+$/.test(command)) {
    return { kind: "error", command: "", args: {}, code: "SYNTAX" };
  }
  const args = {};
  for (const token of parts.slice(1)) {
    const first = token.indexOf("=");
    if (first <= 0 || first !== token.lastIndexOf("=") || first === token.length - 1) {
      return { kind: "error", command: "", args: {}, code: "SYNTAX" };
    }
    const key = token.slice(0, first).toLowerCase();
    const value = token.slice(first + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { kind: "error", command: "", args: {}, code: "FIELD" };
    }
    args[key] = value;
  }
  return { kind: "command", command, args, code: "" };
}

function readInt(raw, low, high) {
  if (raw === undefined || raw === null) {
    return { value: null, code: "VALUE" };
  }
  const text = String(raw);
  const body = text.startsWith("-") ? text.slice(1) : text;
  if (!body || !/^\d+$/.test(body)) {
    return { value: null, code: "VALUE" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, code: "VALUE" };
  }
  return { value, code: "" };
}

function readChoice(raw, choices) {
  if (raw === undefined || raw === null) {
    return { value: null, code: "VALUE" };
  }
  const value = String(raw).toLowerCase();
  if (!choices.includes(value)) {
    return { value: null, code: "VALUE" };
  }
  return { value, code: "" };
}

function validId(raw, limit = 16) {
  if (typeof raw !== "string" || !raw || raw.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_]+$/.test(raw);
}

module.exports = { tokenizeLine, readInt, readChoice, validId };
