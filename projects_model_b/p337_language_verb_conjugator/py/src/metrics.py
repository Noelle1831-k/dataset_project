"""Integer statistical rollups and canonical report formatting."""


class MetricsCalculator:
    """Computes distribution summaries without floating point."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def report(self):
        """Render count, floor mean/median, p90 and drill totals."""
        records = self.registry.records_list()
        scores = sorted(verb.score for verb in records)
        count = len(scores)
        total = 0
        for score in scores:
            total += score
        mean = total // count if count else 0
        median = scores[(count - 1) // 2] if count else 0
        p90 = scores[((count - 1) * 90) // 100] if count else 0
        irregular = sum(1 for verb in records if verb.irregular == 1)
        drills = sum(verb.drills for verb in records)
        return ["OK REPORT count={} avg={} median={} p90={} irregular={} drills={}".format(
            count, mean, median, p90, irregular, drills)]

    def snapshot_line(self):
        """Small diagnostic used by REPORT-adjacent tests."""
        return "JOURNAL depth={} serial={}".format(self.journal.depth(), self.journal.serial)
