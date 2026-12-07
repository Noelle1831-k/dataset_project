"use strict";

const analytics = require("./analytics");
const history = require("./history");
const parser = require("./parser");
const store = require("./store");

const OPS = ["TINT", "SCALE", "CONTRAST", "INVERT", "GRAY", "DUOTONE", "CHAIN"];

function define(db, args) {
  if (args.length < 2) {
    return ["ERR SYNTAX"];
  }
  const fid = parser.parseIdent(args[0]);
  const op = args[1];
  if (fid === null || OPS.indexOf(op) < 0) {
    return ["ERR SYNTAX"];
  }
  if (db.findFilter(fid) !== null) {
    return ["ERR EXISTS"];
  }
  let refs = [];
  let a = 0;
  let b = 0;
  let c = 0;
  if (op === "TINT") {
    if (args.length !== 5) {
      return ["ERR SYNTAX"];
    }
    const vals = parser.parseInts(args.slice(2), -255, 255);
    if (vals === null) {
      return ["ERR ARG"];
    }
    a = vals[0];
    b = vals[1];
    c = vals[2];
  } else if (op === "SCALE") {
    if (args.length !== 5) {
      return ["ERR SYNTAX"];
    }
    const vals = parser.parseInts(args.slice(2), 0, 20000);
    if (vals === null) {
      return ["ERR ARG"];
    }
    a = vals[0];
    b = vals[1];
    c = vals[2];
  } else if (op === "CONTRAST") {
    if (args.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const vals = parser.parseInts(args.slice(2), 0, 20000);
    if (vals === null) {
      return ["ERR ARG"];
    }
    a = vals[0];
  } else if (op === "DUOTONE") {
    if (args.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const vals = parser.parseInts(args.slice(2), 0, 255);
    if (vals === null) {
      return ["ERR ARG"];
    }
    a = vals[0];
    b = vals[1];
  } else if (op === "CHAIN") {
    if (args.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const r1 = parser.parseIdent(args[2]);
    const r2 = parser.parseIdent(args[3]);
    if (r1 === null || r2 === null) {
      return ["ERR SYNTAX"];
    }
    if (db.findFilter(r1) === null || db.findFilter(r2) === null) {
      return ["ERR NO_FILTER"];
    }
    refs = [r1, r2];
  } else if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (db.filterOrder.length >= store.MAX_FILTERS) {
    return ["ERR LIMIT"];
  }
  db.addFilter(new store.Filter(fid, op, a, b, c, refs));
  return ["OK DEF " + fid + " " + op];
}

function load(db, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const iid = parser.parseIdent(args[0]);
  if (iid === null) {
    return ["ERR SYNTAX"];
  }
  if (db.findImage(iid) !== null) {
    return ["ERR EXISTS"];
  }
  const w = parser.parseInteger(args[1], 1, 32);
  const h = parser.parseInteger(args[2], 1, 32);
  const seed = parser.parseInteger(args[3], 0, 2147483647);
  if (w === null || h === null || seed === null) {
    return ["ERR ARG"];
  }
  if (w * h > store.MAX_PIXELS) {
    return ["ERR ARG"];
  }
  if (db.imageOrder.length >= store.MAX_IMAGES) {
    return ["ERR LIMIT"];
  }
  const img = new store.Image(iid, w, h, seed);
  db.addImage(img);
  return ["OK LOAD " + iid + " " + w + " " + h + " px=" + img.n];
}

function apply(db, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const iid = parser.parseIdent(args[0]);
  const fid = parser.parseIdent(args[1]);
  if (iid === null || fid === null) {
    return ["ERR SYNTAX"];
  }
  const img = db.findImage(iid);
  if (img === null) {
    return ["ERR NO_IMG"];
  }
  const filt = db.findFilter(fid);
  if (filt === null) {
    return ["ERR NO_FILTER"];
  }
  const bp = parser.parseInteger(args[2], 0, 10000);
  if (bp === null) {
    return ["ERR ARG"];
  }
  if (!history.canPush(img)) {
    return ["ERR HIST_FULL"];
  }
  history.pushSnapshot(img);
  img.px = analytics.applyBuffer(db, img.px, filt, bp);
  const rev = history.bump(img);
  return ["OK APPLY " + iid + " " + fid + " bp=" + bp + " rev=" + rev];
}

function mix(db, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const iid = parser.parseIdent(args[0]);
  const fa = parser.parseIdent(args[1]);
  const fb = parser.parseIdent(args[2]);
  if (iid === null || fa === null || fb === null) {
    return ["ERR SYNTAX"];
  }
  const img = db.findImage(iid);
  if (img === null) {
    return ["ERR NO_IMG"];
  }
  const left = db.findFilter(fa);
  const right = db.findFilter(fb);
  if (left === null || right === null) {
    return ["ERR NO_FILTER"];
  }
  const t = parser.parseInteger(args[3], 0, 10000);
  if (t === null) {
    return ["ERR ARG"];
  }
  if (!history.canPush(img)) {
    return ["ERR HIST_FULL"];
  }
  history.pushSnapshot(img);
  img.px = analytics.mixBuffer(db, img.px, left, right, t);
  const rev = history.bump(img);
  return ["OK MIX " + iid + " " + fa + " " + fb + " t=" + t + " rev=" + rev];
}

module.exports = { define, load, apply, mix };
