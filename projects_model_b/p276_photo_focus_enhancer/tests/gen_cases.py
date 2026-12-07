"""Deterministic case generator for the photo focus enhancer (seed 7777)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")
RNG = random.Random(7777)
ENTRIES = []


def add(case_id, tag, description, lines):
    """Write one .in payload and append its manifest descriptor."""
    path = os.path.join(CASE_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def join(values):
    return ",".join(str(value) for value in values)


def thresholds():
    lines = []
    for base, name in ((199, "band_d"), (200, "band_c"), (399, "band_c2"),
                       (400, "band_b"), (699, "band_b2"), (700, "band_a")):
        lines.append("REGISTER id=%s w=640 h=480 base=%d intensity=100" % (name, base))
        lines.append("FEED id=%s v=%d" % (name, base % 97))
        lines.append("METRICS id=%s" % name)
    lines.append("FILTER key=score min=400 max=400 order=asc")
    lines.append("FILTER key=score min=699 max=700 order=desc")
    lines.append("EXIT")
    return lines


def extremes():
    lines = [
        "REGISTER id=harsh w=4096 h=4096 base=1000 intensity=100",
        "FEED id=harsh v=-1000,-1000,1000,1000,0",
        "METRICS id=harsh",
        "ENHANCE id=harsh strength=100",
        "METRICS id=harsh",
        "ENHANCE id=harsh strength=0",
        "INSPECT id=harsh",
        "REGISTER id=negative w=1 h=1 base=0 intensity=37",
        "FEED id=negative v=-3,-2",
        "METRICS id=negative",
        "ENHANCE id=negative strength=50",
        "METRICS id=negative",
        "FILTER key=mean min=-1000 max=0 order=asc",
        "EXIT",
    ]
    return lines


def ties():
    lines = []
    for name in ("ahoy", "bravo", "cobra", "delta", "echo"):
        lines.append("REGISTER id=%s w=800 h=600 base=500 intensity=60" % name)
        lines.append("FEED id=%s v=12" % name)
    lines.append("FILTER key=score min=500 max=500 order=desc limit=2")
    lines.append("FILTER key=score min=500 max=500 order=asc limit=4")
    lines.append("FILTER key=contrast min=0 max=0 order=desc")
    lines.append("METRICS id=cobra")
    lines.append("FILTER key=mean min=12 max=12 order=asc limit=0")
    lines.append("EXIT")
    return lines


def scale():
    lines = []
    names = ["im%02d" % index for index in range(70)]
    for name in names:
        width = RNG.randint(64, 4096)
        height = RNG.randint(64, 4096)
        base = RNG.randint(0, 1000)
        intensity = RNG.randint(0, 100)
        lines.append("REGISTER id=%s w=%d h=%d base=%d intensity=%d"
                     % (name, width, height, base, intensity))
        values = [RNG.randint(-1000, 1000) for _ in range(RNG.randint(3, 10))]
        lines.append("FEED id=%s v=%s" % (name, join(values)))
    for _ in range(210):
        name = RNG.choice(names)
        lines.append("ENHANCE id=%s strength=%d" % (name, RNG.randint(0, 100)))
    for _ in range(70):
        lines.append("METRICS id=%s" % RNG.choice(names))
    for _ in range(30):
        key = RNG.choice(["score", "mean", "contrast"])
        lines.append("FILTER key=%s min=%d max=%d order=%s limit=%d"
                     % (key, RNG.randint(-500, 500), RNG.randint(600, 1500),
                        RNG.choice(["asc", "desc"]), RNG.randint(0, 12)))
    for _ in range(60):
        name = RNG.choice(names)
        lines.append("ROLLBACK id=%s steps=%d" % (name, RNG.randint(1, 3)))
    lines.append("EXIT")
    return lines


def churn():
    lines = []
    names = ["slot%02d" % index for index in range(16)]
    live = []
    for _ in range(240):
        name = RNG.choice(names)
        pick = RNG.randint(0, 6)
        if pick == 0:
            if name in live:
                lines.append("INSPECT id=%s" % name)
            else:
                lines.append("REGISTER id=%s w=%d h=%d base=%d intensity=%d"
                             % (name, RNG.randint(32, 4096), RNG.randint(32, 4096),
                                RNG.randint(0, 1000), RNG.randint(0, 100)))
                live.append(name)
        elif pick == 1:
            values = [RNG.randint(-1000, 1000) for _ in range(RNG.randint(1, 8))]
            lines.append("FEED id=%s v=%s" % (name, join(values)))
        elif pick in (2, 3):
            lines.append("ENHANCE id=%s strength=%d" % (name, RNG.randint(0, 100)))
        elif pick == 4:
            lines.append("ROLLBACK id=%s steps=%d" % (name, RNG.randint(1, 3)))
        elif pick == 5:
            key = RNG.choice(["score", "mean", "contrast"])
            lines.append("FILTER key=%s min=%d order=%s limit=%d"
                         % (key, RNG.randint(-400, 400),
                            RNG.choice(["asc", "desc"]), RNG.randint(0, 6)))
        else:
            lines.append("METRICS id=%s" % name)
    lines.append("EXIT")
    return lines


def main():
    """Emit every case payload and the schema 2.0 manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    add("01_smoke_basic", "smoke", "single asset register, feed, metrics, enhance and inspect",
        ["REGISTER id=portrait w=1024 h=768 base=420 intensity=65",
         "FEED id=portrait v=-40,10,90,-25,55,0",
         "METRICS id=portrait",
         "ENHANCE id=portrait",
         "INSPECT id=portrait",
         "EXIT"])
    add("02_smoke_workflow", "smoke", "two assets compared with a leaderboard and a rollback",
        ["REGISTER id=closeup w=800 h=800 base=300",
         "REGISTER id=landscape w=1920 h=1080 base=150 intensity=40",
         "FEED id=closeup v=5,-10,60,-20,15",
         "FEED id=landscape v=-80,0,0,0,80,0,0",
         "ENHANCE id=closeup strength=80",
         "METRICS id=landscape",
         "FILTER key=score min=0 order=desc",
         "ROLLBACK id=closeup",
         "FILTER key=score min=0 order=asc limit=1",
         "EXIT"])
    add("03_func_register_inspect", "functional", "default intensity, duplicate id and inspect",
        ["REGISTER id=alpha w=400 h=300 base=250",
         "INSPECT id=alpha",
         "REGISTER id=beta w=4096 h=1 base=999 intensity=0",
         "INSPECT id=beta",
         "REGISTER id=alpha w=1 h=1 base=0",
         "METRICS id=beta",
         "EXIT"])
    add("04_func_feed_metrics", "functional", "odd and even tracks exercise mean, median and p90",
        ["REGISTER id=odd w=100 h=100 base=100 intensity=50",
         "FEED id=odd v=1,2,3,4,5,6,7,8,9",
         "METRICS id=odd",
         "REGISTER id=even w=100 h=100 base=90 intensity=20",
         "FEED id=even v=10,-10,20,-20,30,-30,40,-40",
         "METRICS id=even",
         "FEED id=even v=-7",
         "METRICS id=even",
         "EXIT"])
    add("05_func_enhance_passes", "functional", "repeated sharpen passes raise gradient energy",
        ["REGISTER id=stack w=200 h=200 base=120 intensity=30",
         "FEED id=stack v=-100,100,-100,100,-100",
         "METRICS id=stack",
         "ENHANCE id=stack strength=25",
         "METRICS id=stack",
         "ENHANCE id=stack strength=75",
         "METRICS id=stack",
         "ENHANCE id=stack",
         "INSPECT id=stack",
         "EXIT"])
    add("06_func_filter_asc", "functional", "ascending score leaderboard with a cap",
        ["REGISTER id=a1 w=100 h=100 base=120 intensity=10",
         "REGISTER id=a2 w=100 h=100 base=480 intensity=90",
         "REGISTER id=a3 w=100 h=100 base=760 intensity=55",
         "REGISTER id=a4 w=100 h=100 base=330 intensity=100",
         "FEED id=a1 v=-500,500,-500,500",
         "FEED id=a2 v=-90,90,-90,90",
         "FEED id=a3 v=0,0,0",
         "FEED id=a4 v=42,-42,42,-42,42",
         "FILTER key=score min=0 order=asc limit=3",
         "FILTER key=score min=0 order=asc",
         "EXIT"])
    add("07_func_filter_desc_keys", "functional", "desc ordering across mean and contrast",
        ["REGISTER id=wide w=640 h=480 base=200 intensity=45",
         "REGISTER id=narrow w=640 h=480 base=200 intensity=90",
         "REGISTER id=flat w=640 h=480 base=200 intensity=0",
         "FEED id=wide v=-1000,1000,0,0",
         "FEED id=narrow v=5,6,7",
         "FEED id=flat v=0,0,0,0,0",
         "FILTER key=contrast min=0 order=desc limit=2",
         "FILTER key=mean min=0 order=desc",
         "FILTER key=contrast min=1000 max=2000 order=asc",
         "EXIT"])
    add("08_func_rollback_chain", "functional", "three enhancements unwound one and two steps",
        ["REGISTER id=chain w=300 h=300 base=140 intensity=20",
         "FEED id=chain v=-300,300,-300,300",
         "ENHANCE id=chain strength=20",
         "ENHANCE id=chain strength=40",
         "ENHANCE id=chain strength=60",
         "INSPECT id=chain",
         "ROLLBACK id=chain",
         "METRICS id=chain",
         "ROLLBACK id=chain steps=2",
         "METRICS id=chain",
         "INSPECT id=chain",
         "EXIT"])
    add("09_func_cross_state", "functional", "enhance updates intensity used by later scans",
        ["REGISTER id=live w=500 h=500 base=310 intensity=10",
         "REGISTER id=idle w=500 h=500 base=310 intensity=10",
         "FEED id=live v=-60,60,-60,60,-60,60",
         "FEED id=idle v=-60,60,-60,60,-60,60",
         "FILTER key=score min=0 order=asc",
         "ENHANCE id=live strength=95",
         "FILTER key=score min=0 order=desc limit=1",
         "INSPECT id=live",
         "METRICS id=idle",
         "EXIT"])
    add("10_func_inspect_history", "functional", "history depth grows and shrinks with rollback",
        ["REGISTER id=hist w=10 h=10 base=1 intensity=1",
         "INSPECT id=hist",
         "FEED id=hist v=1,2,3",
         "INSPECT id=hist",
         "ENHANCE id=hist",
         "INSPECT id=hist",
         "ENHANCE id=hist",
         "INSPECT id=hist",
         "ROLLBACK id=hist steps=2",
         "INSPECT id=hist",
         "EXIT"])
    add("11_edge_empty", "boundary", "empty registry scans and empty tracks",
        ["FILTER key=score min=0 order=asc",
         "METRICS id=ghost",
         "REGISTER id=blank w=1 h=1 base=0",
         "METRICS id=blank",
         "INSPECT id=blank",
         "ROLLBACK id=blank",
         "FILTER key=contrast min=-100 max=100 order=desc",
         "EXIT"])
    add("12_edge_thresholds", "boundary", "exact 199/200/399/400/699/700 verdict bands",
        thresholds())
    add("13_edge_zero_neg_extremes", "boundary", "clamped extremes and truncation toward zero",
        extremes())
    add("14_edge_single_and_ties", "boundary", "single samples and deterministic id tie-breaks",
        ties())
    add("15_cf_early_exits", "control_flow", "EXIT stops the loop before trailing junk runs",
        ["REGISTER id=first w=100 h=100 base=10",
         "FEED id=first v=1,2,3",
         "METRICS id=first",
         "EXIT",
         "BOGUS junk=1",
         "REGISTER id=never w=1 h=1 base=1",
         "METRICS id=never"])
    add("16_cf_loop_continue_break", "control_flow", "blank lines, guard clauses and QUIT stop",
        ["", "   ", "REGISTER id=loop w=200 h=200 base=222",
         "", "METRICS id=loop",
         "ENHANCE id=loop",
         "FILTER key=score min=0 order=asc limit=0",
         "ROLLBACK id=loop steps=1",
         "FILTER key=score min=222 order=desc",
         "",
         "QUIT",
         "METRICS id=loop"])
    add("17_err_syntax_args", "error_handling", "syntax, key and numeric decode failures",
        ["BOGUS",
         "REGISTER",
         "REGISTER id=one w=abc h=100 base=10",
         "REGISTER id=two w=100 h=100 base=10 extra=3",
         "REGISTER id=Bad w=100 h=100 base=10",
         "FEED id=two",
         "FOO=1 bar=2",
         "REGISTER id=ok w=100 h=100 base=10",
         "FEED id=ok v=1,x,3",
         "METRICS id=ok",
         "EXIT"])
    add("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
        ["METRICS id=absent",
         "REGISTER id=dup w=1 h=1 base=1",
         "REGISTER id=dup w=1 h=1 base=1",
         "REGISTER id=rng w=0 h=4097 base=1001 intensity=101",
         "REGISTER id=rec w=100 h=100 base=50 intensity=10",
         "FEED id=rec v=1000,-1000,1000,-1000",
         "ENHANCE id=rec strength=101",
         "ROLLBACK id=rec",
         "ENHANCE id=rec strength=40",
         "METRICS id=rec",
         "ROLLBACK id=rec steps=2",
         "ROLLBACK id=rec",
         "EXIT"])
    add("19_stress_scale", "stress", "seventy assets with enhance, scan and rollback load",
        scale())
    add("20_stress_adversarial_churn", "stress", "interleaved create, feed, enhance and undo churn",
        churn())
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump({"schema_version": "2.0", "task_id": "p276_photo_focus_enhancer",
                   "default_timeout_ms": 2000, "float_tol": None,
                   "cases": ENTRIES}, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
