"use strict";

const fs = require("fs");
const { statsLine } = require("./analytics");
const { History } = require("./history");
const {
  addObject,
  buildObject,
  configureObserver,
  deleteObject,
  updateObject,
} = require("./mutations");
const { MAX_ID, inRange, isLowerWord, lower, parseInteger, parseKind, tokenize } = require("./parser");
const { search, visible } = require("./query");
const { rank } = require("./ranking");
const { Catalog, Observer } = require("./store");

const VISIBLE_ALT_MIN = -90000;
const VISIBLE_ALT_MAX = 90000;
const MAG_CAP_MIN = -30000;
const MAG_CAP_MAX = 30000;
const RANK_MAX = 512;

function render(prefix, ids) {
  if (ids.length === 0) {
    return prefix + " 0";
  }
  const parts = [prefix, String(ids.length)];
  for (let i = 0; i < ids.length; i += 1) {
    parts.push(String(ids[i]));
  }
  return parts.join(" ");
}

function wordOk(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  return isLowerWord(lower(tok), 32);
}

function cmdLoc(tokens, state) {
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const lat = parseInteger(tokens[1]);
  const lon = parseInteger(tokens[2]);
  const utc = parseInteger(tokens[3]);
  if (!lat.ok || !lon.ok || !utc.ok) {
    return "ERR ARG";
  }
  const err = configureObserver(state.observer, lat.value, lon.value, utc.value);
  if (err !== null) {
    return "ERR " + err;
  }
  return "OK LOC " + state.observer.lstMdeg();
}

function cmdAdd(tokens, state) {
  if (tokens.length !== 8) {
    return "ERR SYNTAX";
  }
  const oid = parseInteger(tokens[1]);
  const ra = parseInteger(tokens[4]);
  const dec = parseInteger(tokens[5]);
  const mag = parseInteger(tokens[6]);
  if (!oid.ok || !ra.ok || !dec.ok || !mag.ok) {
    return "ERR ARG";
  }
  const kind = parseKind(tokens[3]);
  if (kind === null || !wordOk(tokens[2]) || !wordOk(tokens[7])) {
    return "ERR ARG";
  }
  if (!inRange(oid.value, 1, MAX_ID)) {
    return "ERR RANGE";
  }
  if (!inRange(ra.value, 0, 359999) || !inRange(dec.value, -90000, 90000)) {
    return "ERR RANGE";
  }
  if (!inRange(mag.value, MAG_CAP_MIN, MAG_CAP_MAX)) {
    return "ERR RANGE";
  }
  const obj = buildObject(oid.value, tokens[2], kind, ra.value, dec.value, mag.value, tokens[7]);
  const err = addObject(state.catalog, state.history, obj);
  if (err !== null) {
    return "ERR " + err;
  }
  return "OK ADD " + oid.value;
}

function cmdDel(tokens, state) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const oid = parseInteger(tokens[1]);
  if (!oid.ok) {
    return "ERR ARG";
  }
  const err = deleteObject(state.catalog, state.history, oid.value);
  if (err !== null) {
    return "ERR " + err;
  }
  return "OK DEL " + oid.value;
}

function cmdUpd(tokens, state) {
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const oid = parseInteger(tokens[1]);
  if (!oid.ok) {
    return "ERR ARG";
  }
  const field = lower(tokens[2]);
  let textValue = tokens[3];
  let intValue = null;
  if (field === "ra" || field === "dec" || field === "mag") {
    const num = parseInteger(textValue);
    if (!num.ok) {
      return "ERR ARG";
    }
    intValue = num.value;
  } else if (field === "name" || field === "const") {
    if (!wordOk(textValue)) {
      return "ERR ARG";
    }
    textValue = lower(textValue);
  } else if (field === "kind") {
    textValue = parseKind(textValue);
    if (textValue === null) {
      return "ERR ARG";
    }
  } else {
    return "ERR ARG";
  }
  const err = updateObject(state.catalog, state.history, oid.value, field, textValue, intValue);
  if (err !== null) {
    return "ERR " + err;
  }
  return "OK UPD " + oid.value;
}

function cmdSearch(tokens, state) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  if (!wordOk(tokens[1])) {
    return "ERR ARG";
  }
  return render("RESULT", search(state.catalog, tokens[1]));
}

function cmdVisible(tokens, state) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const minAlt = parseInteger(tokens[1]);
  const maxMag = parseInteger(tokens[2]);
  if (!minAlt.ok || !maxMag.ok) {
    return "ERR ARG";
  }
  if (!inRange(minAlt.value, VISIBLE_ALT_MIN, VISIBLE_ALT_MAX)) {
    return "ERR RANGE";
  }
  if (!inRange(maxMag.value, MAG_CAP_MIN, MAG_CAP_MAX)) {
    return "ERR RANGE";
  }
  return render("VISIBLE", visible(state.catalog, state.observer, minAlt.value, maxMag.value));
}

function cmdRank(tokens, state) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const k = parseInteger(tokens[1]);
  if (!k.ok) {
    return "ERR ARG";
  }
  if (!inRange(k.value, 0, RANK_MAX)) {
    return "ERR RANGE";
  }
  return render("RANK", rank(state.catalog, k.value));
}

function cmdStats(tokens, state) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  return statsLine(state.catalog);
}

function cmdUndo(tokens, state) {
  if (tokens.length !== 1) {
    return "ERR SYNTAX";
  }
  if (!state.history.undo(state.catalog)) {
    return "ERR NO_UNDO";
  }
  return "OK UNDO";
}

const ROUTES = {
  LOC: cmdLoc,
  ADD: cmdAdd,
  DEL: cmdDel,
  UPD: cmdUpd,
  SEARCH: cmdSearch,
  VISIBLE: cmdVisible,
  RANK: cmdRank,
  STATS: cmdStats,
  UNDO: cmdUndo,
};

function dispatch(line, state) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return null;
  }
  const cmd = tokens[0].toUpperCase();
  if (cmd === "QUIT") {
    return "QUIT";
  }
  const handler = ROUTES[cmd];
  if (handler === undefined) {
    return "ERR UNKNOWN";
  }
  return handler(tokens, state);
}

function run(text) {
  const state = { catalog: new Catalog(), observer: new Observer(), history: new History() };
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i];
    if (line.trim() === "") {
      continue;
    }
    const out = dispatch(line, state);
    if (out === null) {
      continue;
    }
    if (out === "QUIT") {
      break;
    }
    process.stdout.write(out + "\n");
  }
  return 0;
}

const input = fs.readFileSync(0, "utf8");
run(input);
