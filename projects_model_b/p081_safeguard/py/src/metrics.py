"""Integer statistical rollups, scan profiling and REPORT rendering."""

import domain

VERDICT_FAIL_AT = 5000
VERDICT_REVIEW_AT = 2000


class MetricsCalculator:
    """Aggregate statistics over a snapshot of live devices."""

    __slots__ = ("devices",)

    def __init__(self, devices):
        self.devices = devices

    def count(self):
        """Number of devices in the snapshot."""
        return len(self.devices)

    def blocked(self):
        """Devices currently quarantined."""
        total = 0
        for device in self.devices:
            total += device.blocked
        return total

    def threats(self):
        """Total threat events recorded across the snapshot."""
        total = 0
        for device in self.devices:
            total += device.threats
        return total

    def mean_risk(self):
        """Floor-average risk across all devices."""
        if not self.devices:
            return 0
        total = 0
        for device in self.devices:
            total += device.risk
        return total // len(self.devices)

    def sorted_risks(self):
        """Risk values in ascending order."""
        return sorted(device.risk for device in self.devices)

    def median_risk(self):
        """Lower-middle element of the ascending risk list."""
        risks = self.sorted_risks()
        if not risks:
            return 0
        return risks[(len(risks) - 1) // 2]

    def max_risk(self):
        """Largest risk value, or zero when empty."""
        risks = self.sorted_risks()
        return risks[-1] if risks else 0

    def p90_risk(self):
        """Nearest-rank 90th percentile over the ascending risk list."""
        risks = self.sorted_risks()
        if not risks:
            return 0
        index = ((len(risks) - 1) * 90) // 100
        return risks[index]


def scan_profile(device, depth):
    """Compute exposure, coverage and an integer-threshold verdict."""
    exposure = (device.risk * depth) // 3
    coverage = domain.clamp(100 - depth * 20 - device.threats * 5, 0, 100)
    if exposure >= VERDICT_FAIL_AT:
        verdict = "FAIL"
    elif exposure >= VERDICT_REVIEW_AT:
        verdict = "REVIEW"
    else:
        verdict = "PASS"
    return {"exposure": exposure, "coverage": coverage, "verdict": verdict}


def render_report(calculator):
    """Render the two REPORT lines, or the empty marker."""
    if calculator.count() == 0:
        return ["REPORT EMPTY"]
    return [
        "REPORT count=%d blocked=%d threats=%d"
        % (calculator.count(), calculator.blocked(), calculator.threats()),
        "REPORT mean=%d median=%d max=%d p90=%d"
        % (
            calculator.mean_risk(),
            calculator.median_risk(),
            calculator.max_risk(),
            calculator.p90_risk(),
        ),
    ]
