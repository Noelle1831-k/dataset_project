"use strict";

const parser = require("./parser");
const history = require("./history");
const store = require("./store");

function appendLine(e, bid, text) {
  const b = store.getBuffer(e, bid);
  if (b === undefined) {
    return [false, "NO_BUF", 0];
  }
  if (text === "") {
    return [false, "EMPTY_TEXT", 0];
  }
  if (b.lines.length >= store.MAX_LINES) {
    return [false, "LIMIT", 0];
  }
  history.push(b);
  b.lines.push(text);
  b.rev += 1;
  return [true, "", b.lines.length];
}

function spaceOf(style, depth) {
  let count = style.indent * depth;
  let out = "";
  while (count > 0) {
    out += " ";
    count -= 1;
  }
  return out;
}

function wrapLine(style, depth, text) {
  const prefix = spaceOf(style, depth);
  const cont = spaceOf(style, depth + 1);
  const out = [];
  let cur = text;
  let pre = prefix;
  let guard = 0;
  while (pre.length + cur.length > style.maxWidth && guard < 64) {
    const room = style.maxWidth - pre.length;
    if (room <= 0) {
      break;
    }
    const cut = cur.lastIndexOf(" ", room);
    if (cut <= 0) {
      break;
    }
    out.push(pre + cur.slice(0, cut));
    cur = cur.slice(cut + 1);
    while (cur.length > 0 && cur[0] === " ") {
      cur = cur.slice(1);
    }
    pre = cont;
    guard += 1;
  }
  out.push(pre + cur);
  return out;
}

function shapeLine(style, depth, text) {
  let close = 0;
  while (close < text.length && text[close] === "}") {
    close += 1;
  }
  if (close > 0) {
    depth = Math.max(0, depth - close);
  }
  const rest = text.slice(close, text.length).trim();
  const units = [];
  if (close > 0 && rest !== "" && style.brace === "allman") {
    units.push([depth, "}".repeat(close)]);
    units.push([depth, rest]);
  } else {
    let body = "}".repeat(close);
    if (rest !== "") {
      body = body !== "" ? body + " " + rest : rest;
    }
    units.push([depth, body]);
  }
  const shaped = [];
  for (const unit of units) {
    const d = unit[0];
    const t = unit[1];
    if (style.brace === "allman" && t !== "{" && t.endsWith("{")) {
      const head = t.slice(0, -1).trim();
      if (head !== "") {
        shaped.push([d, head]);
      }
      shaped.push([d, "{"]);
    } else {
      shaped.push([d, t]);
    }
  }
  const counts = parser.countBraces(text);
  depth = Math.max(0, depth + counts[0] - (counts[1] - close));
  return [depth, shaped];
}

function formatBuffer(e, bid) {
  const b = store.getBuffer(e, bid);
  if (b === undefined) {
    return [false, "NO_BUF", 0, 0];
  }
  const style = store.styleOf(e, b);
  if (style === undefined) {
    return [false, "NO_STYLE", 0, 0];
  }
  history.push(b);
  const out = [];
  let depth = 0;
  let pendingBlank = 0;
  for (const raw of b.lines) {
    const text = parser.collapseWs(raw);
    if (text === "") {
      if (out.length > 0) {
        pendingBlank = 1;
      }
      continue;
    }
    if (pendingBlank) {
      out.push("");
      pendingBlank = 0;
    }
    const shapedInfo = shapeLine(style, depth, text);
    depth = shapedInfo[0];
    for (const unit of shapedInfo[1]) {
      const d = unit[0];
      const t = unit[1];
      if (style.brace === "knr" && t === "{" && out.length > 0 && out[out.length - 1] !== "") {
        const merged = out[out.length - 1] + " {";
        if (merged.length <= style.maxWidth) {
          out[out.length - 1] = merged;
          continue;
        }
      }
      for (const line of wrapLine(style, d, t)) {
        out.push(line);
      }
    }
  }
  while (out.length > 0 && out[out.length - 1] === "") {
    out.pop();
  }
  b.lines = out;
  b.rev += 1;
  return [true, "", out.length, store.totalChars(b)];
}

module.exports = { appendLine, spaceOf, wrapLine, shapeLine, formatBuffer };
