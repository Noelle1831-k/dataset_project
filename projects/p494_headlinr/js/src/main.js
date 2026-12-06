"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeMod = require("./store");

const WILDCARD = "*";

class Engine {
  constructor() {
    this.store = new storeMod.Store();
    this.hist = new history.History();
  }

  dispatch(tokens) {
    if (tokens.length === 0) {
      return [];
    }
    const cmd = parser.parseUpper(tokens[0]);
    if (cmd === "ADD") {
      return this.doAdd(tokens);
    }
    if (cmd === "PREF") {
      return this.doPref(tokens);
    }
    if (cmd === "DROP") {
      return this.doDrop(tokens);
    }
    if (cmd === "UPDATE") {
      return this.doUpdate(tokens);
    }
    if (cmd === "DEL") {
      return this.doDel(tokens);
    }
    if (cmd === "UNDO") {
      return this.doUndo(tokens);
    }
    if (cmd === "TOP") {
      return this.doTop(tokens);
    }
    if (cmd === "LIST") {
      return this.doList(tokens);
    }
    if (cmd === "GET") {
      return this.doGet(tokens);
    }
    if (cmd === "BOOK") {
      return this.doBook(tokens);
    }
    if (cmd === "STATS") {
      return this.doStats(tokens);
    }
    return ["ERR CMD"];
  }

  doAdd(tokens) {
    if (!parser.requireCount(tokens, 6, 7)) {
      return ["ERR ARG"];
    }
    const aid = tokens[1];
    const topic = tokens[2];
    const source = tokens[3];
    if (!parser.isIdent(aid)) {
      return ["ERR ARG"];
    }
    if (!parser.isIdent(topic) || !parser.isIdent(source)) {
      return ["ERR ARG"];
    }
    const score = parser.parseUint(tokens[4], 0, parser.MAX_SCORE);
    const words = parser.parseUint(tokens[5], 1, parser.MAX_WORDS);
    if (score === null || words === null) {
      return ["ERR ARG"];
    }
    let mark = 0;
    if (tokens.length === 7) {
      if (parser.parseUpper(tokens[6]) === "B") {
        mark = 1;
      } else {
        mark = parser.parseFlag(tokens[6]);
      }
      if (mark === null) {
        return ["ERR ARG"];
      }
    }
    return [mutations.addArticle(this.store, this.hist, aid, topic, source, score, words, mark)];
  }

  doPref(tokens) {
    if (tokens.length !== 4) {
      return ["ERR ARG"];
    }
    const kind = parser.parseUpper(tokens[1]);
    if (kind !== "T" && kind !== "S") {
      return ["ERR ARG"];
    }
    if (!parser.isIdent(tokens[2])) {
      return ["ERR ARG"];
    }
    const weight = parser.parseUint(tokens[3], 1, parser.MAX_WEIGHT);
    if (weight === null) {
      return ["ERR ARG"];
    }
    return [mutations.setPreference(this.store, this.hist, kind, tokens[2], weight)];
  }

  doDrop(tokens) {
    if (tokens.length !== 3) {
      return ["ERR ARG"];
    }
    const kind = parser.parseUpper(tokens[1]);
    if (kind !== "T" && kind !== "S") {
      return ["ERR ARG"];
    }
    if (!parser.isIdent(tokens[2])) {
      return ["ERR ARG"];
    }
    return [mutations.dropPreference(this.store, this.hist, kind, tokens[2])];
  }

  doUpdate(tokens) {
    if (tokens.length !== 4) {
      return ["ERR ARG"];
    }
    const aid = tokens[1];
    if (!parser.isIdent(aid)) {
      return ["ERR ARG"];
    }
    const score = parser.parseUint(tokens[2], 0, parser.MAX_SCORE);
    const words = parser.parseUint(tokens[3], 1, parser.MAX_WORDS);
    if (score === null || words === null) {
      return ["ERR ARG"];
    }
    return [mutations.updateArticle(this.store, this.hist, aid, score, words)];
  }

  doDel(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    if (!parser.isIdent(tokens[1])) {
      return ["ERR ARG"];
    }
    return [mutations.deleteArticle(this.store, this.hist, tokens[1])];
  }

  doUndo(tokens) {
    if (!parser.requireCount(tokens, 1, 2)) {
      return ["ERR ARG"];
    }
    let steps = 1;
    if (tokens.length === 2) {
      const parsed = parser.parseUint(tokens[1], 1, parser.MAX_WORDS);
      if (parsed === null) {
        return ["ERR ARG"];
      }
      steps = parsed;
    }
    if (!this.hist.canUndo()) {
      return ["ERR EMPTY"];
    }
    return [mutations.undo(this.store, this.hist, steps)];
  }

  doTop(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const raw = tokens[1];
    if (!/^[0-9]+$/.test(raw)) {
      return ["ERR ARG"];
    }
    const k = Number(raw);
    if (k < 1 || k > 100) {
      return ["ERR RANGE"];
    }
    const picked = ranking.topK(this.store, k);
    const lines = ["OK TOP " + k];
    let place = 1;
    for (const art of picked) {
      const rel = ranking.relevance(this.store, art);
      lines.push(place + " " + art.aid + " " + rel);
      place += 1;
    }
    lines.push("END");
    return lines;
  }

  doList(tokens) {
    if (!parser.requireCount(tokens, 1, 3)) {
      return ["ERR ARG"];
    }
    let topic = null;
    let source = null;
    if (tokens.length >= 2) {
      if (tokens[1] !== WILDCARD) {
        if (!parser.isIdent(tokens[1])) {
          return ["ERR ARG"];
        }
        topic = tokens[1];
      }
    }
    if (tokens.length === 3) {
      if (tokens[2] !== WILDCARD) {
        if (!parser.isIdent(tokens[2])) {
          return ["ERR ARG"];
        }
        source = tokens[2];
      }
    }
    const rows = query.listRows(this.store, topic, source);
    const lines = ["OK LIST " + rows.length];
    for (const row of rows) {
      lines.push(row[0] + " " + row[1]);
    }
    lines.push("END");
    return lines;
  }

  doGet(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    if (!parser.isIdent(tokens[1])) {
      return ["ERR ARG"];
    }
    const art = query.findById(this.store, tokens[1]);
    if (art === null) {
      return ["ERR NOENT"];
    }
    const lines = ["OK GET " + art.aid];
    for (const row of query.detailLines(this.store, art)) {
      lines.push(row);
    }
    lines.push("END");
    return lines;
  }

  doBook(tokens) {
    if (tokens.length !== 3) {
      return ["ERR ARG"];
    }
    if (!parser.isIdent(tokens[1])) {
      return ["ERR ARG"];
    }
    const flag = parser.parseFlag(tokens[2]);
    if (flag === null) {
      return ["ERR ARG"];
    }
    return [mutations.setBookmark(this.store, this.hist, tokens[1], flag)];
  }

  doStats(tokens) {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    const lines = ["OK STATS"];
    for (const row of analytics.formatStats(this.store)) {
      lines.push(row);
    }
    lines.push("END");
    return lines;
  }
}

function runStream(text) {
  const engine = new Engine();
  const rawLines = text.split("\n");
  for (const raw of rawLines) {
    const tokens = parser.splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    const head = parser.parseUpper(tokens[0]);
    if (head === "QUIT" || head === "EOF") {
      break;
    }
    for (const line of engine.dispatch(tokens)) {
      console.log(line);
    }
  }
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  runStream(data);
}

main();

module.exports = { Engine, runStream };
