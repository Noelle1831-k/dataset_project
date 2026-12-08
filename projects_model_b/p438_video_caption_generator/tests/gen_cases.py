"""Generate the deterministic 20-case acceptance corpus (seed 7777)."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
rng = random.Random(7777)

CASES.mkdir(parents=True, exist_ok=True)


def emit(case_id, tag, description, body):
    """Write one input file and return its manifest record."""
    name = case_id + ".in"
    path = CASES / name
    text = body.strip("\n") + "\n"
    path.write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


cases = []
cases.append(emit("01_smoke_basic", "smoke", "Register, caption and report one clip", """
REGISTER vid=alpha dur_ms=1000 lang=en
CAPTION vid=alpha start_ms=0 dur_ms=250 text=Opening
REPORT vid=alpha
EXIT
"""))
cases.append(emit("02_smoke_workflow", "smoke", "Full create revise rank rollback workflow", """
REGISTER vid=beta dur_ms=2000 lang=fr
CAPTION vid=beta start_ms=100 dur_ms=400 text=Bonjour
REVISE vid=beta start_ms=100 text=Salut
CAPTION vid=beta start_ms=500 dur_ms=500 text=Monde
LEADERBOARD metric=chars limit=3
ROLLBACK steps=1
REPORT vid=beta
QUIT
"""))
cases.append(emit("03_func_register", "functional", "Registration variants and duplicate protection", """
REGISTER vid=a1 dur_ms=1 lang=en
REGISTER vid=a2 dur_ms=3600000 lang=de
REGISTER vid=_x9 dur_ms=500 lang=zh
REGISTER vid=a1 dur_ms=999 lang=en
REGISTER vid=a_3 dur_ms=100 lang=en
REGISTER vid=a4 dur_ms=200 lang=en
LEADERBOARD metric=cues limit=10
EXIT
"""))
cases.append(emit("04_func_caption_revise", "functional", "Caption insertion order and text revision", """
REGISTER vid=cap dur_ms=1000 lang=en
CAPTION vid=cap start_ms=400 dur_ms=100 text=Later
CAPTION vid=cap start_ms=100 dur_ms=200 text=Early
REVISE vid=cap start_ms=400 text=Final
REVISE vid=cap start_ms=999 text=Nope
CAPTION vid=cap start_ms=300 dur_ms=100 text=Middle
REPORT vid=cap
EXIT
"""))
cases.append(emit("05_func_remove_report", "functional", "Removal changes coverage and gap count", """
REGISTER vid=rm dur_ms=2000 lang=en
CAPTION vid=rm start_ms=100 dur_ms=300 text=One
CAPTION vid=rm start_ms=400 dur_ms=300 text=Two
CAPTION vid=rm start_ms=900 dur_ms=500 text=Three
REMOVE vid=rm start_ms=400
REPORT vid=rm
REMOVE vid=rm start_ms=400
REPORT vid=rm
EXIT
"""))
cases.append(emit("06_func_leader_metrics", "functional", "All metrics and multi-key tie breaks", """
REGISTER vid=t1 dur_ms=1000 lang=en
REGISTER vid=t2 dur_ms=1000 lang=en
REGISTER vid=t3 dur_ms=500 lang=en
CAPTION vid=t1 start_ms=0 dur_ms=500 text=aa
CAPTION vid=t2 start_ms=0 dur_ms=500 text=bb
CAPTION vid=t3 start_ms=0 dur_ms=250 text=cc
LEADERBOARD metric=chars limit=5
LEADERBOARD metric=cues limit=5
LEADERBOARD metric=coverage limit=5
LEADERBOARD metric=coverage limit=2
EXIT
"""))
cases.append(emit("07_func_filters", "functional", "Language and duration filter intersections", """
REGISTER vid=f1 dur_ms=500 lang=en
REGISTER vid=f2 dur_ms=1500 lang=en
REGISTER vid=f3 dur_ms=1500 lang=fr
REGISTER vid=f4 dur_ms=2500 lang=fr
CAPTION vid=f1 start_ms=0 dur_ms=500 text=short
CAPTION vid=f2 start_ms=500 dur_ms=500 text=mid
CAPTION vid=f3 start_ms=0 dur_ms=750 text=long
LEADERBOARD metric=coverage limit=10 lang=en min_ms=500 max_ms=1500
LEADERBOARD metric=cues limit=10 lang=fr
LEADERBOARD metric=chars limit=10 min_ms=2000 max_ms=2000
LEADERBOARD metric=cues limit=10 lang=zz
EXIT
"""))
cases.append(emit("08_func_rollback_chain", "functional", "Nested inverse snapshots restore older state", """
REGISTER vid=rb dur_ms=1000 lang=en
CAPTION vid=rb start_ms=100 dur_ms=200 text=One
REVISE vid=rb start_ms=100 text=Changed
CAPTION vid=rb start_ms=400 dur_ms=100 text=Two
REMOVE vid=rb start_ms=100
REPORT vid=rb
ROLLBACK steps=1
REPORT vid=rb
ROLLBACK steps=2
REPORT vid=rb
ROLLBACK steps=1
REPORT vid=rb
ROLLBACK steps=0
EXIT
"""))
cases.append(emit("09_func_boundaries", "functional", "Adjacent cues and exact containment", """
REGISTER vid=ad dur_ms=1000 lang=en
CAPTION vid=ad start_ms=0 dur_ms=100 text=A
CAPTION vid=ad start_ms=100 dur_ms=100 text=B
REVISE vid=ad start_ms=200 text=No
CAPTION vid=ad start_ms=200 dur_ms=800 text=C
CAPTION vid=ad start_ms=999 dur_ms=1 text=D
REPORT vid=ad
LEADERBOARD metric=cues limit=1
EXIT
"""))
cases.append(emit("10_func_state", "functional", "Cross-command state and independent videos", """
REGISTER vid=s1 dur_ms=3000 lang=en
REGISTER vid=s2 dur_ms=3000 lang=ja
CAPTION vid=s1 start_ms=0 dur_ms=1000 text=First
CAPTION vid=s2 start_ms=1000 dur_ms=1000 text=Second
REVISE vid=s1 start_ms=0 text=Updated
LEADERBOARD metric=chars limit=4
REMOVE vid=s1 start_ms=0
LEADERBOARD metric=coverage limit=4
REGISTER vid=s3 dur_ms=3000 lang=en
CAPTION vid=s3 start_ms=0 dur_ms=3000 text=Everything
LEADERBOARD metric=coverage limit=4
REPORT vid=s3
EXIT
""" ))
cases.append(emit("11_edge_empty", "boundary", "Blank lines, empty registry, zero rollback", """
 
