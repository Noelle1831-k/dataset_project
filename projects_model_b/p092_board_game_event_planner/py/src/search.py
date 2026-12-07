"""Predicate scanning, multi-key ranking and recommendation formatting."""


def eligible_games(repository, event, max_complexity, max_minutes):
    """Return unplanned games that fit the guest count and time envelope."""
    games = []
    players = len(event.attendees)
    for game in repository.games.values():
        if any(plan.game_id == game.game_id for plan in event.plans):
            continue
        if players < game.min_players or players > game.max_players:
            continue
        if game.complexity > max_complexity:
            continue
        if game.minutes > max_minutes or game.minutes > event.duration:
            continue
        games.append(game)
    games.sort(key=lambda game: (game.complexity, game.minutes, game.game_id))
    return games


def top_sessions(event, count=3):
    """Select the most demanding planned sessions with stable tie-breaks."""
    ordered = sorted(
        event.plans,
        key=lambda plan: (-plan.complexity, -plan.minutes, plan.game_id),
    )
    return ordered[:count]


def render_recommendations(event_id, games):
    """Format recommendation count followed by canonical game rows."""
    lines = [f"REC {event_id} count={len(games)}"]
    for game in games:
        lines.append(
            f"GAME {game.game_id} players={game.min_players}-"
            f"{game.max_players} minutes={game.minutes} "
            f"complexity={game.complexity}"
        )
    return lines


def render_top(event_id, plans):
    """Format leaderboard count followed by selected session rows."""
    lines = [f"TOP {event_id} count={len(plans)}"]
    for plan in plans:
        lines.append(
            f"SESSION {plan.seq} game={plan.game_id} players={plan.players} "
            f"minutes={plan.minutes} complexity={plan.complexity}"
        )
    return lines
