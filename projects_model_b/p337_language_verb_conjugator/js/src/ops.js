"use strict";

const domain = require("./domain");
const { LexError, requireKeys, parseInteger, validId, validWord } = require("./lexer");

function createOperationEngine(registry, journal) {
  function commit(action, before, lines) {
    journal.record(action, before);
    return { ok: true, lines };
  }

  function failed(error) {
    if (error instanceof LexError) return { ok: false, lines: ["ERR " + error.code] };
    throw error;
  }

  function register(pairs) {
    try {
      requireKeys(pairs, ["id", "verb", "lang", "group", "stem", "irregular"]);
      const ident = pairs.id;
      const lemma = pairs.verb;
      const lang = pairs.lang;
      const group = pairs.group;
      const stem = pairs.stem;
      const irregular = parseInteger(pairs, "irregular", 0, 1);
      if (!validId(ident) || !validWord(lemma) || !validWord(stem, 1) ||
          !domain.groupIsValid(lang, group)) {
        throw new LexError("ARG");
      }
      const before = registry.snapshot();
      if (!registry.add(domain.createVerb(ident, lemma, lang, group, stem, irregular))) {
        throw new LexError("DUPLICATE");
      }
      return commit("REGISTER", before, ["OK REGISTER id=" + ident]);
    } catch (error) {
      return failed(error);
    }
  }

  function conjugate(pairs) {
    try {
      requireKeys(pairs, ["id", "tense", "person"]);
      const ident = pairs.id;
      const tense = pairs.tense;
      const person = parseInteger(pairs, "person", 1, 6);
      if (!validId(ident) || !domain.TENSES.includes(tense)) throw new LexError("ARG");
      const verb = registry.get(ident);
      if (verb === undefined) return { ok: false, lines: ["ERR NOT_FOUND"] };
      const form = domain.conjugate(verb, tense, person);
      const before = registry.snapshot();
      verb.score += domain.drillGain(person, verb.irregular);
      verb.drills += 1;
      const line = `OK CONJ id=${ident} form=${form} score=${verb.score} mastery=${domain.mastery(verb.score)}`;
      return commit("CONJUGATE", before, [line]);
    } catch (error) {
      return failed(error);
    }
  }

  function update(pairs) {
    try {
      requireKeys(pairs, ["id", "field", "value"]);
      const ident = pairs.id;
      const field = pairs.field;
      let value = pairs.value;
      if (!["verb", "lang", "group", "stem", "irregular"].includes(field)) {
        throw new LexError("ARG");
      }
      const verb = registry.get(ident);
      if (verb === undefined) return { ok: false, lines: ["ERR NOT_FOUND"] };
      if ((field === "verb" || field === "stem") &&
          !validWord(value, field === "verb" ? 2 : 1)) throw new LexError("ARG");
      if (field === "irregular") value = parseInteger(pairs, "value", 0, 1);
      if (field === "lang" || field === "group") {
        const lang = field === "lang" ? value : verb.lang;
        const group = field === "group" ? value : verb.group;
        if (!domain.groupIsValid(lang, group)) throw new LexError("ARG");
      }
      const before = registry.snapshot();
      if (field === "verb") verb.lemma = value;
      else if (field === "lang") verb.lang = value;
      else if (field === "group") verb.group = value;
      else if (field === "stem") verb.stem = value;
      else verb.irregular = value;
      return commit("UPDATE", before, ["OK UPDATE id=" + ident]);
    } catch (error) {
      return failed(error);
    }
  }

  function remove(pairs) {
    try {
      requireKeys(pairs, ["id"]);
      const ident = pairs.id;
      if (!validId(ident)) throw new LexError("ARG");
      if (registry.get(ident) === undefined) return { ok: false, lines: ["ERR NOT_FOUND"] };
      const before = registry.snapshot();
      registry.remove(ident);
      return commit("REMOVE", before, ["OK REMOVE id=" + ident]);
    } catch (error) {
      return failed(error);
    }
  }

  return { register, conjugate, update, remove };
}

module.exports = { createOperationEngine };
