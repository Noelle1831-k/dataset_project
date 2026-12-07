"use strict";

const { codeLines } = require("./store");

function stats(entries) {
  const files = entries.length;
  let totalLoc = 0;
  let totalCode = 0;
  let totalBlank = 0;
  let totalComment = 0;
  let totalCplx = 0;
  const codes = [];
  for (const entry of entries) {
    const code = codeLines(entry);
    totalLoc += entry.loc;
    totalCode += code;
    totalBlank += entry.blank;
    totalComment += entry.comment;
    totalCplx += entry.cplx;
    codes.push(code);
  }
  codes.sort((a, b) => a - b);
  if (files === 0) {
    return {
      files: 0, loc: 0, code: 0, blank: 0, comment: 0,
      cplx: 0, mean: 0, median: 0, max: 0, outliers: 0,
    };
  }
  const mean = Math.floor(totalCode / files);
  const median = codes[Math.floor((files - 1) / 2)];
  const maximum = codes[files - 1];
  let outliers = 0;
  for (const code of codes) {
    if (code > mean) {
      outliers += 1;
    }
  }
  return {
    files,
    loc: totalLoc,
    code: totalCode,
    blank: totalBlank,
    comment: totalComment,
    cplx: totalCplx,
    mean,
    median,
    max: maximum,
    outliers,
  };
}

function formatStats(summary) {
  const fields = [
    "files", "loc", "code", "blank", "comment",
    "cplx", "mean", "median", "max", "outliers",
  ];
  const parts = [];
  for (const name of fields) {
    parts.push(name + "=" + summary[name]);
  }
  return "OK STATS " + parts.join(" ");
}

module.exports = { stats, formatStats };
