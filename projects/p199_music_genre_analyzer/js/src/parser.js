"use strict";

const GENRES = ["classical", "electronic", "jazz", "pop", "rock"];
const COMMANDS = ["ADD", "UPDATE", "DEL", "UNDO", "PREDICT", "RANK", "STATS"];

function tokenize(line) {
  return line.trim().split(/\s+/);
}

function parseInteger(text) {
  if (!text) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return sign * parseInt(body, 10);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function parseId(text) {
  const value = parseInteger(text);
  return inRange(value, 1, 999999) ? value : null;
}

function parseField(text, low, high) {
  const value = parseInteger(text);
  return inRange(value, low, high) ? value : null;
}

function parseTrackArgs(args) {
  if (args.length !== 6) {
    return null;
  }
  const trackId = parseId(args[0]);
  if (trackId === null) {
    return null;
  }
  const limits = [[40, 220], [0, 100], [0, 100], [0, 100], [1000, 1200000]];
  const fields = [trackId];
  for (let i = 0; i < limits.length; i += 1) {
    const value = parseField(args[i + 1], limits[i][0], limits[i][1]);
    if (value === null) {
      return null;
    }
    fields.push(value);
  }
  return fields;
}

function parseGenre(text) {
  return GENRES.includes(text) ? text : null;
}

function commandName(tokens) {
  if (tokens.length === 0) {
    return null;
  }
  const name = tokens[0].toUpperCase();
  return COMMANDS.includes(name) ? name : null;
}

module.exports = {
  GENRES,
  COMMANDS,
  tokenize,
  parseInteger,
  inRange,
  parseId,
  parseField,
  parseTrackArgs,
  parseGenre,
  commandName,
};
