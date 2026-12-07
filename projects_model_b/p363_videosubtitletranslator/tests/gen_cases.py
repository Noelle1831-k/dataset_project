"""Deterministic case generator for the Model-B subtitle translator."""
import json
import os
import random

SEED = 7777
LANGS = ["en", "es", "fr", "de", "ja"]
FMTS = ["srt", "vtt"]
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")


def project_line(pid, cues=40, chars=900, src="en", dst="es", fmt="srt",
                 video=None):
    """Build one CREATE line with stable field order."""
    return ("CREATE id=%s video=%s src=%s dst=%s fmt=%s cues=%d chars=%d"
            % (pid, video or ("clip_" + pid), src, dst, fmt, cues, chars))


def smoke_basic():
    lines = [project_line("promo", 120, 4800),
             project_line("trailer", 60, 2100, "fr", "de", "vtt"),
             "TRANSLATE id=promo segs=30",
             "FILTER by=cost",
             "REPORT",
             "EXIT"]
    return lines, "two projects, one translation, cost filter and totals"


def smoke_workflow():
    return [project_line("ep01", 300, 12000),
            "TRANSLATE id=ep01 segs=300",
            "LOCK id=ep01",
            "REPORT id=ep01",
            "FILTER status=locked",
            "ROLLBACK n=2",
            "REPORT id=ep01",
            "EXIT"], "full lifecycle then a two-step rollback"


def func_create():
    lines = [project_line("a01", 25, 400, "en", "ja", "srt"),
             project_line("a02", 90, 1500, "es", "fr", "vtt"),
             project_line("a03", 12, 0, "de", "it", "srt"),
             project_line("a01", 5, 10),
             "FILTER fmt=vtt",
             "REPORT",
             "EXIT"]
    return lines, "creation across languages, duplicate refusal, format filter"


def func_translate():
    lines = [project_line("t01", 8, 100),
             "TRANSLATE id=t01 segs=0",
             "TRANSLATE id=t01 segs=2",
             "TRANSLATE id=t01 segs=8",
             "TRANSLATE id=t01 segs=8",
             "FILTER status=complete",
             "REPORT id=t01",
             "EXIT"]
    return lines, "coverage and status transitions across four translations"


def func_revise():
    lines = [project_line("r01", 10, 100),
             "TRANSLATE id=r01 segs=10",
             "REVISE id=r01 cues=50 chars=900",
             "REPORT id=r01",
             "REVISE id=r01 cues=50 chars=900 fmt=vtt",
             "REPORT id=r01",
             "REVISE id=r01 cues=7 chars=3",
             "REPORT id=r01",
             "EXIT"]
    return lines, "revision resets coverage, bumps rev and recomputes cost"


def func_lock():
    lines = [project_line("l01", 20, 80),
             "LOCK id=l01",
             "LOCK id=l01",
             "TRANSLATE id=l01 segs=4",
             "REVISE id=l01 cues=9 chars=9",
             "FILTER status=locked",
             "REPORT",
             "EXIT"]
    return lines, "lock idempotence and freeze errors on translate/revise"


def func_rollback():
    lines = [project_line("c1", 30, 200),
             project_line("c2", 40, 300),
             project_line("c3", 50, 400),
             "TRANSLATE id=c1 segs=15",
             "REVISE id=c2 cues=44 chars=333",
             "LOCK id=c3",
             "REPORT",
             "ROLLBACK n=3",
             "REPORT",
             "ROLLBACK n=3",
             "REPORT",
             "EXIT"]
    return lines, "two consecutive three-step rollback chains"


def func_filter():
    lines = [project_line("f1", 5, 60, "en", "es"),
             project_line("f2", 60, 900, "en", "fr", "vtt"),
             project_line("f3", 300, 100, "ja", "ko"),
             project_line("f4", 300, 7000, "de", "es"),
             "FILTER src=en",
             "FILTER mincues=60 maxcues=300 by=cues",
             "FILTER dst=es k=1 by=chars",
             "FILTER status=open fmt=srt by=cost",
             "FILTER mincues=10 maxcues=4",
             "EXIT"]
    return lines, "conjunctive predicates, ordering, limit and bad range"


def func_leaderboard():
    lines = [project_line("g1", 30, 300),
             project_line("g2", 30, 300),
             project_line("g3", 30, 300),
             project_line("g4", 90, 10),
             "LEADERBOARD k=3 by=cues",
             "LEADERBOARD k=3 by=cost",
             "LEADERBOARD k=2 by=coverage",
             "LEADERBOARD k=2 by=id",
             "EXIT"]
    return lines, "leaderboard ties broken by ascending identifier"


