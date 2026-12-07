"use strict";

const domain = require("./domain");
const { LexError, parseInteger, validId, hasKey } = require("./lexer");

function createSearch(registry) {
  function common(pairs, extra) {
    const allowed = new Set(["mode", "lang", "group", "irregular", "min_score", ...extra]);
    for (const key of Object.keys(pairs)) {
      if (!allowed.has(key)) throw new LexError("ARG");
    }
    const lang = hasKey(pairs, "lang") ? pairs.lang : undefined;
    const group = hasKey(pairs, "group") ? pairs.group : undefined;
    if (lang !== undefined && !Object.prototype.hasOwnProperty.call(domain.LANG_GROUPS, lang)) {
      throw new LexError("ARG");
    }
    if (group !== undefined && lang !== undefined && !domain.groupIsValid(lang, group)) {
      throw new LexError("ARG");
    }
    return { lang, group };
  }

  function filter(pairs) {
    const { lang, group } = common(pairs, []);
    const irregular = hasKey(pairs, "irregular") ? parseInteger(pairs, "irregular", 0, 1) : undefined;
    const minimum = hasKey(pairs, "min_score") ? parseInteger(pairs, "min_score", 0, 100000) : undefined;
    const matches = [];
    for (const verb of registry.values()) {
      if (lang !== undefined && verb.lang !== lang) continue;
      if (group !== undefined && verb.group !== group) continue;
      if (irregular !== undefined && verb.irregular !== irregular) continue;
      if (minimum !== undefined && verb.score < minimum) continue;
      matches.push(verb.ident);
    }
    matches.sort();
    return [`OK FILTER n=${matches.length} ids=${matches.join(",")}`];
  }

  function rank(pairs) {
    const { lang, group } = common(pairs, ["k"]);
    if (!hasKey(pairs, "k")) throw new LexError("ARG");
    const k = parseInteger(pairs, "k", 1, 50);
    const candidates = registry.values().filter((verb) =>
      (lang === undefined || verb.lang === lang) && (group === undefined || verb.group === group));
    candidates.sort((left, right) => {
      if (left.score !== right.score) return right.score - left.score;
      return left.ident < right.ident ? -1 : 1;
    });
    const chosen = candidates.slice(0, k);
    return [`OK RANK n=${chosen.length} ids=${chosen.map((verb) => verb.ident).join(",")}`];
  }

  function view(pairs) {
    common(pairs, ["id", "tense"]);
    const ident = hasKey(pairs, "id") ? pairs.id : undefined;
    if (ident === undefined || !validId(ident)) throw new LexError("ARG");
    const tense = hasKey(pairs, "tense") ? pairs.tense : "PRESENT";
    if (!domain.TENSES.includes(tense)) throw new LexError("ARG");
    const verb = registry.get(ident);
    if (verb === undefined) return ["ERR NOT_FOUND"];
    const lines = [`OK VIEW id=${verb.ident} verb=${verb.lemma} lang=${verb.lang} group=${verb.group} mastery=${domain.mastery(verb.score)}`];
    for (let person = 1; person <= 6; person += 1) {
      lines.push(`FORM person=${person} tense=${tense} value=${domain.conjugate(verb, tense, person)}`);
    }
    return lines;
  }

  function handle(pairs) {
    const mode = hasKey(pairs, "mode") ? pairs.mode : undefined;
    try {
      if (mode === "filter") return filter(pairs);
      if (mode === "rank") return rank(pairs);
      if (mode === "view") return view(pairs);
      return ["ERR ARG"];
    } catch (error) {
      if (error instanceof LexError) return ["ERR " + error.code];
      throw error;
    }
  }

  return { handle };
}

module.exports = { createSearch };
