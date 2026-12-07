"use strict";

const LANG_GROUPS = { es: ["ar", "er", "ir"], fr: ["er", "ir", "re"] };
const TENSES = ["PRESENT", "PAST"];
const ENDINGS = {
  "es|PRESENT|ar": ["o", "as", "a", "amos", "ais", "an"],
  "es|PRESENT|er": ["o", "es", "e", "emos", "eis", "en"],
  "es|PRESENT|ir": ["o", "es", "e", "imos", "is", "en"],
  "es|PAST|ar": ["e", "aste", "o", "amos", "asteis", "aron"],
  "es|PAST|er": ["i", "iste", "io", "imos", "isteis", "ieron"],
  "es|PAST|ir": ["i", "iste", "io", "imos", "isteis", "ieron"],
  "fr|PRESENT|er": ["e", "es", "e", "ons", "ez", "ent"],
  "fr|PRESENT|ir": ["is", "is", "it", "issons", "issez", "issent"],
  "fr|PRESENT|re": ["s", "s", "", "ons", "ez", "ent"],
  "fr|PAST|er": ["ai", "as", "a", "ames", "ates", "erent"],
  "fr|PAST|ir": ["is", "is", "it", "imes", "ites", "irent"],
  "fr|PAST|re": ["is", "is", "it", "imes", "ites", "irent"],
};

function groupIsValid(lang, group) {
  return Object.prototype.hasOwnProperty.call(LANG_GROUPS, lang) &&
    LANG_GROUPS[lang].includes(group);
}

function createVerb(ident, lemma, lang, group, stem, irregular, seq = 0) {
  return { ident, lemma, lang, group, stem, irregular, score: 0, drills: 0, seq };
}

function cloneVerb(verb) {
  return { ...verb };
}

function mastery(score) {
  if (score >= 400) return "mastered";
  if (score >= 200) return "learning";
  return "new";
}

function suffix(lang, tense, group, person) {
  return ENDINGS[`${lang}|${tense}|${group}`][person - 1];
}

function conjugate(verb, tense, person) {
  return verb.stem + suffix(verb.lang, tense, verb.group, person);
}

function drillGain(person, irregular) {
  return 120 - 15 * Math.abs(person - 3) + (irregular ? 20 : 0);
}

module.exports = {
  LANG_GROUPS, TENSES, groupIsValid, createVerb, cloneVerb, mastery, suffix, conjugate, drillGain,
};
