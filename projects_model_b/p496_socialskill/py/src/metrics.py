"""Progress rollups, community statistics, advice, and canonical formatting."""

import domain
from lexer import ProtocolError


def average(values):
    """Non-negative integer floor mean, or zero for an empty sample."""
    if not values:
        return 0
    return sum(values) // len(values)


def median(values):
    """Lower-middle median for even samples using exact integer arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def advice_code(pct):
    """Choose one stable coaching cue from a basis-point threshold sweep."""
    if pct < 2500:
        return "START_SMALL"
    if pct < 5000:
        return "BUILD_ROUTINE"
    if pct < 7500:
        return "SEEK_FEEDBACK"
    return "SHARE_EXPERIENCE"


def render_report(registry, uid):
    """Render one member report plus a community mean/median rollup."""
    user = registry.get(uid)
    total = domain.total_points(user)
    goal_total = domain.total_goal(user)
    total_pct = domain.skill_pct(total, goal_total)
    lines = ["USER %s %s focus=%s level=%s" % (user.uid, user.name, user.focus,
                                                domain.level_for(total))]
    for skill in domain.SKILLS:
        pct = domain.skill_pct(user.points[skill], user.goals[skill])
        lines.append("SKILL %s pts=%d goal=%d pct=%d" %
                     (skill, user.points[skill], user.goals[skill], pct))
    lines.append("TOTAL pts=%d goal=%d pct=%d" % (total, goal_total, total_pct))
    weak, weak_pct = domain.weakest_skill(user)
    gap = max(0, user.goals[weak] - user.points[weak])
    lines.append("FOCUS %s gap=%d pct=%d" % (weak, gap, weak_pct))
    lines.append("ADVICE %s %s" % (weak, advice_code(weak_pct)))
    totals = [domain.total_points(u) for u in registry.all_users()]
    lines.append("COMMUNITY members=%d mean=%d median=%d" %
                 (len(totals), average(totals), median(totals)))
    return lines
