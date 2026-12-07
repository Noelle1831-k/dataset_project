"""Summary entities, protocol status codes and field invariants."""

from dataclasses import dataclass

OK = 0
ERR_SYNTAX = 1
ERR_ARG = 2
ERR_CMD = 3
ERR_DUP = 4
ERR_NOTFOUND = 5
ERR_EMPTY = 6
ERR_FULL = 7

CODE_TEXT = {
    ERR_SYNTAX: "SYNTAX",
    ERR_ARG: "ARG",
    ERR_CMD: "CMD",
    ERR_DUP: "DUP",
    ERR_NOTFOUND: "NOTFOUND",
    ERR_EMPTY: "EMPTY",
    ERR_FULL: "FULL",
}

ID_MAX = 32
TITLE_MAX = 48
CATEGORY_MAX = 20
PAGES_MIN, PAGES_MAX = 1, 5000
RATING_MIN, RATING_MAX = 0, 10000
MINUTES_MIN, MINUTES_MAX = 1, 1440


def code_text(code):
    """Map an integer status code to its wire token."""
    return CODE_TEXT.get(code, "ARG")


def valid_word(text, limit, allow_punct):
    """Check length and printable ASCII for a rendered field."""
    if not text or len(text) > limit:
        return False
    for ch in text:
        if ord(ch) < 33 or ord(ch) > 126 or ch == "=":
            return False
        if not allow_punct and not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def valid_id(text):
    """Identifier words carry only letters, digits, underscore and dash."""
    return valid_word(text, ID_MAX, False)


@dataclass
class Summary:
    """One catalogued non-fiction summary."""

    sid: str
    title: str
    category: str
    pages: int
    rating: int
    minutes: int

    def snapshot(self):
        """Immutable tuple used by the undo journal."""
        return (self.sid, self.title, self.category,
                self.pages, self.rating, self.minutes)

    def changed(self, updates):
        """Return a new Summary with the requested fields replaced."""
        data = {
            "title": self.title,
            "category": self.category,
            "pages": self.pages,
            "rating": self.rating,
            "minutes": self.minutes,
        }
        for key, value in updates.items():
            data[key] = value
        return Summary(self.sid, data["title"], data["category"],
                       data["pages"], data["rating"], data["minutes"])


def restore(snapshot):
    """Rebuild a Summary from a journal snapshot tuple."""
    return Summary(snapshot[0], snapshot[1], snapshot[2],
                   snapshot[3], snapshot[4], snapshot[5])
