"use strict";

const LANGUAGES = ["C", "CPP", "PY", "JS", "GO", "RS", "JAVA", "TS", "OTHER"];
const FIELDS = ["loc", "comments", "blanks", "deps"];
const STATUSES = ["EMPTY", "SMALL", "MEDIUM", "LARGE"];
const LIMIT = 1000000;
const CAPACITY = 512;

function statusFor(loc) {
  if (loc === 0) return "EMPTY";
  if (loc <= 500) return "SMALL";
  if (loc <= 2000) return "MEDIUM";
  return "LARGE";
}

function densityFor(loc, total) {
  return total <= 0 ? 0 : Math.floor((loc * 10000) / total);
}

function normalizeLang(raw) {
  const lang = raw.toUpperCase();
  return LANGUAGES.includes(lang) ? lang : null;
}

function moduleTotal(module) {
  return module.loc + module.comments + module.blanks;
}

function moduleDensity(module) {
  return densityFor(module.loc, moduleTotal(module));
}

function buildModule(id, lang, values) {
  const normalized = normalizeLang(lang);
  if (normalized === null) return null;
  for (const field of FIELDS) {
    const value = values[field];
    if (!Number.isInteger(value) || value < 0 || value > LIMIT) return null;
  }
  return {
    id,
    lang: normalized,
    loc: values.loc,
    comments: values.comments,
    blanks: values.blanks,
    deps: values.deps,
  };
}

module.exports = {
  LANGUAGES,
  FIELDS,
  STATUSES,
  LIMIT,
  CAPACITY,
  statusFor,
  densityFor,
  normalizeLang,
  moduleTotal,
  moduleDensity,
  buildModule,
};
