"""Trend entities, constants and invariant checks."""

from dataclasses import dataclass, replace

from lexer import parse_enum, parse_int

CATEGORIES = {"politics", "sports", "entertainment", "technology", "health", "business"}
TRACK_FIELDS = {"id", "topic", "category", "sentiment", "reach", "engagement"}
UPDATE_FIELDS = {"id", "topic", "category", "sentiment", "reach", "engagement"}
MAX_ITEMS = 500


def valid_word(text, limit, extra):
    """Validate a compact ASCII identifier or topic."""
    if not text or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in extra)):
            return False
    return True


@dataclass(frozen=True)
class Trend:
    """One tracked news trend record."""

    id: str
    topic: str
    category: str
    sentiment: int
    reach: int
    engagement: int

    def score(self):
        """Integer trend score; sentiment is normalized to 0..200."""
        weighted = (self.reach * 7 + self.engagement * 3) // 10
        return weighted + (self.sentiment + 100) * 50


def make_trend(pairs):
    """Build a fully validated entity from decoded command pairs."""
    for key in TRACK_FIELDS:
        if key not in pairs:
            return None, "ARG"
    ident = pairs["id"]
    topic = pairs["topic"]
    if not valid_word(ident, 16, "_"):
        return None, "ARG"
    if not valid_word(topic, 32, "_-"):
        return None, "ARG"
    category, err = parse_enum(pairs["category"], CATEGORIES)
    if err:
        return None, err
    sentiment, err = parse_int(pairs["sentiment"], -100, 100)
    if err:
        return None, err
    reach, err = parse_int(pairs["reach"], 0, 1000000)
    if err:
        return None, err
    engagement, err = parse_int(pairs["engagement"], 0, 1000000)
    if err:
        return None, err
    return Trend(ident, topic, category, sentiment, reach, engagement), None


def change_trend(entity, pairs):
    """Apply an UPDATE patch, validating every supplied field."""
    data = {"topic": entity.topic, "category": entity.category,
            "sentiment": entity.sentiment, "reach": entity.reach,
            "engagement": entity.engagement}
    for key, text in pairs.items():
        if key == "id":
            continue
        if key == "topic":
            if not valid_word(text, 32, "_-"):
                return None, "ARG"
            data[key] = text
        elif key == "category":
            value, err = parse_enum(text, CATEGORIES)
            if err:
                return None, err
            data[key] = value
        else:
            low, high = (-100, 100) if key == "sentiment" else (0, 1000000)
            value, err = parse_int(text, low, high)
            if err:
                return None, err
            data[key] = value
    return replace(entity, **data), None
