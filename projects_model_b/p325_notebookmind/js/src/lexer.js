"use strict";

const ID_MAX = 16;
const LABEL_MAX = 24;
const WEIGHT_MIN = 0;
const WEIGHT_MAX = 1000;
const ORDER_MIN = 0;
const ORDER_MAX = 999;
const LIMIT_MIN = 1;
const LIMIT_MAX = 64;
const BOARD_K_MAX = 32;
const SNAPSHOT_DEPTH = 96;
const NB_CAP = 32;
const PAGE_CAP = 128;
const IDEA_CAP = 512;
const TOOLS = ["mind", "flow", "diagram"];
const COLORS = ["red", "orange", "amber", "green", "teal", "blue", "indigo", "violet", "gray"];
const ID_PATTERN = /^[A-Za-z0-9_-]+$/;

function tokenize(line) {
  const words = line.trim().split(/\s+/);
  if (words.length === 0 || words[0] === "") {
    return { verb: "", fields: [] };
  }
  const fields = [];
  for (let index = 1; index < words.length; index += 1) {
    const word = words[index];
    const cut = word.indexOf("=");
    if (cut <= 0 || cut === word.length - 1) {
      return { verb: "", fields: [] };
    }
    const key = word.slice(0, cut);
    const value = word.slice(cut + 1);
    if (!/^[\x00-\x7f]+$/.test(key)) {
      return { verb: "", fields: [] };
    }
    fields.push([key.toLowerCase(), value]);
  }
  return { verb: words[0].toUpperCase(), fields };
}

function gather(fields, allowed) {
  const data = {};
  for (const pair of fields) {
    const key = pair[0];
    if (Object.prototype.hasOwnProperty.call(data, key) || !allowed.has(key)) {
      return null;
    }
    data[key] = pair[1];
  }
  return data;
}

function decodeFields(fields, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  const data = gather(fields, allowed);
  if (data === null) {
    return { data: null, error: "ERR SYNTAX" };
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(data, key)) {
      return { data: null, error: "ERR ARG" };
    }
  }
  return { data, error: null };
}

function parseInteger(text) {
  if (typeof text !== "string" || text.length === 0) {
    return null;
  }
  const negative = text[0] === "-";
  const body = negative ? text.slice(1) : text;
  if (body.length === 0 || body.length > 9) {
    return null;
  }
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(body);
  return negative ? -value : value;
}

function validId(text) {
  return typeof text === "string" && text.length > 0 &&
    text.length <= ID_MAX && ID_PATTERN.test(text);
}

function validLabel(text) {
  return typeof text === "string" && text.length > 0 &&
    text.length <= LABEL_MAX && ID_PATTERN.test(text);
}

function inRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

function errLine(code, detail) {
  return detail === undefined ? "ERR " + code : "ERR " + code + " " + detail;
}

module.exports = {
  ID_MAX, LABEL_MAX, WEIGHT_MIN, WEIGHT_MAX, ORDER_MIN, ORDER_MAX,
  LIMIT_MIN, LIMIT_MAX, BOARD_K_MAX, SNAPSHOT_DEPTH, NB_CAP, PAGE_CAP,
  IDEA_CAP, TOOLS, COLORS, tokenize, gather, decodeFields, parseInteger,
  validId, validLabel, inRange, errLine,
};
