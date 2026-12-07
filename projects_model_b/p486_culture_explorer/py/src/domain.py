"""Culture catalog entities, enumerations, and invariant checks."""
MEDIA = ("book", "music", "art", "film")
MIN_YEAR = 1000
MAX_YEAR = 2100
MIN_SCORE = 0
MAX_SCORE = 100

class CultureItem:
    """One curated cultural work."""
    def __init__(self, item_id, title, medium, culture, year, score):
        self.id = item_id
        self.title = title
        self.medium = medium
        self.culture = culture
        self.year = year
        self.score = score

    def as_dict(self):
        """Return the serializable field mapping."""
        return {"id": self.id, "title": self.title, "medium": self.medium,
                "culture": self.culture, "year": self.year, "score": self.score}

    def line(self):
        """Render the canonical pipe-delimited record form."""
        return "ITEM {}|{}|{}|{}|{}|{}".format(self.id, self.title, self.medium,
            self.culture, self.year, self.score)

def medium_ok(value):
    """Check membership in the supported medium enumeration."""
    return value in MEDIA

def parse_entity(args):
    """Decode and validate the six REGISTER fields; None means bad input."""
    if len(args) != 6:
        return None
    item_id, title, medium, culture, tok_year, tok_score = args
    year = int(tok_year) if tok_year.isdigit() else None
    score = int(tok_score) if tok_score.isdigit() else None
    if year is None or score is None or not (MIN_YEAR <= year <= MAX_YEAR):
        return None
    if not (MIN_SCORE <= score <= MAX_SCORE) or not medium_ok(medium):
        return None
    if not title or not culture:
        return None
    return CultureItem(item_id, title, medium, culture, year, score)
