"""Integer-only fleet statistics and canonical output formatting."""

from typing import Dict, List

import domain


class MetricsCalculator:
    """Computes rollups from the current registry contents."""

    def summarize(self, enemies: List[Dict[str, object]]) -> Dict[str, int]:
        alive = [int(enemy["hull"]) for enemy in enemies if int(enemy["hull"]) > 0]
        threats = sorted(int(enemy["threat"]) for enemy in enemies)
        bounties = [int(enemy["bounty"]) for enemy in enemies]
        total = len(enemies)
        mean_hull = sum(alive) // len(alive) if alive else 0
        if not alive:
            median_hull = 0
        elif len(alive) % 2 == 1:
            median_hull = sorted(alive)[len(alive) // 2]
        else:
            ordered = sorted(alive)
            median_hull = (ordered[len(alive) // 2 - 1] + ordered[len(alive) // 2]) // 2
        p90_threat = 0
        if threats:
            rank = (9 * len(threats) + 9) // 10
            p90_threat = threats[max(0, rank - 1)]
        outliers = sum(1 for hull in alive if mean_hull > 0 and hull > mean_hull * 2)
        return {
            "total": total,
            "alive": len(alive),
            "destroyed": total - len(alive),
            "mean_hull": mean_hull,
            "median_hull": median_hull,
            "p90_threat": p90_threat,
            "max_threat": threats[-1] if threats else 0,
            "mean_bounty": sum(bounties) // total if total else 0,
            "outliers": outliers,
        }

    def header(self, world: Dict[str, object], metrics: Dict[str, int],
               matched: int, shown: int) -> str:
        return ("OK REPORT callsign=%s tick=%d score=%d hull=%d shield=%d energy=%d "
                "credits=%d total=%d alive=%d destroyed=%d match=%d shown=%d "
                "mean_hull=%d median_hull=%d p90_threat=%d max_threat=%d "
                "mean_bounty=%d outliers=%d"
                % (world["callsign"], int(world["tick"]), int(world["score"]),
                   int(world["hull"]), int(world["shield"]), int(world["energy"]),
                   int(world["credits"]), metrics["total"], metrics["alive"],
                   metrics["destroyed"], matched, shown, metrics["mean_hull"],
                   metrics["median_hull"], metrics["p90_threat"], metrics["max_threat"],
                   metrics["mean_bounty"], metrics["outliers"]))

    def row(self, enemy: Dict[str, object]) -> str:
        return ("ROW id=%s hull=%d threat=%d bounty=%d state=%s"
                % (enemy["id"], int(enemy["hull"]), int(enemy["threat"]),
                   int(enemy["bounty"]), domain.enemy_state(enemy)))
