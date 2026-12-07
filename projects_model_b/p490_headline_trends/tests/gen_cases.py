"""Deterministic case generator for the Headline Trends engine (seed 7777)."""

import json
import os
import random

CATS = ("politics", "business", "tech", "sports", "science", "culture")
HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
OUT_DIR_NAME = "cases"


def reg(hid, cat, sent, reads, shares):
    """Render one REGISTER command line."""
    return "REGISTER id=%s cat=%s sent=%s reads=%s shares=%s" % (hid, cat, sent, reads, shares)


def upd(hid, **kw):
    """Render one UPDATE command line with optional fields."""
    parts = ["UPDATE", "id=" + hid]
    for key in ("cat", "sent", "reads", "shares"):
        if key in kw:
            parts.append("%s=%s" % (key, kw[key]))
    return " ".join(parts)


def build_cases(rnd):
    """Assemble the full (id, tag, description, lines) case table."""
    cases = []

    cases.append(("01_smoke_basic", "smoke", "Minimal register/leaderboard/report path", [
        reg("nw-01", "tech", 25, 12000, 300),
        reg("nw-02", "sports", -10, 8000, 90),
        reg("nw-03", "business", 60, 5000, 50),
        "LEADERBOARD k=3",
        "REPORT",
        "EXIT",
    ]))

    cases.append(("02_smoke_workflow", "smoke", "Register, update, browse, inspect then exit", [
        reg("wf-alpha", "politics", 12, 4200, 40),
        reg("wf-beta", "science", -35, 9100, 120),
        upd("wf-alpha", sent=48, reads=7800),
        "FILTER cat=politics order=heat",
        "INSPECT id=wf-beta",
        "LEADERBOARD k=5",
        "REPORT cat=science",
        "EXIT",
    ]))

    lines = []
    for idx, cat in enumerate(CATS):
        lines.append(reg("fn-reg-%02d" % idx, cat, idx * 9 - 20, 1000 + idx * 700, 10 * idx))
    lines.append(upd("fn-reg-00", sent=-60, reads=30000, shares=900))
    lines.append(upd("fn-reg-03", cat="tech", shares=250))
    lines.append(upd("fn-reg-05", reads=0, shares=0))
    lines.append("FILTER order=heat limit=4")
    lines.append("REPORT")
    cases.append(("03_func_register_update", "functional", "Create/update across categories", lines + ["EXIT"]))

    cases.append(("04_func_remove_rollback", "functional", "Removal followed by reverse replay", [
        reg("rm-a1", "tech", 30, 6000, 60),
        reg("rm-a2", "culture", -5, 2500, 25),
        reg("rm-a3", "business", 75, 1500, 400),
        "REMOVE id=rm-a2",
        "REMOVE id=rm-a1",
        "LEADERBOARD k=3",
        "ROLLBACK n=2",
        "LEADERBOARD k=3",
        "INSPECT id=rm-a2",
        "REPORT",
        "EXIT",
    ]))

    flt = []
    for sent in (-40, -10, 0, 22, 61):
        flt.append(reg("flt-%d" % (sent + 100), "tech", sent, 3000 + sent * 5, 40))
    flt += [
        "FILTER sent=lt sentv=0",
        "FILTER sent=le sentv=0 order=sent",
        "FILTER sent=eq sentv=22",
        "FILTER sent=ne sentv=0 order=id",
        "FILTER sent=ge sentv=22 limit=2",
        "FILTER sent=gt sentv=22",
        "FILTER minheat=3000 order=reads",
        "EXIT",
    ]
    cases.append(("05_func_filter_predicates", "functional", "Sentiment predicate matrix", flt))

    ties = [
        reg("tie-aa", "tech", 50, 4000, 0),
        reg("tie-bb", "tech", 50, 4000, 0),
        reg("tie-cc", "tech", 50, 9000, 0),
        reg("tie-dd", "sports", 0, 4000, 0),
        "FILTER order=heat",
        "FILTER order=reads",
        "FILTER order=sent limit=3",
        "FILTER order=id",
        "LEADERBOARD k=4",
        "EXIT",
    ]
    cases.append(("06_func_sort_ties", "functional", "Multi-key tie-breaking across order modes", ties))

    lb = []
    for idx in range(9):
        lb.append(reg("lb-%03d" % idx, CATS[idx % 6], 100 - idx * 5, 900 + idx * 640, idx * 90))
    lb += [
        "LEADERBOARD",
        "LEADERBOARD k=1",
        "LEADERBOARD k=50",
        "LEADERBOARD k=4 cat=tech",
        "LEADERBOARD k=2 cat=culture",
        "EXIT",
    ]
    cases.append(("07_func_leaderboard_topk", "functional", "Top-K sweeps with category narrowing", lb))

    stat = []
    for idx in range(8):
        stat.append(reg("st-%02d" % idx, "business", idx * 12, 500 + idx * 333, idx * 21))
    stat += [
        "REPORT",
        "REPORT cat=business",
        reg("st-08", "science", 5, 7000, 70),
        "REPORT",
        "INSPECT id=st-06",
        "EXIT",
    ]
    cases.append(("08_func_report_stats", "functional", "Mean/median/p90/outlier rollups", stat))

    insp = [
        reg("ins-1", "tech", 80, 12000, 500),
        reg("ins-2", "tech", 10, 500, 10),
        reg("ins-3", "tech", -70, 3000, 5),
        upd("ins-3", sent=95, reads=20000, shares=800),
        "INSPECT id=ins-1",
        "INSPECT id=ins-2",
        "INSPECT id=ins-3",
        "REPORT",
        "EXIT",
    ]
    cases.append(("09_func_inspect_rank", "functional", "Insight rows with rank and mean delta", insp))

    chain = [
        reg("cb-x", "sports", 5, 2000, 20),
        upd("cb-x", reads=4000),
        upd("cb-x", sent=30),
        upd("cb-x", shares=300),
        upd("cb-x", cat="tech"),
        "INSPECT id=cb-x",
        "ROLLBACK n=4",
        "INSPECT id=cb-x",
        "ROLLBACK n=1",
        "ROLLBACK n=1",
        "LEADERBOARD",
        "EXIT",
    ]
    cases.append(("10_func_rollback_chain", "functional", "Deep rollback chain over update history", chain))

    cases.append(("11_edge_empty", "boundary", "Queries against an empty registry", [
        "FILTER",
        "FILTER cat=tech",
        "LEADERBOARD k=7",
        "BOARD",
        "REPORT",
        "REPORT cat=sports",
        "INSPECT id=ghost-1",
        "ROLLBACK n=3",
        "ROLLBACK n=64",
        "EXIT",
    ]))

    thr = [
        reg("th-lo", "culture", -100, 0, 0),
        reg("th-zero", "culture", 0, 1000000, 0),
        reg("th-hi", "culture", 100, 0, 1000000),
        reg("th-mid", "culture", 0, 1000000, 1000000),
        "FILTER minheat=0",
        "FILTER minheat=1000000",
        "FILTER minheat=1000001",
        "FILTER limit=0",
        "FILTER limit=200",
        "LEADERBOARD k=1",
        "LEADERBOARD k=50",
        "REPORT",
        "EXIT",
    ]
    cases.append(("12_edge_thresholds", "boundary", "Exact boundary sweeps for heat/limit/k", thr))

    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero engagement and negative sentiment", [
        reg("zx-0", "science", -100, 0, 0),
        reg("zx-1", "science", -99, 0, 0),
        reg("zx-2", "science", -1, 0, 0),
        reg("zx-3", "science", 0, 0, 0),
        "FILTER order=heat",
        "REPORT",
        "LEADERBOARD k=2",
        "INSPECT id=zx-0",
        "INSPECT id=zx-3",
        "EXIT",
    ]))

    cases.append(("14_edge_single_and_ties", "boundary", "Single record plus repeated heat ties", [
        reg("sg-only", "politics", 0, 5000, 0),
        "INSPECT id=sg-only",
        "REPORT",
        "LEADERBOARD k=3",
        reg("sg-twin1", "politics", 0, 5000, 0),
        reg("sg-twin2", "politics", 0, 5000, 0),
        "FILTER order=heat",
        "LEADERBOARD k=3",
        "REPORT",
        "EXIT",
    ]))

    cases.append(("15_cf_early_exits", "control_flow", "Blank lines, unknown verb then early EXIT", [
        "",
        "   ",
        reg("cf-1", "tech", 3, 111, 7),
        "NOOP",
        "STATUS",
        "",
        "FILTER cat=tech",
        "EXIT",
        reg("cf-never", "tech", 50, 900, 90),
        "LEADERBOARD",
    ]))

    cf = []
    for idx in range(12):
        cf.append(reg("lp-%02d" % idx, CATS[idx % 6], idx - 6, 1000 + idx * 400, idx * 30))
        if idx % 3 == 0:
            cf.append("UPDATE id=lp-%02d sent=%d reads=%d" % (idx, idx * 4 - 20, 2500 + idx * 100))
        if idx % 4 == 0:
            cf.append("FILTER minheat=%d order=id" % (idx * 200))
        if idx % 5 == 0:
            cf.append("BADTOKEN")
    cf += ["REPORT", "LEADERBOARD k=6", "ROLLBACK n=2", "FILTER limit=3", "EXIT"]
    cases.append(("16_cf_loop_continue_break", "control_flow", "Interleaved invalid guards and valid flow", cf))

    cases.append(("17_err_syntax_args", "error_handling", "Malformed syntax and argument rejections", [
        "REGISTER id=er-1 cat=tech",
        "REGISTER id=er-2 cat=tech sent=5 reads=10 shares=2 shares=3",
        "REGISTER id=er-3 cat=tech sent=5.5 reads=10 shares=2",
        "REGISTER id=er-4 cat=weather sent=5 reads=10 shares=2",
        "REGISTER id=x cat=tech sent=1 reads=2 shares=3",
        "UPDATE id=er-9 sent=4",
        "REMOVE",
        "REGISTER id=er-5 cat=tech sent=-101 reads=10 shares=2",
        "REGISTER id=er-6 cat=tech sent=5 reads=1000001 shares=2",
        "ROLLBACK n=0",
        "ROLLBACK n=65",
        "ROLLBACK n=abc",
        "EXIT",
    ]))

    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", [
        "REMOVE id=missing-1",
        "INSPECT id=missing-2",
        reg("rec-1", "tech", 10, 3000, 30),
        "REGISTER id=rec-1 cat=tech sent=20 reads=100 shares=1",
        "UPDATE id=rec-1 sent=900",
        "UPDATE id=rec-1 cat=nonsense",
        "UPDATE id=rec-1 sent=55 reads=6000",
        "FILTER cat=tech",
        "ROLLBACK n=1",
        "FILTER cat=tech",
        "REGISTER id=rec-1 cat=tech sent=20 reads=100 shares=1",
        "ROLLBACK n=3",
        "FILTER",
        "EXIT",
    ]))

    return cases


