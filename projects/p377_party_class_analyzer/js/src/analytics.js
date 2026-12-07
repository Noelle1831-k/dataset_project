"use strict";

const { ROLES, ROLE_BONUS } = require("./parser");
const { classScore } = require("./ranking");
const { selectByRole } = require("./query");

function verdictFor(score) {
  if (score >= 2500) {
    return "ELITE";
  }
  if (score >= 1600) {
    return "STRONG";
  }
  if (score >= 800) {
    return "BALANCED";
  }
  if (score >= 300) {
    return "WEAK";
  }
  return "FRAGILE";
}

function evaluate(store) {
  const members = store.partyMembers();
  const count = members.length;
  if (count === 0) {
    return "EVAL score=0 coverage=0/5 balance=0 verdict=EMPTY";
  }
  const roles = new Set();
  let total = 0;
  let sumAtk = 0;
  let sumDfn = 0;
  let sumUtil = 0;
  for (const item of members) {
    roles.add(item.role);
    total += classScore(item);
    sumAtk += item.atk;
    sumDfn += item.dfn;
    sumUtil += item.util;
  }
  const coverage = roles.size;
  let penalty = 0;
  if (!roles.has("tank")) {
    penalty += 40;
  }
  if (!roles.has("healer")) {
    penalty += 40;
  }
  const means = [
    Math.floor(sumAtk / count),
    Math.floor(sumDfn / count),
    Math.floor(sumUtil / count),
  ];
  const spread = Math.max(...means) - Math.min(...means);
  let balance = 1000 - spread * 5;
  if (balance < 0) {
    balance = 0;
  }
  let score = total + coverage * 50 + Math.floor(balance / 10) - penalty;
  if (score < 0) {
    score = 0;
  }
  return `EVAL score=${score} coverage=${coverage}/5 balance=${balance} verdict=${verdictFor(score)}`;
}

function stats(store) {
  const items = store.classes;
  const count = items.length;
  const head = `STATS classes=${count} party=${store.partySize()} cap=${store.cap}`;
  if (count === 0) {
    return `${head} mean_atk=0 mean_def=0 mean_util=0 median_score=0 top_role=NONE`;
  }
  let sumAtk = 0;
  let sumDfn = 0;
  let sumUtil = 0;
  const scores = [];
  for (const item of items) {
    sumAtk += item.atk;
    sumDfn += item.dfn;
    sumUtil += item.util;
    scores.push(classScore(item));
  }
  scores.sort((left, right) => left - right);
  const median = scores[Math.floor((count - 1) / 2)];
  let bestRole = "NONE";
  let bestMean = -1;
  const ordered = ROLES.slice().sort();
  for (const role of ordered) {
    const roleItems = selectByRole(items, role);
    if (roleItems.length === 0) {
      continue;
    }
    let roleTotal = 0;
    for (const item of roleItems) {
      roleTotal += classScore(item);
    }
    const mean = Math.floor(roleTotal / roleItems.length);
    if (mean > bestMean) {
      bestMean = mean;
      bestRole = role;
    }
  }
  return `${head} mean_atk=${Math.floor(sumAtk / count)} mean_def=${Math.floor(sumDfn / count)} mean_util=${Math.floor(sumUtil / count)} median_score=${median} top_role=${bestRole}`;
}

module.exports = { verdictFor, evaluate, stats };
