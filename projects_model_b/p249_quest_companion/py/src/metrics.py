"""Statistical rollups and canonical stdout line formatters."""

from domain import COMPLETE, PAUSED, tag_text


def compute_stats(quests):
    """Build integer-only distribution statistics for a quest collection."""
    count = len(quests)
    active = 0
    paused = 0
    complete = 0
    total = 0
    top_score = 0
    values = []
    for quest in quests:
        progress = quest.progress()
        total += progress
        values.append(progress)
        score = quest.score()
        if score > top_score:
            top_score = score
        if quest.status == "ACTIVE":
            active += 1
        elif quest.status == PAUSED:
            paused += 1
        elif quest.status == COMPLETE:
            complete += 1
    values.sort()
    mean = total // count if count else 0
    median = values[(count - 1) // 2] if count else 0
    p90 = values[((count - 1) * 90) // 100] if count else 0
    return {
        "count": count,
        "active": active,
        "paused": paused,
        "complete": complete,
        "mean": mean,
        "median": median,
        "p90": p90,
        "top_score": top_score,
    }


def render_stats(stats):
    """Render the compact aggregate line appended to leaderboards."""
    return (
        "STATS count=%d active=%d paused=%d complete=%d mean_progress=%d "
        "median_progress=%d p90_progress=%d top_score=%d"
        % (
            stats["count"], stats["active"], stats["paused"], stats["complete"],
            stats["mean"], stats["median"], stats["p90"], stats["top_score"],
        )
    )


def render_quest(quest, history):
    """Render the detailed inspect record."""
    return (
        "QUEST id=%s name=%s category=%s difficulty=%d objectives=%d tags=%s done=%d "
        "status=%s progress=%d score=%d history=%d"
        % (
            quest.id, quest.name, quest.category, quest.difficulty, quest.objectives,
            tag_text(quest.tags), quest.done, quest.status, quest.progress(),
            quest.score(), history,
        )
    )


def render_register(quest, history):
    """Render a successful registration."""
    return (
        "OK REGISTER id=%s name=%s category=%s difficulty=%d objectives=%d tags=%s "
        "done=%d status=%s progress=%d score=%d history=%d"
        % (
            quest.id, quest.name, quest.category, quest.difficulty, quest.objectives,
            tag_text(quest.tags), quest.done, quest.status, quest.progress(),
            quest.score(), history,
        )
    )


def render_update(quest, history):
    """Render a successful progress or status update."""
    return (
        "OK UPDATE id=%s done=%d status=%s progress=%d score=%d history=%d"
        % (quest.id, quest.done, quest.status, quest.progress(), quest.score(), history)
    )


def render_rollback(quest, steps, history):
    """Render a restored checkpoint."""
    return (
        "OK ROLLBACK id=%s steps=%d done=%d status=%s progress=%d score=%d history=%d"
        % (quest.id, steps, quest.done, quest.status, quest.progress(), quest.score(), history)
    )


def render_match(quest):
    """Render one filtered match."""
    return "MATCH id=%s progress=%d status=%s category=%s score=%d" % (
        quest.id, quest.progress(), quest.status, quest.category, quest.score()
    )


def render_rank(rank, quest, metric):
    """Render one leaderboard row using its selected metric."""
    if metric == "progress":
        value = quest.progress()
    elif metric == "score":
        value = quest.score()
    else:
        value = quest.difficulty
    return "RANK rank=%d id=%s value=%d" % (rank, quest.id, value)