def stress_scale(rnd):
    """700 deterministic commands exercising scale and mutation mix."""
    lines = []
    ids = ["sc-%04d" % i for i in range(220)]
    for hid in ids:
        lines.append(reg(hid, CATS[rnd.randrange(6)], rnd.randint(-100, 100),
                         rnd.randint(0, 9000), rnd.randint(0, 400)))
    for _ in range(240):
        hid = ids[rnd.randrange(len(ids))]
        mode = rnd.randrange(4)
        if mode == 0:
            lines.append(upd(hid, sent=rnd.randint(-100, 100)))
        elif mode == 1:
            lines.append(upd(hid, reads=rnd.randint(0, 50000)))
        elif mode == 2:
            lines.append(upd(hid, shares=rnd.randint(0, 900)))
        else:
            lines.append(upd(hid, cat=CATS[rnd.randrange(6)], sent=rnd.randint(-100, 100)))
    for _ in range(60):
        lines.append("REMOVE id=" + ids[rnd.randrange(len(ids))])
    for _ in range(40):
        lines.append("ROLLBACK n=%d" % rnd.randint(1, 4))
    for _ in range(50):
        lines.append("FILTER cat=%s order=%s limit=%d" % (
            CATS[rnd.randrange(6)], ("heat", "reads", "sent", "id")[rnd.randrange(4)],
            rnd.randint(0, 6)))
    for _ in range(40):
        lines.append("LEADERBOARD k=%d" % rnd.randint(1, 12))
    for _ in range(30):
        lines.append("REPORT")
    for _ in range(20):
        lines.append("INSPECT id=" + ids[rnd.randrange(len(ids))])
    lines.append("EXIT")
    return lines


