"""Deterministic NoteHub case generator (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST = []


def add_case(case_id, tag, lines, description, timeout=2000):
    """Write one stdin fixture and register its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "REGISTER title=alpha lang=py topic=cli score=80",
    "REGISTER title=beta lang=c topic=memory score=65 status=active tag=core",
    "FILTER limit=2",
    "LEADERBOARD n=2",
    "REPORT group=lang",
    "EXIT",
], "Create two notes and exercise all read-side services.")

add_case("02_smoke_workflow", "smoke", [
    "REGISTER title=parser lang=py topic=cli score=70 status=active tag=parser",
    "REGISTER title=cache lang=cpp topic=perf score=88 tag=core",
    "UPDATE id=1 score=91",
    "FILTER status=active",
    "REPORT group=topic",
    "REMOVE id=2",
    "ROLLBACK steps=1",
    "LEADERBOARD n=3",
    "EXIT",
], "A compact register-update-remove-rollback workflow.")

add_case("03_func_register", "functional", [
    "REGISTER title=solo lang=rs topic=threads score=55",
    "REGISTER title=tagged lang=js topic=web score=33 tag=front",
    "REGISTER title=archived lang=go topic=api score=77 status=archived",
    "FILTER sort=id order=asc",
    "REPORT group=status",
    "EXIT",
], "Register optional defaults and lifecycle statuses.")

add_case("04_func_update_lifecycle", "functional", [
    "REGISTER title=worker lang=c topic=queue score=40",
    "UPDATE id=1 status=active score=64 tag=hot",
    "UPDATE id=1 status=archived title=worker_v2",
    "UPDATE id=1 status=draft",
    "UPDATE id=1 status=draft rev_marker=ignored",
    "UPDATE id=1 title=worker_v3",
    "FILTER sort=rev order=asc",
    "EXIT",
], "Patch fields and verify strict lifecycle transitions.")

add_case("05_func_remove_rollback", "functional", [
    "REGISTER title=one lang=py topic=t score=10",
    "REGISTER title=two lang=c topic=t score=20",
    "REGISTER title=three lang=js topic=t score=30",
    "REMOVE id=2",
    "REMOVE id=3",
    "FILTER sort=id order=asc",
    "ROLLBACK steps=1",
    "FILTER sort=id order=asc",
    "ROLLBACK steps=2",
    "FILTER sort=id order=asc",
    "REPORT group=status",
    "EXIT",
], "Remove notes then replay one and two journal frames.")

add_case("06_func_rollback_chain", "functional", [
    "REGISTER title=a lang=py topic=x score=11",
    "REGISTER title=b lang=c topic=x score=22",
    "REGISTER title=c lang=js topic=y score=33",
    "REGISTER title=d lang=go topic=y score=44",
    "UPDATE id=1 score=91",
    "UPDATE id=2 status=active",
    "REMOVE id=4",
    "ROLLBACK steps=3",
    "FILTER sort=id order=asc",
    "REPORT group=topic",
    "ROLLBACK steps=5",
    "LEADERBOARD n=10",
    "EXIT",
], "Chain snapshots across updates and removals.")

add_case("07_func_filter_sort", "functional", [
    "REGISTER title=zeta lang=py topic=cli score=60 tag=core",
    "REGISTER title=alpha lang=c topic=memory score=60 tag=core",
    "REGISTER title=mid lang=cpp topic=perf score=90 tag=bench",
    "REGISTER title=low lang=js topic=web score=20 tag=front",
    "REGISTER title=beta lang=c topic=memory score=75 tag=core",
    "UPDATE id=5 tag=core",
    "FILTER sort=title order=asc limit=3",
    "FILTER sort=score order=asc",
    "FILTER sort=rev order=desc",
    "FILTER lang=c min_score=50 max_score=90",
    "FILTER tag=core sort=id order=desc",
    "EXIT",
], "Exercise every filter axis, sort key and order.")

add_case("08_func_leaderboard", "functional", [
    "REGISTER title=one lang=py topic=cli score=90",
    "REGISTER title=two lang=c topic=cli score=70",
    "REGISTER title=three lang=js topic=cli score=90",
    "REGISTER title=four lang=go topic=api score=70",
    "REGISTER title=five lang=rs topic=api score=50",
    "UPDATE id=2 status=active",
    "UPDATE id=3 status=active",
    "LEADERBOARD n=5",
    "LEADERBOARD n=2 lang=py",
    "LEADERBOARD n=3 status=active",
    "EXIT",
], "Rank equal scores by ascending id with filters.")

