"use strict";

const { GROUP_RE, isAlnumToken, isNameToken, parseGroup, splitLines, tokenize } = require("./parser");

const LONG_LINE_LIMIT = 60;
const MAX_TEXT_LEN = 4000;
const DEEP_NEST_LIMIT = 4;
const GROUP_LIMIT = 512;
const ID_CEILING = 1000000000;

const FORBIDDEN = {
  py: ["eval", "goto"],
  js: ["eval", "debugger"],
  cpp: ["goto", "using_namespace"],
  c: ["goto", "strcpy"],
};

const GRADES = [
  [90000, "A"],
  [75000, "B"],
  [60000, "C"],
  [40000, "D"],
];

function normalize(x) {
  return Math.abs(x) < 1e-9 ? 0.0 : x;
}

// Millis (hundredths of a score point) -> "x.yz"; halves round up like Python.
function fmt2(millis) {
  const val = Math.abs(millis);
  const negative = millis < 0;
  const cents = Math.floor(val / 10);
  const spare = val - cents * 10;
  const rounded = spare > 5 || (spare === 5 && cents % 2 === 1) ? cents + 1 : cents;
  const whole = Math.floor(rounded / 100);
  const rest = rounded - whole * 100;
  const frac = rest < 10 ? `0${rest}` : `${rest}`;
  const sign = negative && rounded > 0 ? "-" : "";
  return `${sign}${whole}.${frac}`;
}

function gradeFor(score) {
  for (const [limit, letter] of GRADES) {
    if (score >= limit) {
      return letter;
    }
  }
  return "F";
}

function makeViolation(rule, line, detail, sev) {
  return { rule, line, detail, sev };
}

function compareViolation(a, b) {
  if (a.line !== b.line) {
    return a.line - b.line;
  }
  if (a.rule !== b.rule) {
    return a.rule < b.rule ? -1 : 1;
  }
  if (a.detail === b.detail) {
    return 0;
  }
  return a.detail < b.detail ? -1 : 1;
}

function ruleLongLine(lines) {
  const out = [];
  for (let idx = 0; idx < lines.length; idx += 1) {
    if (lines[idx].length > LONG_LINE_LIMIT) {
      out.push(makeViolation("R1", idx + 1, `len=${lines[idx].length}`, 2));
    }
  }
  return out;
}

function ruleForbidden(tokens, lang) {
  const marks = FORBIDDEN[lang];
  if (marks === undefined) {
    return [];
  }
  const out = [];
  for (const item of tokens) {
    if (marks.includes(item.tok)) {
      out.push(makeViolation("R2", item.line, `token=${item.tok}`, 3));
    }
  }
  return out;
}

function ruleDuplicate(tokens) {
  const counts = {};
  for (const item of tokens) {
    if (parseGroup(item.tok) !== null) {
      continue;
    }
    if (!isAlnumToken(item.tok)) {
      continue;
    }
    counts[item.tok] = (counts[item.tok] || 0) + 1;
  }
  const keys = Object.keys(counts).sort();
  const out = [];
  for (const key of keys) {
    if (counts[key] >= 3) {
      out.push(makeViolation("R3", 0, `token=${key} n=${counts[key]}`, 1));
    }
  }
  return out;
}

function ruleDeepNest(tokens) {
  const out = [];
  for (const item of tokens) {
    let depth = 0;
    for (const ch of item.tok) {
      if (ch === "{") {
        depth += 1;
      }
    }
    if (depth >= DEEP_NEST_LIMIT) {
      out.push(makeViolation("R4", item.line, `depth=${depth}`, 2));
    }
  }
  return out;
}

function ruleGroupMissing(tokens) {
  const groups = {};
  for (const item of tokens) {
    const range = parseGroup(item.tok);
    if (range === null) {
      continue;
    }
    const key = `${range.lo}-${range.hi}`;
    if (groups[key] === undefined) {
      groups[key] = new Set();
    }
    groups[key].add(item.tok);
  }
  const keys = Object.keys(groups).sort((a, b) => {
    const pa = a.split("-").map((x) => parseInt(x, 10));
    const pb = b.split("-").map((x) => parseInt(x, 10));
    if (pa[0] !== pb[0]) {
      return pa[0] - pb[0];
    }
    return pa[1] - pb[1];
  });
  const out = [];
  for (const key of keys) {
    const present = new Set();
    for (const tok of groups[key]) {
      const m = GROUP_RE.exec(tok);
      present.add(parseInt(m[1], 10));
      present.add(parseInt(m[2], 10));
    }
    const parts = key.split("-").map((x) => parseInt(x, 10));
    const lo = parts[0];
    const hi = parts[1];
    const span = hi - lo + 1;
    let missing = 0;
    let first = -1;
    if (span <= GROUP_LIMIT) {
      for (let i = lo; i <= hi; i += 1) {
        if (!present.has(i)) {
          missing += 1;
          if (first < 0) {
            first = i;
          }
        }
      }
    }
    if (missing > 0) {
      out.push(makeViolation("R5", 0, `grp=${key} missing=${first} cnt=${missing}`, 2 * missing));
    }
  }
  return out;
}

function ruleNaming(tokens) {
  const out = [];
  for (const item of tokens) {
    if (!isNameToken(item.tok)) {
      continue;
    }
    out.push(makeViolation("R6", item.line, `token=${item.tok}`, 1));
  }
  return out;
}

function runRules(text, lang) {
  const lines = splitLines(text);
  const tokens = tokenize(text);
  const viols = [];
  viols.push(...ruleLongLine(lines));
  viols.push(...ruleForbidden(tokens, lang));
  viols.push(...ruleDuplicate(tokens));
  viols.push(...ruleDeepNest(tokens));
  viols.push(...ruleGroupMissing(tokens));
  viols.push(...ruleNaming(tokens));
  let total = 0;
  for (const v of viols) {
    total += v.sev;
  }
  viols.sort(compareViolation);
  const millis = normalize(Math.max(0.0, 100000.0 - total * 5000.0));
  return { violations: viols, lines: lines.length, total, millis, grade: gradeFor(millis) };
}

module.exports = {
  LONG_LINE_LIMIT,
  MAX_TEXT_LEN,
  normalize,
  fmt2,
  gradeFor,
  runRules,
};