def stress_churn(rnd):
    """Interleaved create/update/remove/rollback/query cycles."""
    lines = []
    pool = []
    counter = 0
    for step in range(300):
        action = step % 6
        if action == 0:
            counter += 1
            hid = "ch-%03d" % counter
            pool.append(hid)
            lines.append(reg(hid, CATS[rnd.randrange(6)], rnd.randint(-100, 100),
                             rnd.randint(0, 4000), rnd.randint(0, 200)))
        elif action == 1 and pool:
            lines.append(upd(pool[rnd.randrange(len(pool))], sent=rnd.randint(-100, 100)))
        elif action == 2 and pool:
            hid = pool[rnd.randrange(len(pool))]
            lines.append("REMOVE id=" + hid)
            pool.remove(hid)
        elif action == 3:
            lines.append("ROLLBACK n=%d" % rnd.randint(1, 3))
        elif action == 4:
            lines.append("FILTER cat=%s limit=%d" % (CATS[rnd.randrange(6)], rnd.randint(0, 4)))
        else:
            lines.append("LEADERBOARD k=%d" % rnd.randint(1, 5))
            if pool:
                lines.append("INSPECT id=" + pool[rnd.randrange(len(pool))])
    lines += ["REPORT", "FILTER order=id limit=5", "ROLLBACK n=2", "FILTER order=heat limit=3", "EXIT"]
    return lines


def write_case(cid, tag, desc, lines):
    """Write the .in file and return the manifest entry."""
    path = os.path.join(CASE_DIR, cid + ".in")
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    return {
        "id": cid,
        "tag": tag,
        "in_file": OUT_DIR_NAME + "/" + cid + ".in",
        "out_file": OUT_DIR_NAME + "/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    }


def main():
    """Generate every case input plus the manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    rnd = random.Random(7777)
    cases = build_cases(rnd)
    cases.append(("19_stress_scale", "stress", "700-command deterministic scale run",
                  stress_scale(rnd)))
    cases.append(("20_stress_adversarial_churn", "stress", "Churn cycles across all mutations",
                  stress_churn(rnd)))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p490_headline_trends",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, lines in cases:
        manifest["cases"].append(write_case(cid, tag, desc, lines))
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
