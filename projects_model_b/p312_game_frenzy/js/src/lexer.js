"use strict";

// Protocol tokenizer and strict scalar decoders.
const MAX_ID_LEN = 16;
const ID_PATTERN = /^[A-Za-z][A-Za-z0-9_-]{0,15}$/;
const DIGIT_PATTERN = /^[0-9]+$/;

function tokenize(line) {
  const stripped = String(line).trim();
  return stripped ? stripped.split(/\s+/) : [];
}

function normalizeCommand(token) {
  if (!token || !/^[A-Za-z]+$/.test(token)) {
    return "";
  }
  return token.toUpperCase();
}

function validId(value) {
  return typeof value === "string" && value.length <= MAX_ID_LEN
    && ID_PATTERN.test(value);
}

function parseKv(tokens) {
  const args = {};
  for (const token of tokens) {
    const first = token.indexOf("=");
    if (first <= 0 || first !== token.lastIndexOf("=")
        || first === token.length - 1) {
      return { args: null, error: "BAD_SYNTAX" };
    }
    const key = token.slice(0, first).toLowerCase();
    const value = token.slice(first + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { args: null, error: "DUP_ARG" };
    }
    args[key] = value;
  }
  return { args, error: null };
}

function parseInteger(text, low, high) {
  if (typeof text !== "string" || text === "") {
    return { value: null, error: "BAD_ARG" };
  }
  let sign = 1;
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    sign = body[0] === "-" ? -1 : 1;
    body = body.slice(1);
  }
  if (!body || !DIGIT_PATTERN.test(body)) {
    return { value: null, error: "BAD_ARG" };
  }
  const magnitude = Number(body);
  if (!Number.isFinite(magnitude)) {
    return { value: null, error: "OUT_OF_RANGE" };
  }
  const value = sign * magnitude;
  if (value < low || value > high) {
    return { value: null, error: "OUT_OF_RANGE" };
  }
  return { value, error: null };
}

function checkKeys(args, required, allowed) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return "MISSING_ARG";
    }
  }
  for (const key of Object.keys(args)) {
    if (!allowed.includes(key)) {
      return "BAD_ARG";
    }
  }
  return null;
}

module.exports = { tokenize, normalizeCommand, validId, parseKv,
  parseInteger, checkKeys };