add_case("09_func_report", "functional", [
    "REGISTER title=zero lang=py topic=ml score=0",
    "REGISTER title=hundred lang=c topic=ml score=100",
    "REGISTER title=low lang=py topic=cli score=24",
    "REGISTER title=edge_low lang=c topic=cli score=25 status=active",
    "REGISTER title=edge_high lang=py topic=cli score=75 status=active",
    "REGISTER title=high lang=c topic=ml score=76 status=archived",
    "REGISTER title=hint lang=js topic=web score=50",
    "REPORT group=lang",
    "REPORT group=topic",
    "REPORT group=status",
    "EXIT",
], "Verify integer mean, lower median, p90 and outlier rollups.")

add_case("10_func_cross_state", "functional", [
    "REGISTER title=n1 lang=py topic=cli score=40",
    "REGISTER title=n2 lang=c topic=cli score=60",
    "UPDATE id=2 status=active score=90",
    "REMOVE id=1",
    "ROLLBACK steps=1",
    "UPDATE id=2 status=archived",
    "REGISTER title=gamma lang=js topic=web score=55 tag=ui",
    "FILTER sort=id order=asc",
    "REPORT group=topic",
    "EXIT",
], "Combine create, patch, remove, undo and a later create.")

add_case("11_edge_empty", "boundary", [
    "",
    "   ",
    "FILTER",
    "LEADERBOARD",
    "REPORT",
    "ROLLBACK",
    "UPDATE id=1",
    "REMOVE id=1",
    "EXIT",
], "Empty registry queries and empty journal errors.")

add_case("12_edge_thresholds", "boundary", [
    "REGISTER title=s0 lang=c topic=t score=0",
    "REGISTER title=s24 lang=py topic=t score=24",
    "REGISTER title=s25 lang=js topic=t score=25",
    "REGISTER title=s75 lang=go topic=t score=75",
    "REGISTER title=s76 lang=cpp topic=t score=76",
    "REGISTER title=s100 lang=rs topic=t score=100",
    "FILTER min_score=25 max_score=75 sort=score order=asc",
    "FILTER min_score=0 max_score=0",
    "FILTER min_score=100 max_score=100",
    "FILTER min_score=76 max_score=75",
    "REPORT group=lang",
    "EXIT",
], "Sweep exact inclusive score thresholds and inverted bounds.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER title=neg lang=py topic=t score=-1",
    "REGISTER title=over lang=c topic=t score=101",
    "REGISTER title=zero lang=py topic=t score=00",
    "UPDATE id=0 title=x",
    "UPDATE id=999999999999999999999 title=x",
    "ROLLBACK steps=0",
    "ROLLBACK steps=65",
    "FILTER min_score=90 max_score=10",
    "LEADERBOARD n=0",
    "LEADERBOARD n=21",
    "FILTER sort=id order=asc",
    "EXIT",
], "Negative, oversized and zero numeric extremes followed by recovery.")

add_case("14_edge_single_ties", "boundary", [
    "REGISTER title=single lang=py topic=t score=50",
    "FILTER sort=title order=desc limit=1",
    "LEADERBOARD n=20",
    "REPORT group=status",
    "REGISTER title=tie_b lang=c topic=t score=50",
    "REGISTER title=tie_c lang=js topic=t score=50",
    "LEADERBOARD n=20",
    "FILTER sort=score order=desc limit=2",
    "EXIT",
], "Single-record report plus equal-score ranking ties.")

add_case("15_cf_early_exits", "control_flow", [
    "REGISTER title=first lang=c topic=t score=10",
    "UPDATE id=1 score=not_an_integer",
    "FILTER sort=unknown",
    "EXIT",
    "REGISTER title=never lang=py topic=t score=99",
    "REPORT",
], "Errors short-circuit, then EXIT ignores trailing commands.")

add_case("16_cf_continue_break", "control_flow", [
    "",
    "NONSENSE",
    "FILTER missing=ghost",
    "REGISTER title=live lang=go topic=t score=45",
    "UPDATE id=99 title=absent",
    "REGISTER title=second lang=rs topic=t score=85 status=active",
    "FILTER sort=score order=desc limit=1",
    "QUIT",
    "REMOVE id=1",
], "Blank and failing lines continue the loop before QUIT breaks it.")

