"""Integer statistics rollups and canonical report formatting."""

from lexer import InputError, decode_uid


class MetricsCalculator:
    """Builds deterministic analytical summaries from workout history."""

    def _median(self, ordered):
        """Return a lower-middle integer median without float arithmetic."""
        size = len(ordered)
        middle = size // 2
        if size % 2 == 1:
            return ordered[middle]
        return (ordered[middle - 1] + ordered[middle]) // 2

    def summarize(self, user):
        """Compute sessions, load totals, percentiles, and top muscle."""
        if not user.entries:
            raise InputError("EMPTY", user.uid)
        loads = sorted(entry[3] for entry in user.entries)
        total = 0
        muscle_totals = {}
        for entry in user.entries:
            total += entry[3]
            muscle = entry[4]
            muscle_totals[muscle] = muscle_totals.get(muscle, 0) + entry[3]
        count = len(loads)
        p90_index = ((count - 1) * 9) // 10
        top_muscle = min(
            muscle_totals,
            key=lambda name: (-muscle_totals[name], name),
        )
        return {
            "sessions": count,
            "total": total,
            "mean": total // count,
            "median": self._median(loads),
            "max": loads[-1],
            "p90": loads[p90_index],
            "top": top_muscle,
        }

    def report(self, registry, uid_token):
        """Look up a user and render the canonical REPORT line."""
        uid = decode_uid(uid_token)
        user = registry.get(uid)
        stats = self.summarize(user)
        line = (
            "REPORT "
            + uid
            + " sessions="
            + str(stats["sessions"])
            + " total="
            + str(stats["total"])
            + " mean="
            + str(stats["mean"])
            + " median="
            + str(stats["median"])
            + " max="
            + str(stats["max"])
            + " p90="
            + str(stats["p90"])
            + " top="
            + stats["top"]
        )
        return [line]
