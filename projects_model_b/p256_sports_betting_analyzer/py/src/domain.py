"""Betting-domain entities, invariants and exact probability formulas."""
from dataclasses import dataclass, replace
from lexer import TokenError, parse_text, parse_int, parse_choice

STATUS_OPEN = "OPEN"
STATUS_VOID = "VOID"
STATUS_SETTLED = "SETTLED"
STATUSES = (STATUS_OPEN, STATUS_VOID, STATUS_SETTLED)
NUMERIC_FIELDS = {
    "hr": ("home_rating", 0, 100),
    "ar": ("away_rating", 0, 100),
    "ho": ("odds_home", 101, 1000),
    "do": ("odds_draw", 101, 1000),
    "ao": ("odds_away", 101, 1000),
}
REQUIRED = ("id", "league", "home", "away", "hr", "ar", "ho", "do", "ao")


@dataclass
class Match:
    """An immutable-by-convention match quote in the indexed registry."""

    match_id: str
    league: str
    home: str
    away: str
    home_rating: int
    away_rating: int
    odds_home: int
    odds_draw: int
    odds_away: int
    status: str = STATUS_OPEN
    revision: int = 1

    def clone(self):
        """Return an independent copy suitable for a journal snapshot."""
        return replace(self)


def build_match(tokens):
    """Build a validated Match from fully specified REGISTER tokens."""
    if any(key not in REQUIRED for key in tokens) or len(tokens) != len(REQUIRED):
        raise TokenError("BAD_ARG")
    numeric = {name: parse_int(tokens[key], low, high)
               for key, (name, low, high) in NUMERIC_FIELDS.items()}
    return Match(
        match_id=parse_text(tokens["id"]), league=parse_text(tokens["league"]),
        home=parse_text(tokens["home"]), away=parse_text(tokens["away"]),
        **numeric,
    )


def apply_fields(match, tokens):
    """Validate UPDATE fields and return a revised copy without mutating input."""
    if "id" in tokens:
        raise TokenError("BAD_ARG")
    updated = match.clone()
    for key, value in tokens.items():
        if key in NUMERIC_FIELDS:
            name, low, high = NUMERIC_FIELDS[key]
            setattr(updated, name, parse_int(value, low, high))
        elif key == "league":
            updated.league = parse_text(value)
        elif key == "status":
            updated.status = parse_choice(value, STATUSES)
        else:
            raise TokenError("BAD_ARG")
    updated.revision += 1
    return updated


def model_probabilities(match):
    """Compute normalised HOME/DRAW/AWAY basis-point probabilities."""
    strength = match.home_rating - match.away_rating
    values = [5000 + strength * 35, 2600 - abs(strength) * 10]
    values.append(10000 - values[0] - values[1])
    values = [max(800, min(7200, value)) for value in values]
    total = sum(values)
    normalised = [(value * 10000) // total for value in values]
    normalised[2] += 10000 - sum(normalised)
    return tuple(normalised)


def implied_probability(odds):
    """Convert decimal odds x100 into floored implied basis points."""
    return 1000000 // odds


def edges(match):
    """Return model minus implied edge for each of the three outcomes."""
    probs = model_probabilities(match)
    odds = (match.odds_home, match.odds_draw, match.odds_away)
    return tuple(prob - implied_probability(price) for prob, price in zip(probs, odds))


def recommended(match):
    """Select the highest-edge outcome, preserving HOME/DRAW/AWAY tie order."""
    values = edges(match)
    best = 0
    for index in (1, 2):
        if values[index] > values[best]:
            best = index
    return ("HOME", "DRAW", "AWAY")[best]
