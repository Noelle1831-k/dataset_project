"use strict";

const { AMBIGUOUS } = require("./store");

class Stats {
  constructor() {
    this.total = 0;
    this.totalLength = 0;
    this.lengthCounts = new Array(129).fill(0);
    this.minScore = 101;
    this.maxScore = -1;
  }

  record(info) {
    this.total += 1;
    this.totalLength += info.length;
    if (info.length <= 128) {
      this.lengthCounts[info.length] += 1;
    }
    if (info.score < this.minScore) {
      this.minScore = info.score;
    }
    if (info.score > this.maxScore) {
      this.maxScore = info.score;
    }
  }

  medianLength() {
    if (this.total === 0) {
      return 0;
    }
    const target = Math.floor((this.total + 1) / 2);
    let seen = 0;
    let length = 0;
    while (length <= 128) {
      seen += this.lengthCounts[length];
      if (seen >= target) {
        return length;
      }
      length += 1;
    }
    return 0;
  }

  summary(profileCount) {
    const mean = this.total === 0 ? 0 : Math.floor(this.totalLength / this.total);
    const low = this.maxScore < 0 ? 0 : this.minScore;
    const high = this.maxScore < 0 ? 0 : this.maxScore;
    return [profileCount, this.total, mean, this.medianLength(), low, high];
  }
}

function analyzePassword(password) {
  let hasUpper = false;
  let hasLower = false;
  let hasDigit = false;
  let hasSymbol = false;
  const unique = new Set();
  let ambiguous = 0;
  let adjacent = 0;
  let index = 0;
  while (index < password.length) {
    const ch = password[index];
    const code = password.charCodeAt(index);
    if (code >= 65 && code <= 90) {
      hasUpper = true;
    } else if (code >= 97 && code <= 122) {
      hasLower = true;
    } else if (code >= 48 && code <= 57) {
      hasDigit = true;
    } else {
      hasSymbol = true;
    }
    unique.add(ch);
    if (AMBIGUOUS.indexOf(ch) >= 0) {
      ambiguous += 1;
    }
    if (index > 0 && password[index - 1] === ch) {
      adjacent += 1;
    }
    index += 1;
  }
  let classCount = 0;
  for (const present of [hasUpper, hasLower, hasDigit, hasSymbol]) {
    if (present) {
      classCount += 1;
    }
  }
  let score = Math.min(password.length * 4, 48);
  score += classCount * 8;
  score += Math.min(unique.size, 20);
  score -= ambiguous * 3;
  score -= adjacent * 5;
  if (score < 0) {
    score = 0;
  }
  if (score > 100) {
    score = 100;
  }
  return {
    length: password.length,
    score,
    classes: classCount,
    unique: unique.size,
    ambiguous,
  };
}

module.exports = { Stats, analyzePassword };
