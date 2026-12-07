"use strict";

const MAX_NOTES = 16;
const MAX_ID_LEN = 24;

function parseLine(line) {
  const fields = line.trim().split(/\s+/).filter(Boolean);
  if (fields.length === 0) {
    return { command: "", args: {}, error: null };
  }
  const command = fields[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    return { command, args: {}, error: "SYNTAX" };
  }
  const args = {};
  for (const field of fields.slice(1)) {
    const at = field.indexOf("=");
    if (at <= 0 || at === field.length - 1) {
      return { command, args: {}, error: "SYNTAX" };
    }
    const key = field.slice(0, at);
    const value = field.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { command, args: {}, error: "SYNTAX" };
    }
    args[key] = value;
  }
  return { command, args, error: null };
}

function parseUint(text, low, high) {
  if (!/^[0-9]+$/.test(text)) {
    return { value: null, error: "VALUE" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, error: "VALUE" };
  }
  return { value, error: null };
}

function parseId(text) {
  if (text.length < 1 || text.length > MAX_ID_LEN || !/^[A-Za-z0-9_]+$/.test(text)) {
    return { value: null, error: "VALUE" };
  }
  return { value: text, error: null };
}

function parseNotes(text) {
  const parts = text.split(",");
  if (parts.length > MAX_NOTES) {
    return { value: null, error: "VALUE" };
  }
  const notes = [];
  for (const part of parts) {
    const decoded = parseUint(part, 0, 127);
    if (decoded.error !== null) {
      return { value: null, error: decoded.error };
    }
    notes.push(decoded.value);
  }
  return { value: notes, error: null };
}

function checkArgs(args, allowed) {
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      return "SYNTAX";
    }
  }
  return null;
}

module.exports = { parseLine, parseUint, parseId, parseNotes, checkArgs };
