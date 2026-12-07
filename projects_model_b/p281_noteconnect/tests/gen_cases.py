"""Generate the deterministic NoteConnect semantic-preservation suite."""

import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")


def joined(lines):
    """Normalize a command list into a trailing-newline file body."""
    return "\n".join(lines) + "\n"


def smoke_cases():
    """Two short end-to-end scenarios."""
    return [
        (
            "01_smoke_basic", "smoke",
            "Three notes, a link, report, and a bounded traversal.",
            [
                "ADD a1 First work 72", "ADD b2 Second ideas 64",
                "ADD c3 Third work 91", "LINK a1 b2", "LINK b2 c3",
                "REPORT work 0 3", "CONNECT b2 2", "EXIT",
            ],
        ),
        (
            "02_smoke_workflow", "smoke",
            "Complete create/link/update/report/rollback lifecycle.",
            [
                "ADD n1 Alpha work 60", "ADD n2 Beta ideas 80",
                "ADD n3 Gamma work 95", "LINK n1 n2", "LINK n1 n3",
                "UPDATE n2 work 75", "REPORT all 70 4", "CONNECT n1 1",
                "ROLLBACK 2", "REPORT all 70 4", "QUIT",
            ],
        ),
    ]


def functional_cases():
    """Cover every command and its principal algorithm branches."""
    return [
        (
            "03_func_crud", "functional",
            "Add, update, remove, and lookup behavior.",
            [
                "ADD x1 Seed misc 40", "ADD x2 Leaf misc 55",
                "ADD x3 Root work 60", "UPDATE x1 work 77",
                "REPORT misc 0 2", "REPORT work 0 3",
                "REMOVE x2", "REPORT misc 0 2", "CONNECT x3 1", "EXIT",
            ],
        ),
        (
            "04_func_links", "functional",
            "Symmetric link creation, duplicate rejection, and unlink on remove.",
            [
                "ADD p Alpha work 10", "ADD q Beta work 20",
                "ADD r Gamma work 30", "LINK p q", "LINK q r",
                "CONNECT p 2", "LINK q p", "REMOVE q",
                "CONNECT p 2", "CONNECT r 2", "EXIT",
            ],
        ),
        (
            "05_func_filter", "functional",
            "Tag and minimum-score filter combinations.",
            [
                "ADD f1 One work 0", "ADD f2 Two work 50",
                "ADD f3 Three ideas 50", "ADD f4 Four ideas 99",
                "REPORT work 50 4", "REPORT ideas 50 2",
                "REPORT all 50 4", "REPORT all 100 4", "EXIT",
            ],
        ),
        (
            "06_func_depth", "functional",
            "Traversal at depths zero through three on a branching graph.",
            [
                "ADD d0 Hub root 10", "ADD d1 L1 root 10", "ADD d2 L2 root 10",
                "ADD d3 L3 root 10", "ADD d4 L4 root 10",
                "LINK d0 d1", "LINK d0 d2", "LINK d1 d3", "LINK d2 d3",
                "CONNECT d0 0", "CONNECT d0 1", "CONNECT d0 2",
                "CONNECT d0 3", "EXIT",
            ],
        ),
        (
            "07_func_rank_ties", "functional",
            "Descending score with lexicographic id tie-breaking and top-k cap.",
            [
                "ADD z9 Zed work 70", "ADD a1 Ace work 70",
                "ADD m5 Mid work 70", "ADD q0 Quiet work 90",
                "ADD b2 Best work 85", "REPORT work 0 3",
                "REPORT work 0 20", "EXIT",
            ],
        ),
        (
            "08_func_rollback", "functional",
            "Nested snapshots, chained rollback, and post-rollback additions.",
            [
                "ADD a A work 10", "ADD b B work 20",
                "LINK a b", "UPDATE a work 95", "ROLLBACK 2",
                "CONNECT a 1", "ROLLBACK 1", "REPORT all 0 3",
                "ADD c C ideas 30", "ROLLBACK 1", "EXIT",
            ],
        ),
        (
            "09_func_remove_add", "functional",
            "Removal clears incident edges before a reused id is recreated.",
            [
                "ADD n1 N1 work 10", "ADD n2 N2 work 20",
                "ADD n3 N3 work 30", "LINK n1 n2", "LINK n2 n3",
                "REMOVE n2", "REPORT all 0 3", "ADD n2 N2b ideas 88",
                "CONNECT n1 2", "REPORT ideas 0 2", "EXIT",
            ],
        ),
        (
            "10_func_alerts", "functional",
            "Policy alert around 89, 90, and 100 on add and update.",
            [
                "ADD s1 Low work 89", "ADD s2 Edge work 90",
                "ADD s3 Max work 100", "UPDATE s1 work 90",
                "UPDATE s1 work 89", "UPDATE s2 ideas 100",
                "REPORT all 89 3", "EXIT",
            ],
        ),
    ]


