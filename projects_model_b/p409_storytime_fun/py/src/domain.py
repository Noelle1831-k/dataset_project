"""Story entities, enums, builders and invariant checks."""
from dataclasses import dataclass, replace
from lexer import in_range, parse_int, valid_ident

THEMES = ("castle", "fable", "forest", "ocean", "space")
STATUSES = ("archived", "draft", "published")


@dataclass
class Story:
    story_id: str
    title: str
    theme: str
    pages: int
    min_age: int
    max_age: int
    status: str = "draft"
    rating_total: int = 0
    rating_count: int = 0

    def score(self):
        """Average star score in basis points, using floor integer division."""
        if self.rating_count == 0:
            return 0
        return self.rating_total * 10000 // self.rating_count

    def clone(self):
        return replace(self)


def valid_theme(theme):
    return theme in THEMES


def valid_status(status):
    return status in STATUSES


def check_ranges(pages, min_age, max_age):
    return in_range(pages, 1, 200) and in_range(min_age, 1, 12) \
        and in_range(max_age, 1, 12) and min_age <= max_age


def build_story(story_id, title, theme, pages, min_age, max_age):
    """Build a validated draft story or raise ValueError."""
    if not valid_ident(story_id, 24) or not valid_ident(title, 32):
        raise ValueError("bad identifier")
    if not valid_theme(theme) or not check_ranges(pages, min_age, max_age):
        raise ValueError("bad fields")
    return Story(story_id, title, theme, pages, min_age, max_age)


def update_story(story, field, raw):
    """Return an updated copy; rollback journals receive the old snapshot."""
    if field == "title":
        if not valid_ident(raw, 32):
            raise ValueError("bad title")
        return replace(story, title=raw)
    if field == "theme":
        if not valid_theme(raw):
            raise ValueError("bad theme")
        return replace(story, theme=raw)
    if field == "status":
        if not valid_status(raw):
            raise ValueError("bad status")
        return replace(story, status=raw)
    if field in ("pages", "min_age", "max_age"):
        value = parse_int(raw)
        low, high = (1, 200) if field == "pages" else (1, 12)
        if not in_range(value, low, high):
            raise ValueError("bad number")
        candidate = replace(story, **{field: value})
        if candidate.min_age > candidate.max_age:
            raise ValueError("bad age range")
        return candidate
    raise ValueError("unknown field")


def add_rating(story, stars):
    if not in_range(stars, 1, 5):
        raise ValueError("bad stars")
    return replace(story, rating_total=story.rating_total + stars,
                   rating_count=story.rating_count + 1)
