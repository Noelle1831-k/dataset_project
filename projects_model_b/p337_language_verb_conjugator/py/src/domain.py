"""Verb entities, conjugation tables and domain invariants."""
from dataclasses import dataclass

LANG_GROUPS = {"es": ("ar", "er", "ir"), "fr": ("er", "ir", "re")}
TENSES = ("PRESENT", "PAST")
ENDINGS = {
    ("es", "PRESENT", "ar"): ("o", "as", "a", "amos", "ais", "an"),
    ("es", "PRESENT", "er"): ("o", "es", "e", "emos", "eis", "en"),
    ("es", "PRESENT", "ir"): ("o", "es", "e", "imos", "is", "en"),
    ("es", "PAST", "ar"): ("e", "aste", "o", "amos", "asteis", "aron"),
    ("es", "PAST", "er"): ("i", "iste", "io", "imos", "isteis", "ieron"),
    ("es", "PAST", "ir"): ("i", "iste", "io", "imos", "isteis", "ieron"),
    ("fr", "PRESENT", "er"): ("e", "es", "e", "ons", "ez", "ent"),
    ("fr", "PRESENT", "ir"): ("is", "is", "it", "issons", "issez", "issent"),
    ("fr", "PRESENT", "re"): ("s", "s", "", "ons", "ez", "ent"),
    ("fr", "PAST", "er"): ("ai", "as", "a", "ames", "ates", "erent"),
    ("fr", "PAST", "ir"): ("is", "is", "it", "imes", "ites", "irent"),
    ("fr", "PAST", "re"): ("is", "is", "it", "imes", "ites", "irent"),
}


@dataclass
class Verb:
    """A registry record with accumulated drill statistics."""
    ident: str
    lemma: str
    lang: str
    group: str
    stem: str
    irregular: int = 0
    score: int = 0
    drills: int = 0
    seq: int = 0

    def copy(self):
        """Return an independent snapshot value."""
        return Verb(self.ident, self.lemma, self.lang, self.group, self.stem,
                    self.irregular, self.score, self.drills, self.seq)


def group_is_valid(lang, group):
    """Check a language/group pair against the supported inventory."""
    return lang in LANG_GROUPS and group in LANG_GROUPS[lang]


def make_verb(ident, lemma, lang, group, stem, irregular, seq):
    """Build a checked entity or return None."""
    if not group_is_valid(lang, group):
        return None
    return Verb(ident, lemma, lang, group, stem, irregular, 0, 0, seq)


def mastery(score):
    """Map an integer score to a stable mastery band."""
    if score >= 400:
        return "mastered"
    if score >= 200:
        return "learning"
    return "new"


def suffix(lang, tense, group, person):
    """Return the six-person ending table entry."""
    return ENDINGS[(lang, tense, group)][person - 1]


def conjugate(verb, tense, person):
    """Apply the regular ending to the stored stem."""
    return verb.stem + suffix(verb.lang, tense, verb.group, person)


def drill_gain(person, irregular):
    """Integer-only score increment; person three is the anchor."""
    return 120 - 15 * abs(person - 3) + (20 if irregular else 0)
