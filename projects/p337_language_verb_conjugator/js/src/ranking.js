"use strict";

const { TENSES, PERSONS, findIndex } = require("./parser");

const ENDINGS = {
  ar: {
    pres: ["o", "as", "a", "amos", "ais", "an"],
    pret: ["e", "aste", "o", "amos", "asteis", "aron"],
    fut: ["e", "as", "a", "emos", "eis", "an"],
    impf: ["aba", "abas", "aba", "abamos", "abais", "aban"],
    subj: ["e", "es", "e", "emos", "eis", "en"],
  },
  er: {
    pres: ["o", "es", "e", "emos", "eis", "en"],
    pret: ["i", "iste", "io", "imos", "isteis", "ieron"],
    fut: ["e", "as", "a", "emos", "eis", "an"],
    impf: ["ia", "ias", "ia", "iamos", "iais", "ian"],
    subj: ["a", "as", "a", "amos", "ais", "an"],
  },
  ir: {
    pres: ["o", "es", "e", "imos", "is", "en"],
    pret: ["i", "iste", "io", "imos", "isteis", "ieron"],
    fut: ["e", "as", "a", "emos", "eis", "an"],
    impf: ["ia", "ias", "ia", "iamos", "iais", "ian"],
    subj: ["a", "as", "a", "amos", "ais", "an"],
  },
  irr: {
    pres: ["o", "es", "e", "imos", "is", "en"],
    pret: ["i", "iste", "o", "imos", "isteis", "ieron"],
    fut: ["e", "as", "a", "emos", "eis", "an"],
    impf: ["ia", "ias", "ia", "iamos", "iais", "ian"],
    subj: ["a", "as", "a", "amos", "ais", "an"],
  },
};

const GROUP_WEIGHT = { ar: 1, er: 2, ir: 3, irr: 5 };
const TENSE_WEIGHT = { pres: 1, pret: 2, fut: 3, impf: 4, subj: 5 };

function prefixOverlap(form, inf) {
  let limit = form.length;
  if (inf.length < limit) {
    limit = inf.length;
  }
  let idx = 0;
  while (idx < limit) {
    if (form[idx] !== inf[idx]) {
      break;
    }
    idx += 1;
  }
  return idx;
}

function conjugate(verb, tense, person) {
  const ti = findIndex(tense, TENSES);
  const pi = findIndex(person, PERSONS);
  if (ti < 0 || pi < 0) {
    return null;
  }
  const slot = ti * 6 + pi;
  if (verb.ovr[slot] !== "") {
    return verb.ovr[slot];
  }
  const base = tense === "fut" ? verb.inf : verb.stem;
  const tail = ENDINGS[verb.group][tense][pi];
  return base + tail;
}

function difficulty(verb, tense, person) {
  const form = conjugate(verb, tense, person);
  if (form === null) {
    return -1;
  }
  const ti = findIndex(tense, TENSES);
  const pi = findIndex(person, PERSONS);
  let score = 10 * form.length + 3 * prefixOverlap(form, verb.inf);
  score += GROUP_WEIGHT[verb.group] + 5 * TENSE_WEIGHT[tense];
  if (verb.ovr[ti * 6 + pi] !== "") {
    score += 7;
  }
  return score;
}

function rankVerbs(store, tense, person, k) {
  const rows = [];
  const verbs = store.allVerbs();
  for (let i = 0; i < verbs.length; i += 1) {
    const verb = verbs[i];
    const form = conjugate(verb, tense, person);
    if (form === null) {
      continue;
    }
    rows.push({ neg: -difficulty(verb, tense, person), form: form, vid: verb.vid });
  }
  rows.sort((a, b) => {
    if (a.neg !== b.neg) {
      return a.neg - b.neg;
    }
    if (a.form < b.form) {
      return -1;
    }
    if (a.form > b.form) {
      return 1;
    }
    if (a.vid < b.vid) {
      return -1;
    }
    if (a.vid > b.vid) {
      return 1;
    }
    return 0;
  });
  const trimmed = [];
  for (let i = 0; i < rows.length && i < k; i += 1) {
    trimmed.push({ vid: rows[i].vid, score: -rows[i].neg, form: rows[i].form });
  }
  return trimmed;
}

module.exports = {
  ENDINGS, GROUP_WEIGHT, TENSE_WEIGHT, prefixOverlap, conjugate, difficulty, rankVerbs,
};
