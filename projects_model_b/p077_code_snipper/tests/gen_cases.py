#!/usr/bin/env python3
"""Generate the deterministic CodeSnipper conformance corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
ENTRIES = []


def case(ident, tag, description, lines):
    """Write one input file and append its manifest entry."""
    text = "\n".join(lines).strip("\n") + "\n"
    filename = f"{ident}.in"
    (CASES / filename).write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": ident,
        "tag": tag,
        "in_file": f"cases/{filename}",
        "out_file": f"cases/{ident}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


case("01_smoke_basic", "smoke", "Register, inspect, and summarize a small vault.", [
    "# ignored comment-looking line", "REGISTER id=1 lang=py title=two_sum tags=algo,array lines=12 quality=82",
    "REGISTER id=2 lang=js title=debounce tags=ui,async lines=8 quality=64",
    "REPORT", "REPORT id=1", "EXIT",
])
case("02_smoke_workflow", "smoke", "Update, filter, rank, and report across commands.", [
    "REGISTER id=5 lang=py title=sliding_window tags=window,array lines=21 quality=77",
    "REGISTER id=6 lang=cpp title=union_find tags=graph,dsu lines=33 quality=88",
    "UPDATE id=5 quality=91 tags=window,algo",
    "FILTER lang=py", "LEADERBOARD limit=3", "REPORT lang=py", "QUIT",
])
case("03_func_register_inspect", "functional", "Registration canonicalizes tags and reports records.", [
    "REGISTER id=10 lang=ts title=typed_event tags=zeta,alpha,beta lines=14 quality=70",
    "REGISTER id=11 lang=go title=worker_pool tags=concurrency lines=45 quality=84",
    "REGISTER id=12 lang=rb title=retry_helper tags=net,retry lines=9 quality=55",
    "REPORT id=10", "REPORT id=11", "REPORT id=12", "REPORT",
])
case("04_func_update_partial", "functional", "Partial updates replace only supplied fields.", [
    "REGISTER id=20 lang=py title=old_name tags=one,two lines=10 quality=40",
    "UPDATE id=20 title=new_name", "REPORT id=20",
    "UPDATE id=20 lang=rs lines=0 quality=99", "REPORT id=20",
    "UPDATE id=20 tags=-", "REPORT id=20",
])
case("05_func_remove", "functional", "Removal is visible to lookup and queries.", [
    "REGISTER id=30 lang=java title=stream_sort tags=collection,stream lines=17 quality=73",
    "REGISTER id=31 lang=cs title=async_gate tags=async lines=18 quality=61",
    "REMOVE id=30", "REPORT id=30", "FILTER", "LEADERBOARD", "REPORT",
])
case("06_func_filter_ranges", "functional", "Filter predicates combine with inclusive ranges.", [
    "REGISTER id=40 lang=py title=q0 tags=core lines=0 quality=0",
    "REGISTER id=41 lang=py title=q39 tags=core lines=5 quality=39",
    "REGISTER id=42 lang=py title=q40 tags=core,mid lines=10 quality=40",
    "REGISTER id=43 lang=js title=q75 tags=mid,web lines=100 quality=75",
    "REGISTER id=44 lang=py title=q100 tags=top,core lines=4 quality=100",
    "FILTER min_quality=40 max_lines=10", "FILTER lang=py tag=core min_quality=1",
    "FILTER tag=mid", "FILTER max_lines=0", "FILTER min_quality=100",
])
case("07_func_filter_sort_ties", "functional", "Stable tie-breaking across sort keys and directions.", [
    "REGISTER id=51 lang=py title=delta tags=t lines=9 quality=80",
    "REGISTER id=52 lang=js title=alpha tags=t lines=5 quality=80",
    "REGISTER id=53 lang=cpp title=bravo tags=t lines=9 quality=70",
    "REGISTER id=54 lang=go title=charlie tags=t lines=5 quality=80",
    "FILTER", "FILTER sort=quality order=asc", "FILTER sort=lines order=asc",
    "FILTER sort=title order=desc", "FILTER sort=id order=desc", "FILTER limit=2",
])
case("08_func_leaderboard", "functional", "Top-K uses quality, lines, and id tie-breaks.", [
    "REGISTER id=61 lang=py title=one tags=t lines=10 quality=90",
    "REGISTER id=62 lang=py title=two tags=t lines=12 quality=90",
    "REGISTER id=63 lang=js title=three tags=t lines=12 quality=90",
    "REGISTER id=64 lang=py title=four tags=t lines=4 quality=95",
    "LEADERBOARD", "LEADERBOARD lang=py", "LEADERBOARD limit=0", "LEADERBOARD limit=10",
])
case("09_func_report_stats", "functional", "Exact floor average, lower median, p90, and bands.", [
    "REGISTER id=71 lang=py title=q0 tags=a lines=1 quality=0",
    "REGISTER id=72 lang=js title=q39 tags=b lines=2 quality=39",
    "REGISTER id=73 lang=py title=q40 tags=a,c lines=3 quality=40",
    "REGISTER id=74 lang=go title=q74 tags=c lines=4 quality=74",
    "REGISTER id=75 lang=py title=q75 tags=d lines=5 quality=75",
    "REGISTER id=76 lang=rs title=q100 tags=d,e lines=6 quality=100",
    "REPORT", "REPORT lang=py", "REPORT lang=rb",
])
case("10_func_rollback_chain", "functional", "Nested undo restores updates, removals, and creations.", [
    "REGISTER id=81 lang=py title=base tags=a lines=10 quality=50",
    "REGISTER id=82 lang=js title=second tags=b lines=20 quality=60",
    "UPDATE id=81 quality=90", "REMOVE id=82", "REPORT",
    "ROLLBACK steps=1", "REPORT", "FILTER",
    "ROLLBACK steps=2", "REPORT", "ROLLBACK steps=99", "ROLLBACK steps=1", "LEADERBOARD",
])
case("11_edge_empty", "boundary", "All read commands are well-defined on an empty vault.", [
    "REPORT", "FILTER", "LEADERBOARD", "REPORT id=999", "FILTER lang=py",
    "ROLLBACK steps=0", "REPORT", "EXIT", "REGISTER id=1 lang=py title=ignored tags=- lines=1 quality=1",
])
case("12_edge_thresholds", "boundary", "Exact quality and line-count boundaries, including limit zero.", [
    "REGISTER id=90 lang=py title=zero tags=e lines=0 quality=0",
    "REGISTER id=91 lang=py title=forty tags=e lines=10 quality=40",
    "REGISTER id=92 lang=py title=hundred tags=e lines=1000000 quality=100",
    "FILTER min_quality=0 max_lines=0", "FILTER min_quality=40 max_lines=10",
    "FILTER min_quality=41", "FILTER min_quality=100 max_lines=1000000",
    "FILTER limit=0", "LEADERBOARD limit=0", "REPORT",
])
case("13_edge_zero_neg_extremes", "boundary", "Extremes are accepted or rejected without crashes.", [
    "REGISTER id=0 lang=py title=bad tags=- lines=1 quality=1",
    "REGISTER id=-1 lang=py title=bad tags=- lines=1 quality=1",
    "REGISTER id=1000000001 lang=py title=bad tags=- lines=1 quality=1",
    "REGISTER id=95 lang=py title=bad tags=- lines=-1 quality=1",
    "REGISTER id=95 lang=py title=bad tags=- lines=1000001 quality=1",
    "REGISTER id=95 lang=py title=bad tags=- lines=1 quality=-1",
    "REGISTER id=95 lang=py title=bad tags=- lines=1 quality=101",
    "REGISTER id=95 lang=py title=low tags=- lines=0 quality=0",
    "REGISTER id=96 lang=c title=high tags=- lines=1000000 quality=100",
    "FILTER", "REPORT",
])
case("14_edge_single_and_ties", "boundary", "Single-record statistics and tie ordering.", [
    "REGISTER id=101 lang=py title=solo tags=only lines=7 quality=83",
    "REPORT", "REPORT id=101", "FILTER", "LEADERBOARD", "LEADERBOARD limit=99",
    "FILTER sort=title order=asc", "REMOVE id=101", "REPORT", "ROLLBACK steps=1", "REPORT",
])
case("15_cf_early_exits", "control_flow", "EXIT and QUIT terminate immediately; blanks are ignored.", [
    "REGISTER id=111 lang=py title=before_exit tags=x lines=1 quality=10",
    "", "EXIT", "REGISTER id=112 lang=py title=after_exit tags=x lines=1 quality=20",
    "REPORT", "QUIT", "REGISTER id=113 lang=py title=after_quit tags=x lines=1 quality=30",
])
case("16_cf_loop_continue_break", "control_flow", "Guard clauses, malformed lines, recovery, then stop.", [
    "", "BOGUS", "REGISTER id=121 lang=py title=first tags=x lines=1 quality=20",
    "UPDATE id=121", "REGISTER id=122 lang=py title=second tags=x lines=2 quality=30",
    "FILTER", "REGISTER id=122 lang=js title=dup tags=x lines=2 quality=30",
    "REPORT", "ROLLBACK steps=1", "LEADERBOARD limit=1", "EXIT", "REPORT",
])
case("17_err_syntax_args", "error_handling", "Malformed tokens and arguments return stable errors.", [
    "NOPE", "REGISTER id=1 lang=py title=ok", "REGISTER id=1 id=2 lang=py title=ok tags=- lines=1 quality=1",
    "REGISTER id=abc lang=py title=ok tags=- lines=1 quality=1",
    "REGISTER id=1 lang=py title=ok tags=- lines=1 quality=201",
    "FILTER sort=bogus", "FILTER order=sideways", "FILTER limit=10001",
    "REPORT id=1 lang=py", "REPORT id=999", "UPDATE id=1", "REMOVE id=1",
])
case("18_err_domain_recovery", "error_handling", "Domain violations are followed by successful recovery.", [
    "REGISTER id=131 lang=py title=valid tags=a,b lines=5 quality=50",
    "REGISTER id=131 lang=js title=dup tags=a lines=2 quality=30",
    "UPDATE id=131 lang=unknown", "UPDATE id=999 quality=90", "REMOVE id=999",
    "REGISTER id=132 lang=py title=dup_tags tags=a,a lines=1 quality=1",
    "REGISTER id=132 lang=py title=empty_tag tags=a,,b lines=1 quality=1",
    "UPDATE id=131 quality=77", "UPDATE id=131 tags=b,c", "FILTER tag=b",
    "ROLLBACK steps=1", "REPORT id=131", "REPORT",
])
case("19_stress_scale", "stress", "Six hundred deterministic mixed operations at scale.", [])


def build_scale():
    rng = random.Random(7777)
    langs = ["py", "js", "cpp", "c", "go", "rs", "ts", "java"]
    tags = ["algo", "web", "graph", "db", "net", "ui", "math", "sys"]
    lines = []
    for ident in range(1, 121):
        lang = rng.choice(langs)
        tag_a = rng.choice(tags)
        tag_b = rng.choice(tags)
        lines.append(
            f"REGISTER id={ident} lang={lang} title=snippet_{ident} "
            f"tags={tag_a},{tag_b} lines={rng.randint(0, 500)} quality={rng.randint(0, 100)}"
        )
    for step in range(300):
        ident = rng.randint(1, 120)
        pick = rng.randint(0, 3)
        if pick == 0:
            lines.append(f"UPDATE id={ident} quality={rng.randint(0, 100)}")
        elif pick == 1:
            lines.append(f"UPDATE id={ident} lines={rng.randint(0, 900)}")
        elif pick == 2:
            lines.append(f"UPDATE id={ident} tags={rng.choice(tags)},{rng.choice(tags)}")
        else:
            lines.append(f"UPDATE id={ident} lang={rng.choice(langs)} title=snippet_v{step}")
    for step in range(180):
        if step % 6 == 0:
            lines.append(f"LEADERBOARD lang={rng.choice(langs)} limit={rng.randint(0, 12)}")
        elif step % 6 == 1:
            lines.append(f"REPORT id={rng.randint(1, 120)}")
        elif step % 6 == 2:
            lines.append("REPORT")
        else:
            lines.append(
                f"FILTER lang={rng.choice(langs)} min_quality={rng.randint(0, 100)} "
                f"sort={rng.choice(['quality', 'lines', 'id', 'title'])} "
                f"order={rng.choice(['asc', 'desc'])} limit={rng.randint(0, 20)}"
            )
    return lines


case("20_stress_adversarial_churn", "stress", "Interleaved create, update, remove, rollback, and queries.", [])


def build_churn():
    rng = random.Random(7777)
    lines = []
    live = set()
    next_id = 201
    for _ in range(30):
        ident = next_id
        next_id += 1
        live.add(ident)
        lines.append(
            f"REGISTER id={ident} lang=py title=churn_{ident} tags=churn "
            f"lines={rng.randint(0, 100)} quality={rng.randint(0, 100)}"
        )
    for cycle in range(170):
        action = rng.randint(0, 4)
        if action <= 1 and live:
            ident = rng.choice(sorted(live))
            lines.append(f"UPDATE id={ident} quality={rng.randint(0, 100)} lines={rng.randint(0, 250)}")
        elif action == 2:
            ident = next_id
            next_id += 1
            live.add(ident)
            lines.append(
                f"REGISTER id={ident} lang={rng.choice(['py', 'js', 'cpp', 'c'])} "
                f"title=churn_{ident} tags=churn,{rng.choice(['a', 'b', 'c'])} "
                f"lines={rng.randint(0, 400)} quality={rng.randint(0, 100)}"
            )
        elif action == 3 and live:
            ident = rng.choice(sorted(live))
            live.discard(ident)
            lines.append(f"REMOVE id={ident}")
        else:
            lines.append(f"ROLLBACK steps={rng.randint(0, 5)}")
        query = rng.randint(0, 2)
        if query == 0:
            lines.append(f"FILTER tag=churn min_quality={rng.randint(0, 90)} limit={rng.randint(0, 10)}")
        elif query == 1:
            lines.append(f"LEADERBOARD limit={rng.randint(0, 8)}")
        else:
            lines.append(f"REPORT lang={rng.choice(['py', 'js'])}")
    return lines


case("21_func_filter_zero_limit", "functional", "Zero limits and language-restricted reports.", [
    "REGISTER id=141 lang=py title=alpha tags=one lines=1 quality=50",
    "REGISTER id=142 lang=js title=beta tags=two lines=2 quality=60",
    "FILTER limit=0", "FILTER sort=id order=asc limit=1", "LEADERBOARD limit=0",
    "REPORT lang=js", "REPORT lang=c", "REPORT",
])
case("22_func_tag_semantics", "functional", "Tag replacement, sorted output, and tag lookup.", [
    "REGISTER id=151 lang=py title=tags_demo tags=beta,alpha lines=3 quality=66",
    "REPORT id=151", "UPDATE id=151 tags=gamma,beta", "FILTER tag=alpha",
    "FILTER tag=beta", "FILTER tag=gamma", "UPDATE id=151 tags=-", "FILTER tag=beta", "REPORT",
])


def main():
    """Materialize corpus inputs, manifest, and object/array ordering."""
    scale = build_scale()
    churn = build_churn()
    inputs = [
        ("19_stress_scale", "stress", "Six hundred deterministic mixed operations at scale.", scale),
        ("20_stress_adversarial_churn", "stress", "Interleaved create, update, remove, rollback, and queries.", churn),
    ]
    for ident, tag, description, lines in inputs:
        (CASES / f"{ident}.in").write_text("\n".join(lines).strip("\n") + "\n", encoding="utf-8")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p077_code_snipper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(ENTRIES)} cases, scale={len(scale)}, churn={len(churn)}")


if __name__ == "__main__":
    main()
