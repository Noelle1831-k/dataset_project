"use strict";

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    throw new Error("empty integer");
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
  }
  if (start === text.length) {
    throw new Error("sign only");
  }
  for (let index = start; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      throw new Error("non-digit");
    }
  }
  return Number.parseInt(text, 10);
}

function splitLine(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return null;
  }
  const parts = trimmed.split(/\s+/);
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

function requireCount(args, expected) {
  return args.length === expected;
}

function integerArgs(args) {
  const values = [];
  for (const token of args) {
    try {
      values.push(parseInteger(token));
    } catch (error) {
      return null;
    }
  }
  return values;
}

function within(value, low, high) {
  return value >= low && value <= high;
}

module.exports = { parseInteger, splitLine, requireCount, integerArgs, within };