def boundary_cases():
    """Exact thresholds, empty state, extremes, and tie behavior."""
    return [
        (
            "11_edge_empty", "boundary",
            "Blank input, empty report, no-match filters, and single note.",
            [
                "", "   ", "REPORT all 0 1", "REPORT work 0 1",
                "ADD one Solo work 0", "REPORT all 100 1",
                "REPORT all 0 1", "CONNECT one 0", "", "EXIT",
            ],
        ),
        (
            "12_edge_thresholds", "boundary",
            "Score and filter sweeps across 0, 89, 90, and 100.",
            [
                "ADD t0 Zero work 0", "ADD t89 Near work 89",
                "ADD t90 Edge work 90", "ADD t100 Full work 100",
                "REPORT work 0 4", "REPORT work 89 4",
                "REPORT work 90 4", "REPORT work 100 4",
                "UPDATE t89 ideas 100", "ADD deep D work 1",
                "CONNECT deep 8", "EXIT",
            ],
        ),
        (
            "13_edge_extremes", "boundary",
            "Zero score, max score, k=1, k=20, depth zero, and invalid negatives.",
            [
                "ADD e0 Min work 0", "ADD e1 Max work 100",
                "REPORT all 0 1", "REPORT all 0 20",
                "CONNECT e0 0", "ADD bad Negative -1",
                "CONNECT e1 9", "REPORT all 101 2",
                "ROLLBACK 0", "REPORT all 0 2", "EXIT",
            ],
        ),
        (
            "14_edge_ties", "boundary",
            "Single-note median and a wide equal-score tie.",
            [
                "ADD solo Only work 50", "REPORT work 0 1",
                "ADD t1 T1 work 50", "ADD t2 T2 work 50",
                "ADD t3 T3 work 50", "ADD t4 T4 work 50",
                "ADD t5 T5 work 50", "REPORT all 50 20", "EXIT",
            ],
        ),
    ]


def control_cases():
    """Early termination, blank-skipping, and interrupted command streams."""
    return [
        (
            "15_cf_early_exit", "control_flow",
            "EXIT stops immediately and trailing valid commands are ignored.",
            [
                "ADD keep A work 10", "REPORT all 0 1", "EXIT",
                "ADD ghost B work 20", "REMOVE keep",
                "THIS SHOULD NOT RUN",
            ],
        ),
        (
            "16_cf_interleave", "control_flow",
            "Blank and malformed lines interleave with successful loop iterations.",
            [
                "", "ADD c1 A work 11", "   ", "ADD c1 B work 12",
                "LINK c1 c2", "REPORT all 0 1", "", "UPDATE missing work 50",
                "ADD c2 B work 22", "LINK c1 c2", "", "CONNECT c1 1",
                "REPORT all 0 2", "ADD c3 C work 33", "ROLLBACK 1",
                "REPORT all 0 2",
            ],
        ),
    ]


