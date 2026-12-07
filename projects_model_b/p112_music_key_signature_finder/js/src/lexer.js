"use strict";

const MAX_ID = 32;
const MAX_NOTES = 64;
const LETTER_PC = { C: 0, D: 2, E: 4, F: 5, G: 7, A: 9, B: 11 };

function createCliError(code, detail) {
  const error = new Error(code);
  error.cliCode = code;
  error.cliDetail = detail || "";
  error.line = function () {
    return "ERR " + code + (this.cliDetail ? " " + this.cliDetail : "");
  };
  return error;
}

function tokenizeLine(raw) {
  const text = raw.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  const command = parts[0];
  const fields = {};
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const at = part.indexOf("=");
    if (at <= 0 || part.indexOf("=", at + 1) !== -1) throw createCliError("SYNTAX");
    const name = part.slice(0, at);
    const value = part.slice(at + 1);
    if (!/^[a-z_][a-z0-9_]*$/.test(name) || !value || Object.prototype.hasOwnProperty.call(fields, name)) {
      throw createCliError("SYNTAX");
    }
    fields[name] = value;
  }
  return { command, fields };
}

function requireFields(fields, required, optional) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) throw createCliError("ARG");
  }
  for (const key of required) {
    if (!(key in fields)) throw createCliError("ARG");
  }
}

function decodeInteger(text, low, high) {
  if (!/^[0-9]+$/.test(text || "")) throw createCliError("ARG");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) throw createCliError("ARG");
  return value;
}

function decodeId(text) {
  if (!/^[A-Za-z0-9_-]{1,32}$/.test(text || "")) throw createCliError("ARG");
  return text;
}

function decodeMode(text) {
  const mode = (text || "").toLowerCase();
  if (mode !== "major" && mode !== "minor") throw createCliError("ARG");
  return mode;
}

function pitchParts(text, allowOctave) {
  if (!text || !Object.prototype.hasOwnProperty.call(LETTER_PC, text[0])) throw createCliError("ARG");
  let pos = 1;
  let accidental = "";
  if (pos < text.length && (text[pos] === "#" || text[pos] === "b")) {
    accidental = text[pos];
    pos += 1;
  }
  if (allowOctave && pos < text.length) {
    if (pos !== text.length - 1 || text[pos] < "0" || text[pos] > "8") throw createCliError("ARG");
    pos += 1;
  }
  if (pos !== text.length) throw createCliError("ARG");
  const delta = accidental === "#" ? 1 : accidental === "b" ? -1 : 0;
  return (LETTER_PC[text[0]] + delta + 12) % 12;
}

function decodeNote(text) {
  return pitchParts(text, true);
}

function decodeTonic(text) {
  return pitchParts(text, false);
}

function decodeNotes(text) {
  const pieces = (text || "").split(",");
  if (!pieces.length || pieces.length > MAX_NOTES || pieces.some((piece) => piece.length === 0)) {
    throw createCliError("ARG");
  }
  return pieces.map((piece) => decodeNote(piece));
}

module.exports = {
  MAX_ID, MAX_NOTES, createCliError, tokenizeLine, requireFields,
  decodeInteger, decodeId, decodeMode, decodeNote, decodeTonic, decodeNotes,
};
