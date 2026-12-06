"use strict";

const { GROUPS } = require("./parser");

function collected(store, lang) {
  const verbs = store.allVerbs();
  if (lang === "*") {
    return verbs;
  }
  const kept = [];
  for (let i = 0; i < verbs.length; i += 1) {
    if (verbs[i].lang === lang) {
      kept.push(verbs[i]);
    }
  }
  return kept;
}

function countLangs(store, verbs, lang) {
  if (lang === "*") {
    return store.langIds().length;
  }
  return verbs.length > 0 ? 1 : 0;
}

function countGroups(verbs) {
  const tally = new Array(GROUPS.length).fill(0);
  for (let i = 0; i < verbs.length; i += 1) {
    let idx = 0;
    while (idx < GROUPS.length) {
      if (GROUPS[idx] === verbs[i].group) {
        tally[idx] += 1;
        break;
      }
      idx += 1;
    }
  }
  return tally;
}

function countOverrides(verbs) {
  let total = 0;
  for (let i = 0; i < verbs.length; i += 1) {
    const cells = verbs[i].ovr;
    for (let j = 0; j < cells.length; j += 1) {
      if (cells[j] !== "") {
        total += 1;
      }
    }
  }
  return total;
}

function lengthSummary(verbs) {
  if (verbs.length === 0) {
    return [0, 0, 0, 0];
  }
  const lengths = verbs.map((verb) => verb.inf.length);
  lengths.sort((a, b) => a - b);
  let total = 0;
  for (let i = 0; i < lengths.length; i += 1) {
    total += lengths[i];
  }
  const mean = Math.floor(total / lengths.length);
  const low = lengths[0];
  const high = lengths[lengths.length - 1];
  const median = lengths[Math.floor((lengths.length - 1) / 2)];
  return [mean, low, high, median];
}

function render(store, lang) {
  const verbs = collected(store, lang);
  const tally = countGroups(verbs);
  const lens = lengthSummary(verbs);
  return [
    "VERBS " + verbs.length,
    "LANGS " + countLangs(store, verbs, lang),
    "GROUPS " + tally[0] + " " + tally[1] + " " + tally[2] + " " + tally[3],
    "FORMS " + countOverrides(verbs),
    "LEN " + lens[0] + " " + lens[1] + " " + lens[2] + " " + lens[3],
  ];
}

module.exports = {
  collected, countLangs, countGroups, countOverrides, lengthSummary, render,
};
