"use strict";

const { conjugate } = require("./ranking");

function matchPrefix(text, prefix) {
  if (prefix === "") {
    return true;
  }
  if (prefix.length > text.length) {
    return false;
  }
  for (let idx = 0; idx < prefix.length; idx += 1) {
    if (text[idx] !== prefix[idx]) {
      return false;
    }
  }
  return true;
}

function select(store, lang, group, prefix) {
  const picked = [];
  const verbs = store.allVerbs();
  for (let i = 0; i < verbs.length; i += 1) {
    const verb = verbs[i];
    if (lang !== "*" && verb.lang !== lang) {
      continue;
    }
    if (group !== "*" && verb.group !== group) {
      continue;
    }
    if (!matchPrefix(verb.inf, prefix)) {
      continue;
    }
    picked.push(verb);
  }
  picked.sort((a, b) => {
    if (a.inf < b.inf) {
      return -1;
    }
    if (a.inf > b.inf) {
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
  return picked;
}

function resolveForm(verb, tense, person) {
  return conjugate(verb, tense, person);
}

function slotUsed(verb, ti, pi) {
  const slot = ti * 6 + pi;
  if (slot < 0 || slot >= verb.ovr.length) {
    return false;
  }
  return verb.ovr[slot] !== "";
}

function scanByLang(store, lang) {
  const out = [];
  const verbs = store.allVerbs();
  for (let i = 0; i < verbs.length; i += 1) {
    if (verbs[i].lang === lang) {
      out.push(verbs[i]);
    }
  }
  return out;
}

module.exports = { matchPrefix, select, resolveForm, slotUsed, scanByLang };
