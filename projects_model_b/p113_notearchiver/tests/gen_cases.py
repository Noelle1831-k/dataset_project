"""Deterministic generator for the NoteArchiver conformance corpus.

Seeded with random.Random(7777) so the stress cases are byte-stable.
"""

import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
TIMEOUT_MS = 2000


def register(nid, book, title, words, tags=None):
    line = "REGISTER id=%s book=%s title=%s words=%d" % (nid, book, title, words)
    if tags:
        line += " tags=" + ",".join(tags)
    return line


def build_direct_cases():
    """Hand-authored cases covering every command and branch."""
    cases = []

    cases.append((
        "01_smoke_basic", "smoke", "register two notes, filter and rank them",
        [
            register("n1", "work", "plan", 120, ["alpha"]),
            register("n2", "work", "draft", 340, ["beta", "alpha"]),
            "FILTER book=work sort=words order=desc",
            "LEADERBOARD k=2",
            "EXIT",
        ],
    ))
    cases.append((
        "02_smoke_workflow", "smoke", "full lifecycle: update, archive, restore",
        [
            register("n1", "work", "plan", 120, ["alpha"]),
            "UPDATE id=n1 words=180 tag=beta",
            "ARCHIVE id=n1",
            "FILTER status=ARCHIVED",
            "RESTORE id=n1",
            "FILTER status=ACTIVE sort=id",
            "EXIT",
        ],
    ))
    cases.append((
        "03_func_register", "functional", "registration, tag dedupe, book scope",
        [
            register("n1", "work", "plan", 120, ["alpha", "beta", "alpha"]),
            register("n2", "work", "paper", 0),
            register("n3", "home", "diary", 999999, ["zeta"]),
            "FILTER sort=id",
            "LEADERBOARD k=5 book=work",
            "EXIT",
        ],
    ))
    cases.append((
        "04_func_update", "functional", "field updates, tag append and revisions",
        [
            register("n1", "work", "plan", 120, ["alpha"]),
            "UPDATE id=n1 words=150",
            "UPDATE id=n1 title=plan2 book=lab",
            "UPDATE id=n1 tags=beta,gamma",
            "UPDATE id=n1 tag=alpha",
            "UPDATE id=n1 tag=alpha",
            "FILTER sort=id",
            "EXIT",
        ],
    ))
    cases.append((
        "05_func_archive_restore", "functional", "state machine cycles and rev growth",
        [
            register("n1", "work", "a", 10),
            register("n2", "work", "b", 20),
            "ARCHIVE id=n1",
            "ARCHIVE id=n1",
            "ARCHIVE id=n2",
            "RESTORE id=n2",
            "RESTORE id=n2",
            "RESTORE id=n1",
            "FILTER sort=rev order=desc",
            "EXIT",
        ],
    ))
    cases.append((
        "06_func_rollback_chain", "functional", "chained rollback across notes and re-registration",
        [
            register("n1", "work", "a", 10, ["alpha"]),
            register("n2", "work", "b", 20),
            "UPDATE id=n1 words=30",
            "ARCHIVE id=n2",
            "UPDATE id=n2 words=40",
            "FILTER sort=id",
            "ROLLBACK n=2",
            "FILTER sort=id",
            "ROLLBACK n=1",
            "FILTER sort=id",
            "ROLLBACK n=99",
            "LEADERBOARD k=3",
            "EXIT",
        ],
    ))
    cases.append((
        "07_func_filter_predicates", "functional", "book, status, tag, min and max conjunctions",
        [
            register("n1", "work", "alpha", 100, ["red", "blue"]),
            register("n2", "work", "beta", 250, ["red"]),
            register("n3", "home", "gamma", 400, ["blue", "green"]),
            register("n4", "home", "delta", 700, ["red", "green"]),
            "FILTER tag=red",
            "FILTER tag=red,green",
            "FILTER book=home min=300",
            "FILTER max=250 sort=words order=asc",
            "ARCHIVE id=n4",
            "FILTER status=ARCHIVED",
            "FILTER status=archived tag=green",
            "EXIT",
        ],
    ))
    cases.append((
        "08_func_filter_sort_ties", "functional", "multi-key sorting with id tie-breaks",
        [
            register("n5", "work", "ee", 500),
            register("n2", "work", "bb", 500),
            register("n4", "work", "dd", 500),
            register("n1", "work", "aa", 100),
            register("n3", "work", "cc", 900),
            "FILTER book=work sort=words order=desc",
            "FILTER book=work sort=words order=asc limit=3",
            "FILTER sort=title order=desc",
            "FILTER sort=rev order=asc",
            "FILTER sort=id order=desc",
            "EXIT",
        ],
    ))
    cases.append((
        "09_func_leaderboard_ties", "functional", "leaderboard ties, truncation and scoping",
        [
            register("a1", "work", "x", 300),
            register("a2", "work", "y", 300),
            register("a3", "work", "z", 300),
            register("b1", "home", "q", 900),
            register("b2", "home", "r", 50),
            "LEADERBOARD k=2",
            "LEADERBOARD k=5 book=work",
            "LEADERBOARD k=1 book=home",
            "ARCHIVE id=b1",
            "LEADERBOARD k=3 status=ARCHIVED",
            "EXIT",
        ],
    ))
    cases.append((
        "10_func_metrics_rollup", "functional", "mean, median and p90 over odd and even sets",
        [
            register("n1", "m", "a", 10),
            register("n2", "m", "b", 20),
            register("n3", "m", "c", 60),
            register("n4", "m", "d", 90),
            "FILTER book=m",
            register("n5", "m", "e", 100),
            "FILTER book=m",
            "FILTER book=m min=20 max=90",
            "LEADERBOARD k=4 book=m",
            "EXIT",
        ],
    ))
    cases.append((
        "11_edge_empty", "boundary", "empty store queries and rollbacks",
        [
            "FILTER",
            "LEADERBOARD k=3",
            "ROLLBACK n=1",
            "UPDATE id=x words=1",
            "RESTORE id=x",
            "FILTER limit=1",
            "EXIT",
        ],
    ))
    cases.append((
        "12_edge_thresholds", "boundary", "inclusive range and limit boundary sweeps",
        [
            register("a", "t", "a", 0),
            register("b", "t", "b", 1000000),
            register("c", "t", "c", 500),
            "FILTER min=500 max=500",
            "FILTER max=0",
            "FILTER min=1000000",
            "FILTER min=499 max=501",
            "FILTER min=1000001",
            "FILTER limit=1 sort=words order=desc",
            "FILTER limit=500",
            "EXIT",
        ],
    ))
    cases.append((
        "13_edge_zero_neg_extremes", "boundary", "zero, negative and out-of-range integer guards",
        [
            register("z", "t", "z", 0, ["a"]),
            "UPDATE id=z words=-1",
            register("neg", "t", "n", -5),
            "REGISTER id=big book=t title=b words=1000001",
            "FILTER min=-1",
            "FILTER sort=bogus",
            "FILTER order=sideways",
            "FILTER sort=words order=desc limit=1",
            "ROLLBACK n=0",
            "EXIT",
        ],
    ))
    cases.append((
        "14_edge_single_and_ties", "boundary", "single note repeated queries and equal keys",
        [
            register("s", "only", "solo", 42, ["t"]),
            "FILTER",
            "FILTER tag=t",
            "FILTER tag=missing",
            "ARCHIVE id=s",
            "ROLLBACK n=1",
            "FILTER status=ACTIVE",
            "LEADERBOARD k=3",
            "EXIT",
        ],
    ))
    cases.append((
        "15_cf_early_exits", "control_flow", "EXIT stops the loop and trailing lines are ignored",
        [
            register("n1", "work", "a", 10),
            "FILTER",
            "EXIT",
            register("n2", "work", "b", 20),
            "FILTER",
            "LEADERBOARD k=2",
        ],
    ))
    cases.append((
        "16_cf_loop_continue_break", "control_flow", "blank lines skipped, errors do not abort",
        [
            register("n1", "work", "a", 10),
            "",
            "   ",
            "BOGUS verb",
            "FILTER",
            "\t",
            "UPDATE id=n1 words=abc",
            register("n2", "work", "b", 20),
            "LEADERBOARD k=2",
            "QUIT",
            "FILTER",
        ],
    ))
    cases.append((
        "17_err_syntax_args", "error_handling", "malformed syntax, keys and argument types",
        [
            "BOGUS",
            "REGISTER",
            "REGISTER id",
            "REGISTER id=n1 book=work title=a",
            "REGISTER id=n1 book=work title=a words=abc",
            "REGISTER id=n1 id=n2 book=work title=a words=1",
            "REGISTER id=n1 book=work title=a words=1 extra=2",
            "UPDATE id=nope",
            "FILTER bogus=1",
            "FILTER book=!bad",
            register("n1", "work", "a", 1),
            "FILTER",
            "EXIT",
        ],
    ))
    cases.append((
        "18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
        [
            "UPDATE id=ghost words=5",
            register("n1", "work", "a", 10, ["x"]),
            "REGISTER id=n1 book=work title=b words=20",
            "ARCHIVE id=ghost",
            "ARCHIVE id=n1",
            "ARCHIVE id=n1",
            "RESTORE id=n1",
            "RESTORE id=n1",
            "UPDATE id=n1 words=999",
            "ROLLBACK n=2",
            "FILTER sort=id",
            "ROLLBACK n=99",
            "ROLLBACK n=1",
            "EXIT",
        ],
    ))
    return cases


