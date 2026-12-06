"""Deterministic semantic-preservation case generator for NoteArchiver."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
TASK_ID = "p113_notearchiver"


def build_cases():
    """Return (id, tag, description, lines) tuples for the full suite."""
    cases = []

    cases.append((
        "01_smoke_basic", "smoke", "Create, archive, search, and summarize one notebook.",
        ["ADD 1 work 70 alpha", "ADD 2 work 40 beta", "ARCH 1",
         "SEARCH alpha 50", "STATS work", "QUIT"],
    ))
    cases.append((
        "02_smoke_workflow", "smoke", "Tags, archive/restore transitions, stats, and undo.",
        ["ADD 10 work 91 core", "ADD 11 work 67 later", "ADD 12 home 88 core",
         "TAG 10 later", "ARCH 10", "ARCH 12", "SEARCH core 80", "REST 10",
         "STATS work", "UNDO", "STATS work", "QUIT"],
    ))

    cases.append((
        "03_func_command_cycle", "functional", "Exercise every protocol command in sequence.",
        ["ADD 101 alpha_nb 55 red", "TAG 101 blue", "ARCH 101", "REST 101",
         "ARCH 101", "SEARCH red 0", "STATS alpha_nb", "UNDO", "UNDO",
         "SEARCH red 0", "STATS alpha_nb", "QUIT"],
    ))
    cases.append((
        "04_func_ranking_ties", "functional", "Score-descending and id-ascending tie breaks.",
        ["ADD 30 mix 75 t", "ADD 8 mix 75 t", "ADD 21 mix 91 t", "ADD 14 mix 60 t",
         "ARCH 30", "ARCH 8", "ARCH 21", "ARCH 14", "SEARCH t 60", "SEARCH t 75", "QUIT"],
    ))
    cases.append((
        "05_func_tag_filter", "functional", "Only archived notes carrying the queried tag appear.",
        ["ADD 1 n1 44 alpha", "ADD 2 n1 70 beta", "TAG 1 beta", "TAG 2 alpha",
         "ARCH 1", "ARCH 2", "SEARCH alpha 0", "SEARCH beta 60", "SEARCH beta 71",
         "SEARCH gamma 0", "QUIT"],
    ))
    cases.append((
        "06_func_stats_math", "functional", "Floor mean, maximum, counts, and distinct tags.",
        ["ADD 1 algebra 81 x", "ADD 2 algebra 33 y", "ADD 3 algebra 96 x",
         "ADD 4 geometry 50 z", "ARCH 2", "TAG 4 x", "STATS algebra", "STATS geometry",
         "STATS missing", "QUIT"],
    ))
    cases.append((
        "07_func_undo_chain", "functional", "Repeated snapshots replay prior states exactly.",
        ["ADD 7 journal 20 base", "TAG 7 extra", "ARCH 7", "ADD 9 journal 88 base",
         "UNDO", "UNDO", "STATS journal", "UNDO", "UNDO", "STATS journal",
         "SEARCH base 0", "UNDO", "QUIT"],
    ))
    cases.append((
        "08_func_restore_search", "functional", "Restoration removes a note from archived retrieval.",
        ["ADD 4 box 90 keep", "ADD 5 box 90 drop", "ARCH 4", "ARCH 5",
         "SEARCH keep 0", "REST 4", "SEARCH keep 0", "STATS box", "ARCH 4",
         "SEARCH keep 0", "QUIT"],
    ))
    cases.append((
        "09_func_cross_notebook", "functional", "Notebook partitions stay independent under churn.",
        ["ADD 40 red 62 shared", "ADD 41 blue 62 shared", "ADD 42 red 10 only_red",
         "ARCH 40", "ARCH 41", "TAG 42 shared", "SEARCH shared 0", "STATS red",
         "STATS blue", "REST 40", "STATS red", "SEARCH shared 62", "QUIT"],
    ))
    cases.append((
        "10_func_tag_capacity", "functional", "Four tags fit; duplicate and fifth tags fail.",
        ["ADD 50 vault 99 a", "TAG 50 b", "TAG 50 c", "TAG 50 d", "TAG 50 d",
         "TAG 50 e", "ARCH 50", "SEARCH a 0", "SEARCH d 90", "UNDO", "SEARCH d 90",
         "STATS vault", "QUIT"],
    ))

    cases.append((
        "11_edge_empty", "boundary", "Whitespace-only stream produces no output.",
        ["", "   ", "\t", "  \t  "],
    ))
    cases.append((
        "12_edge_thresholds", "boundary", "Inclusive score floors at 59, 60, 61, 0, and 100.",
        ["ADD 1 th 59 cut", "ADD 2 th 60 cut", "ADD 3 th 61 cut", "ADD 4 th 0 cut",
         "ADD 5 th 100 cut", "ARCH 1", "ARCH 2", "ARCH 3", "ARCH 4", "ARCH 5",
         "SEARCH cut 60", "SEARCH cut 0", "SEARCH cut 100", "SEARCH cut 101", "QUIT"],
    ))
    cases.append((
        "13_edge_zero_neg_extremes", "boundary", "Zero ids, negative scores, and oversized ids.",
        ["ADD 0 z 10 bad", "ADD -3 z 20 bad", "ADD 6 z -1 bad", "ADD 7 z 0 low",
         "ADD 8 z 100 high", "ARCH 7", "ARCH 8", "SEARCH low 0", "SEARCH high 100",
         "STATS z", "UNDO", "STATS z", "QUIT"],
    ))
    cases.append((
        "14_edge_single_and_ties", "boundary", "Single-note notebook and five equal-score ties.",
        ["ADD 5 solo 42 tag", "ARCH 5", "SEARCH tag 42", "STATS solo", "ADD 44 tie 50 q",
         "ADD 12 tie 50 q", "ADD 31 tie 50 q", "ADD 2 tie 50 q", "ADD 20 tie 50 q",
         "ARCH 44", "ARCH 12", "ARCH 31", "ARCH 2", "ARCH 20", "SEARCH q 50", "QUIT"],
    ))

    cases.append((
        "15_cf_early_exits", "control_flow", "Guard clauses reject early, then valid commands recover.",
        ["ADD 1 cf 10 one extra arg", "ADD 2 cf 200 one", "ADD 3 cf 30 one",
         "ARCH 3", "ARCH 3", "REST 3", "REST 3", "TAG 3 one", "TAG 3 two",
         "SEARCH one 0", "QUIT now", "STATS cf", "QUIT"],
    ))
    cases.append((
        "16_cf_loop_filters", "control_flow", "Skip/continue paths across many tags and score bands.",
        ["ADD 1 loop 5 skip", "ADD 2 loop 25 keep", "ADD 3 loop 50 keep", "ADD 4 loop 75 keep",
         "ADD 5 loop 100 keep", "TAG 2 low", "TAG 3 mid", "TAG 4 high", "TAG 5 high",
         "ARCH 1", "ARCH 2", "ARCH 3", "ARCH 4", "ARCH 5", "SEARCH low 0", "SEARCH mid 50",
         "SEARCH high 75", "SEARCH keep 25", "SEARCH skip 0", "STATS loop", "QUIT"],
    ))

    cases.append((
        "17_err_syntax_args", "error_handling", "Arity, integer syntax, names, and unknown commands.",
        ["ADD", "ADD 1", "ADD one nb 10 tag", "ADD 2 nb ten tag", "ADD 3 nb 10",
         "ADD 4 n!b 10 tag", "ADD 5 nb 10 t@g", "ARCH", "ARCH x", "REST 1 2",
         "TAG 1", "TAG bad 1", "SEARCH", "SEARCH x", "SEARCH x y", "STATS",
         "STATS bad name", "UNDO 1", "NOPE", "QUIT"],
    ))
    cases.append((
        "18_err_domain_recovery", "error_handling", "Domain errors are followed by successful recovery.",
        ["ADD 1 dom 30 a", "ADD 1 dom 40 b", "ADD 2 dom 101 c", "ARCH 99",
         "REST 1", "ARCH 1", "ARCH 1", "TAG 1 a", "REST 1", "TAG 2 d", "TAG 2 e",
         "TAG 2 f", "TAG 2 g", "ARCH 2", "SEARCH a 0", "SEARCH d 0", "UNDO",
         "STATS dom", "QUIT"],
    ))

    rng = random.Random(2026)
    stress = []
    labels = ["math", "science", "history", "language", "art", "code", "home", "work"]
    for index in range(1, 421):
        score = rng.randint(0, 100)
        stress.append(f"ADD {index} nb{index % 4} {score} {labels[index % 8]}")
        if index % 3 == 0:
            stress.append(f"ARCH {index}")
        if index % 5 == 0:
            stress.append(f"TAG {index} {labels[(index + 3) % 8]}")
        if index % 7 == 0:
            stress.append(f"TAG {index} {labels[(index + 5) % 8]}")
        if index % 40 == 0:
            stress.append(f"SEARCH {labels[index % 8]} 0")
        if index % 80 == 0:
            stress.append(f"STATS nb{index % 4}")
        if index % 120 == 0:
            stress.append("UNDO")
    stress.extend(["SEARCH math 50", "STATS nb0", "QUIT"])
    cases.append((
        "19_stress_scale", "stress", "Hundreds of creates, archives, tags, searches, and stats.",
        stress,
    ))

    churn = []
    for step in range(680):
        pick = rng.random()
        ident = rng.randint(1, 140)
        notebook = f"churn{ident % 5}"
        label = labels[rng.randrange(len(labels))]
        score = rng.randint(0, 100)
        if pick < 0.42:
            churn.append(f"ADD {ident} {notebook} {score} {label}")
        elif pick < 0.58:
            churn.append(f"ARCH {ident}")
        elif pick < 0.70:
            churn.append(f"REST {ident}")
        elif pick < 0.82:
            churn.append(f"TAG {ident} {label}")
        elif pick < 0.89:
            churn.append("UNDO")
        elif pick < 0.96:
            churn.append(f"SEARCH {label} {rng.randint(0, 100)}")
        else:
            churn.append(f"STATS {notebook}")
    churn.extend(["STATS churn0", "SEARCH code 0", "QUIT"])
    cases.append((
        "20_stress_adversarial_churn", "stress", "Interleaved add/archive/restore/tag/undo/query churn.",
        churn,
    ))
    return cases


def main():
    """Write input files and a schema-2.0 manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in build_cases():
        payload = "\n".join(lines) + "\n"
        (CASES / f"{case_id}.in").write_text(payload, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"wrote {len(entries)} cases")


if __name__ == "__main__":
    main()