def error_cases():
    """Syntax/type errors and domain failures followed by recovery."""
    return [
        (
            "17_err_syntax", "error_handling",
            "Bad arity, bad tokens, unknown commands, and invalid numbers.",
            [
                "ADD", "ADD only", "ADD i1 Title tag",
                "ADD i1 Title tag 1 extra", "ADD bad! Title tag 5",
                "ADD ok Title tag -5", "ADD ok Title tag 5.5",
                "WUT", "LINK a", "UPDATE only", "REMOVE",
                "REPORT all 0", "REPORT all 0 21", "EXIT",
            ],
        ),
        (
            "18_err_recovery", "error_handling",
            "Duplicate, missing, self-link, and rollback errors recover in place.",
            [
                "ADD r1 R1 work 10", "ADD r1 R1b work 20",
                "LINK r1 r1", "LINK r1 ghost", "LINK ghost r1",
                "UPDATE ghost ideas 50", "REMOVE ghost",
                "ROLLBACK 1", "ADD r2 R2 ideas 30",
                "LINK r1 r2", "LINK r1 r2", "ROLLBACK 9",
                "REPORT all 0 2", "CONNECT r1 1", "EXIT",
            ],
        ),
    ]


def stress_cases():
    """Large deterministic workloads plus adversarial state churn."""
    rng = random.Random(SEED)
    tags = ["work", "ideas", "life", "study", "misc"]
    lines = []
    ids = [f"n{i:03d}" for i in range(1, 81)]
    for note_id in ids:
        score = rng.randrange(0, 101)
        tag = tags[rng.randrange(0, len(tags))]
        lines.append(f"ADD {note_id} Note{note_id[1:]} {tag} {score}")
    pairs = set()
    while len(pairs) < 160:
        left = ids[rng.randrange(0, len(ids))]
        right = ids[rng.randrange(0, len(ids))]
        if left == right:
            continue
        pairs.add((left, right) if left < right else (right, left))
    for left, right in sorted(pairs):
        lines.append(f"LINK {left} {right}")
    for _ in range(160):
        note_id = ids[rng.randrange(0, len(ids))]
        tag = tags[rng.randrange(0, len(tags))]
        lines.append(f"UPDATE {note_id} {tag} {rng.randrange(0, 101)}")
    for index in range(100):
        note_id = ids[rng.randrange(0, len(ids))]
        if index % 2 == 0:
            lines.append(f"CONNECT {note_id} {rng.randrange(0, 5)}")
        else:
            lines.append(f"REPORT {tags[index % len(tags)]} {rng.randrange(0, 101)} 5")
    for _ in range(10):
        lines.append("ROLLBACK 1")
    lines.extend(["REPORT all 0 20", "EXIT"])
    stress_scale = ("19_stress_scale", "stress",
                    "510 deterministic commands over an 80-note connected graph.",
                    lines)

    churn = []
    for index in range(1, 13):
        churn.append(f"ADD c{index:02d} C{index} {tags[index % 5]} {index * 7}")
    for cycle in range(35):
        extra = f"x{cycle:03d}"
        victim = f"c{(cycle % 12) + 1:02d}"
        churn.extend([
            f"ADD {extra} X{cycle} {tags[cycle % 5]} {rng.randrange(0, 101)}",
            f"UPDATE c{(cycle % 12) + 1:02d} {tags[(cycle + 2) % 5]} {rng.randrange(0, 101)}",
            f"LINK c{(cycle % 12) + 1:02d} {extra}",
            f"CONNECT {extra} 2",
            f"REPORT {tags[cycle % 5]} 0 4",
            f"REMOVE {victim}",
            "ROLLBACK 3",
            f"UPDATE {extra} ideas 90",
            "REPORT all 0 6",
            f"REMOVE {extra}",
        ])
    churn.extend(["REPORT all 0 20", "EXIT"])
    stress_churn = ("20_stress_churn", "stress",
                    "350 interleaved create/update/link/remove/rollback/query cycles.",
                    churn)
    return [stress_scale, stress_churn]


def all_cases():
    """Assemble cases in manifest order."""
    return smoke_cases() + functional_cases() + boundary_cases() + control_cases() + error_cases() + stress_cases()


def write_suite():
    """Write .in files and the manifest, returning the case count."""
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in all_cases():
        in_name = f"{case_id}.in"
        in_path = os.path.join(CASES_DIR, in_name)
        with open(in_path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(joined(lines))
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p281_noteconnect",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


if __name__ == "__main__":
    print(f"wrote {write_suite()} cases to {CASES_DIR}")