def stress_scale():
    """600 interleaved commands over 40+ notes."""
    rng = random.Random(SEED)
    books = ["work", "home", "lab", "archive", "misc"]
    tags = ["alpha", "beta", "gamma", "delta", "zeta"]
    lines = []
    live = []
    for step in range(600):
        mode = rng.random()
        if step < 40 or mode < 0.35:
            nid = "n%03d" % step
            book = books[rng.randrange(len(books))]
            words = rng.randrange(0, 10001)
            tag = tags[rng.randrange(len(tags))]
            lines.append(register(nid, book, "t%03d" % step, words, [tag]))
            live.append(nid)
        elif mode < 0.55 and live:
            nid = live[rng.randrange(len(live))]
            lines.append("UPDATE id=%s words=%d" % (nid, rng.randrange(0, 10001)))
        elif mode < 0.70 and live:
            lines.append("ARCHIVE id=%s" % live[rng.randrange(len(live))])
        elif mode < 0.78 and live:
            lines.append("RESTORE id=%s" % live[rng.randrange(len(live))])
        elif mode < 0.86:
            lines.append("FILTER book=%s sort=words order=desc limit=3"
                         % books[rng.randrange(len(books))])
        elif mode < 0.93:
            lines.append("LEADERBOARD k=%d" % rng.randrange(1, 6))
        else:
            lines.append("ROLLBACK n=%d" % rng.randrange(1, 4))
    lines.extend(["FILTER sort=words order=desc limit=5", "LEADERBOARD k=5", "EXIT"])
    return lines


