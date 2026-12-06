"use strict";

const fs = require("fs");
const { tokenize, isIdentifier, parseIntStrict, parseHex } = require("./parser");
const { Store } = require("./store");
const { History } = require("./history");
const { addPhoto, dropPhoto, extractPalette } = require("./mutations");
const { paletteQuery, matchQuery } = require("./query");
const { SCHEMES, harmonyColors, harmonyLines, statsLine } = require("./analytics");

function guardId(tokens) {
  if (tokens.length < 2) {
    return null;
  }
  return isIdentifier(tokens[1]) ? tokens[1] : null;
}

function cmdPhoto(store, history, tokens) {
  if (tokens.length < 3) {
    return ["ERR ARG"];
  }
  const pid = guardId(tokens);
  if (pid === null) {
    return ["ERR ID"];
  }
  const count = parseIntStrict(tokens[2], 1, 64);
  if (count === null) {
    return ["ERR RANGE"];
  }
  if (tokens.length !== 3 + count) {
    return ["ERR ARG"];
  }
  const colors = [];
  for (let i = 3; i < tokens.length; i += 1) {
    const color = parseHex(tokens[i]);
    if (color === null) {
      return ["ERR HEX"];
    }
    colors.push(color);
  }
  return addPhoto(store, history, pid, colors);
}

function cmdExtract(store, history, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const pid = guardId(tokens);
  if (pid === null) {
    return ["ERR ID"];
  }
  const limit = parseIntStrict(tokens[2], 1, 8);
  if (limit === null) {
    return ["ERR RANGE"];
  }
  return extractPalette(store, history, pid, limit);
}

function cmdPalette(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const pid = guardId(tokens);
  if (pid === null) {
    return ["ERR ID"];
  }
  return paletteQuery(store, pid);
}

function cmdMatch(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const pid = guardId(tokens);
  if (pid === null) {
    return ["ERR ID"];
  }
  const color = parseHex(tokens[2]);
  if (color === null) {
    return ["ERR HEX"];
  }
  return matchQuery(store, pid, color);
}

function cmdHarmony(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const pid = guardId(tokens);
  if (pid === null) {
    return ["ERR ID"];
  }
  const scheme = tokens[2].toLowerCase();
  if (SCHEMES.indexOf(scheme) < 0) {
    return ["ERR SCHEME"];
  }
  const record = store.get(pid);
  if (record === null) {
    return ["ERR MISSING"];
  }
  if (record.palette === null || record.palette.length === 0) {
    return ["ERR NOPALETTE"];
  }
  const base = [record.palette[0][0], record.palette[0][1], record.palette[0][2]];
  return harmonyLines(scheme, harmonyColors(scheme, base));
}

function cmdUndo(store, history, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  if (!history.rollback(store)) {
    return ["ERR NO_UNDO"];
  }
  return ["OK UNDO"];
}

function cmdStats(store, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  return [statsLine(store)];
}

function dispatch(store, history, tokens) {
  const verb = tokens[0].toUpperCase();
  if (verb === "PHOTO") {
    return cmdPhoto(store, history, tokens);
  }
  if (verb === "DROP") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const pid = guardId(tokens);
    if (pid === null) {
      return ["ERR ID"];
    }
    return dropPhoto(store, history, pid);
  }
  if (verb === "EXTRACT") {
    return cmdExtract(store, history, tokens);
  }
  if (verb === "PALETTE") {
    return cmdPalette(store, tokens);
  }
  if (verb === "MATCH") {
    return cmdMatch(store, tokens);
  }
  if (verb === "HARMONY") {
    return cmdHarmony(store, tokens);
  }
  if (verb === "UNDO") {
    return cmdUndo(store, history, tokens);
  }
  if (verb === "STATS") {
    return cmdStats(store, tokens);
  }
  return ["ERR CMD"];
}

function main() {
  const store = new Store();
  const history = new History();
  const buffer = fs.readFileSync(0, "utf8");
  const rows = buffer.split(/\r?\n/);
  for (const raw of rows) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    for (const line of dispatch(store, history, tokens)) {
      process.stdout.write(line + "\n");
    }
  }
  return 0;
}

process.exitCode = main();
