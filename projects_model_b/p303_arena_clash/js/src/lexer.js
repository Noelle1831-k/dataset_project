"use strict";

const PY_SPACE = /[\u0009-\u000d\u001c-\u001f\u0020\u0085\u00a0\u1680\u2000-\u200a\u2028\u2029\u202f\u205f\u3000]/;
const DECIMAL_ZEROES = [
  0x30, 0x660, 0x6f0, 0x7c0, 0x966, 0x9e6, 0xa66, 0xae6, 0xb66, 0xbe6,
  0xc66, 0xce6, 0xd66, 0xde6, 0xe50, 0xed0, 0xf20, 0x1040, 0x1090, 0x17e0,
  0x1810, 0x1946, 0x19d0, 0x1a80, 0x1a90, 0x1b50, 0x1bb0, 0x1c40, 0x1c50,
  0xa620, 0xa8d0, 0xa900, 0xa9d0, 0xa9f0, 0xaa50, 0xabf0, 0xff10, 0x104a0,
  0x10d30, 0x11066, 0x110f0, 0x11136, 0x111d0, 0x112f0, 0x11450, 0x114d0,
  0x11650, 0x116c0, 0x11730, 0x118e0, 0x11950, 0x11c50, 0x11d50, 0x11da0,
  0x16a60, 0x16ac0, 0x16b50, 0x1d7ce, 0x1e140, 0x1e2f0, 0x1e950, 0x1fbf0,
];

function isPythonSpace(ch) {
  return PY_SPACE.test(ch);
}

function stripPythonSpace(text) {
  let first = 0;
  let last = text.length;
  while (first < last && isPythonSpace(text[first])) {
    first += 1;
  }
  while (last > first && isPythonSpace(text[last - 1])) {
    last -= 1;
  }
  return text.slice(first, last);
}

function splitWords(text) {
  const words = [];
  let current = "";
  for (const ch of text) {
    if (isPythonSpace(ch)) {
      if (current) {
        words.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current) {
    words.push(current);
  }
  return words;
}

function decimalDigitValue(ch) {
  const cp = ch.codePointAt(0);
  if (cp >= 0x1d7ce && cp <= 0x1d7ff) {
    return (cp - 0x1d7ce) % 10;
  }
  for (const zero of DECIMAL_ZEROES) {
    if (cp >= zero && cp < zero + 10) {
      return cp - zero;
    }
  }
  return -1;
}

function tokenize(line) {
  const parts = splitWords(stripPythonSpace(line));
  if (parts.length === 0) {
    return { cmd: "", args: Object.create(null), error: null };
  }
  const cmd = parts[0].toUpperCase();
  if (cmd.length === 0) {
    return { cmd, args: Object.create(null), error: "SYNTAX" };
  }
  for (const ch of cmd) {
    if (ch < "A" || ch > "Z") {
      return { cmd, args: Object.create(null), error: "SYNTAX" };
    }
  }
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    if (token.split("=").length !== 2) {
      return { cmd, args: Object.create(null), error: "SYNTAX" };
    }
    const pair = token.split("=");
    const key = pair[0];
    const value = pair[1];
    if (!key || !value) {
      return { cmd, args: Object.create(null), error: "SYNTAX" };
    }
    const lowered = key.toLowerCase();
    if (lowered in args) {
      return { cmd, args: Object.create(null), error: "DUPLICATE_KEY" };
    }
    args[lowered] = value;
  }
  return { cmd, args, error: null };
}

function checkKeys(args, required, optional) {
  const allowed = new Set(required.concat(optional || []));
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      return "UNKNOWN_KEY";
    }
  }
  for (const key of required) {
    if (!(key in args)) {
      return "ARGS";
    }
  }
  return null;
}

function parseChoice(raw, choices) {
  const value = raw.toLowerCase();
  if (!choices.includes(value)) {
    return [null, "BAD_CHOICE"];
  }
  return [value, null];
}

function validSlug(raw, maximum) {
  const cap = maximum === undefined ? 16 : maximum;
  const chars = Array.from(raw);
  if (chars.length === 0 || chars.length > cap) {
    return false;
  }
  for (const ch of chars) {
    if (!((ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_")) {
      return false;
    }
  }
  return true;
}

function parseBoundedInt(raw, low, high) {
  const text = Array.from(stripPythonSpace(raw));
  let sign = 1;
  let index = 0;
  if (text[index] === "+" || text[index] === "-") {
    sign = text[index] === "-" ? -1 : 1;
    index += 1;
  }
  if (index >= text.length) {
    return [null, "BAD_INT"];
  }
  let magnitude = 0n;
  let previousWasDigit = false;
  let tooLarge = false;
  while (index < text.length) {
    const ch = text[index];
    if (ch === "_") {
      if (!previousWasDigit || index + 1 >= text.length) {
        return [null, "BAD_INT"];
      }
      previousWasDigit = false;
      index += 1;
      continue;
    }
    const digit = decimalDigitValue(ch);
    if (digit < 0) {
      return [null, "BAD_INT"];
    }
    if (!tooLarge) {
      magnitude = magnitude * 10n + BigInt(digit);
      if (magnitude > 1000000n) {
        tooLarge = true;
      }
    }
    previousWasDigit = true;
    index += 1;
  }
  if (!previousWasDigit) {
    return [null, "BAD_INT"];
  }
  if (tooLarge) {
    return [null, "RANGE"];
  }
  const value = sign < 0 ? -magnitude : magnitude;
  if (value < BigInt(low) || value > BigInt(high)) {
    return [null, "RANGE"];
  }
  return [Number(value), null];
}

module.exports = {
  checkKeys,
  parseBoundedInt,
  parseChoice,
  splitWords,
  stripPythonSpace,
  tokenize,
  validSlug,
};
