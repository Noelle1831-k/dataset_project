"use strict";

const RACES = ["human", "elf", "dwarf", "orc"];
const CLASSES = ["warrior", "mage", "rogue", "cleric"];
const ATTRS = ["str", "dex", "int", "vit", "level"];

function splitLine(line) {
  const parts = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n") {
      if (cur.length > 0) {
        parts.push(cur);
        cur = "";
      }
      continue;
    }
    cur += ch;
  }
  if (cur.length > 0) {
    parts.push(cur);
  }
  return parts;
}

function isInt(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0) {
    return false;
  }
  let start = 0;
  if (tok[0] === "-" || tok[0] === "+") {
    start = 1;
    if (tok.length === 1) {
      return false;
    }
  }
  for (let i = start; i < tok.length; i += 1) {
    const c = tok.charCodeAt(i);
    if (c < 48 || c > 57) {
      return false;
    }
  }
  return true;
}

function toInt(tok) {
  if (!isInt(tok)) {
    return 0;
  }
  let sign = 1;
  let body = tok;
  if (tok[0] === "-") {
    sign = -1;
    body = tok.slice(1);
  } else if (tok[0] === "+") {
    body = tok.slice(1);
  }
  let acc = 0;
  for (let i = 0; i < body.length; i += 1) {
    acc = acc * 10 + (body.charCodeAt(i) - 48);
    if (acc > 1e15) {
      acc = 1e15;
    }
  }
  return sign * acc;
}

function isWord(tok, maxlen) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length === 0 || tok.length > maxlen) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const low = tok[i].toLowerCase();
    if (tok[i] === "_") {
      continue;
    }
    if (low >= "a" && low <= "z") {
      continue;
    }
    if (tok[i] >= "0" && tok[i] <= "9") {
      continue;
    }
    return false;
  }
  return true;
}

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function parseCreate(args) {
  if (args.length !== 4) {
    return null;
  }
  const cid = args[0];
  const name = args[1];
  const race = args[2];
  const klass = args[3];
  if (!isWord(cid, 16) || !isWord(name, 16)) {
    return null;
  }
  if (RACES.indexOf(race) < 0) {
    return null;
  }
  if (CLASSES.indexOf(klass) < 0) {
    return null;
  }
  return [cid, name, race, klass];
}

function parseFilter(args) {
  if (args.length === 0) {
    return ["", ""];
  }
  if (args.length === 1) {
    const only = args[0];
    if (RACES.indexOf(only) < 0 && CLASSES.indexOf(only) < 0) {
      return null;
    }
    if (RACES.indexOf(only) >= 0) {
      return [only, ""];
    }
    return ["", only];
  }
  if (args.length === 2) {
    if (RACES.indexOf(args[0]) < 0 || CLASSES.indexOf(args[1]) < 0) {
      return null;
    }
    return [args[0], args[1]];
  }
  return null;
}

module.exports = {
  RACES, CLASSES, ATTRS,
  splitLine, isInt, toInt, isWord, inRange, parseCreate, parseFilter,
};
