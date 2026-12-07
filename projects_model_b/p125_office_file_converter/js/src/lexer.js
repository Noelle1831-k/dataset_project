"use strict";

function tokenize(line) {
  const trimmed = line.trim();
  return trimmed ? trimmed.split(/\s+/) : [];
}

function decodeInt(token, low, high) {
  if (token === undefined || !/^\d+$/.test(token)) return null;
  if (token.length > 1 && token[0] === "0") return null;
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function decodeId(token) {
  if (token === undefined || token.length < 1 || token.length > 24) return null;
  return /^[A-Za-z0-9_-]+$/.test(token) ? token : null;
}

function decodeWord(token, allowed) {
  if (token === undefined) return null;
  const value = token.toLowerCase();
  const list = Array.isArray(allowed) ? allowed : Object.keys(allowed);
  return list.includes(value) ? value : null;
}

function parseCommand(line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return { command: null, args: [] };
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function splitAssignment(token) {
  const position = token.indexOf("=");
  if (position < 1 || position !== token.lastIndexOf("=") || position === token.length - 1) {
    return null;
  }
  return { key: token.slice(0, position).toLowerCase(), value: token.slice(position + 1) };
}

module.exports = { tokenize, decodeInt, decodeId, decodeWord, parseCommand, splitAssignment };
