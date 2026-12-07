"""Stateful register/conjugate/update/remove operations."""
import domain
import lexer


class OperationEngine:
    """Applies validated mutations to a Registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self, action, before, lines):
        self.journal.record(action, before)
        return True, lines

    def register(self, pairs):
        """Create a record from exactly six fields."""
        try:
            lexer.require(pairs, ("id", "verb", "lang", "group", "stem", "irregular"))
            ident, lemma = pairs["id"], pairs["verb"]
            lang, group, stem = pairs["lang"], pairs["group"], pairs["stem"]
            irregular = lexer.parse_int(pairs, "irregular", 0, 1)
            if not lexer.valid_id(ident) or not lexer.valid_word(lemma):
                raise lexer.LexError("ARG")
            if not lexer.valid_word(stem, 1) or not domain.group_is_valid(lang, group):
                raise lexer.LexError("ARG")
            verb = domain.make_verb(ident, lemma, lang, group, stem, irregular, 0)
            before = self.registry.snapshot()
            if verb is None or not self.registry.add(verb):
                raise lexer.LexError("DUPLICATE")
            return self._commit("REGISTER", before, ["OK REGISTER id=" + ident])
        except lexer.LexError as error:
            return False, ["ERR " + error.code]

    def conjugate(self, pairs):
        """Drill one person and update integer mastery points."""
        try:
            lexer.require(pairs, ("id", "tense", "person"))
            ident, tense = pairs["id"], pairs["tense"]
            person = lexer.parse_int(pairs, "person", 1, 6)
            if not lexer.valid_id(ident) or tense not in domain.TENSES:
                raise lexer.LexError("ARG")
            verb = self.registry.get(ident)
            if verb is None:
                return False, ["ERR NOT_FOUND"]
            form = domain.conjugate(verb, tense, person)
            before = self.registry.snapshot()
            verb.score += domain.drill_gain(person, verb.irregular)
            verb.drills += 1
            line = "OK CONJ id={} form={} score={} mastery={}".format(
                ident, form, verb.score, domain.mastery(verb.score))
            return self._commit("CONJUGATE", before, [line])
        except lexer.LexError as error:
            return False, ["ERR " + error.code]

    def update(self, pairs):
        """Change one mutable field while preserving invariants."""
        try:
            lexer.require(pairs, ("id", "field", "value"))
            ident, field, value = pairs["id"], pairs["field"], pairs["value"]
            if field not in ("verb", "lang", "group", "stem", "irregular"):
                raise lexer.LexError("ARG")
            verb = self.registry.get(ident)
            if verb is None:
                return False, ["ERR NOT_FOUND"]
            if field in ("verb", "stem") and not lexer.valid_word(value, 2 if field == "verb" else 1):
                raise lexer.LexError("ARG")
            if field == "irregular":
                value = lexer.parse_int(pairs, "value", 0, 1)
            if field == "lang" or field == "group":
                lang = value if field == "lang" else verb.lang
                group = value if field == "group" else verb.group
                if not domain.group_is_valid(lang, group):
                    raise lexer.LexError("ARG")
            before = self.registry.snapshot()
            if field == "verb":
                verb.lemma = value
            elif field == "lang":
                verb.lang = value
            elif field == "group":
                verb.group = value
            elif field == "stem":
                verb.stem = value
            else:
                verb.irregular = value
            return self._commit("UPDATE", before, ["OK UPDATE id=" + ident])
        except lexer.LexError as error:
            return False, ["ERR " + error.code]

    def remove(self, pairs):
        """Delete one record and preserve its pre-image in the journal."""
        try:
            lexer.require(pairs, ("id",))
            ident = pairs["id"]
            if not lexer.valid_id(ident):
                raise lexer.LexError("ARG")
            if self.registry.get(ident) is None:
                return False, ["ERR NOT_FOUND"]
            before = self.registry.snapshot()
            self.registry.remove(ident)
            return self._commit("REMOVE", before, ["OK REMOVE id=" + ident])
        except lexer.LexError as error:
            return False, ["ERR " + error.code]
