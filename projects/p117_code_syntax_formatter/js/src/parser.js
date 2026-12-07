"use strict";

const LANGS = ["py", "js", "c", "cpp"];
const BRACES = ["knr", "allman"];
const MAX_ID = 16;

function isSpace(ch) {
  return ch === " " || ch === "\t";
}

function splitHead(line) {
  const s = line.replace(/\r$/, "");
  let i = 0;
  while (i < s.length && isSpace(s[i])) {
    i += 1;
  }
  let j = i;
  while (j < s.length && !isSpace(s[j])) {
    j += 1;
  }
  let k = j;
  while (k < s.length && isSpace(s[k])) {
    k += 1;
  }
  return [s.slice(i, j), s.slice(k)];
}

function splitArgs(line) {
  const s = line.replace(/\r$/, "");
  let i = 0;
  while (i < s.length && isSpace(s[i])) {
    i += 1;
  }
  let j = i;
  while (j < s.length && !isSpace(s[j])) {
    j += 1;
  }
  let k = j;
  while (k < s.length && isSpace(s[k])) {
    k += 1;
  }
  let m = k;
  while (m < s.length && !isSpace(s[m])) {
    m += 1;
  }
  let t = m;
  if (t < s.length && isSpace(s[t])) {
    t += 1;
  }
  return [s.slice(i, j), s.slice(k, m), s.slice(t)];
}

function takeToken(rest) {
  let i = 0;
  while (i < rest.length && isSpace(rest[i])) {
    i += 1;
  }
  let j = i;
  while (j < rest.length && !isSpace(rest[j])) {
    j += 1;
  }
  let tail = rest.slice(j);
  while (tail.length > 0 && isSpace(tail[0])) {
    tail = tail.slice(1);
  }
  return [rest.slice(i, j), tail];
}

function parseIntStrict(tok) {
  if (tok.length === 0 || tok.length > 9) {
    return [false, 0];
  }
  let i = 0;
  let neg = false;
  if (tok[0] === "+" || tok[0] === "-") {
    neg = tok[0] === "-";
    i = 1;
  }
  if (i >= tok.length) {
    return [false, 0];
  }
  let val = 0;
  for (; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return [false, 0];
    }
    val = val * 10 + (ch.charCodeAt(0) - 48);
  }
  return [true, neg ? -val : val];
}

function validId(s) {
  if (s.length === 0 || s.length > MAX_ID) {
    return false;
  }
  for (const ch of s) {
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    if (!ok && !(ch >= "0" && ch <= "9") && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function collapseWs(s) {
  const out = [];
  let inStr = false;
  let prevSpace = false;
  for (const ch of s) {
    if (ch === '"') {
      inStr = !inStr;
      out.push(ch);
      prevSpace = false;
    } else if (isSpace(ch) && !inStr) {
      if (!prevSpace && out.length > 0) {
        out.push(" ");
      }
      prevSpace = true;
    } else {
      out.push(ch);
      prevSpace = false;
    }
  }
  let text = out.join("");
  while (text.length > 0 && text[0] === " ") {
    text = text.slice(1);
  }
  while (text.length > 0 && text[text.length - 1] === " ") {
    text = text.slice(0, -1);
  }
  return text;
}

function countBraces(s) {
  let opens = 0;
  let closes = 0;
  let inStr = false;
  let escape = false;
  for (const ch of s) {
    if (escape) {
      escape = false;
      continue;
    }
    if (ch === "\\" && inStr) {
      escape = true;
    } else if (ch === '"') {
      inStr = !inStr;
    } else if (!inStr) {
      if (ch === "{") {
        opens += 1;
      } else if (ch === "}") {
        closes += 1;
      }
    }
  }
  return [opens, closes];
}

function validLang(s) {
  return LANGS.includes(s);
}

function validBrace(s) {
  return BRACES.includes(s);
}

module.exports = {
  LANGS,
  BRACES,
  MAX_ID,
  splitHead,
  splitArgs,
  takeToken,
  parseIntStrict,
  validId,
  collapseWs,
  countBraces,
  validLang,
  validBrace,
};
