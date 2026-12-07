"""Profiler record entity, metric vocabulary, and invariant helpers."""

from dataclasses import dataclass

METRIC_NAMES = ("cpu", "mem", "io", "calls")
ALERT_THRESHOLD = 500000


@dataclass
class Profile:
    """One profiled code section with non-negative integer metrics."""

    id: str
    cpu: int
    mem: int
    io: int
    calls: int

    def total(self):
        """Return the summed resource volume."""
        return self.cpu + self.mem + self.io

    def hotspot(self):
        """Return the weighted bottleneck score."""
        return 4 * self.cpu + 2 * self.mem + self.io + 3 * self.calls

    def metric(self, name):
        """Read a named metric, including the derived total."""
        if name == "total":
            return self.total()
        return getattr(self, name)

    def with_metric(self, name, value):
        """Build a replacement profile with one metric changed."""
        values = {key: getattr(self, key) for key in METRIC_NAMES}
        values[name] = value
        return build_profile(self.id, values["cpu"], values["mem"],
                             values["io"], values["calls"])


def build_profile(identifier, cpu, mem, io, calls):
    """Construct and invariant-check a profiler record."""
    if not identifier or len(identifier) > 16:
        raise ValueError("bad id")
    if min(cpu, mem, io) < 0 or calls < 1:
        raise ValueError("bad metric")
    return Profile(identifier, cpu, mem, io, calls)


def alert_line(profile):
    """Render a policy alert when the hotspot reaches the threshold."""
    if profile.hotspot() < ALERT_THRESHOLD:
        return None
    return "ALERT id=%s hotspot=%d" % (profile.id, profile.hotspot())
