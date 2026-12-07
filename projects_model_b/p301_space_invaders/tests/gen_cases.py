"""Deterministic generator for the Space Invaders protocol suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)


def dump_case(case_id, body):
    """Write one normalized input file."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(body).strip() + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")


def command_block(*lines):
    """Small readability helper for static scenarios."""
    return list(lines)


def random_stress(total, churn=False):
    """Generate a long deterministic mixed-command session."""
    body = ["INIT width=9 shields=3"]
    views = ["state", "stats", "roster", "top"]
    kinds = ["SCOUT", "DRONE", "TANK"]
    for index in range(total):
        gate = RNG.randrange(100)
        if index and index % (71 if churn else 103) == 0:
            body.append("INIT width=%d shields=%d" %
                        (RNG.randint(5, 12), RNG.randint(0, 8)))
        elif gate < 25:
            body.append("SPAWN kind=%s x=%d hp=%d" %
                        (RNG.choice(kinds), RNG.randint(0, 8),
                         RNG.randint(1, 4)))
        elif gate < 45:
            body.append("FIRE id=%d" % RNG.randint(1, 14))
        elif gate < 62:
            body.append("MOVE delta=%d" % RNG.randint(-3, 3))
        elif gate < 78:
            body.append("STEP n=%d" % RNG.randint(1, 4))
        elif gate < 87:
            body.append("ROLLBACK steps=%d" % RNG.randint(1, 3))
        else:
            view = RNG.choice(views)
            if view == "roster":
                body.append("REPORT view=roster kind=%s" %
                            RNG.choice(kinds))
            elif view == "top":
                body.append("REPORT view=top n=%d" % RNG.randint(1, 5))
            else:
                body.append("REPORT view=%s" % view)
    body.extend(["REPORT view=state", "REPORT view=stats", "EXIT"])
    return body


