"""Stateful editing operations, policy gates, and threshold alerts."""
from domain import (BG_STYLES, MAX_SIDE, bounded, coverage_bp, is_identifier,
                    make_photo, score_after_refine, score_for_mask)
from lexer import (CommandError, check_keys, decode_enum, decode_int,
                   require_keys)

MAX_STEPS = 100


class OperationEngine:
    """Mutating command layer over a repository and journal."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def _photo(self, pairs):
        photo_id = pairs.get("id")
        if not is_identifier(photo_id):
            raise CommandError("ARG")
        photo = self.repository.get(photo_id)
        if photo is None:
            raise CommandError("NOT_FOUND")
        return photo

    def _commit(self, photo, edited=True):
        photo.version += 1
        if edited:
            photo.state = "edited"
        self.journal.record(photo)
        return photo

    def _alert(self, photo):
        if photo.score < 5000:
            return ["ALERT LOW_CONFIDENCE"]
        return []

    def register(self, pairs):
        check_keys(pairs, ("id", "width", "height", "subject_px", "bg_style"))
        require_keys(pairs, ("id", "width", "height", "subject_px", "bg_style"))
        photo_id = pairs["id"]
        if not is_identifier(photo_id):
            raise CommandError("ARG")
        width = decode_int(pairs["width"], 1, MAX_SIDE)
        height = decode_int(pairs["height"], 1, MAX_SIDE)
        subject_px = decode_int(pairs["subject_px"], 0, width * height)
        style = decode_enum(pairs["bg_style"], BG_STYLES)
        if self.repository.get(photo_id) is not None:
            raise CommandError("DUP_ID")
        photo = make_photo(photo_id, width, height, subject_px, style)
        if not self.repository.add(photo):
            raise CommandError("RANGE")
        self.journal.record(photo)
        base = coverage_bp(subject_px, width * height)
        return [f"OK REGISTER id={photo_id} score={photo.score} coverage_bp={base}"]

    def mask(self, pairs):
        check_keys(pairs, ("id", "x", "y", "w", "h", "op"))
        require_keys(pairs, ("id", "x", "y", "w", "h", "op"))
        photo = self._photo(pairs)
        x = decode_int(pairs["x"], 0, MAX_SIDE - 1)
        y = decode_int(pairs["y"], 0, MAX_SIDE - 1)
        w = decode_int(pairs["w"], 1, MAX_SIDE)
        h = decode_int(pairs["h"], 1, MAX_SIDE)
        operation = decode_enum(pairs["op"], ("add", "cut"))
        if x >= photo.width or y >= photo.height:
            raise CommandError("RANGE")
        area = (min(photo.width, x + w) - x) * (min(photo.height, y + h) - y)
        if area <= 0:
            raise CommandError("RANGE")
        if operation == "add":
            photo.mask_px = min(photo.total_px(), photo.mask_px + area)
        else:
            photo.mask_px = max(0, photo.mask_px - area)
        photo.score = score_for_mask(photo.mask_px, photo.subject_px)
        self._commit(photo)
        return [f"OK MASK id={photo.photo_id} mask_px={photo.mask_px} "
                f"score={photo.score} state={photo.state}"] + self._alert(photo)

    def replace(self, pairs):
        check_keys(pairs, ("id", "bg_style"))
        require_keys(pairs, ("id", "bg_style"))
        photo = self._photo(pairs)
        style = decode_enum(pairs["bg_style"], BG_STYLES)
        if photo.mask_px == 0:
            raise CommandError("EMPTY")
        photo.bg_style = style
        self._commit(photo)
        replaced = photo.total_px() - photo.mask_px
        return [f"OK REPLACE id={photo.photo_id} bg_style={style} "
                f"replaced_px={replaced} score={photo.score}"] + self._alert(photo)

    def refine(self, pairs):
        check_keys(pairs, ("id", "radius", "tolerance"))
        require_keys(pairs, ("id", "radius", "tolerance"))
        photo = self._photo(pairs)
        radius = decode_int(pairs["radius"], 0, 20)
        tolerance = decode_int(pairs["tolerance"], 0, 100)
        photo.radius = radius
        photo.tolerance = tolerance
        photo.score = score_after_refine(photo.score, radius, tolerance)
        self._commit(photo)
        return [f"OK REFINE id={photo.photo_id} radius={radius} "
                f"tolerance={tolerance} score={photo.score}"] + self._alert(photo)

    def rollback(self, pairs):
        check_keys(pairs, ("id", "steps"))
        photo = self._photo(pairs)
        steps = decode_int(pairs.get("steps", "1"), 1, MAX_STEPS)
        snapshot = self.journal.rewind(photo.photo_id, steps)
        if snapshot is None:
            raise CommandError("VERSION")
        self.repository.replace(snapshot)
        return [f"OK ROLLBACK id={snapshot.photo_id} version={snapshot.version} "
                f"state={snapshot.state} score={snapshot.score} "
                f"mask_px={snapshot.mask_px}"]
