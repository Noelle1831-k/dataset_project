"use strict";

const fs = require("fs");
const parser = require("./parser");
const stmod = require("./store");
const mutations = require("./mutations");
const histmod = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(st, hist, toks) {
  const verb = toks[0];
  if (verb === "QUIT") {
    return null;
  }
  if (mutations.isMutator(verb)) {
    const before = st.clone();
    const msg = mutations.apply(st, toks);
    if (msg.startsWith("OK ")) {
      hist.pushSnapshot(before);
    }
    return [msg];
  }
  if (verb === "PATH") {
    if (toks.length !== 3) {
      return ["ERR BAD_ARGS"];
    }
    const a = toks[1];
    const b = toks[2];
    if (!parser.isIdent(a) || !parser.isIdent(b)) {
      return ["ERR BAD_ARGS"];
    }
    if (!st.has(a)) {
      return ["ERR NO_SUCH " + a];
    }
    if (!st.has(b)) {
      return ["ERR NO_SUCH " + b];
    }
    const path = query.bfsPath(st, a, b);
    if (path === null) {
      return ["PATH -1"];
    }
    return ["PATH " + String(path.length - 1) + " " + path.join(" > ")];
  }
  if (verb === "IMPACT") {
    if (toks.length !== 2) {
      return ["ERR BAD_ARGS"];
    }
    const mid = toks[1];
    if (!parser.isIdent(mid)) {
      return ["ERR BAD_ARGS"];
    }
    if (!st.has(mid)) {
      return ["ERR NO_SUCH " + mid];
    }
    return [analytics.impactLine(st, mid)];
  }
  if (verb === "TOP") {
    if (toks.length !== 2) {
      return ["ERR BAD_ARGS"];
    }
    const k = parser.parseIntTok(toks[1], 0, 1000000);
    if (k === null) {
      return ["ERR BAD_ARGS"];
    }
    return ranking.formatTop(ranking.top(st, k));
  }
  if (verb === "LIST") {
    if (toks.length !== 2) {
      return ["ERR BAD_ARGS"];
    }
    if (!parser.validFilter(toks[1])) {
      return ["ERR BAD_KIND"];
    }
    return analytics.listLines(st, toks[1]);
  }
  if (verb === "STATS") {
    if (toks.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    return [analytics.statsLine(st)];
  }
  if (verb === "UNDO") {
    if (toks.length !== 1) {
      return ["ERR BAD_ARGS"];
    }
    const snap = hist.undo();
    if (snap === null) {
      return ["ERR NO_UNDO"];
    }
    st.mods = snap.mods;
    st.order = snap.order;
    st.edges = snap.edges;
    return ["OK UNDO"];
  }
  return ["ERR BAD_VERB"];
}

function run(text) {
  const st = new stmod.Store();
  const hist = new histmod.History();
  const lines = text.split("\n");
  const out = [];
  for (let i = 0; i < lines.length; i += 1) {
    let line = lines[i];
    if (line.endsWith("\r")) {
      line = line.slice(0, -1);
    }
    const toks = parser.tokenize(line);
    if (toks.length === 0) {
      continue;
    }
    const res = dispatch(st, hist, toks);
    if (res === null) {
      break;
    }
    for (let j = 0; j < res.length; j += 1) {
      out.push(res[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  const body = out.length > 0 ? out.join("\n") + "\n" : "";
  process.stdout.write(body);
  return 0;
}

process.exitCode = main();
