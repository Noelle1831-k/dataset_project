"use strict";

const store = require("./store");

function issues(b, style) {
  const found = [];
  for (let idx = 0; idx < b.lines.length; idx += 1) {
    const line = b.lines[idx];
    if (line.trim() === "") {
      continue;
    }
    const codes = [];
    if (line.includes("\t")) {
      codes.push("TABS");
    }
    if (line !== line.replace(/[ \t]+$/, "")) {
      codes.push("TRAILING");
    }
    if (line.length > style.maxWidth) {
      codes.push("LONG");
    }
    const trimmedLeft = line.replace(/^ +/, "");
    const lead = line.length - trimmedLeft.length;
    if (lead > 0 && lead % style.indent !== 0) {
      codes.push("INDENT");
    }
    const trimmed = line.trim();
    if (style.brace === "allman") {
      if (trimmed !== "{" && trimmed.endsWith("{")) {
        codes.push("BRACE");
      }
    } else if (trimmed === "{") {
      codes.push("BRACE");
    }
    codes.sort();
    for (const code of codes) {
      found.push([idx + 1, code]);
    }
  }
  return found;
}

function issueCount(e, b) {
  const style = store.styleOf(e, b);
  if (style === undefined) {
    return 0;
  }
  return issues(b, style).length;
}

function buildRows(e, buffers) {
  const rows = [];
  for (const b of buffers) {
    rows.push({
      buf: b,
      lines: b.lines.length,
      chars: store.totalChars(b),
      issues: issueCount(e, b),
    });
  }
  return rows;
}

function stats(e) {
  const buffers = e.buffers.size;
  const styles = e.styles.size;
  let lines = 0;
  let chars = 0;
  const sizes = [];
  for (const b of e.buffers.values()) {
    const n = b.lines.length;
    lines += n;
    chars += store.totalChars(b);
    sizes.push(n);
  }
  sizes.sort((x, y) => x - y);
  let mean = 0;
  let median = 0;
  let biggest = 0;
  if (buffers > 0) {
    mean = Math.floor(lines / buffers);
    biggest = sizes[sizes.length - 1];
    const half = Math.floor(buffers / 2);
    if (buffers % 2 === 1) {
      median = sizes[half];
    } else {
      median = Math.floor((sizes[half - 1] + sizes[half]) / 2);
    }
  }
  return [buffers, styles, lines, chars, mean, median, biggest];
}

module.exports = { issues, issueCount, buildRows, stats };
