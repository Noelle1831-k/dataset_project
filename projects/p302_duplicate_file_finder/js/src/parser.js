"use strict";

const MAX_SIZE = 1000000000;
const MAX_ID = 1000000000;

function parseInteger(text) {
  if (!text || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseId(text) {
  const value = parseInteger(text);
  if (value === null || value < 1 || value > MAX_ID) {
    return null;
  }
  return value;
}

function parseSize(text) {
  const value = parseInteger(text);
  if (value === null || value < 0 || value > MAX_SIZE) {
    return null;
  }
  return value;
}

function parseRecord(args) {
  if (args.length !== 5) {
    return null;
  }
  const id = parseId(args[0]);
  const size = parseSize(args[2]);
  if (id === null || size === null) {
    return null;
  }
  if (!args[1] || !args[3] || !args[4]) {
    return null;
  }
  return { id: id, name: args[1], size: size, hash: args[3], dir: args[4] };
}

function validKind(text) {
  return text === "content" || text === "name" || text === "size";
}

function tokens(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

module.exports = { MAX_SIZE, MAX_ID, parseInteger, parseId, parseSize, parseRecord, validKind, tokens };
