"""Integer statistical rollups and report rendering."""
from __future__ import annotations

from domain import Device
from lexer import CommandError, decode_int, decode_options
from registry import Repository


class MetricsCalculator:
    """Pure helpers over ordered device collections."""

    @staticmethod
    def summary(devices: list[Device]) -> dict[str, int]:
        scores = sorted(device.score for device in devices)
        total = 0
        for value in scores:
            total += value
        count = len(scores)
        avg = total // count if count else 0
        if count == 0:
            median = 0
        elif count % 2:
            median = scores[count // 2]
        else:
            median = (scores[count // 2 - 1] + scores[count // 2]) // 2
        p90 = scores[((count - 1) * 90) // 100] if count else 0
        risk_total = 0
        for device in devices:
            risk_total += device.risk
        return {
            "count": count, "avg": avg, "median": median,
            "p90": p90, "risk": risk_total,
        }

    @staticmethod
    def leaderboard(devices: list[Device], top: int) -> list[Device]:
        ordered = sorted(devices, key=lambda d: (-d.risk, -d.score, d.id))
        return ordered[:top]


def handle_report(repository: Repository, tokens: list[str]) -> None:
    """Dispatch summary and leaderboard report modes."""
    options = decode_options(tokens)
    mode = options.get("mode", "summary")
    if mode not in ("summary", "leaderboard"):
        raise CommandError("BAD_OPTION")
    top = 5
    if "top" in options:
        if mode != "leaderboard":
            raise CommandError("BAD_OPTION")
        top = decode_int(options["top"], 1, 20, "BAD_OPTION")
    if any(key not in ("mode", "top") for key in options):
        raise CommandError("BAD_OPTION")
    devices = repository.all_devices()
    if mode == "summary":
        stats = MetricsCalculator.summary(devices)
        counts = repository.status_counts()
        print(f"OK REPORT count={stats['count']} active={counts['active']} "
              f"quarantined={counts['quarantined']} offline={counts['offline']} "
              f"avg={stats['avg']} median={stats['median']} p90={stats['p90']} "
              f"risk={stats['risk']}")
        return
    ranked = MetricsCalculator.leaderboard(devices, top)
    print(f"OK REPORT count={len(ranked)} mode=leaderboard")
    for position, device in enumerate(ranked, 1):
        print(f"RANK pos={position} id={device.id} score={device.score} "
              f"risk={device.risk} status={device.status}")
