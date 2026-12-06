"use strict";

const parser = require("./parser");

function scorePassword(password) {
  const size = password.length;
  if (size === 0) {
    return 0;
  }
  const flags = [false, false, false, false];
  const seen = new Set();
  let classes = 0;
  let repeats = 0;
  let previous = "";
  for (let index = 0; index < size; index += 1) {
    const ch = password[index];
    const cid = parser.charClass(ch);
    if (!flags[cid]) {
      flags[cid] = true;
      classes += 1;
    }
    if (!seen.has(ch)) {
      seen.add(ch);
    }
    if (index > 0 && ch === previous) {
      repeats += 1;
    }
    previous = ch;
  }
  const unique = seen.size;
  const base = Math.min(size, 20) * 3;
  const bonus = classes * 6;
  const variety = Math.min(unique, 8);
  const penalty = Math.min(repeats, 8);
  let score = base + bonus + variety - penalty;
  if (score < 0) {
    score = 0;
  }
  if (score > 100) {
    score = 100;
  }
  return score;
}

function gradeOf(score) {
  if (score >= 85) {
    return "A";
  }
  if (score >= 70) {
    return "B";
  }
  if (score >= 50) {
    return "C";
  }
  if (score >= 30) {
    return "D";
  }
  return "F";
}

function statsLine(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const name = tokens[1];
  if (!parser.validVaultName(name)) {
    return ["ERR NAME"];
  }
  const vault = store.findVault(name);
  if (vault === undefined) {
    return ["ERR NOVAULT"];
  }
  const entries = store.vaultEntries(name);
  const count = entries.length;
  const grades = { A: 0, B: 0, C: 0, D: 0, F: 0 };
  const scores = [];
  for (const entry of entries) {
    scores.push(entry.score);
    if (Object.prototype.hasOwnProperty.call(grades, entry.grade)) {
      grades[entry.grade] += 1;
    }
  }
  scores.sort((left, right) => left - right);
  let avg = 0;
  let median = 0;
  let minimum = 0;
  let maximum = 0;
  let weak = 0;
  if (count > 0) {
    let total = 0;
    for (const value of scores) {
      total += value;
    }
    avg = Math.floor(total / count);
    median = scores[Math.floor((count - 1) / 2)];
    minimum = scores[0];
    maximum = scores[scores.length - 1];
    for (const value of scores) {
      if (value < 50) {
        weak += 1;
      }
    }
  }
  const parts = [count, avg, median, minimum, maximum, weak];
  for (const key of ["A", "B", "C", "D", "F"]) {
    parts.push(grades[key]);
  }
  return ["STATS " + name + " " + parts.join(" ")];
}

module.exports = { scorePassword, gradeOf, statsLine };
