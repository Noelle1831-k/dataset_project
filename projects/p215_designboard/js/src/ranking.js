"use strict";

const parser = require("./parser");

function compareRank(canvas, left, right) {
  const le = canvas.elements.get(left);
  const re = canvas.elements.get(right);
  const la = parser.areaOf(le);
  const ra = parser.areaOf(re);
  if (la !== ra) {
    return ra - la;
  }
  if (le.style !== re.style) {
    return re.style - le.style;
  }
  return left < right ? -1 : left > right ? 1 : 0;
}

function rankAll(canvas) {
  const ids = Array.from(canvas.elements.keys());
  ids.sort(function (left, right) {
    return compareRank(canvas, left, right);
  });
  return ids;
}

function cmdRank(canvas, args) {
  if (!canvas.ready()) {
    return ["ERR NO_CANVAS"];
  }
  if (args.length !== 1) {
    return ["ERR BAD_ARG"];
  }
  const k = parser.parseBounded(args[0], 0, 100);
  if (k === null) {
    return ["ERR BAD_ARG"];
  }
  const ordered = rankAll(canvas);
  let emit = k;
  if (ordered.length < emit) {
    emit = ordered.length;
  }
  const lines = ["OK RANK " + emit];
  let index = 0;
  while (index < emit) {
    const elem = canvas.elements.get(ordered[index]);
    lines.push(ordered[index] + " " + parser.areaOf(elem) + " " + elem.style);
    index += 1;
  }
  return lines;
}

function topArea(canvas, limit) {
  if (limit <= 0) {
    return [];
  }
  const ordered = rankAll(canvas);
  return ordered.slice(0, limit);
}

function bestStyle(canvas) {
  const ids = Array.from(canvas.elements.keys());
  if (ids.length === 0) {
    return null;
  }
  ids.sort(function (left, right) {
    const le = canvas.elements.get(left);
    const re = canvas.elements.get(right);
    if (le.style !== re.style) {
      return re.style - le.style;
    }
    const la = parser.areaOf(le);
    const ra = parser.areaOf(re);
    if (la !== ra) {
      return la - ra;
    }
    return left < right ? -1 : left > right ? 1 : 0;
  });
  return ids[0];
}

module.exports = { cmdRank, rankAll, topArea, bestStyle };
