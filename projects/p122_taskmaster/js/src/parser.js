"use strict";

const MAX_ID = 1000000;
const MAX_DEADLINE = 100000;
const MAX_DURATION = 600;
const MAX_NAME = 20;

function parseInteger(text, low, high) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  if (text[0] === "-") {
    return null;
  }
  let index = 0;
  if (text[0] === "+") {
    index = 1;
    if (index === text.length) {
      return null;
    }
  }
  let value = 0;
  while (index < text.length) {
    const code = text.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
    value = value * 10 + (code - 48);
    if (value > high) {
      return null;
    }
    index += 1;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isName(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > MAX_NAME) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isMode(text) {
  return text === "ALL" || text === "PENDING" || text === "SCHEDULED" ||
    text === "DONE" || text === "URGENT";
}

function statusToken(status) {
  if (status === 0) {
    return "PENDING";
  }
  if (status === 1) {
    return "SCHEDULED";
  }
  return "DONE";
}

module.exports = {
  MAX_ID,
  MAX_DEADLINE,
  MAX_DURATION,
  MAX_NAME,
  parseInteger,
  isName,
  tokenize,
  isMode,
  statusToken,
};