add_case("17_err_syntax_args", "error_handling", [
    "BOGUS",
    "REGISTER title=a lang=c",
    "REGISTER title=a title=b lang=c topic=t score=1",
    "REGISTER title=a=b lang=c topic=t score=1",
    "REGISTER title=a lang=c topic=t score=+5",
    "REGISTER title=a lang=c topic=t score=5 extra=field",
    "UPDATE id=one",
    "FILTER min_score=x",
    "FILTER lang=c sort=id order=sideways",
    "REGISTER title=ok lang=c topic=t score=5",
    "FILTER",
    "EXIT",
], "Malformed syntax, duplicate keys, bad types and recovery.")

add_case("18_err_domain_recovery", "error_handling", [
    "REGISTER title=base lang=rust topic=t score=50",
    "REGISTER title=base lang=c topic=t score=101",
    "REGISTER title=base lang=c topic=t score=50 status=deleted",
    "REGISTER title=active_note lang=py topic=t score=60 status=active",
    "UPDATE id=42 title=ghost",
    "UPDATE id=1 status=draft",
    "UPDATE id=1 title=recovered score=72",
    "UPDATE id=1 status=archived",
    "FILTER sort=id order=asc",
    "REPORT group=status",
    "EXIT",
], "Vocabulary, range, missing-id and transition errors with recovery.")

# Stress scale: exactly 600 deterministic command lines.
stress = []
for index in range(1, 201):
    lang = ("c", "cpp", "js", "py", "go", "rs", "sh")[index % 7]
    status = ("draft", "active", "archived")[index % 3]
    stress.append(
        f"REGISTER title=n{index:03d} lang={lang} topic=topic{index % 9} "
        f"score={RNG.randint(0, 100)} status={status} tag=tag{index % 5}"
    )
for _ in range(120):
    stress.append(f"UPDATE id={RNG.randint(1, 200)} score={RNG.randint(0, 100)}")
for _ in range(100):
    low = RNG.randint(0, 60)
    high = RNG.randint(low, 100)
    stress.append(
        f"FILTER lang={RNG.choice(('c', 'cpp', 'js', 'py', 'go', 'rs', 'sh'))} "
        f"min_score={low} max_score={high} "
        f"sort={RNG.choice(('id', 'title', 'score', 'rev'))} "
        f"order={RNG.choice(('asc', 'desc'))} limit=5"
    )
for _ in range(80):
    stress.append(f"UPDATE id={RNG.randint(1, 200)} score={RNG.randint(0, 100)}")
for _ in range(40):
    stress.append(f"FILTER topic=topic{RNG.randint(0, 8)} limit=4")
for _ in range(20):
    stress.append(f"LEADERBOARD n={RNG.randint(1, 10)} lang={RNG.choice(('c', 'cpp', 'js', 'py', 'go', 'rs', 'sh'))}")
for _ in range(10):
    stress.append(f"REPORT group={RNG.choice(('lang', 'topic', 'status'))}")
for _ in range(10):
    stress.append(f"ROLLBACK steps={RNG.randint(1, 4)}")
stress.append("EXIT")
add_case("19_stress_scale", "stress", stress,
         "Six hundred mixed commands over two hundred notes.", timeout=4000)

# Adversarial churn: create/update/remove/search then a three-frame replay.
churn = []
for index in range(1, 51):
    churn.append(
        f"REGISTER title=base{index} lang={('py', 'c', 'js')[index % 3]} "
        f"topic=core score={RNG.randint(0, 100)} status=draft"
    )
next_id = 51
for cycle in range(40):
    churn.append(
        f"REGISTER title=churn{cycle} lang={('go', 'rs', 'cpp')[cycle % 3]} "
        f"topic=churn score={RNG.randint(0, 100)} status=draft"
    )
    churn.append(f"UPDATE id={RNG.randint(1, 50)} score={RNG.randint(0, 100)}")
    churn.append(f"REMOVE id={next_id}")
    churn.append(f"FILTER sort=score order=desc limit=3")
    churn.append(f"LEADERBOARD n=3 status=draft")
    churn.append("ROLLBACK steps=3")
    churn.append("REPORT group=status")
    next_id += 1
churn.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", churn,
         "Interleaved create, patch, remove, query and replay cycles.",
         timeout=4000)

manifest = {
    "schema_version": "2.0",
    "task_id": "p004_notehub",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print(f"generated {len(MANIFEST)} cases")
