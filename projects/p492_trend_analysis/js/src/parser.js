const CATEGORIES = [
  "politics",
  "sports",
  "entertainment",
  "technology",
  "business",
  "health",
  "science",
  "world",
];
const ID_MAX = 16;
const TOPIC_MAX = 24;
const SCORE_MAX = 100000;
const SENT_ABS_MAX = 100;
const VIEWS_MAX = 100000000;
const VIEW_DELTA_MAX = 1000000;
const TOP_K_MAX = 100;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/[ \t\v\f\r]+/);
}

function isDigitChar(ch) {
  return ch >= "0" && ch <= "9";
}

function classifyInt(tok, lo, hi) {
  if (tok === undefined || tok === null || tok === "") {
    return { code: "bad", value: 0 };
  }
  let body = tok;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  } else if (body[0] === "+") {
    return { code: "bad", value: 0 };
  }
  if (body.length === 0 || body.length > 12) {
    return { code: "bad", value: 0 };
  }
  for (let idx = 0; idx < body.length; idx += 1) {
    if (!isDigitChar(body[idx])) {
      return { code: "bad", value: 0 };
    }
  }
  const value = sign * Number(body);
  if (value < lo || value > hi) {
    return { code: "range", value: 0 };
  }
  return { code: "ok", value: value };
}

function validId(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > ID_MAX) {
    return false;
  }
  for (let idx = 0; idx < tok.length; idx += 1) {
    const ch = tok[idx];
    const low = ch >= "a" && ch <= "z";
    const up = ch >= "A" && ch <= "Z";
    const dig = isDigitChar(ch);
    if (low || up || dig) {
      continue;
    }
    if (ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validTopic(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > TOPIC_MAX) {
    return false;
  }
  for (let idx = 0; idx < tok.length; idx += 1) {
    const code = tok.charCodeAt(idx);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function validCategory(tok) {
  return tok !== undefined && CATEGORIES.indexOf(tok) >= 0;
}

function truncDiv(num, den) {
  if (den === 0) {
    return 0;
  }
  if (num < 0) {
    return -Math.floor(-num / den);
  }
  return Math.floor(num / den);
}

module.exports = {
  CATEGORIES,
  ID_MAX,
  TOPIC_MAX,
  SCORE_MAX,
  SENT_ABS_MAX,
  VIEWS_MAX,
  VIEW_DELTA_MAX,
  TOP_K_MAX,
  tokenize,
  classifyInt,
  validId,
  validTopic,
  validCategory,
  truncDiv,
};
