"""Statistical rollups and canonical line-oriented report formatters."""
from domain import ROLES, quest_pct


def summary_lines(engine):
    """Render party-level completion, progress, reward, and role metrics."""
    state = engine.state
    quests = engine.repo.quest_rows()
    counts = engine.repo.status_counts()
    pcts = sorted(quest_pct(engine.repo.quest(qid)) for qid in state.quests)
    total_pct = 0
    for value in pcts:
        total_pct += value
    mean_pct = total_pct // len(pcts) if pcts else 0
    if not pcts:
        median_pct = 0
    elif len(pcts) % 2 == 1:
        median_pct = pcts[len(pcts) // 2]
    else:
        middle = len(pcts) // 2
        median_pct = (pcts[middle - 1] + pcts[middle]) // 2
    total = len(quests)
    completion = counts["done"] * 10000 // total if total else 0
    reward_total = 0
    for row in quests:
        if row["status"] == "done":
            reward_total += row["reward"]
    mean_reward = reward_total // counts["done"] if counts["done"] else 0
    points_total = 0
    for member in state.members.values():
        points_total += member.points
    roles = engine.repo.role_counts()
    lines = ["REPORT SUMMARY party=%s capacity=%d members=%d quests=%d active=%d done=%d tick=%d"
             % (state.party, state.capacity, len(state.members), total,
                counts["active"], counts["done"], state.tick)]
    lines.append("METRIC completion_bp=%d mean_progress_bp=%d median_progress_bp=%d"
                 % (completion, mean_pct, median_pct))
    lines.append("METRIC reward_total=%d mean_reward=%d points_total=%d"
                 % (reward_total, mean_reward, points_total))
    lines.append("METRIC roles tank=%d healer=%d dps=%d support=%d journal=%d"
                 % (roles["tank"], roles["healer"], roles["dps"],
                    roles["support"], len(engine.journal.entries)))
    return lines


def team_text(team):
    """Render a team identifier list or a dash for an empty team."""
    return ",".join(team) if team else "-"


def quest_lines(rows, title="QUESTS"):
    """Render a filtered quest collection."""
    lines = ["REPORT %s count=%d" % (title, len(rows))]
    for row in rows:
        lines.append("QUEST id=%s status=%s difficulty=%d progress=%d/%d pct=%d team=%s reward=%d"
                     % (row["id"], row["status"], row["difficulty"], row["progress"],
                        row["required"], row["pct"], team_text(row["team"]),
                        row["reward"]))
    return lines


def member_lines(rows):
    """Render a filtered and ranked member collection."""
    lines = ["REPORT MEMBERS count=%d" % len(rows)]
    for row in rows:
        lines.append("MEMBER id=%s name=%s role=%s slot=%d points=%d completed=%d active=%d"
                     % (row["id"], row["name"], row["role"], row["slot"],
                        row["points"], row["completed"], row["active"]))
    return lines


def quest_detail_lines(row):
    """Render one quest detail block."""
    return ["REPORT QUEST id=%s title=%s status=%s difficulty=%d reward=%d progress=%d/%d pct=%d team=%s"
            % (row["id"], row["title"], row["status"], row["difficulty"],
               row["reward"], row["progress"], row["required"], row["pct"],
               team_text(row["team"]) )]


def history_lines(rows):
    """Render journal rows in chronological order."""
    lines = ["REPORT HISTORY count=%d" % len(rows)]
    for row in rows:
        lines.append("JOURNAL seq=%d tick=%d command=%s note=%s"
                     % (row["seq"], row["tick"], row["command"], row["note"]))
    return lines
