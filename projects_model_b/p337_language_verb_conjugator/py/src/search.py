"""Predicate search, conjugation views and top-K ranking."""
import domain
import lexer


class SearchService:
    """Read-only queries over the live registry."""

    def __init__(self, registry):
        self.registry = registry

    def _common(self, pairs, extra):
        allowed = {"mode", "lang", "group", "irregular", "min_score"}
        allowed.update(extra)
        if any(key not in allowed for key in pairs):
            raise lexer.LexError("ARG")
        lang = pairs.get("lang")
        group = pairs.get("group")
        if lang is not None and lang not in domain.LANG_GROUPS:
            raise lexer.LexError("ARG")
        if group is not None and lang is not None and not domain.group_is_valid(lang, group):
            raise lexer.LexError("ARG")
        return lang, group

    def _filter(self, pairs):
        lang, group = self._common(pairs, ())
        irregular = lexer.parse_int(pairs, "irregular", 0, 1) if "irregular" in pairs else None
        minimum = lexer.parse_int(pairs, "min_score", 0, 100000) if "min_score" in pairs else None
        matches = []
        for verb in self.registry.records.values():
            if lang is not None and verb.lang != lang:
                continue
            if group is not None and verb.group != group:
                continue
            if irregular is not None and verb.irregular != irregular:
                continue
            if minimum is not None and verb.score < minimum:
                continue
            matches.append(verb.ident)
        matches.sort()
        return ["OK FILTER n={} ids={}".format(len(matches), ",".join(matches))]

    def _rank(self, pairs):
        lang, group = self._common(pairs, ("k",))
        if "k" not in pairs:
            raise lexer.LexError("ARG")
        k = lexer.parse_int(pairs, "k", 1, 50)
        candidates = [verb for verb in self.registry.records.values()
                      if (lang is None or verb.lang == lang)
                      and (group is None or verb.group == group)]
        candidates.sort(key=lambda verb: (-verb.score, verb.ident))
        chosen = candidates[:k]
        return ["OK RANK n={} ids={}".format(
            len(chosen), ",".join(verb.ident for verb in chosen))]

    def _view(self, pairs):
        self._common(pairs, ("id", "tense"))
        ident = pairs.get("id")
        if ident is None or not lexer.valid_id(ident):
            raise lexer.LexError("ARG")
        tense = pairs.get("tense", "PRESENT")
        if tense not in domain.TENSES:
            raise lexer.LexError("ARG")
        verb = self.registry.get(ident)
        if verb is None:
            return ["ERR NOT_FOUND"]
        lines = ["OK VIEW id={} verb={} lang={} group={} mastery={}".format(
            verb.ident, verb.lemma, verb.lang, verb.group, domain.mastery(verb.score))]
        for person in range(1, 7):
            lines.append("FORM person={} tense={} value={}".format(
                person, tense, domain.conjugate(verb, tense, person)))
        return lines

    def handle(self, pairs):
        """Dispatch a SEARCH mode or emit a syntax error."""
        mode = pairs.get("mode")
        try:
            if mode == "filter":
                return self._filter(pairs)
            if mode == "rank":
                return self._rank(pairs)
            if mode == "view":
                return self._view(pairs)
            return ["ERR ARG"]
        except lexer.LexError as error:
            return ["ERR " + error.code]
