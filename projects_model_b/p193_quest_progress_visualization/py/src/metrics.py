"""Integer statistical rollups and canonical report formatting."""

from domain import STATUS_ACTIVE, STATUS_COMPLETED, STATUS_READY


class MetricsCalculator:
    def __init__(self, quests, xp):
        self.quests = list(quests)
        self.xp = xp

    def median_reward(self):
        rewards = sorted(quest.reward for quest in self.quests)
        count = len(rewards)
        if count == 0:
            return 0
        if count % 2 == 1:
            return rewards[count // 2]
        return (rewards[count // 2 - 1] + rewards[count // 2]) // 2

    def summarize(self):
        count = len(self.quests)
        total_reward = sum(quest.reward for quest in self.quests)
        mean_reward = total_reward // count if count > 0 else 0
        completed = sum(1 for quest in self.quests if quest.status == STATUS_COMPLETED)
        progress_total = sum(quest.percent_bps() for quest in self.quests)
        outliers = 0
        for quest in self.quests:
            if quest.reward > mean_reward + 1000:
                outliers += 1
        return {
            "count": count,
            "active": sum(1 for quest in self.quests if quest.status == STATUS_ACTIVE),
            "ready": sum(1 for quest in self.quests if quest.status == STATUS_READY),
            "completed": completed,
            "xp": self.xp,
            "total_reward": total_reward,
            "mean_reward": mean_reward,
            "median_reward": self.median_reward(),
            "completion_bps": (completed * 10000) // count if count > 0 else 0,
            "avg_progress_bps": progress_total // count if count > 0 else 0,
            "outliers": outliers,
        }

    def top_quest(self):
        if not self.quests:
            return None
        return sorted(self.quests, key=lambda quest: (-quest.reward, quest.quest_id))[0]


def format_report(calculator):
    summary = calculator.summarize()
    lines = ["REPORT quests=%d active=%d ready=%d completed=%d xp=%d" %
             (summary["count"], summary["active"], summary["ready"],
              summary["completed"], summary["xp"])]
    lines.append("METRICS mean_reward=%d median_reward=%d completion_bps=%d avg_progress_bps=%d outliers=%d total_reward=%d" %
                 (summary["mean_reward"], summary["median_reward"],
                  summary["completion_bps"], summary["avg_progress_bps"],
                  summary["outliers"], summary["total_reward"]))
    top = calculator.top_quest()
    if top is None:
        lines.append("TOP id=- reward=0 percent=0")
    else:
        lines.append("TOP id=%s reward=%d percent=%d" %
                     (top.quest_id, top.reward, top.percent_bps()))
    return lines
