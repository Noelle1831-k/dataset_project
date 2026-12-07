"use strict";

const RIFLES = ["M24", "AWM", "SR25"];
const APPROACHES = ["STEALTH", "ASSAULT"];

function tokenize(line) {
  const cleaned = line.trim();
  if (cleaned === "") {
    return [];
  }
  const parts = [];
  let buf = "";
  for (let i = 0; i < cleaned.length; i += 1) {
    const ch = cleaned.charAt(i);
    if (ch === " " || ch === "\t") {
      if (buf !== "") {
        parts.push(buf);
        buf = "";
      }
    } else {
      buf += ch;
    }
  }
  if (buf !== "") {
    parts.push(buf);
  }
  return parts;
}

function parseSigned(text) {
  if (text === undefined || text === null || text === "") {
    return { ok: false, value: 0 };
  }
  let sign = 1;
  let i = 0;
  if (text.charAt(0) === "+" || text.charAt(0) === "-") {
    if (text.charAt(0) === "-") {
      sign = -1;
    }
    i = 1;
    if (text.length === 1) {
      return { ok: false, value: 0 };
    }
  }
  let total = 0;
  while (i < text.length) {
    const c = text.charCodeAt(i);
    if (c < 48 || c > 57) {
      return { ok: false, value: 0 };
    }
    total = total * 10 + (c - 48);
    if (total > 100000000) {
      return { ok: false, value: 0 };
    }
    i += 1;
  }
  return { ok: true, value: sign * total };
}

function parseRange(text, low, high) {
  const parsed = parseSigned(text);
  if (!parsed.ok) {
    return { ok: false, value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: parsed.value };
}

function isIdent(text) {
  if (text === undefined || text === null || text === "" || text.length > 12) {
    return false;
  }
  const head = text.charAt(0);
  const headOk = (head >= "a" && head <= "z") || (head >= "A" && head <= "Z") || head === "_";
  if (!headOk) {
    return false;
  }
  for (let i = 1; i < text.length; i += 1) {
    const ch = text.charAt(i);
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") ||
      (ch >= "0" && ch <= "9") || ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function isMission(text) {
  if (text === undefined || text === null || text === "" || text.length > 16) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text.charAt(i);
    const ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z") ||
      (ch >= "0" && ch <= "9") || ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}

function inSet(text, allowed) {
  for (let i = 0; i < allowed.length; i += 1) {
    if (allowed[i] === text) {
      return true;
    }
  }
  return false;
}

module.exports = {
  RIFLES,
  APPROACHES,
  tokenize,
  parseSigned,
  parseRange,
  isIdent,
  isMission,
  inSet,
};