REGISTER vid=q dur_ms=100 lang=en
ROLLBACK steps=0
LEADERBOARD metric=coverage limit=100
REPORT vid=missing

EXIT
"""))
cases.append(emit("12_edge_thresholds", "boundary", "Exact limit, duration and boundary sweeps", """
REGISTER vid=e1 dur_ms=1 lang=en
CAPTION vid=e1 start_ms=0 dur_ms=1 text=x
REGISTER vid=e2 dur_ms=3600000 lang=en
CAPTION vid=e2 start_ms=3599999 dur_ms=1 text=y
CAPTION vid=e2 start_ms=3600000 dur_ms=1 text=z
REGISTER vid=e3 dur_ms=1000 lang=en
CAPTION vid=e3 start_ms=0 dur_ms=999 text=a
CAPTION vid=e3 start_ms=999 dur_ms=1 text=b
LEADERBOARD metric=coverage limit=1
LEADERBOARD metric=coverage limit=100
LEADERBOARD metric=coverage limit=101
REPORT vid=e2
EXIT
"""))
cases.append(emit("13_edge_zero_neg", "boundary", "Zero, negative and over-max scalar rejection", """
REGISTER vid=neg dur_ms=0 lang=en
REGISTER vid=neg2 dur_ms=-1 lang=en
REGISTER vid=neg3 dur_ms=3600001 lang=en
REGISTER vid=good dur_ms=10 lang=en
CAPTION vid=good start_ms=-1 dur_ms=2 text=a
CAPTION vid=good start_ms=0 dur_ms=0 text=b
CAPTION vid=good start_ms=0 dur_ms=11 text=c
CAPTION vid=good start_ms=0 dur_ms=5 text=d
ROLLBACK steps=-1
ROLLBACK steps=999
REPORT vid=good
EXIT
"""))
cases.append(emit("14_edge_single_ties", "boundary", "Single record, identical metrics, alphabet tie", """
REGISTER vid=z9 dur_ms=2 lang=en
REGISTER vid=a1 dur_ms=2 lang=en
REGISTER vid=m5 dur_ms=2 lang=en
CAPTION vid=z9 start_ms=0 dur_ms=1 text=same
CAPTION vid=a1 start_ms=0 dur_ms=1 text=same
CAPTION vid=m5 start_ms=0 dur_ms=1 text=same
LEADERBOARD metric=coverage limit=3
LEADERBOARD metric=chars limit=1
REPORT vid=a1
EXIT
"""))
cases.append(emit("15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit remaining input", """
REGISTER vid=exit1 dur_ms=10 lang=en
CAPTION vid=exit1 start_ms=0 dur_ms=5 text=first
LEADERBOARD metric=cues limit=1
EXIT
REGISTER vid=ignored dur_ms=10 lang=en
"""))
cases.append(emit("16_cf_loop_filters", "control_flow", "Predicate guards, continue paths and alternation", """
REGISTER vid=c1 dur_ms=100 lang=en
REGISTER vid=c2 dur_ms=200 lang=fr
REGISTER vid=c3 dur_ms=300 lang=en
REGISTER vid=c4 dur_ms=400 lang=de
CAPTION vid=c1 start_ms=0 dur_ms=50 text=a
CAPTION vid=c2 start_ms=0 dur_ms=100 text=bb
CAPTION vid=c3 start_ms=0 dur_ms=300 text=ccc
CAPTION vid=c4 start_ms=0 dur_ms=400 text=dddd
LEADERBOARD metric=chars limit=10 min_ms=200
LEADERBOARD metric=chars limit=10 max_ms=200
LEADERBOARD metric=chars limit=10 min_ms=201 max_ms=399
LEADERBOARD metric=chars limit=10 lang=en max_ms=100
LEADERBOARD metric=chars limit=3 min_ms=0 max_ms=400
ROLLBACK steps=3
LEADERBOARD metric=cues limit=2
QUIT
"""))
cases.append(emit("17_err_syntax_args", "error_handling", "Bad verbs, keys, types and duplicate scalars", """
register vid=x dur_ms=1 lang=en
REGISTER vid=x dur_ms=abc lang=en
REGISTER vid=x dur_ms=1
REGISTER vid=x dur_ms=1 lang=en extra=9
REGISTER vid=x dur_ms=1 dur_ms=2 lang=en
REGISTER vid=x missing_pair
CAPTION vid=x start_ms=one dur_ms=2 text=t
REVISE vid=x start_ms=0
REMOVE vid=x start_ms=0 extra=1
ROLLBACK
LEADERBOARD metric=nope limit=1
LEADERBOARD metric=cues limit=0
LEADERBOARD metric=cues limit=1 lang=bad-tag
REPORT vid=x extra=1
EXIT
"""))
cases.append(emit("18_err_domain_recovery", "error_handling", "Domain failures recover with valid commands", """
REGISTER vid=r dur_ms=100 lang=en
CAPTION vid=missing start_ms=0 dur_ms=10 text=x
CAPTION vid=r start_ms=0 dur_ms=101 text=x
CAPTION vid=r start_ms=90 dur_ms=20 text=x
CAPTION vid=r start_ms=0 dur_ms=10 text=ok
CAPTION vid=r start_ms=0 dur_ms=10 text=dupstart
REVISE vid=r start_ms=5 text=nope
REMOVE vid=r start_ms=5
ROLLBACK steps=2
ROLLBACK steps=9
REGISTER vid=r dur_ms=100 lang=en
CAPTION vid=r start_ms=20 dur_ms=10 text=good
REPORT vid=r
EXIT
"""))
stress_one = ["# generated scale run"]
for index in range(90):
    vid = "v%03d" % index
    stress_one.append("REGISTER vid=%s dur_ms=%d lang=%s" % (
        vid, 400 + index * 37, ["en", "fr", "de"][index % 3]))
for index in range(90):
    vid = "v%03d" % index
    for slot in range(4):
        start = 10 + slot * 45 + index
        stress_one.append("CAPTION vid=%s start_ms=%d dur_ms=%d text=w%s_%d" % (
            vid, start, 20 + (index + slot) % 20, vid, slot))
for index in range(70):
    stress_one.append("REPORT vid=v%03d" % (index % 90))
for index in range(50):
    stress_one.append("LEADERBOARD metric=%s limit=%d lang=%s" % (
        ["cues", "coverage", "chars"][index % 3], 1 + index % 8,
        ["en", "fr", "de"][index % 3]))
stress_one.append("EXIT")
cases.append(emit("19_stress_scale", "stress", "610 deterministic commands over 90 videos",
                  "\n".join(stress_one)))

stress_two = []
for cycle in range(40):
    vid = "c%02d" % cycle
    stress_two.append("REGISTER vid=%s dur_ms=%d lang=en" % (vid, 500 + cycle))
    stress_two.append("CAPTION vid=%s start_ms=%d dur_ms=20 text=t%02d" % (vid, cycle, cycle))
    stress_two.append("REVISE vid=%s start_ms=%d text=u%02d" % (vid, cycle, cycle))
    if cycle % 3 == 0:
        stress_two.append("REMOVE vid=%s start_ms=%d" % (vid, cycle))
    if cycle % 4 == 0:
        stress_two.append("ROLLBACK steps=1")
    stress_two.append("LEADERBOARD metric=chars limit=5")
stress_two.append("ROLLBACK steps=6")
stress_two.append("REPORT vid=c39")
stress_two.append("EXIT")
cases.append(emit("20_stress_adversarial_churn", "stress",
                  "Interleaved create/revise/remove/rollback/query cycles",
                  "\n".join(stress_two)))

manifest = {
    "schema_version": "2.0",
    "task_id": "p438_video_caption_generator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(cases), "cases; stress1 lines", len(stress_one))
