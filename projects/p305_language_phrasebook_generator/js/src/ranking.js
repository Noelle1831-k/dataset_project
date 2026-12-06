"use strict";

const { CATEGORIES, parseGoal, parseInteger } = require("./parser");
const { compareIds } = require("./store");

const WEIGHTS = {
  travel: [30, 25, 25, 15, 20, 5],
  fluency: [12, 14, 10, 11, 9, 20],
  business: [20, 15, 5, 10, 5, 30],
  exam: [15, 18, 12, 10, 8, 25],
};

function scoreOf(rec, goal) {
  const slot = CATEGORIES.indexOf(rec.cat);
  const weight = WEIGHTS[goal][slot];
  return weight * 10 + rec.mastery * 3 + rec.level * 7;
}

function ordered(store, goal) {
  const scored = [];
  const ids = store.idsSorted();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    scored.push({ score: scoreOf(rec, goal), rec });
  }
  scored.sort(function (a, b) {
    if (b.score !== a.score) {
      return b.score - a.score;
    }
    return compareIds(a.rec.id, b.rec.id);
  });
  return scored;
}

function doRank(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const k = parseInteger(args[0]);
  if (k === null || k < 0) {
    return ["ERR ARG"];
  }
  const goal = parseGoal(args[1]);
  if (goal === null) {
    return ["ERR GOAL"];
  }
  const cands = ordered(store, goal);
  const limit = k < cands.length ? k : cands.length;
  const out = ["CNT " + limit];
  let pos = 0;
  while (pos < limit) {
    const rec = cands[pos].rec;
    out.push(pos + 1 + " " + rec.id + " " + cands[pos].score);
    pos += 1;
  }
  return out;
}

function doPlan(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const goal = parseGoal(args[0]);
  if (goal === null) {
    return ["ERR GOAL"];
  }
  const budget = parseInteger(args[1]);
  if (budget === null || budget < 0) {
    return ["ERR ARG"];
  }
  const cands = ordered(store, goal);
  const picked = [];
  let cost = 0;
  let score = 0;
  let index = 0;
  while (index < cands.length) {
    if (cost >= budget) {
      break;
    }
    const current = cands[index].score;
    const rec = cands[index].rec;
    index += 1;
    const step = rec.cost();
    if (cost + step > budget) {
      continue;
    }
    cost += step;
    score += current;
    picked.push(rec.id);
  }
  const out = ["PLAN " + picked.length + " " + cost + " " + score];
  for (let i = 0; i < picked.length; i += 1) {
    out.push(picked[i]);
  }
  return out;
}

module.exports = { WEIGHTS, scoreOf, ordered, doRank, doPlan };
