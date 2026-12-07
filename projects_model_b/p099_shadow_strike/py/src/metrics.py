"""Statistical rollups and compact canonical output formatters."""

from domain import ACTIVE


def median_of(values):
    """Exact lower-middle median using non-negative integer floor division."""
    if not values:
        return 0
    ordered = sorted(values)
    count = len(ordered)
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def evaluate_metrics(registry, mission):
    """Compute mission-wide integer metrics without floating point."""
    agents = registry.agents.values()
    scores = [agent.score for agent in agents]
    total_targets = registry.target_count()
    eliminated = registry.eliminated_targets()
    completion = eliminated * 10000 // max(total_targets, 1)
    average = registry.total_score() // max(registry.agent_count(), 1)
    efficiency = mission.silent_hits * 10000 // max(mission.turn, 1)
    return {
        "agents": registry.agent_count(),
        "targets": total_targets,
        "active_targets": registry.active_targets(),
        "eliminated": eliminated,
        "silent_hits": mission.silent_hits,
        "completion_bp": completion,
        "average_score": average,
        "median_score": median_of(scores),
        "max_score": max(scores) if scores else 0,
        "efficiency_bp": efficiency,
    }


def format_state(registry, mission):
    """Render one all-in-one mission state line."""
    return (
        f"STATE mission={mission.mission_id} status={mission.status} "
        f"security={mission.security} alert={mission.alert} "
        f"alert_limit={mission.alert_limit} turn={mission.turn} "
        f"turn_limit={mission.turn_limit} agents={registry.agent_count()} "
        f"targets={registry.active_targets()}/{registry.target_count()} "
        f"score={registry.total_score()}"
    )


def format_metrics(registry, mission):
    """Render the metrics aggregate in a stable key order."""
    values = evaluate_metrics(registry, mission)
    return (
        f"METRICS agents={values['agents']} targets={values['targets']} "
        f"active_targets={values['active_targets']} "
        f"eliminated={values['eliminated']} silent_hits={values['silent_hits']} "
        f"completion_bp={values['completion_bp']} "
        f"average_score={values['average_score']} "
        f"median_score={values['median_score']} max_score={values['max_score']} "
        f"efficiency_bp={values['efficiency_bp']}"
    )


def format_leaderboard(rows):
    """Render ranked rows with one-based positions."""
    lines = [f"LEADERBOARD count={len(rows)}"]
    rank = 1
    for agent in rows:
        lines.append(
            f"RANK {rank} id={agent.agent_id} score={agent.score} "
            f"strikes={agent.strikes} detections={agent.detections}"
        )
        rank += 1
    return lines


def is_active(mission):
    """Small shared predicate used by report policy checks."""
    return mission.status == ACTIVE
