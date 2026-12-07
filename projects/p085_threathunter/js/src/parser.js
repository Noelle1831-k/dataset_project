"use strict";

const CATEGORIES = ["malware", "phishing", "exfil", "lateral", "recon", "c2"];

const CAT_WEIGHTS = {
  malware: 50,
  phishing: 15,
  exfil: 40,
  lateral: 25,
  recon: 10,
  c2: 35,
};

const SCORE_MIN = 0;
const SCORE_MAX = 1000;
const TS_MAX = 1000000000;
const ID_MAX = 1000000000;
const K_MAX = 100000;
const WINDOW_MAX = 1000000;
const MINCOUNT_MAX = 1000;
const HISTORY_CAP = 64;
const HOST_MAX = 32;
const DIGIT_CAP = 12;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isDigitRun(text) {
  if (text.length === 0) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return false;
    }
  }
  return true;
}

function parseInteger(text, low, high) {
  let body = text;
  let sign = 1;
  if (body.length > 0 && (body[0] === "-" || body[0] === "+")) {
    if (body[0] === "-") {
      sign = -1;
    }
    body = body.slice(1);
  }
  if (!isDigitRun(body)) {
    return null;
  }
  if (body.length > DIGIT_CAP) {
    return null;
  }
  const value = sign * Number(body);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isAlphaCode(code) {
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function validHost(text) {
  if (text.length === 0 || text.length > HOST_MAX) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (isAlphaCode(code) || (code >= 48 && code <= 57)) {
      continue;
    }
    if (code === 45 || code === 95 || code === 46) {
      continue;
    }
    return false;
  }
  return true;
}

function validCategory(text) {
  for (let i = 0; i < CATEGORIES.length; i += 1) {
    if (CATEGORIES[i] === text) {
      return true;
    }
  }
  return false;
}

function categoryWeight(cat) {
  let weight = 0;
  const keys = Object.keys(CAT_WEIGHTS);
  for (let i = 0; i < keys.length; i += 1) {
    if (keys[i] === cat) {
      weight = CAT_WEIGHTS[keys[i]];
      break;
    }
  }
  return weight;
}

module.exports = {
  CATEGORIES,
  CAT_WEIGHTS,
  SCORE_MIN,
  SCORE_MAX,
  TS_MAX,
  ID_MAX,
  K_MAX,
  WINDOW_MAX,
  MINCOUNT_MAX,
  HISTORY_CAP,
  HOST_MAX,
  tokenize,
  isDigitRun,
  parseInteger,
  validHost,
  validCategory,
  categoryWeight,
};
