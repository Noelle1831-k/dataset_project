"""Statistical rollups and canonical report formatting."""


class MetricsCalculator:
    """Computes deterministic integer-only track statistics."""

    @staticmethod
    def _top(labels):
        counts = {}
        for label in labels:
            counts[label] = counts.get(label, 0) + 1
        winner = None
        best = -1
        for label in sorted(counts):
            if counts[label] > best:
                winner = label
                best = counts[label]
        return winner

    def calculate(self, events):
        """Return a one-line REPORT or an EMPTY error."""
        if not events:
            return ["ERR EMPTY"]
        velocities = sorted(event.velocity for event in events)
        count = len(events)
        total_beats = sum(event.beats for event in events)
        total_velocity = 0
        for event in events:
            total_velocity += event.velocity
        if count % 2 == 1:
            median = velocities[count // 2]
        else:
            median = (velocities[count // 2 - 1] + velocities[count // 2]) // 2
        top_chord = self._top(event.chord for event in events)
        top_quality = self._top(event.quality for event in events)
        return [
            f"REPORT count={count} total_beats={total_beats} "
            f"mean_velocity={total_velocity // count} median_velocity={median} "
            f"min_velocity={velocities[0]} max_velocity={velocities[-1]} "
            f"top_chord={top_chord} top_quality={top_quality}"
        ]