def func_report():
    lines = []
    for i in range(1, 8):
        lines.append(project_line("m%02d" % i, 10 * i, 100 * i))
    lines.append("REPORT")
    lines.append("REPORT id=m03")
    lines.append("TRANSLATE id=m07 segs=35")
    lines.append("REPORT")
    lines.append("LEADERBOARD k=9 by=chars")
    lines.append("EXIT")
    return lines, "registry rollup mean, median, p90 and outlier counting"


def edge_empty():
    return ["", "   ", "", "REPORT", "FILTER", "LEADERBOARD k=3 by=cues",
            "ROLLBACK n=1", "", "EXIT", "", "CREATE id=zz video=zz src=en dst=es fmt=srt cues=1 chars=0"], \
           "empty registry queries and rollback on an empty journal"


def edge_thresholds():
    lines = [project_line("h1", 20000, 1000)]
    for segs in (9998, 10000, 10002, 19998, 20000):
        lines.append("TRANSLATE id=h1 segs=%d" % segs)
    lines += ["FILTER mincues=20000 maxcues=20000", "FILTER mincues=19999",
              "REPORT id=h1", "EXIT"]
    return lines, "coverage sweeps around 4999, 5000, 5001, 9999 and 10000 bps"


def edge_extremes():
    lines = [project_line("z1", 1, 0),
             project_line("z2", 400000, 8000000),
             "TRANSLATE id=z1 segs=0",
             "TRANSLATE id=z2 segs=0",
             "TRANSLATE id=z1 segs=-1",
             "CREATE id=z3 video=z3 src=en dst=es fmt=srt cues=0 chars=0",
             "CREATE id=z4 video=z4 src=en dst=es fmt=srt cues=400001 chars=0",
             "FILTER mincues=0 maxcues=400000 by=cues",
             "REPORT",
             "EXIT"]
    return lines, "zero and maximum footprints plus negative/over-limit rejection"


def edge_ties():
    return [project_line("s1", 10, 40),
            "LEADERBOARD k=5 by=cues",
            "FILTER k=4 by=coverage",
            "TRANSLATE id=s1 segs=5",
            "LEADERBOARD k=1 by=coverage",
            "REPORT id=s1",
            "EXIT"], "single entity, repeated ties and limit larger than registry"


def cf_early_exit():
    return [project_line("x1", 10, 40),
            "TRANSLATE id=x1 segs=10",
            "QUIT",
            "CREATE id=x2 video=x2 src=en dst=es fmt=srt cues=5 chars=5",
            "REPORT"], "QUIT terminates before the trailing create and report"


def cf_branch_loop():
    lines = ["", project_line("b1", 3, 9), "", "TRANSLATE id=b1 segs=1",
             "REPORT id=b1", "FILTER k=0", "", "FILTER status=partial k=2",
             "TRANSLATE id=b1 segs=3", "FILTER status=complete",
             "ROLLBACK n=1", "REPORT", "EXIT"]
    return lines, "blank-line continuation, guarded limits and alternating branches"


def err_syntax():
    return ["CREATE id=bad", "CREATE id=bad video=v src=en dst=es fmt=srt cues=x chars=1",
            "CREATE id=bad video=v src=en dst=es fmt=mp4 cues=1 chars=1",
            "CREATE id=bad video=v src=en dst=en fmt=srt cues=1 chars=1",
            "CREATE id=ok video=ok src=en dst=es fmt=srt cues=1 chars=1 extra=7",
            "TRANSLATE id=ok segs=1=2", "TRANSLATE id=ok segs=1",
            "FILTER status=bogus", "LEADERBOARD k=0 by=cues",
            "GRIND now=1", "REPORT", "EXIT"], \
           "syntax, enum, duplicate-argument and verb errors with valid tail"


def err_recovery():
    return ["TRANSLATE id=ghost segs=1",
            "REVISE id=ghost cues=2 chars=2",
            "LOCK id=ghost",
            project_line("k1", 6, 30),
            project_line("k1", 6, 30),
            "TRANSLATE id=k1 segs=7",
            "ROLLBACK n=9",
            "TRANSLATE id=k1 segs=6",
            "LOCK id=k1",
            "TRANSLATE id=k1 segs=0",
            "REVISE id=k1 cues=4 chars=10",
            "FILTER",
            "REPORT",
            "EXIT"], "missing ids, duplicate create, bad ranges, then recovery"