def stress_churn():
    """Interleaved create/update/archive/restore/rollback/query cycles."""
    rng = random.Random(SEED + 1)
    pool = ["a%d" % index for index in range(8)]
    lines = []
    for index, nid in enumerate(pool):
        lines.append(register(nid, "churn", "c%d" % index, 100 + index * 37, ["t%d" % (index % 3)]))
    cycle = ("ARCHIVE", "UPDATE", "ROLLBACK", "RESTORE", "FILTER", "LEADERBOARD", "ARCHIVE")
    for step in range(420):
        action = cycle[step % len(cycle)]
        nid = pool[rng.randrange(len(pool))]
        if action == "ARCHIVE":
            lines.append("ARCHIVE id=%s" % nid)
        elif action == "RESTORE":
            lines.append("RESTORE id=%s" % nid)
        elif action == "UPDATE":
            lines.append("UPDATE id=%s words=%d tag=t%d"
                         % (nid, rng.randrange(0, 1000), rng.randrange(4)))
        elif action == "ROLLBACK":
            lines.append("ROLLBACK n=%d" % rng.randrange(1, 3))
        elif action == "FILTER":
            lines.append("FILTER tag=t%d sort=rev order=desc limit=4" % rng.randrange(4))
        else:
            lines.append("LEADERBOARD k=3 book=churn")
    lines.append("EXIT")
    return lines


def build_cases():
    cases = build_direct_cases()
    cases.append(("19_stress_scale", "stress", "600 interleaved commands over a growing registry",
                  stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "420 churn cycles mixing mutation, rollback and queries", stress_churn()))
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in build_cases():
        in_path = os.path.join(CASES_DIR, case_id + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": TIMEOUT_MS,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p113_notearchiver",
        "default_timeout_ms": TIMEOUT_MS,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
