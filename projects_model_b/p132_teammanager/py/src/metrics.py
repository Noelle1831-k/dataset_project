"""Statistical rollups and canonical report renderers."""

from domain import DomainIssue, ORDERS, ROLES, SORTS, require_choice, require_range
from lexer import SyntaxIssue, decode_int
from search import filter_players, sort_players, top_players


def summary_values(players):
    """Compute integer-only summary statistics for the current roster."""
    if not players:
        return (0, 0, 0, 0, 0, 0, 0)
    total_rating = 0
    total_form = 0
    total_wage = 0
    ratings = []
    for player in players:
        total_rating += player.rating
        total_form += player.form
        total_wage += player.wage
        ratings.append(player.rating)
    count = len(players)
    ratings.sort()
    middle = count // 2
    if count % 2 == 1:
        median = ratings[middle]
    else:
        median = (ratings[middle - 1] + ratings[middle]) // 2
    return (count, total_wage, total_rating // count, median,
            ratings[-1], ratings[0], total_form // count)


def _read_integer(cmd, key, default=None):
    text = cmd.get(key)
    if text is None:
        if default is None:
            raise SyntaxIssue("BAD_ARG")
        return default
    value = decode_int(text)
    if value is None:
        raise DomainIssue("BAD_ARG")
    return value


def _build_summary(state, cmd):
    cmd.only(("scope",))
    players = list(state.players.values())
    count, wage, avg, median, high, low, avg_form = summary_values(players)
    return ["OK REPORT scope=summary players=%d wage=%d avg_rating=%d median_rating=%d max_rating=%d min_rating=%d avg_form=%d points=%d tick=%d wins=%d draws=%d losses=%d budget=%d"
            % (count, wage, avg, median, high, low, avg_form,
               state.points, state.tick, state.wins, state.draws,
               state.losses, state.budget)]


def _build_squad(state, cmd):
    cmd.only(("scope", "role", "min_rating", "sort", "order", "limit"))
    role = None
    if cmd.get("role") is not None:
        role = require_choice(cmd.get("role"), ROLES)
    minimum = 0
    if cmd.get("min_rating") is not None:
        minimum = require_range(_read_integer(cmd, "min_rating"), 0, 100)
    sort_field = cmd.get("sort", "id").lower()
    if sort_field not in SORTS:
        raise DomainIssue("BAD_ARG")
    order = cmd.get("order", "asc").lower()
    if order not in ORDERS:
        raise DomainIssue("BAD_ARG")
    limit = require_range(_read_integer(cmd, "limit", 50), 1, 50)
    players = list(state.players.values())
    selected = filter_players(players, role, minimum)
    selected = sort_players(selected, sort_field, order)[:limit]
    lines = ["OK REPORT scope=squad count=%d" % len(selected)]
    for player in selected:
        lines.append("PLAYER id=%s role=%s rating=%d form=%d wage=%d"
                     % (player.player_id, player.role, player.rating,
                        player.form, player.wage))
    return lines


def _build_leaders(state, cmd):
    cmd.only(("scope", "limit"))
    limit = require_range(_read_integer(cmd, "limit", 3), 1, 20)
    players = list(state.players.values())
    if not players:
        raise DomainIssue("EMPTY")
    chosen = top_players(players, limit)
    lines = ["OK REPORT scope=leaders count=%d" % len(chosen)]
    rank = 1
    for player in chosen:
        lines.append("RANK rank=%d id=%s rating=%d form=%d"
                     % (rank, player.player_id, player.rating, player.form))
        rank += 1
    return lines


def build_report(state, cmd):
    """Validate a REPORT command and render its canonical output."""
    cmd.require(("scope",))
    scope = cmd.get("scope").upper()
    if scope == "SUMMARY":
        return _build_summary(state, cmd)
    if scope == "SQUAD":
        return _build_squad(state, cmd)
    if scope == "LEADERS":
        return _build_leaders(state, cmd)
    raise DomainIssue("BAD_ARG")
