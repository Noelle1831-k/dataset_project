"use strict";

const ERR_UNKNOWN = "UNKNOWN_CMD";
const ERR_ARGS = "ARG_COUNT";
const ERR_ID = "BAD_ID";
const ERR_NUM = "BAD_NUM";
const ERR_RANGE = "BAD_RANGE";
const ERR_DUP = "DUP_ID";
const ERR_MISS = "NOT_FOUND";
const ERR_GRADE = "BAD_GRADE";
const ERR_K = "BAD_K";

const ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

function validId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 24) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    if (ID_CHARS.indexOf(text[i]) < 0) {
      return false;
    }
  }
  return true;
}

function parseInteger(token) {
  if (typeof token !== "string" || token.length === 0) {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const digits = token[0] === "+" || token[0] === "-" ? token.slice(1) : token;
  if (digits.length > 10) {
    return null;
  }
  const value = parseInt(token, 10);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function parseParams(tokens) {
  if (tokens.length !== 3) {
    return null;
  }
  const values = [];
  for (let i = 0; i < tokens.length; i += 1) {
    const value = parseInteger(tokens[i]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function inParamRange(enemy, skill, time) {
  return enemy >= 1 && enemy <= 100 && skill >= 1 && skill <= 100 && time >= 1 && time <= 1000;
}

function validGrade(token) {
  return token === "S" || token === "A" || token === "B" ||
    token === "C" || token === "D" || token === "ALL";
}

function positiveK(token) {
  const value = parseInteger(token);
  if (value === null || value <= 0) {
    return null;
  }
  return value;
}

module.exports = {
  ERR_UNKNOWN, ERR_ARGS, ERR_ID, ERR_NUM, ERR_RANGE, ERR_DUP,
  ERR_MISS, ERR_GRADE, ERR_K, validId, parseInteger, parseParams,
  inParamRange, validGrade, positiveK
};
