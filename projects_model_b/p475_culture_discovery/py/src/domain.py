"""Entity definitions, domain constants and invariant-preserving builders."""
from dataclasses import dataclass, replace
from lexer import LexError, check_keys, parse_int, parse_slug, parse_tags

MEDIA = ("food", "fashion", "tradition", "music")
SORTS = ("score_desc", "score_asc", "year_asc", "id_asc")
LANDMARK_THRESHOLD = 9000
FEATURED_THRESHOLD = 7000

REGISTER_KEYS = {"id", "region", "medium", "title", "score", "year", "tags"}
REGISTER_REQUIRED = {"id", "region", "medium", "title", "score", "year"}
UPDATE_KEYS = {"id", "region", "medium", "title", "score", "year", "tags"}


@dataclass
class CultureItem:
    """A single curated culture discovery record."""

    ident: str
    region: str
    medium: str
    title: str
    score: int
    year: int
    tags: tuple

    def clone(self):
        """Return an independent copy suitable for journal snapshots."""
        return replace(self)

    def tag_text(self):
        """Render tags in stable canonical form."""
        return ",".join(self.tags) if self.tags else "-"

    def line(self):
        """Render one canonical ITEM output row."""
        return (
            "ITEM id={} region={} medium={} title={} score={} year={} tags={}".format(
                self.ident, self.region, self.medium, self.title,
                self.score, self.year, self.tag_text()
            )
        )


def build_item(fields):
    """Construct a validated item from REGISTER fields."""
    check_keys(fields, REGISTER_KEYS)
    if not REGISTER_REQUIRED <= set(fields):
        raise LexError("missing field")
    medium = fields["medium"]
    if medium not in MEDIA:
        raise LexError("medium")
    return CultureItem(
        parse_slug(fields["id"]), parse_slug(fields["region"]), medium,
        parse_slug(fields["title"], 32), parse_int(fields["score"], 0, 10000),
        parse_int(fields["year"], 1000, 2100), parse_tags(fields.get("tags", "-"))
    )


def revise_item(item, fields):
    """Apply a non-empty UPDATE patch without mutating the source item."""
    check_keys(fields, UPDATE_KEYS)
    unknown = set(fields) - {"id"}
    if not unknown:
        raise LexError("empty update")
    ident = parse_slug(fields["id"])
    if ident != item.ident:
        raise LexError("identity mismatch")
    region = parse_slug(fields["region"]) if "region" in fields else item.region
    medium = fields["medium"] if "medium" in fields else item.medium
    if medium not in MEDIA:
        raise LexError("medium")
    title = parse_slug(fields["title"], 32) if "title" in fields else item.title
    score = parse_int(fields["score"], 0, 10000) if "score" in fields else item.score
    year = parse_int(fields["year"], 1000, 2100) if "year" in fields else item.year
    tags = parse_tags(fields["tags"]) if "tags" in fields else item.tags
    return CultureItem(ident, region, medium, title, score, year, tags)
