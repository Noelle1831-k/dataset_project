"use strict";

const MAX_TOKEN = 64;
const MAX_ID = 100000;
const MAX_SCORE = 1000;

function splitLine(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (!text || !/^[+-]?[0-9]+$/.test(text)) {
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
  if (value === null || value <= 0 || value > MAX_ID) {
    return null;
  }
  return value;
}

function parseScore(text) {
  if (text === "_") {
    return -1;
  }
  const value = parseInteger(text);
  if (value === null || value < 0 || value > MAX_SCORE) {
    return null;
  }
  return value;
}

function validateText(text) {
  if (!text || text.length > MAX_TOKEN) {
    return null;
  }
  return text;
}

function validField(text) {
  return text === "name" || text === "score" || text === "city";
}

function parseCommand(tokens) {
  if (!tokens.length) {
    return null;
  }
  const command = tokens[0].toUpperCase();
  const count = tokens.length;
  if (command === "CREATE" && count === 5) {
    return { command, args: tokens.slice(1) };
  }
  if (command === "UPDATE" && count === 4) {
    return { command, args: tokens.slice(1) };
  }
  if (command === "DELETE" && count === 2) {
    return { command, args: tokens.slice(1) };
  }
  if (command === "UNDO" && count === 1) {
    return { command, args: [] };
  }
  if (command === "QUERY" && count === 4) {
    return { command, args: tokens.slice(1) };
  }
  if (command === "RANK" && count === 2) {
    return { command, args: tokens.slice(1) };
  }
  if (command === "PROFILE" && count === 1) {
    return { command, args: [] };
  }
  if (command === "QUIT" && count === 1) {
    return { command, args: [] };
  }
  return null;
}

module.exports = {
  MAX_ID, MAX_SCORE, MAX_TOKEN, splitLine, parseInteger, parseId,
  parseScore, validateText, validField, parseCommand
};
