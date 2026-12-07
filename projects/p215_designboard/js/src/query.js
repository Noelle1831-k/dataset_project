"use strict";

const parser = require("./parser");

function positionKey(canvas, ident) {
  const elem = canvas.get(ident);
  return { y: elem.y, x: elem.x, id: ident };
}

function comparePosition(a, b) {
  if (a.y !== b.y) {
    return a.y - b.y;
  }
  if (a.x !== b.x) {
    return a.x - b.x;
  }
  if (a.id < b.id) {
    return -1;
  }
  return a.id > b.id ? 1 : 0;
}

function sortByPosition(canvas, ids) {
  const result = ids.slice();
  result.sort(function (left, right) {
    return comparePosition(positionKey(canvas, left), positionKey(canvas, right));
  });
  return result;
}

function queryId(canvas, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARG"];
  }
  const ident = args[0];
  const elem = canvas.get(ident);
  if (elem === undefined) {
    return ["ERR NO_ID"];
  }
  const line = "OK QUERY " + elem.id + " " + elem.kind + " " + elem.x + " " +
    elem.y + " " + elem.w + " " + elem.h + " " + elem.style + " " +
    elem.layer + " " + canvas.outDegree(ident) + " " + canvas.inDegree(ident);
  return [line];
}

function queryBox(canvas, args) {
  if (args.length !== 4) {
    return ["ERR BAD_ARG"];
  }
  const bx = parser.parseBounded(args[0], 0, 5000);
  const by = parser.parseBounded(args[1], 0, 5000);
  const bw = parser.parseBounded(args[2], 0, 5000);
  const bh = parser.parseBounded(args[3], 0, 5000);
  if (bx === null || by === null || bw === null || bh === null) {
    return ["ERR BAD_ARG"];
  }
  const hits = [];
  const ids = Array.from(canvas.elements.keys());
  for (let i = 0; i < ids.length; i += 1) {
    const elem = canvas.elements.get(ids[i]);
    if (parser.insideBox(elem, bx, by, bw, bh)) {
      hits.push(ids[i]);
    }
  }
  const ordered = sortByPosition(canvas, hits);
  const lines = ["OK QUERY " + ordered.length];
  for (let i = 0; i < ordered.length; i += 1) {
    const elem = canvas.elements.get(ordered[i]);
    lines.push(ordered[i] + " " + elem.x + " " + elem.y);
  }
  return lines;
}

function queryLayer(canvas, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARG"];
  }
  const layer = parser.parseBounded(args[0], 0, 100000);
  if (layer === null) {
    return ["ERR BAD_ARG"];
  }
  const hits = [];
  const ids = Array.from(canvas.elements.keys());
  for (let i = 0; i < ids.length; i += 1) {
    if (canvas.elements.get(ids[i]).layer === layer) {
      hits.push(ids[i]);
    }
  }
  hits.sort();
  const lines = ["OK QUERY " + hits.length];
  for (let i = 0; i < hits.length; i += 1) {
    lines.push(hits[i]);
  }
  return lines;
}

function queryKind(canvas, args) {
  if (args.length !== 1) {
    return ["ERR BAD_ARG"];
  }
  const kind = parser.parseKind(args[0]);
  if (kind === null) {
    return ["ERR BAD_KIND"];
  }
  const hits = [];
  const ids = Array.from(canvas.elements.keys());
  for (let i = 0; i < ids.length; i += 1) {
    if (canvas.elements.get(ids[i]).kind === kind) {
      hits.push(ids[i]);
    }
  }
  hits.sort(function (left, right) {
    const la = parser.areaOf(canvas.elements.get(left));
    const ra = parser.areaOf(canvas.elements.get(right));
    if (la !== ra) {
      return ra - la;
    }
    return left < right ? -1 : left > right ? 1 : 0;
  });
  const lines = ["OK QUERY " + hits.length];
  for (let i = 0; i < hits.length; i += 1) {
    lines.push(hits[i] + " " + parser.areaOf(canvas.elements.get(hits[i])));
  }
  return lines;
}

function queryNear(canvas, args) {
  if (args.length !== 2) {
    return ["ERR BAD_ARG"];
  }
  const px = parser.parseBounded(args[0], 0, 5000);
  const py = parser.parseBounded(args[1], 0, 5000);
  if (px === null || py === null) {
    return ["ERR BAD_ARG"];
  }
  const rows = [];
  const ids = Array.from(canvas.elements.keys());
  for (let i = 0; i < ids.length; i += 1) {
    const elem = canvas.elements.get(ids[i]);
    const dist = parser.squaredDistance(px, py, 0, 0, elem.x, elem.y, elem.w, elem.h);
    rows.push({ dist, id: ids[i] });
  }
  rows.sort(function (left, right) {
    if (left.dist !== right.dist) {
      return left.dist - right.dist;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  let cap = 5;
  if (rows.length < cap) {
    cap = rows.length;
  }
  const lines = ["OK QUERY " + cap];
  let index = 0;
  while (index < cap) {
    lines.push(rows[index].id + " " + rows[index].dist);
    index += 1;
  }
  return lines;
}

function dispatch(canvas, args) {
  if (args.length === 0) {
    return ["ERR BAD_MODE"];
  }
  const mode = args[0].toUpperCase();
  const rest = args.slice(1);
  if (mode === "ID") {
    return queryId(canvas, rest);
  }
  if (mode === "BOX") {
    return queryBox(canvas, rest);
  }
  if (mode === "LAYER") {
    return queryLayer(canvas, rest);
  }
  if (mode === "KIND") {
    return queryKind(canvas, rest);
  }
  if (mode === "NEAR") {
    return queryNear(canvas, rest);
  }
  return ["ERR BAD_MODE"];
}

module.exports = { dispatch, sortByPosition, queryId, queryBox, queryLayer, queryKind, queryNear };
