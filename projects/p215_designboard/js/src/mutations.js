"use strict";

const parser = require("./parser");
const store = require("./store");

function cmdCanvas(canvas, args) {
  if (args.length !== 2) {
    return "ERR BAD_ARG";
  }
  const width = parser.parseBounded(args[0], 1, 5000);
  const height = parser.parseBounded(args[1], 1, 5000);
  if (width === null || height === null) {
    return "ERR BAD_ARG";
  }
  canvas.reset(width, height);
  return "OK CANVAS " + width + " " + height;
}

function cmdAdd(canvas, args) {
  if (!canvas.ready()) {
    return "ERR NO_CANVAS";
  }
  if (args.length !== 6) {
    return "ERR BAD_ARG";
  }
  const ident = args[0];
  if (!parser.isIdent(ident)) {
    return "ERR BAD_ARG";
  }
  const kind = parser.parseKind(args[1]);
  if (kind === null) {
    return "ERR BAD_KIND";
  }
  const x = parser.parseBounded(args[2], 0, 5000);
  const y = parser.parseBounded(args[3], 0, 5000);
  const w = parser.parseBounded(args[4], 1, 5000);
  const h = parser.parseBounded(args[5], 1, 5000);
  if (x === null || y === null || w === null || h === null) {
    return "ERR BAD_ARG";
  }
  if (canvas.has(ident)) {
    return "ERR DUP_ID";
  }
  if (x + w > canvas.width || y + h > canvas.height) {
    return "ERR OUT_OF_BOUNDS";
  }
  const layer = canvas.nextLayer;
  canvas.insert(store.buildElement(ident, kind, x, y, w, h, layer));
  return "OK ADD " + ident + " " + layer;
}

function cmdMove(canvas, args) {
  if (!canvas.ready()) {
    return "ERR NO_CANVAS";
  }
  if (args.length !== 3) {
    return "ERR BAD_ARG";
  }
  const ident = args[0];
  const dx = parser.parseInteger(args[1]);
  const dy = parser.parseInteger(args[2]);
  if (dx === null || dy === null) {
    return "ERR BAD_ARG";
  }
  const elem = canvas.get(ident);
  if (elem === undefined) {
    return "ERR NO_ID";
  }
  const nx = elem.x + dx;
  const ny = elem.y + dy;
  if (nx < 0 || ny < 0) {
    return "ERR OUT_OF_BOUNDS";
  }
  if (nx + elem.w > canvas.width || ny + elem.h > canvas.height) {
    return "ERR OUT_OF_BOUNDS";
  }
  elem.x = nx;
  elem.y = ny;
  return "OK MOVE " + ident + " " + nx + " " + ny;
}

function cmdStyle(canvas, args) {
  if (!canvas.ready()) {
    return "ERR NO_CANVAS";
  }
  if (args.length !== 2) {
    return "ERR BAD_ARG";
  }
  const ident = args[0];
  const value = parser.parseBounded(args[1], 0, 9);
  if (value === null) {
    return "ERR BAD_ARG";
  }
  const elem = canvas.get(ident);
  if (elem === undefined) {
    return "ERR NO_ID";
  }
  elem.style = value;
  return "OK STYLE " + ident + " " + value;
}

function cmdLink(canvas, args) {
  if (!canvas.ready()) {
    return "ERR NO_CANVAS";
  }
  if (args.length !== 2) {
    return "ERR BAD_ARG";
  }
  const src = args[0];
  const dst = args[1];
  if (!canvas.has(src) || !canvas.has(dst)) {
    return "ERR NO_ID";
  }
  if (src === dst) {
    return "ERR SELF_LINK";
  }
  if (canvas.hasLink(src, dst)) {
    return "ERR DUP_LINK";
  }
  canvas.addLink(src, dst);
  return "OK LINK " + src + " " + dst + " " + canvas.linkCount;
}

function cmdDel(canvas, args) {
  if (!canvas.ready()) {
    return "ERR NO_CANVAS";
  }
  if (args.length !== 1) {
    return "ERR BAD_ARG";
  }
  const ident = args[0];
  if (!canvas.has(ident)) {
    return "ERR NO_ID";
  }
  const dropped = canvas.remove(ident);
  return "OK DEL " + ident + " " + dropped;
}

module.exports = { cmdCanvas, cmdAdd, cmdMove, cmdStyle, cmdLink, cmdDel };
