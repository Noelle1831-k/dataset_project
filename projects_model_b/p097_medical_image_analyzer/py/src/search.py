"""Predicate filtering and deterministic ranking queries."""

from domain import MODALITIES, REGIONS, grade_for, status_of, study_score
from lexer import decode_uint


def _match(study, filters):
    score = study_score(study)
    if "modality" in filters and study.modality != filters["modality"]:
        return False
    if "region" in filters and study.region != filters["region"]:
        return False
    if "status" in filters and status_of(study) != filters["status"]:
        return False
    if "minScore" in filters and score < filters["minScore"]:
        return False
    if "maxScore" in filters and score > filters["maxScore"]:
        return False
    return True


def parse_filter(fields):
    """Validate filter values and return decoded criteria."""
    criteria = {}
    if "modality" in fields:
        if fields["modality"] not in MODALITIES:
            return None, "ERR ARG"
        criteria["modality"] = fields["modality"]
    if "region" in fields:
        if fields["region"] not in REGIONS:
            return None, "ERR ARG"
        criteria["region"] = fields["region"]
    if "status" in fields:
        if fields["status"] not in ("REGISTERED", "ANALYZED"):
            return None, "ERR ARG"
        criteria["status"] = fields["status"]
    for key in ("minScore", "maxScore"):
        if key in fields:
            value = decode_uint(fields[key])
            if value is None:
                return None, "ERR ARG"
            criteria[key] = value
    if criteria.get("minScore", 0) > criteria.get("maxScore", 9999):
        return None, "ERR RANGE"
    return criteria, None


def filter_studies(registry, fields):
    """Return a summary line plus sorted matching study rows."""
    criteria, error = parse_filter(fields)
    if error:
        return [error]
    matches = [s for s in registry.studies() if _match(s, criteria)]
    matches.sort(key=lambda s: (-study_score(s), s.ident))
    lines = [f"OK FILTER count={len(matches)}"]
    for study in matches:
        score = study_score(study)
        lines.append(
            f"STUDY id={study.ident} modality={study.modality} "
            f"region={study.region} quality={study.quality} "
            f"score={score} grade={grade_for(score)} status={status_of(study)}"
        )
    return lines


def leaderboard(registry, top, fields):
    """Return the top-scoring studies with id tie-breaking."""
    criteria, error = parse_filter(fields)
    if error:
        return [error]
    candidates = [s for s in registry.studies() if _match(s, criteria)]
    if not candidates:
        return ["ERR EMPTY"]
    candidates.sort(key=lambda s: (-study_score(s), s.ident))
    shown = candidates[:top]
    lines = [f"OK LEADERBOARD count={len(shown)}"]
    for index, study in enumerate(shown, 1):
        score = study_score(study)
        lines.append(
            f"RANK n={index} id={study.ident} modality={study.modality} "
            f"score={score} grade={grade_for(score)}"
        )
    return lines
