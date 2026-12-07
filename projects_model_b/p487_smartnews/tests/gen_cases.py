#!/usr/bin/env python3
"""Deterministic SmartNews case generator (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CASES = ROOT / "tests" / "cases"
SEED = 7777
CASES.mkdir(parents=True, exist_ok=True)


def add(manifest, case_id, tag, description, lines):
    """Write one input file and append its manifest descriptor."""
    text = "\n".join(lines) + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    manifest.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 5000 if tag == "stress" else 2000,
        "description": description,
    })


def reg(article, topic, source, score, quality, freshness, status=None):
    """Short command builder used only while constructing fixtures."""
    tail = f" status={status}" if status else ""
    return (f"REGISTER id={article} topic={topic} source={source} score={score} "
            f"quality={quality} freshness={freshness}{tail}")


rng = random.Random(SEED)
manifest = []

add(manifest, "01_smoke_basic", "smoke", "Register, inspect, list, and report.", [
    reg("a1", "tech", "wire", 80, 70, 90),
    reg("a2", "sports", "arena", 60, 85, 75, "live"),
    "INSPECT id=a1",
    "FILTER",
    "REPORT",
    "EXIT",
])

add(manifest, "02_smoke_workflow", "smoke", "Personalized workflow with update and rollback.", [
    "PREF user=u1 topic=tech weight=80",
    "PREF user=u1 topic=sports weight=30",
    reg("a1", "tech", "wire", 80, 70, 90),
    reg("a2", "sports", "arena", 60, 85, 75),
    "RECOMMEND user=u1 limit=2",
    "UPDATE id=a2 score=95",
    "RECOMMEND user=u1 limit=2",
    "ROLLBACK n=1",
    "REPORT",
    "EXIT",
])

add(manifest, "03_func_register_update", "functional", "Every mutable field and duplicate update guard.", [
    reg("news1", "world", "wire", 50, 60, 70),
    reg("news2", "tech", "byte", 70, 40, 80),
    "UPDATE id=news1 topic=tech source=byte score=0 quality=100 freshness=1 status=muted",
    "INSPECT id=news1",
    "UPDATE id=news2 score=100 quality=0 freshness=100 status=live",
    "INSPECT id=news2",
    "UPDATE id=news2 id=news2",
    reg("news1", "world", "wire", 1, 1, 1),
    "EXIT",
])

add(manifest, "04_func_remove_inspect", "functional", "Removal, missing lookup, and post-remove filtering.", [
    reg("x1", "science", "lab", 66, 77, 88),
    reg("x2", "science", "lab", 67, 77, 88),
    "REMOVE id=x1",
    "INSPECT id=x1",
    "REMOVE id=x1",
    "FILTER topic=science",
    "REPORT",
    "EXIT",
])

add(manifest, "05_func_rank", "functional", "Ranking arithmetic, muted exclusion, and limit.", [
    "PREF user=alice topic=tech weight=100",
    "PREF user=alice topic=sports weight=50",
    reg("r1", "tech", "wire", 50, 80, 60),
    reg("r2", "tech", "wire", 50, 70, 70),
    reg("r3", "tech", "wire", 60, 10, 10, "muted"),
    reg("r4", "sports", "arena", 80, 20, 10),
    "RECOMMEND user=alice",
    "RECOMMEND user=alice limit=20",
    "RECOMMEND user=nobody",
    "EXIT",
])

add(manifest, "06_func_preferences", "functional", "Preference overwrite and multi-topic personalization.", [
    "PREF user=bob topic=world weight=10",
    "PREF user=bob topic=tech weight=90",
    "PREF user=bob topic=world weight=70",
    reg("p1", "world", "gazette", 40, 90, 50),
    reg("p2", "tech", "byte", 95, 10, 20),
    reg("p3", "tech", "circuit", 95, 30, 20),
    "RECOMMEND user=bob limit=2",
    "REPORT",
    "EXIT",
])

add(manifest, "07_func_filter", "functional", "Every filter predicate and deterministic ordering.", [
    reg("f1", "tech", "wire", 90, 20, 30),
    reg("f2", "tech", "byte", 90, 80, 10),
    reg("f3", "tech", "wire", 40, 99, 20, "muted"),
    reg("f4", "world", "wire", 90, 20, 80),
    reg("f5", "world", "byte", 10, 10, 10),
    "FILTER topic=tech",
    "FILTER source=wire",
    "FILTER status=muted",
    "FILTER min_score=90",
    "FILTER topic=tech min_score=90 source=byte status=live",
    "EXIT",
])

add(manifest, "08_func_report", "functional", "Odd/even quality medians and topic leadership.", [
    reg("m1", "a", "s", 10, 10, 10),
    reg("m2", "b", "s", 20, 20, 20),
    reg("m3", "a", "s", 30, 30, 30, "muted"),
    "REPORT",
    "UPDATE id=m2 quality=100",
    "REPORT",
    "EXIT",
])

add(manifest, "09_func_rollback", "functional", "Rollback chains across article and preference mutations.", [
    reg("z1", "one", "s", 10, 10, 10),
    "PREF user=u topic=one weight=50",
    "UPDATE id=z1 score=90",
    "REMOVE id=z1",
    "ROLLBACK n=1",
    "INSPECT id=z1",
    "ROLLBACK n=2",
    "REPORT",
    "ROLLBACK n=64",
    "ROLLBACK n=1",
    "EXIT",
])

add(manifest, "10_func_crossstate", "functional", "State interaction between all command families.", [
    "PREF user=carol topic=culture weight=60",
    "PREF user=carol topic=tech weight=40",
    reg("c1", "culture", "stage", 75, 65, 45),
    reg("c2", "tech", "byte", 85, 35, 55),
    "UPDATE id=c1 freshness=100",
    "RECOMMEND user=carol limit=1",
    "FILTER min_score=70",
    "ROLLBACK n=1",
    "RECOMMEND user=carol limit=2",
    "REPORT",
    "EXIT",
])

add(manifest, "11_edge_empty", "boundary", "Empty catalogue, empty journal, and unknown entities.", [
    "   ",
    "FILTER",
    "REPORT",
    "RECOMMEND user=ghost",
    "ROLLBACK",
    "INSPECT id=missing",
    "REMOVE id=missing",
    "EXIT",
])

add(manifest, "12_edge_thresholds", "boundary", "Exact 0/50/100 and min_score/limit boundaries.", [
    reg("t0", "edge", "s", 0, 0, 0),
    reg("t50", "edge", "s", 50, 50, 50),
    reg("t100", "edge", "s", 100, 100, 100),
    "PREF user=edgeuser topic=edge weight=0",
    "RECOMMEND user=edgeuser limit=1",
    "FILTER min_score=50",
    "FILTER min_score=100",
    "FILTER min_score=0",
    "UPDATE id=t0 score=100 quality=0 freshness=100",
    "UPDATE id=t100 score=101",
    "UPDATE id=t100 quality=-1",
    "ROLLBACK n=64",
    "EXIT",
])

add(manifest, "13_edge_zero_neg_extremes", "boundary", "Zero values, negative arguments, long and odd tokens.", [
    reg("zero", "z", "s", 0, 0, 0),
    "PREF user=u topic=z weight=0",
    "RECOMMEND user=u",
    "UPDATE id=zero score=-1",
    "UPDATE id=zero freshness=101",
    "FILTER min_score=-1",
    "REGISTER id=bad/id topic=z source=s score=1 quality=1 freshness=1",
    "REGISTER id=abcdefghijklmnopqrstuvwxy topic=z source=s score=1 quality=1 freshness=1",
    "REGISTER id=zero topic=z source=s score=1 quality=1 freshness=1",
    "REPORT",
    "EXIT",
])

add(manifest, "14_edge_single_and_ties", "boundary", "Single record and total-key tie resolution.", [
    reg("tie_b", "same", "s", 50, 50, 50),
    reg("tie_a", "same", "s", 50, 50, 50),
    reg("tie_c", "same", "s", 50, 50, 50),
    "PREF user=t topic=same weight=10",
    "PREF user=t topic=same weight=20",
    "RECOMMEND user=t limit=20",
    "FILTER",
    "REPORT",
    "ROLLBACK",
    "REMOVE id=tie_a",
    "REMOVE id=tie_b",
    "REMOVE id=tie_c",
    "FILTER",
    "REPORT",
    "EXIT",
])

add(manifest, "15_cf_early_exits", "control_flow", "Guard failures before and after an early EXIT.", [
    reg("e1", "flow", "s", 10, 20, 30),
    "UPDATE id=e1",
    "EXIT junk",
    "QUIT n=1",
    "EXIT",
    reg("ignored", "flow", "s", 1, 1, 1),
    "REPORT",
])

add(manifest, "16_cf_loop_continue_break", "control_flow", "Alternating failures, blanks, filters, and stops.", [
    "",
    reg("l1", "loop", "a", 10, 10, 10),
    "FILTER topic=loop",
    "UPDATE id=l1 score=notint",
    "UPDATE id=l1 score=20",
    "FILTER min_score=20",
    "PREF user=lu topic=loop weight=50",
    "RECOMMEND user=lu limit=2",
    "INSPECT id=missing",
    "REPORT",
    "QUIT",
    "REPORT",
])

add(manifest, "17_err_syntax_args", "error_handling", "Malformed tokens, duplicates, ranges, then recovery.", [
    "REGISTER id=",
    "REGISTER id=a1 topic=t source=s score=10 quality=10 freshness=10 extra=1",
    "UPDATE id=a1 score=abc",
    "UPDATE id=a1 score=10 score=20",
    "FILTER topic",
    "FROBNICATE x=1",
    "PREF user=u topic=t weight=101",
    "RECOMMEND user=u limit=21",
    "REPORT extra=1",
    "INSPECT id=a1",
    reg("a1", "t", "s", 10, 10, 10),
    "INSPECT id=a1",
    "EXIT",
])

add(manifest, "18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.", [
    "ROLLBACK",
    "PREF user=u topic=t weight=10",
    "RECOMMEND user=u",
    "REMOVE id=ghost",
    reg("dup", "tech", "wire", 40, 50, 60),
    reg("dup", "tech", "wire", 40, 50, 60),
    "UPDATE id=ghost score=1",
    "UPDATE id=dup",
    "UPDATE id=dup status=hidden",
    "FILTER status=archived",
    "INSPECT id=dup",
    "RECOMMEND user=none",
    "UPDATE id=dup score=88",
    "PREF user=u topic=tech weight=70",
    "RECOMMEND user=u limit=2",
    "REPORT",
    "ROLLBACK n=1",
    "INSPECT id=dup",
    "EXIT",
])

scale = []
for i in range(190):
    topic = ("tech", "world", "sports", "science", "culture")[i % 5]
    source = ("wire", "byte", "arena", "lab")[i % 4]
    aid = f"art{i:03d}"
    scale.append(reg(aid, topic, source, rng.randrange(0, 101), rng.randrange(0, 101), rng.randrange(0, 101)))
    if i % 2 == 0:
        scale.append(f"PREF user=u{i % 12} topic={topic} weight={rng.randrange(0, 101)}")
    if i % 3 == 0:
        scale.append(f"UPDATE id={aid} score={rng.randrange(0, 101)} quality={rng.randrange(0, 101)}")
    if i % 4 == 0:
        scale.append(f"FILTER topic={topic} min_score={rng.randrange(0, 101)}")
    if i % 5 == 0:
        scale.append(f"RECOMMEND user=u{i % 12} limit={rng.randrange(1, 21)}")
    if i % 7 == 0:
        scale.append("REPORT")
    if i % 11 == 0:
        scale.append("ROLLBACK n=1")
while len(scale) < 500:
    scale.append(f"FILTER min_score={len(scale) % 101}")
scale.append("REPORT")
scale.append("EXIT")
assert 500 <= len(scale) <= 800
add(manifest, "19_stress_scale", "stress", "Five hundred plus deterministic catalogue commands.", scale)

churn = []
for i in range(100):
    aid = f"churn{i:03d}"
    topic = ("tech", "world", "sports")[i % 3]
    churn.append(reg(aid, topic, "wire", rng.randrange(0, 101), rng.randrange(0, 101), rng.randrange(0, 101)))
    churn.append(f"UPDATE id={aid} score={rng.randrange(0, 101)} status={('live', 'muted')[i % 2]}")
    churn.append(f"PREF user=ch{i % 9} topic={topic} weight={rng.randrange(0, 101)}")
    churn.append(f"RECOMMEND user=ch{i % 9} limit={rng.randrange(1, 8)}")
    churn.append(f"FILTER topic={topic} min_score={i % 50}")
    churn.append(f"ROLLBACK n={1 + (i % 3)}")
    if i % 2 == 0:
        churn.append(f"REMOVE id={aid}")
    else:
        churn.append(f"INSPECT id={aid}")
assert 500 <= len(churn) <= 800
churn.append("REPORT")
churn.append("EXIT")
add(manifest, "20_stress_adversarial_churn", "stress", "Interleaved create/update/pref/remove/rollback churn.", churn)

payload = {
    "schema_version": "2.0",
    "task_id": "p487_smartnews",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest,
}
(ROOT / "tests" / "manifest.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(manifest)} cases")