def build_specs():
    """Return the 20 scenario definitions in manifest order."""
    specs = []
    def add(case_id, tag, description, body):
        specs.append((case_id, tag, description, body))

    add("01_smoke_basic", "smoke", "Initialize, spawn one scout and inspect state.",
        command_block("INIT width=9 shields=3", "SPAWN kind=SCOUT x=2 hp=1",
                      "REPORT view=state", "REPORT view=roster", "EXIT"))
    add("02_smoke_workflow", "smoke", "Full create-move-fire-step-rollback cycle.",
        command_block("INIT width=9 shields=3", "SPAWN kind=SCOUT x=2 hp=2",
                      "SPAWN kind=DRONE x=6 hp=1", "SPAWN kind=TANK x=4 hp=3",
                      "MOVE delta=-1", "FIRE id=1", "STEP n=2",
                      "REPORT view=state", "REPORT view=top n=3",
                      "ROLLBACK steps=1", "REPORT view=state", "QUIT"))
    add("03_func_init_reset", "functional", "Reinitialize and clear prior aliens.",
        command_block("INIT width=7 shields=1", "SPAWN kind=SCOUT x=0 hp=1",
                      "SPAWN kind=DRONE x=6 hp=2", "MOVE delta=3",
                      "INIT width=11 shields=5", "REPORT view=state",
                      "REPORT view=roster", "EXIT"))
    add("04_func_spawn_mixed", "functional", "Register all three alien classes.",
        command_block("INIT width=10 shields=2", "SPAWN kind=DRONE x=1 hp=2",
                      "SPAWN kind=TANK x=8 hp=5", "SPAWN kind=SCOUT x=5 hp=3",
                      "SPAWN kind=DRONE x=3 hp=1", "REPORT view=roster",
                      "REPORT view=top n=4", "EXIT"))
    add("05_func_fire_destroy", "functional", "Damage, destruction and dead-target errors.",
        command_block("INIT width=8 shields=4", "SPAWN kind=SCOUT x=3 hp=1",
                      "FIRE id=1", "FIRE id=1", "SPAWN kind=TANK x=5 hp=3",
                      "FIRE id=2", "FIRE id=2", "REPORT view=state",
                      "REPORT view=stats", "EXIT"))
    add("06_func_rollback_chain", "functional", "Nested rollback restores coherent frames.",
        command_block("INIT width=9 shields=3", "SPAWN kind=SCOUT x=2 hp=2",
                      "MOVE delta=2", "FIRE id=1", "STEP n=3",
                      "ROLLBACK steps=2", "REPORT view=roster",
                      "ROLLBACK steps=1", "REPORT view=state",
                      "ROLLBACK steps=4", "REPORT view=state", "EXIT"))
    add("07_func_roster_filter", "functional", "Kind predicate filtering with empty result.",
        command_block("INIT width=9 shields=4", "SPAWN kind=SCOUT x=1 hp=1",
                      "SPAWN kind=DRONE x=3 hp=2", "SPAWN kind=TANK x=7 hp=3",
                      "SPAWN kind=DRONE x=4 hp=1", "REPORT view=roster kind=DRONE",
                      "REPORT view=roster kind=TANK", "REPORT view=roster kind=SCOUT",
                      "EXIT"))
    add("08_func_top_ties", "functional", "Top-K ordering uses points then id.",
        command_block("INIT width=9 shields=2", "SPAWN kind=SCOUT x=1 hp=2",
                      "SPAWN kind=SCOUT x=2 hp=2", "SPAWN kind=TANK x=3 hp=1",
                      "SPAWN kind=DRONE x=4 hp=3", "REPORT view=top n=3",
                      "FIRE id=3", "REPORT view=top n=4", "REPORT view=top n=2",
                      "EXIT"))
    add("09_func_stats_math", "functional", "Integer mean, median and hit-point rollups.",
        command_block("INIT width=12 shields=6", "SPAWN kind=SCOUT x=0 hp=2",
                      "SPAWN kind=TANK x=4 hp=4", "SPAWN kind=DRONE x=9 hp=3",
                      "SPAWN kind=SCOUT x=11 hp=1", "STEP n=2", "FIRE id=2",
                      "FIRE id=3", "REPORT view=stats", "REPORT view=state",
                      "EXIT"))
    add("10_func_cross_state", "functional", "State survives across all seven commands.",
        command_block("INIT width=8 shields=2", "SPAWN kind=DRONE x=2 hp=2",
                      "MOVE delta=-1", "FIRE id=1", "STEP n=1",
                      "ROLLBACK steps=2", "SPAWN kind=SCOUT x=4 hp=1",
                      "REPORT view=state", "REPORT view=roster",
                      "REPORT view=top n=3", "EXIT"))
    add("11_edge_empty", "boundary", "Queries before INIT and empty aggregate reports.",
        command_block("REPORT view=state", "REPORT view=roster",
                      "REPORT view=stats", "REPORT view=top n=5",
                      "INIT width=5 shields=0", "REPORT view=state",
                      "REPORT view=roster", "REPORT view=stats",
                      "REPORT view=top n=1", "EXIT"))
    add("12_edge_thresholds", "boundary", "Inclusive bounds at width, shield and hp edges.",
        command_block("INIT width=5 shields=0", "SPAWN kind=SCOUT x=0 hp=1",
                      "SPAWN kind=TANK x=4 hp=5", "MOVE delta=-3",
                      "MOVE delta=-2", "FIRE id=1", "STEP n=1", "STEP n=20",
                      "REPORT view=stats", "REPORT view=state", "EXIT"))
    add("13_edge_zero_neg_extremes", "boundary", "Extreme deltas, ids and rollback depths.",
        command_block("INIT width=20 shields=10", "MOVE delta=3", "MOVE delta=3",
                      "MOVE delta=3", "MOVE delta=3", "SPAWN kind=SCOUT x=-1 hp=1",
                      "SPAWN kind=SCOUT x=20 hp=1", "SPAWN kind=DRONE x=20 hp=0",
                      "SPAWN kind=TANK x=0 hp=6", "FIRE id=9999",
                      "ROLLBACK steps=20", "STEP n=20", "REPORT view=stats",
                      "FIRE id=1", "EXIT"))
    add("14_edge_single_and_ties", "boundary", "Singleton metrics and stable id ties.",
        command_block("INIT width=5 shields=1", "SPAWN kind=DRONE x=2 hp=1",
                      "REPORT view=stats", "REPORT view=top n=1",
                      "SPAWN kind=SCOUT x=0 hp=2", "SPAWN kind=SCOUT x=4 hp=2",
                      "REPORT view=top n=5", "ROLLBACK steps=1",
                      "REPORT view=roster", "EXIT"))
    add("15_cf_early_exits", "control_flow", "Blank lines and EXIT short-circuit trailing input.",
        command_block("", "INIT width=6 shields=2", "SPAWN kind=SCOUT x=1 hp=1",
                      "", "REPORT view=state", "EXIT", "SPAWN kind=TANK x=2 hp=5",
                      "REPORT view=roster"))
    add("16_cf_loop_continue", "control_flow", "Invalid lines do not stop the protocol loop.",
        command_block("NOPE", "INIT width=7 shields=2", "BROKEN key",
                      "REPORT view=state", "SPAWN kind=DRONE x=2 hp=2",
                      "FIRE id=0", "STEP n=2", "REPORT view=roster",
                      "", "REPORT view=top n=2", "QUIT", "MOVE delta=1"))
    add("17_err_syntax_args", "error_handling", "Malformed grammar, types, keys and ranges.",
        command_block("INIT width=abc shields=3", "INIT width=4 shields=3",
                      "INIT width=21 shields=11", "INIT width=9 shields=3 extra=1",
                      "INIT width=9 shields=3", "SPAWN kind=UFO x=2 hp=1",
                      "SPAWN kind=SCOUT x=2 hp=0", "SPAWN kind=SCOUT x=9 hp=1",
                      "MOVE delta=4", "MOVE delta=+1", "FIRE id=two",
                      "STEP n=0", "REPORT view=secret", "REPORT view=state n=x",
                      "REPORT view=state", "EXIT"))
    add("18_err_domain_recovery", "error_handling", "Missing/dead ids recover after errors.",
        command_block("INIT width=8 shields=3", "FIRE id=1", "MOVE delta=-3",
                      "SPAWN kind=TANK x=2 hp=2", "FIRE id=1", "FIRE id=1",
                      "ROLLBACK steps=1", "ROLLBACK steps=1",
                      "SPAWN kind=SCOUT x=5 hp=1", "FIRE id=2",
                      "REPORT view=state", "REPORT view=stats", "EXIT"))
    add("19_stress_scale", "stress", "Large deterministic mixed command stream.",
        random_stress(620))
    add("20_stress_churn", "stress", "Adversarial create/update/rollback churn cycles.",
        random_stress(680, churn=True))
    return specs


def main():
    """Generate cases and the schema-compliant manifest."""
    specs = build_specs()
    cases = []
    for case_id, tag, description, body in specs:
        dump_case(case_id, body)
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p301_space_invaders",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2),
                                        encoding="utf-8")
    print("generated %d cases with seed 7777" % len(cases))


if __name__ == "__main__":
    main()
