"use strict";

const PLANS = ["cardiac", "ortho", "neuro", "resp"];
const NUM_FIELDS = ["age", "adh", "phy", "fol", "score"];
const TEXT_FIELDS = ["name", "plan"];
const OPS = ["lt", "le", "eq", "ge", "gt"];
const KINDS = ["adh", "phy", "fol"];

function tokenize(line) {
  const parts = line.split(/\s+/);
  return parts.filter((tok) => tok.length > 0);
}

function isInt(text) {
  if (text === undefined || text === null || text === "") {
    return false;
  }
  let i = 0;
  if (text[0] === "-" || text[0] === "+") {
    i = 1;
    if (text.length === 1) {
      return false;
    }
  }
  while (i < text.length) {
    if (text[i] < "0" || text[i] > "9") {
      return false;
    }
    i += 1;
  }
  return true;
}

function toInt(text) {
  if (!isInt(text)) {
    return null;
  }
  let sign = 1;
  let i = 0;
  if (text[0] === "-") {
    sign = -1;
    i = 1;
  } else if (text[0] === "+") {
    i = 1;
  }
  let acc = 0;
  while (i < text.length) {
    acc = acc * 10 + (text.charCodeAt(i) - 48);
    i += 1;
  }
  return sign * acc;
}

function inRange(value, low, high) {
  if (value === null || value === undefined) {
    return false;
  }
  return value >= low && value <= high;
}

function member(list, token) {
  let i = 0;
  while (i < list.length) {
    if (list[i] === token) {
      return true;
    }
    i += 1;
  }
  return false;
}

function validPlan(token) {
  return member(PLANS, token);
}

function validKind(token) {
  return member(KINDS, token);
}

function validOp(token) {
  return member(OPS, token);
}

function validNumField(token) {
  return member(NUM_FIELDS, token);
}

function validTextField(token) {
  return member(TEXT_FIELDS, token);
}

function validId(token) {
  if (token === undefined || token === null || token === "") {
    return false;
  }
  if (token.indexOf("*") >= 0 || token.indexOf("?") >= 0) {
    return false;
  }
  return true;
}

function compare(left, op, right) {
  if (op === "lt") {
    return left < right;
  }
  if (op === "le") {
    return left <= right;
  }
  if (op === "eq") {
    return left === right;
  }
  if (op === "ge") {
    return left >= right;
  }
  return left > right;
}

module.exports = {
  PLANS, NUM_FIELDS, TEXT_FIELDS, OPS, KINDS,
  tokenize, isInt, toInt, inRange, member,
  validPlan, validKind, validOp, validNumField, validTextField, validId, compare,
};