def stress_scale(rng):
    lines = []
    ids = []
    for i in range(100):
        pid = "p%03d" % i
        ids.append(pid)
        cues = rng.randint(1, 500)
        chars = rng.randint(0, 6000)
        lines.append(project_line(pid, cues, chars,
                                  rng.choice(LANGS), rng.choice(LANGS),
                                  rng.choice(FMTS)))
        if lines[-1].split(" src=")[1][:2] == lines[-1].split(" dst=")[1][:2]:
            lines[-1] = project_line(pid, cues, chars, "en", "es",
                                     rng.choice(FMTS))
    for _ in range(480):
        pid = rng.choice(ids)
        pick = rng.randint(0, 9)
        if pick < 5:
            cues = rng.choice([1, 5, 50, 500])
            lines.append("TRANSLATE id=%s segs=%d" % (pid, rng.randint(0, cues)))
        elif pick < 7:
            lines.append("FILTER by=%s k=%d" % (rng.choice(["cost", "cues", "chars"]),
                                                rng.randint(1, 4)))
        elif pick < 9:
            lines.append("REVISE id=%s cues=%d chars=%d" % (pid, rng.randint(1, 400),
                                                            rng.randint(0, 5000)))
        else:
            lines.append("LEADERBOARD k=%d by=%s" % (rng.randint(1, 5),
                                                      rng.choice(["cues", "cost"])))
    lines += ["REPORT", "ROLLBACK n=50", "REPORT", "EXIT"]
    return lines, "630 mixed commands over 100 projects with a 50-step rollback"


def stress_churn(rng):
    lines = []
    ids = ["ch%02d" % i for i in range(20)]
    for step in range(520):
        pid = rng.choice(ids)
        pick = rng.randint(0, 11)
        if pick == 0:
            lines.append(project_line(pid, rng.randint(1, 120), rng.randint(0, 900)))
        elif pick <= 3:
            cues = rng.choice([1, 10, 40, 120])
            lines.append("TRANSLATE id=%s segs=%d" % (pid, rng.randint(0, cues)))
        elif pick == 4:
            lines.append("LOCK id=%s" % pid)
        elif pick <= 6:
            lines.append("ROLLBACK n=%d" % rng.randint(1, 3))
        elif pick <= 8:
            lines.append("FILTER status=%s by=cost k=%d"
                         % (rng.choice(["open", "partial", "complete", "locked"]),
                            rng.randint(1, 5)))
        elif pick == 9:
            lines.append("REPORT id=%s" % pid)
        elif pick == 10:
            lines.append("REVISE id=%s cues=%d chars=%d" % (pid, rng.randint(1, 200),
                                                            rng.randint(0, 2000)))
        else:
            lines.append("LEADERBOARD k=%d by=%s" % (rng.randint(1, 4),
                                                      rng.choice(["coverage", "chars"])))
    lines += ["REPORT", "FILTER", "EXIT"]
    return lines, "520 interleaved create/translate/lock/rollback/query cycles"


def main():
    """Write every case input plus the manifest."""
    os.makedirs(CASES, exist_ok=True)
    rng = random.Random(SEED)
    plan = [
        ("01_smoke_basic", "smoke", smoke_basic()),
        ("02_smoke_workflow", "smoke", smoke_workflow()),
        ("03_func_create", "functional", func_create()),
        ("04_func_translate", "functional", func_translate()),
        ("05_func_revise", "functional", func_revise()),
        ("06_func_lock", "functional", func_lock()),
        ("07_func_rollback", "functional", func_rollback()),
        ("08_func_filter", "functional", func_filter()),
        ("09_func_leaderboard", "functional", func_leaderboard()),
        ("10_func_report", "functional", func_report()),
        ("11_edge_empty", "boundary", edge_empty()),
        ("12_edge_thresholds", "boundary", edge_thresholds()),
        ("13_edge_zero_neg_extremes", "boundary", edge_extremes()),
        ("14_edge_single_and_ties", "boundary", edge_ties()),
        ("15_cf_early_exits", "control_flow", cf_early_exit()),
        ("16_cf_loop_continue_break", "control_flow", cf_branch_loop()),
        ("17_err_syntax_args", "error_handling", err_syntax()),
        ("18_err_domain_recovery", "error_handling", err_recovery()),
        ("19_stress_scale", "stress", stress_scale(rng)),
        ("20_stress_adversarial_churn", "stress", stress_churn(rng)),
    ]
    manifest = {"schema_version": "2.0",
                "task_id": "p363_videosubtitletranslator",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for name, tag, (lines, note) in plan:
        path = os.path.join(CASES, name + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append({
            "id": name, "tag": tag,
            "in_file": "cases/%s.in" % name,
            "out_file": "cases/%s.out" % name,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": note,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(plan))


if __name__ == "__main__":
    main()
