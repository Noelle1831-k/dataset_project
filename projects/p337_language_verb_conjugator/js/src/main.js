"use strict";

const fs = require("fs");
const {
  tokenize, isId, isWord, isLang, isGroup, isTense, isPerson, parseRange, isKey,
} = require("./parser");
const { Store } = require("./store");
const {
  addVerb, setField, setOverride, deleteVerb,
} = require("./mutations");
const { History } = require("./history");
const { select, resolveForm } = require("./query");
const { rankVerbs } = require("./ranking");
const { render } = require("./analytics");

function cmdAdd(store, history, args) {
  if (args.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const vid = args[0];
  const lang = args[1];
  const inf = args[2];
  const group = args[3];
  const stem = args[4];
  if (!isId(vid)) {
    return ["ERR ID"];
  }
  if (!isLang(lang)) {
    return ["ERR LANG"];
  }
  if (!isWord(inf, 2, 24)) {
    return ["ERR WORD"];
  }
  if (!isGroup(group)) {
    return ["ERR GROUP"];
  }
  if (!isWord(stem, 1, 24)) {
    return ["ERR WORD"];
  }
  const result = addVerb(store, vid, lang, inf, group, stem);
  if (result.err !== null) {
    return [result.err];
  }
  history.record(result.entry);
  return ["OK ADD " + vid];
}

function cmdSet(store, history, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const vid = args[0];
  const key = args[1];
  const value = args[2];
  if (!isId(vid)) {
    return ["ERR ID"];
  }
  if (!isKey(key)) {
    return ["ERR KEY"];
  }
  if (key === "group") {
    if (!isGroup(value)) {
      return ["ERR GROUP"];
    }
  } else if (key === "inf") {
    if (!isWord(value, 2, 24)) {
      return ["ERR WORD"];
    }
  } else if (!isWord(value, 1, 24)) {
    return ["ERR WORD"];
  }
  const result = setField(store, vid, key, value);
  if (result.err !== null) {
    return [result.err];
  }
  history.record(result.entry);
  return ["OK SET " + vid + " " + key];
}

function cmdOvr(store, history, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const vid = args[0];
  const tense = args[1];
  const person = args[2];
  const form = args[3];
  if (!isId(vid)) {
    return ["ERR ID"];
  }
  if (!isTense(tense)) {
    return ["ERR TENSE"];
  }
  if (!isPerson(person)) {
    return ["ERR PERSON"];
  }
  if (!isWord(form, 1, 24)) {
    return ["ERR WORD"];
  }
  const result = setOverride(store, vid, tense, person, form);
  if (result.err !== null) {
    return [result.err];
  }
  history.record(result.entry);
  return ["OK OVR " + vid + " " + tense + " " + person];
}

function cmdDel(store, history, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const vid = args[0];
  if (!isId(vid)) {
    return ["ERR ID"];
  }
  const result = deleteVerb(store, vid);
  if (result.err !== null) {
    return [result.err];
  }
  history.record(result.entry);
  return ["OK DEL " + vid];
}

function cmdUndo(store, history, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const entry = history.undo(store);
  if (entry === null) {
    return ["ERR NO_UNDO"];
  }
  return ["OK UNDO " + entry.op + " " + entry.id];
}

function cmdConj(store, history, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const vid = args[0];
  const tense = args[1];
  const person = args[2];
  if (!isId(vid)) {
    return ["ERR ID"];
  }
  if (!isTense(tense)) {
    return ["ERR TENSE"];
  }
  if (!isPerson(person)) {
    return ["ERR PERSON"];
  }
  const verb = store.get(vid);
  if (verb === null) {
    return ["ERR NOTFOUND"];
  }
  const form = resolveForm(verb, tense, person);
  if (form === null) {
    return ["ERR ARG"];
  }
  return ["FORM " + vid + " " + tense + " " + person + " " + form];
}

function cmdList(store, history, args) {
  if (args.length < 2 || args.length > 3) {
    return ["ERR SYNTAX"];
  }
  const lang = args[0];
  const group = args[1];
  if (lang !== "*" && !isLang(lang)) {
    return ["ERR LANG"];
  }
  if (group !== "*" && !isGroup(group)) {
    return ["ERR GROUP"];
  }
  let prefix = "";
  if (args.length === 3) {
    prefix = args[2];
    if (!isWord(prefix, 1, 24)) {
      return ["ERR WORD"];
    }
  }
  const rows = select(store, lang, group, prefix);
  const lines = ["COUNT " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const verb = rows[i];
    lines.push(verb.vid + " " + verb.lang + " " + verb.inf + " " + verb.group + " " + verb.stem);
  }
  return lines;
}

function cmdRank(store, history, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const tense = args[0];
  const person = args[1];
  if (!isTense(tense)) {
    return ["ERR TENSE"];
  }
  if (!isPerson(person)) {
    return ["ERR PERSON"];
  }
  const k = parseRange(args[2], 1, 100);
  if (k === null) {
    return ["ERR ARG"];
  }
  const rows = rankVerbs(store, tense, person, k);
  const lines = ["RANKED " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(String(i + 1) + " " + rows[i].vid + " " + rows[i].score + " " + rows[i].form);
  }
  return lines;
}

function cmdStats(store, history, args) {
  if (args.length > 1) {
    return ["ERR SYNTAX"];
  }
  let lang = "*";
  if (args.length === 1) {
    lang = args[0];
    if (lang !== "*" && !isLang(lang)) {
      return ["ERR LANG"];
    }
  }
  return render(store, lang);
}

const ROUTES = {
  ADD: cmdAdd,
  SET: cmdSet,
  OVR: cmdOvr,
  DEL: cmdDel,
  UNDO: cmdUndo,
  CONJ: cmdConj,
  LIST: cmdList,
  RANK: cmdRank,
  STATS: cmdStats,
};

function dispatch(store, history, tokens) {
  const handler = ROUTES[tokens[0]];
  if (handler === undefined) {
    return ["ERR SYNTAX"];
  }
  return handler(store, history, tokens.slice(1));
}

function run(data) {
  const store = new Store();
  const history = new History();
  const lines = data.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const produced = dispatch(store, history, tokens);
    for (let j = 0; j < produced.length; j += 1) {
      out.push(produced[j]);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  return run(data);
}

process.exitCode = main();
module.exports = { dispatch, run, ROUTES };
