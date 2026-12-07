"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const mutations = require("./mutations");
const { History } = require("./history");
const ranking = require("./ranking");
const analytics = require("./analytics");

const MAX_CARDS = storeModule.MAX_CARDS;

function cmdAdd(store, hist, tokens) {
  if (tokens.length < 7) {
    return ["ERR SYNTAX"];
  }
  const cid = parser.parseId(tokens[1]);
  const category = parser.parseCategory(tokens[2]);
  const difficulty = parser.parseRange(tokens[3], 1, 5);
  const minutes = parser.parseRange(tokens[4], 1, 1440);
  const score = parser.parseRange(tokens[5], 0, 100);
  const title = parser.joinTitle(tokens, 6);
  if (cid === null || category === null) {
    return ["ERR ARG"];
  }
  if (difficulty === null || minutes === null || score === null) {
    return ["ERR ARG"];
  }
  if (!mutations.validateTitle(title)) {
    return ["ERR ARG"];
  }
  if (store.find(cid) !== null) {
    return ["ERR DUP"];
  }
  if (store.count() >= MAX_CARDS) {
    return ["ERR CAP"];
  }
  hist.push(store.cards);
  const res = mutations.addCard(store, cid, category, difficulty,
    minutes, score, title);
  return [res];
}

function cmdUpd(store, hist, tokens) {
  if (tokens.length < 5) {
    return ["ERR SYNTAX"];
  }
  const cid = parser.parseId(tokens[1]);
  const difficulty = parser.parseRange(tokens[2], 1, 5);
  const minutes = parser.parseRange(tokens[3], 1, 1440);
  const score = parser.parseRange(tokens[4], 0, 100);
  if (cid === null || difficulty === null) {
    return ["ERR ARG"];
  }
  if (minutes === null || score === null) {
    return ["ERR ARG"];
  }
  let title = null;
  if (tokens.length >= 6) {
    title = parser.joinTitle(tokens, 5);
    if (!mutations.validateTitle(title)) {
      return ["ERR ARG"];
    }
  }
  if (store.find(cid) === null) {
    return ["ERR MISSING"];
  }
  hist.push(store.cards);
  const res = mutations.updateCard(store, cid, difficulty, minutes,
    score, title);
  return [res];
}

function cmdDel(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const cid = parser.parseId(tokens[1]);
  if (cid === null) {
    return ["ERR ARG"];
  }
  if (store.find(cid) === null) {
    return ["ERR MISSING"];
  }
  hist.push(store.cards);
  return [mutations.deleteCard(store, cid)];
}

function cmdTop(store, hist, tokens) {
  if (tokens.length < 3 || tokens.length > 4) {
    return ["ERR SYNTAX"];
  }
  const k = parser.parseRange(tokens[1], 1, ranking.K_LIMIT);
  if (k === null) {
    return ["ERR ARG"];
  }
  let category = tokens[2];
  if (category !== "*") {
    category = parser.parseCategory(category);
    if (category === null) {
      return ["ERR ARG"];
    }
  }
  let minScore = 0;
  if (tokens.length === 4) {
    minScore = parser.parseRange(tokens[3], 0, 100);
    if (minScore === null) {
      return ["ERR ARG"];
    }
  }
  const picked = ranking.topCards(store, k, category, minScore);
  const lines = ["TOP " + String(picked.length)];
  let pos = 1;
  for (const card of picked) {
    lines.push("CARD " + String(pos) + " " + card.cid + " " +
      String(card.score) + " " + String(card.minutes) + " " + card.category);
    pos += 1;
  }
  return lines;
}

function cmdPlan(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const budget = parser.parseRange(tokens[1], 1, 100000);
  if (budget === null) {
    return ["ERR ARG"];
  }
  const plan = ranking.buildPlan(store, budget);
  const lines = ["PLAN " + String(plan.used) + " " + String(plan.total) +
    " " + String(plan.picks.length)];
  for (const card of plan.picks) {
    lines.push("PICK " + card.cid + " " + String(card.minutes) +
      " " + String(card.score));
  }
  return lines;
}

function cmdStats(store, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  return analytics.renderStats(store);
}

function cmdUndo(store, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const snapshot = hist.pop();
  if (snapshot === null) {
    return ["ERR EMPTY"];
  }
  store.restore(snapshot);
  return ["OK UNDO " + String(store.count())];
}

function dispatch(store, hist, tokens) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    return cmdAdd(store, hist, tokens);
  }
  if (cmd === "UPD") {
    return cmdUpd(store, hist, tokens);
  }
  if (cmd === "DEL") {
    return cmdDel(store, hist, tokens);
  }
  if (cmd === "TOP") {
    return cmdTop(store, hist, tokens);
  }
  if (cmd === "PLAN") {
    return cmdPlan(store, hist, tokens);
  }
  if (cmd === "STATS") {
    return cmdStats(store, hist, tokens);
  }
  if (cmd === "UNDO") {
    return cmdUndo(store, hist, tokens);
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new storeModule.Store();
  const hist = new History();
  const lines = text.split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const produced = dispatch(store, hist, tokens);
    for (const out of produced) {
      output.push(out);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

const text = fs.readFileSync(0, "utf8");
run(text);
