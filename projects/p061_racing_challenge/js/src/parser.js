"use strict";

// Tokenizer and strict validators shared by every command.

const TRACKS = ["city", "desert", "alpine", "coast"];
const VEHICLES = ["bolt", "comet", "titan", "viper"];

function tokenize(line) {
  const tokens = [];
  for (const raw of line.trim().split(/\s+/)) {
    if (raw.length > 0) {
      tokens.push(raw);
    }
  }
  return tokens;
}

function parseInt10(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return null;
  }
  let body = text;
  let sign = 1;
  if (body[0] === "+" || body[0] === "-") {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  let value = 0;
  for (const ch of body) {
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  value = sign * value;
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseId(text, limit) {
  if (text === undefined || text === null || text.length === 0 || text.length > limit) {
    return null;
  }
  for (const ch of text) {
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    const digit = ch >= "0" && ch <= "9";
    if (!(letter || digit || ch === "_")) {
      return null;
    }
  }
  return text;
}

function parseTrack(text) {
  for (const name of TRACKS) {
    if (name === text) {
      return name;
    }
  }
  return null;
}

function parseVehicle(text) {
  for (const name of VEHICLES) {
    if (name === text) {
      return name;
    }
  }
  return null;
}

module.exports = { TRACKS, VEHICLES, tokenize, parseInt10, parseId, parseTrack, parseVehicle };
