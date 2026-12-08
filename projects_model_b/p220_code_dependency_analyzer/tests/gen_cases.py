"""Deterministic case generator for p220_code_dependency_analyzer (Model-B)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)

NAMES = ["core", "io", "net", "db", "auth", "cache", "api", "ui", "util"]


def mod(i):
    """Stable module name from an index."""
    return "%s%d" % (NAMES[i % len(NAMES)], i)


def basic_case():
    lines = ["REGISTER core 1200", "REGISTER io 340", "REGISTER db 760",
             "REGISTER api 980", "DEPEND core io", "DEPEND core db",
             "DEPEND api core", "ANALYZE", "INSPECT core", "IMPACT db",
             "METRICS", "LEADERBOARD 3"]
    return lines


def workflow_case():
    lines = ["REGISTER alpha 500", "REGISTER beta 400", "REGISTER gamma 300",
             "DEPEND alpha beta", "DEPEND beta gamma", "DEPEND alpha gamma",
             "INSPECT alpha", "UNDEPEND alpha gamma", "IMPACT gamma",
             "REMOVE beta", "ANALYZE", "ROLLBACK 1", "ANALYZE",
             "ROLLBACK 2", "LEADERBOARD 2"]
    return lines


def register_inspect_case():
    lines = ["REGISTER svc.a 100", "REGISTER svc.b 100", "REGISTER svc.c 0",
             "REGISTER svc-d 250", "REGISTER svc_e 999999",
             "INSPECT svc.c", "INSPECT svc_e", "DEPEND svc.a svc.b",
             "DEPEND svc.b svc.c", "DEPEND svc.b svc-d", "INSPECT svc.b",
             "METRICS"]
    return lines


def chain_case():
    lines = []
    for i in range(1, 9):
        lines.append("REGISTER m%d %d" % (i, i * 40))
    for i in range(1, 8):
        lines.append("DEPEND m%d m%d" % (i, i + 1))
    lines.append("IMPACT m1")
    lines.append("IMPACT m8")
    lines.append("INSPECT m1")
    lines.append("ANALYZE")
    return lines


def cycle_case():
    lines = ["REGISTER a 10", "REGISTER b 20", "REGISTER c 30", "REGISTER d 40",
             "DEPEND a b", "DEPEND b c", "DEPEND c d", "DEPEND d a",
             "DEPEND c a", "DEPEND a c", "DEPEND b b", "DEPEND d c",
             "INSPECT a", "LEADERBOARD 4", "ROLLBACK 1", "ANALYZE"]
    return lines


def remove_case():
    lines = ["REGISTER hub 700", "REGISTER l1 100", "REGISTER l2 200",
             "REGISTER l3 300", "DEPEND hub l1", "DEPEND hub l2",
             "DEPEND hub l3", "DEPEND l1 l2", "DEPEND l2 l3", "DEPEND l3 hub",
             "ANALYZE", "REMOVE hub", "ANALYZE", "INSPECT l2",
             "ROLLBACK 1", "ANALYZE"]
    return lines


def rollback_case():
    lines = ["REGISTER x 10", "REGISTER y 20", "REGISTER z 30",
             "DEPEND x y", "DEPEND y z", "DEPEND x z"]
    for step in ("1", "2", "3", "1"):
        lines.append("ROLLBACK " + step)
        lines.append("ANALYZE")
    lines.append("ROLLBACK 50")
    lines.append("LEADERBOARD")
    return lines


def leaderboard_ties_case():
    lines = ["REGISTER d1 500", "REGISTER d2 500", "REGISTER d3 500",
             "REGISTER e1 100", "REGISTER e2 100", "REGISTER hub 50",
             "DEPEND d1 hub", "DEPEND d2 hub", "DEPEND d3 hub",
             "DEPEND e1 d1", "DEPEND e2 d1", "DEPEND hub e1",
             "LEADERBOARD 3", "LEADERBOARD 6", "LEADERBOARD 1"]
    return lines


def impact_case():
    lines = ["REGISTER leaf 30", "REGISTER mid1 60", "REGISTER mid2 90",
             "REGISTER top 120", "REGISTER side 15",
             "DEPEND mid1 leaf", "DEPEND mid2 leaf", "DEPEND top mid1",
             "DEPEND top mid2", "DEPEND mid1 mid2", "DEPEND side top",
             "IMPACT leaf", "IMPACT mid2", "IMPACT top", "IMPACT side",
             "IMPACT missing"]
    return lines


def metrics_case():
    lines = ["REGISTER a 0", "REGISTER b 40", "REGISTER c 80",
             "REGISTER d 160", "REGISTER e 320", "REGISTER f 1000",
             "METRICS", "DEPEND a b", "METRICS", "ROLLBACK 1", "METRICS"]
    return lines


def undepend_rejoin_case():
    lines = ["REGISTER p 10", "REGISTER q 20", "REGISTER r 30",
             "DEPEND p q", "DEPEND q r", "DEPEND p r",
             "UNDEPEND q r", "UNDEPEND q r", "DEPEND r p",
             "DEPEND q r", "ANALYZE", "INSPECT p", "IMPACT r"]
    return lines


def inspect_after_rollback_case():
    lines = ["REGISTER one 11", "REGISTER two 22", "DEPEND one two",
             "INSPECT one", "REGISTER three 33", "DEPEND three one",
             "INSPECT three", "ROLLBACK 1", "INSPECT one",
             "ROLLBACK 1", "INSPECT one", "REMOVE one", "INSPECT two",
             "ROLLBACK 1", "ANALYZE"]
    return lines


def empty_case():
    lines = ["", "   ", "ANALYZE", "LEADERBOARD", "LEADERBOARD 3",
             "METRICS", "ROLLBACK", "ROLLBACK 4", "IMPACT ghost",
             "INSPECT ghost", "UNDEPEND a b", "DEPEND a b", "REMOVE a",
             "QUIT", "", "REGISTER never 1"]
    return lines


def thresholds_case():
    lines = ["REGISTER t0 0", "REGISTER tmax 1000000", "REGISTER tjunk 1000001",
             "LEADERBOARD 0", "LEADERBOARD 1", "LEADERBOARD 10000",
             "LEADERBOARD 10001", "ROLLBACK 0", "ROLLBACK 1",
             "ROLLBACK 100000", "ROLLBACK 100001", "METRICS",
             "REGISTER t32 %s" % "a" * 4]
    lines.append("REGISTER %s 5" % ("n" * 32))
    lines.append("REGISTER %s 6" % ("o" * 33))
    lines.append("INSPECT t0")
    lines.append("LEADERBOARD 2")
    return lines


def extremes_case():
    lines = ["REGISTER zero 0", "REGISTER negzero 0", "REGISTER tiny 1",
             "REGISTER huge 1000000"]
    lines += ["REGISTER minus -5", "REGISTER plus +5", "REGISTER alpha 5x"]
    lines += ["DEPEND zero zero", "DEPEND zero ghost", "DEPEND ghost zero"]
    lines += ["IMPACT zero", "INSPECT huge", "LEADERBOARD 4", "METRICS"]
    lines += ["REGISTER %s 12" % ("k" * 32)]
    lines += ["ANALYZE"]
    return lines


def single_ties_case():
    lines = ["REGISTER solo 888", "LEADERBOARD", "METRICS", "INSPECT solo",
             "DEPEND solo solo", "IMPACT solo", "ROLLBACK", "ANALYZE"]
    lines += ["REGISTER b1 111", "REGISTER a2 111", "REGISTER c3 111"]
    lines += ["LEADERBOARD 3", "LEADERBOARD 2"]
    return lines


def early_exit_case():
    lines = ["REGISTER keep 42", "DEPEND keep keep",
             "ANALYZE", "EXIT", "REGISTER dropped 7", "ANALYZE"]
    return lines


def loop_break_case():
    lines = ["REGISTER r1 1", "REGISTER r2 2", "REGISTER r3 3",
             "DEPEND r1 r2", "DEPEND r2 r3"]
    for _ in range(3):
        lines.append("UNDEPEND r1 r2")
        lines.append("DEPEND r1 r2")
    lines.append("ROLLBACK 99")
    lines.append("LEADERBOARD")
    lines.append("ANALYZE")
    lines.append("QUIT")
    return lines


def syntax_args_case():
    lines = ["REGISTER", "REGISTER solo", "REGISTER solo 1 extra",
             "REGISTER 9bad 5", "REGISTER bad-name! 5",
             "DEPEND a", "DEPEND a b c", "UNDEPEND", "REMOVE",
             "LEADERBOARD a", "LEADERBOARD 5 6", "IMPACT",
             "INSPECT a b", "", "unknown_cmd 1", "12345", "ROLLBACK x",
             "REGISTER ok 77", "INSPECT ok", "EXIT"]
    return lines


def domain_recovery_case():
    lines = ["REGISTER dup 10", "REGISTER dup 20", "REMOVE missing",
             "DEPEND dup missing", "DEPEND missing dup",
             "REGISTER other 30", "DEPEND dup dup",
             "DEPEND dup other", "DEPEND dup other", "DEPEND other dup",
             "UNDEPEND other dup", "UNDEPEND other dup",
             "INSPECT dup", "ANALYZE", "ROLLBACK 1", "ROLLBACK 1",
             "ANALYZE", "REGISTER dup 99", "LEADERBOARD 2", "EXIT"]
    return lines


def stress_scale_case():
    lines = []
    total = 130
    for i in range(total):
        lines.append("REGISTER %s %d" % (mod(i), RNG.randint(0, 9000)))
    edges = 0
    while edges < 420:
        a = RNG.randrange(0, total)
        b = RNG.randrange(0, total)
        if a == b:
            continue
        lines.append("DEPEND %s %s" % (mod(a), mod(b)))
        edges += 1
    for _ in range(40):
        lines.append("LEADERBOARD %d" % RNG.randint(1, 12))
        lines.append("IMPACT %s" % mod(RNG.randrange(0, total)))
    for _ in range(20):
        lines.append("ANALYZE")
        lines.append("METRICS")
    for _ in range(10):
        lines.append("ROLLBACK %d" % RNG.randint(1, 6))
    lines.append("LEADERBOARD 5")
    lines.append("EXIT")
    return lines


def adversarial_churn_case():
    lines = []
    active = []
    created = 0
    for i in range(240):
        choice = i % 6
        if choice == 0 or not active:
            name = "churn%d" % created
            created += 1
            active.append(name)
            lines.append("REGISTER %s %d" % (name, RNG.randint(0, 4000)))
        elif choice == 1 and len(active) >= 2:
            a = RNG.choice(active)
            b = RNG.choice(active)
            lines.append("DEPEND %s %s" % (a, b))
        elif choice == 2 and len(active) >= 2:
            a = RNG.choice(active)
            b = RNG.choice(active)
            lines.append("UNDEPEND %s %s" % (a, b))
        elif choice == 3 and len(active) >= 4:
            victim = RNG.choice(active)
            lines.append("REMOVE %s" % victim)
            active.remove(victim)
        elif choice == 4:
            lines.append("ROLLBACK %d" % RNG.randint(1, 3))
        else:
            lines.append("LEADERBOARD %d" % RNG.randint(1, 4))
            lines.append("IMPACT %s" % RNG.choice(active))
    lines.append("ANALYZE")
    lines.append("METRICS")
    lines.append("ROLLBACK 1")
    lines.append("ANALYZE")
    lines.append("QUIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", basic_case, "core graph registration and report"),
    ("02_smoke_workflow", "smoke", workflow_case, "create/link/unlink/remove/rollback flow"),
    ("03_func_register_inspect", "functional", register_inspect_case, "inspect retyping and loc extremes"),
    ("04_func_depend_chain", "functional", chain_case, "transitive chain impact reporting"),
    ("05_func_cycle_reject", "functional", cycle_case, "cycle screening rejects back edges"),
    ("06_func_remove_cascade", "functional", remove_case, "cascade delete of incident edges"),
    ("07_func_rollback_chain", "functional", rollback_case, "multi-step rollback replay"),
    ("08_func_leaderboard_ties", "functional", leaderboard_ties_case, "rank tie-breaks by loc then name"),
    ("09_func_impact_transitive", "functional", impact_case, "reverse reachability counts"),
    ("10_func_metrics_rollup", "functional", metrics_case, "mean median p90 aggregations"),
    ("11_edge_empty", "boundary", empty_case, "empty graph guards for every query"),
    ("12_edge_thresholds", "boundary", thresholds_case, "inclusive bounds sweeps at limits"),
    ("13_edge_zero_neg_extremes", "boundary", extremes_case, "zero, negative and overflow-adjacent tokens"),
    ("14_edge_single_and_ties", "boundary", single_ties_case, "singleton graph and equal rank keys"),
    ("15_cf_early_exits", "control_flow", early_exit_case, "EXIT short-circuits the loop"),
    ("16_cf_loop_continue_break", "control_flow", loop_break_case, "QUIT break and repeated undo"),
    ("17_err_syntax_args", "error_handling", syntax_args_case, "arity and token syntax failures"),
    ("18_err_domain_recovery", "error_handling", domain_recovery_case, "domain errors then valid recovery"),
    ("19_stress_scale", "stress", stress_scale_case, "scaled graph with 130 modules"),
    ("20_stress_adversarial_churn", "stress", adversarial_churn_case, "interleaved churn and rollback cycles"),
    ("21_func_undepend_rejoin", "functional", undepend_rejoin_case, "edge removal then re-add cycle check"),
    ("22_func_inspect_after_rollback", "functional", inspect_after_rollback_case, "inspect reflects rolled back state"),
]


def main():
    """Write every .in case file plus the manifest."""
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p220_code_dependency_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, builder, desc in CASES:
        lines = builder()
        text = "\n".join(lines) + "\n"
        name = cid + ".in"
        with open(os.path.join(CASES_DIR, name), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest["cases"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
