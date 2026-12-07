"""Deterministic case generator for the Custom Filter Creator CLI (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
EFFECTS = ("none", "blur", "sharpen")
PARAMS = ("brightness", "contrast", "saturation")
IDS = ("alpha", "beta", "gamma", "delta", "omega", "sigma", "zephyr", "kilo")


def preset_block(ident, name, params, effect):
    """Emit the CREATE + SET lines for one preset."""
    lines = ["CREATE id=%s name=%s" % (ident, name)]
    for key in PARAMS:
        lines.append("SET id=%s key=%s value=%d" % (ident, key, params[key]))
    lines.append("SET id=%s key=effect value=%s" % (ident, effect))
    return lines


def smoke_basic():
    return [
        "CREATE id=sunrise name=Sunrise",
        "SET id=sunrise key=brightness value=15",
        "SET id=sunrise key=contrast value=-5",
        "APPLY id=sunrise px=120",
        "INSPECT id=sunrise",
        "EXIT",
    ]


def smoke_workflow():
    lines = preset_block("warm", "WarmTone", {"brightness": 20, "contrast": 10, "saturation": 5}, "sharpen")
    lines += preset_block("cool", "CoolTone", {"brightness": -20, "contrast": 5, "saturation": -30}, "blur")
    lines += [
        "CREATE id=flat name=Flat",
        "APPLY id=warm px=40",
        "APPLY id=cool px=250",
        "FILTER key=brightness min=-30 max=30",
        "RANK n=2",
        "STATS",
        "ROLLBACK steps=1",
        "INSPECT id=flat",
        "QUIT",
    ]
    return lines


def func_param_sweep():
    lines = ["CREATE id=sweep name=Sweep"]
    for value in (-100, -60, -20, 0, 25, 70, 100):
        lines.append("SET id=sweep key=contrast value=%d" % value)
    lines.append("INSPECT id=sweep")
    lines.append("SET id=sweep key=effect value=blur")
    lines.append("INSPECT id=sweep")
    lines.append("SET id=sweep key=effect value=sharpen")
    lines.append("INSPECT id=sweep")
    lines.append("EXIT")
    return lines


def func_pixel_pipeline():
    lines = preset_block("pipe", "Pipeline", {"brightness": 10, "contrast": 30, "saturation": -15}, "sharpen")
    for px in (0, 1, 64, 127, 128, 200, 254, 255):
        lines.append("APPLY id=pipe px=%d" % px)
    lines.append("INSPECT id=pipe")
    lines.append("EXIT")
    return lines


def func_filter_keys():
    lines = []
    for index, ident in enumerate(IDS):
        params = {"brightness": -90 + index * 25, "contrast": index * 10, "saturation": 100 - index * 30}
        lines += preset_block(ident, "N" + str(index), params, EFFECTS[index % 3])
    lines += [
        "FILTER key=brightness min=-90 max=10",
        "FILTER key=contrast min=0 max=100",
        "FILTER key=saturation min=0 max=100",
        "FILTER key=score min=0 max=10000",
        "FILTER key=applies min=0 max=0",
        "FILTER key=brightness min=-100 max=100 effect=blur",
        "FILTER key=score min=7000 max=7000",
        "EXIT",
    ]
    return lines


def func_rank_ties():
    lines = []
    for index, ident in enumerate(IDS):
        lines.append("CREATE id=%s" % ident)
        lines.append("SET id=%s key=contrast value=%d" % (ident, index % 3 * 10))
    lines += ["RANK n=8", "RANK n=3", "RANK n=1", "RANK n=20", "STATS", "EXIT"]
    return lines


def func_stats_even_odd():
    lines = []
    for index, ident in enumerate(IDS[:5]):
        lines.append("CREATE id=%s" % ident)
        lines.append("SET id=%s key=brightness value=%d" % (ident, -40 + index * 20))
    lines += ["STATS", "CREATE id=extra", "SET id=extra key=brightness value=100", "STATS", "EXIT"]
    return lines


def func_remove_and_journal():
    lines = preset_block("keep", "Keep", {"brightness": 5, "contrast": 5, "saturation": 5}, "none")
    lines += preset_block("drop", "Drop", {"brightness": -5, "contrast": -5, "saturation": -5}, "blur")
    lines += [
        "REMOVE id=drop",
        "STATS",
        "REMOVE id=drop",
        "ROLLBACK steps=1",
        "INSPECT id=drop",
        "REMOVE id=drop",
        "RANK n=5",
        "ROLLBACK steps=2",
        "RANK n=5",
        "EXIT",
    ]
    return lines


def func_rollback_chain():
    lines = ["CREATE id=chain name=Chain"]
    for value in range(1, 8):
        lines.append("SET id=chain key=contrast value=%d" % (value * 10))
    lines += [
        "ROLLBACK steps=3",
        "INSPECT id=chain",
        "ROLLBACK steps=2",
        "INSPECT id=chain",
        "ROLLBACK steps=4",
        "INSPECT id=chain",
        "ROLLBACK steps=1",
        "RANK n=2",
        "EXIT",
    ]
    return lines


def func_cross_state():
    lines = preset_block("a1", "A1", {"brightness": 30, "contrast": 20, "saturation": 10}, "sharpen")
    lines += preset_block("b2", "B2", {"brightness": -30, "contrast": -20, "saturation": -10}, "blur")
    lines += ["APPLY id=a1 px=90", "APPLY id=b2 px=90", "APPLY id=a1 px=90"]
    lines += ["FILTER key=applies min=1 max=3", "FILTER key=score min=6000 max=10000", "STATS"]
    lines += ["CREATE id=a1", "SET id=a1 key=effect value=sideways", "INSPECT id=a1", "EXIT"]
    return lines


def func_effect_matrix():
    lines = ["CREATE id=m1 name=M1", "CREATE id=m2 name=M2", "CREATE id=m3 name=M3"]
    for ident in ("m1", "m2", "m3"):
        lines.append("SET id=%s key=brightness value=40" % ident)
        lines.append("SET id=%s key=saturation value=20" % ident)
    lines += [
        "SET id=m1 key=effect value=none",
        "SET id=m2 key=effect value=blur",
        "SET id=m3 key=effect value=sharpen",
        "APPLY id=m1 px=90",
        "APPLY id=m2 px=90",
        "APPLY id=m3 px=90",
        "RANK n=3",
        "FILTER key=score min=0 max=10000 effect=sharpen",
        "INSPECT id=m2",
        "ROLLBACK steps=1",
        "INSPECT id=m2",
        "EXIT",
    ]
    return lines


def edge_empty():
    return ["STATS", "RANK n=3", "FILTER key=score min=0 max=100", "ROLLBACK steps=2", "EXIT"]


def edge_thresholds():
    return [
        "CREATE id=t1",
        "SET id=t1 key=brightness value=-100",
        "SET id=t1 key=contrast value=100",
        "SET id=t1 key=saturation value=100",
        "INSPECT id=t1",
        "SET id=t1 key=brightness value=-101",
        "SET id=t1 key=contrast value=101",
        "APPLY id=t1 px=255",
        "APPLY id=t1 px=256",
        "APPLY id=t1 px=-1",
        "CREATE id=t2",
        "SET id=t2 key=brightness value=100",
        "SET id=t2 key=contrast value=-100",
        "SET id=t2 key=saturation value=-100",
        "APPLY id=t2 px=0",
        "INSPECT id=t2",
        "FILTER key=score min=0 max=10000",
        "EXIT",
    ]


def edge_extremes():
    lines = ["CREATE id=zero", "SET id=zero key=brightness value=0", "SET id=zero key=effect value=none"]
    for px in (0, 255):
        lines.append("APPLY id=zero px=%d" % px)
    lines += [
        "INSPECT id=zero",
        "CREATE id=neg",
        "SET id=neg key=brightness value=-100",
        "SET id=neg key=contrast value=-100",
        "SET id=neg key=saturation value=-100",
        "SET id=neg key=effect value=blur",
        "APPLY id=neg px=128",
        "APPLY id=neg px=129",
        "INSPECT id=neg",
        "STATS",
        "EXIT",
    ]
    return lines


def edge_single_ties():
    lines = ["CREATE id=solo name=Solo", "RANK n=1", "STATS", "RANK n=2"]
    for ident in ("tie1", "tie2", "tie3"):
        lines.append("CREATE id=%s" % ident)
        lines.append("SET id=%s key=saturation value=40" % ident)
    lines += ["RANK n=3", "RANK n=2", "STATS", "EXIT"]
    return lines


def cf_early_exits():
    return [
        "",
        "   ",
        "CREATE id=early",
        "STATS",
        "EXIT trailing=1",
        "INSPECT id=early",
        "QUIT now",
        "INSPECT id=early",
        "EXIT",
        "CREATE id=never",
    ]


def cf_loop_continue_break():
    lines = ["", "  ", "CREATE id=loopy"]
    for value in (-100, -1, 0, 1, 100):
        lines.append("SET id=loopy key=brightness value=%d" % value)
        lines.append("")
    lines += [
        "SET id=loopy key=contrast value=0",
        "INSPECT id=loopy",
        "FILTER key=brightness min=0 max=0",
        "FILTER key=brightness min=1 max=0",
        "RANK n=1",
        "EXIT",
    ]
    return lines


def err_syntax_args():
    return [
        "CREATE",
        "CREATE id=",
        "CREATE id=bad id=dup",
        "CREATE id=ok1",
        "CREATE id=ok1",
        "CREATE id=has space",
        "CREATE id=ok2 name=",
        "SET id=ok1",
        "SET id=ok1 key=brightness",
        "SET id=ok1 key=unknown value=3",
        "SET id=missing key=brightness value=3",
        "APPLY id=ok1",
        "APPLY id=ok1 px=abc",
        "APPLY id=ok1 px=12.5",
        "REMOVE",
        "ROLLBACK",
        "ROLLBACK steps=1.2",
        "RANK n=0",
        "FILTER key=brightness min=0",
        "INSPECT id=nothing",
        "EXIT",
    ]


def err_domain_recovery():
    return [
        "CREATE id=rec",
        "SET id=rec key=brightness value=101",
        "SET id=rec key=contrast value=-101",
        "SET id=rec key=effect value=vintage",
        "SET id=rec key=brightness value=50",
        "APPLY id=rec px=300",
        "APPLY id=rec px=100",
        "INSPECT id=rec",
        "ROLLBACK steps=1",
        "INSPECT id=rec",
        "REMOVE id=rec",
        "RANK n=1",
        "CREATE id=rec",
        "SET id=rec key=saturation value=-50",
        "STATS",
        "FILTER key=score min=9000 max=100",
        "EXIT",
    ]


def err_types_and_unknown():
    return [
        "FROB id=x",
        "STATS extra=1",
        "CREATE id=u1 name=U1",
        "SET id=u1 key=effect value=SHARPEN",
        "SET id=u1 key=effect value=Blur",
        "INSPECT id=u1",
        "SET id=u1 key=effect value=blur extra=1",
        "APPLY id=u1 px=+15",
        "APPLY id=u1 px=-0",
        "APPLY id=u1 px=007",
        "ROLLBACK steps=-3",
        "QUIT",
    ]


def stress_scale(rng):
    lines = []
    for step in range(120):
        ident = "p%03d" % step
        lines.append("CREATE id=%s name=Preset%03d" % (ident, step))
        lines.append("SET id=%s key=brightness value=%d" % (ident, rng.randint(-100, 100)))
        lines.append("SET id=%s key=contrast value=%d" % (ident, rng.randint(-100, 100)))
        lines.append("SET id=%s key=effect value=%s" % (ident, rng.choice(EFFECTS)))
        lines.append("APPLY id=%s px=%d" % (ident, rng.randint(0, 255)))
    for step in range(20):
        ident = "p%03d" % rng.randint(0, 119)
        lines.append("APPLY id=%s px=%d" % (ident, rng.randint(0, 255)))
        lines.append("INSPECT id=%s" % ident)
    lines += ["STATS", "RANK n=10", "FILTER key=score min=5000 max=10000", "EXIT"]
    return lines


def stress_churn(rng):
    lines = ["CREATE id=c0 name=Churn0"]
    live = ["c0"]
    for step in range(1, 101):
        choice = rng.randint(0, 3)
        if choice == 0 or len(live) < 2:
            ident = "c%d" % step
            lines.append("CREATE id=%s name=Churn%d" % (ident, step))
            live.append(ident)
        elif choice == 1:
            ident = rng.choice(live)
            lines.append("SET id=%s key=contrast value=%d" % (ident, rng.randint(-100, 100)))
        elif choice == 2:
            ident = rng.choice(live)
            lines.append("APPLY id=%s px=%d" % (ident, rng.randint(0, 255)))
        else:
            lines.append("ROLLBACK steps=%d" % rng.randint(0, 3))
        if step % 10 == 0:
            lines.append("STATS")
            lines.append("RANK n=3")
        if step % 17 == 0:
            lines.append("REMOVE id=%s" % rng.choice(live))
    lines.append("FILTER key=score min=0 max=10000")
    lines.append("EXIT")
    return lines


def build():
    rng = random.Random(7777)
    entries = [
        ("01_smoke_basic", "smoke", "create, adjust, apply and inspect one preset", smoke_basic()),
        ("02_smoke_workflow", "smoke", "multi-preset create/filter/rank/stats/rollback walkthrough", smoke_workflow()),
        ("03_func_param_sweep", "functional", "SET over the full contrast range and effect transitions", func_param_sweep()),
        ("04_func_pixel_pipeline", "functional", "integer pixel pipeline across channel corners", func_pixel_pipeline()),
        ("05_func_filter_keys", "functional", "FILTER across every filterable key and effect predicate", func_filter_keys()),
        ("06_func_rank_ties", "functional", "RANK top-K with deterministic score/id tie-breaking", func_rank_ties()),
        ("07_func_stats_even_odd", "functional", "STATS rollup for odd then even population", func_stats_even_odd()),
        ("08_func_remove_journal", "functional", "REMOVE plus single and multi-step rollback", func_remove_and_journal()),
        ("09_func_rollback_chain", "functional", "chained rollback replay restoring older snapshots", func_rollback_chain()),
        ("10_func_cross_state", "functional", "cross-command state sharing between presets and counters", func_cross_state()),
        ("11_func_effect_matrix", "functional", "effect matrix over identical parameters", func_effect_matrix()),
        ("12_edge_empty", "boundary", "aggregate commands against an empty registry", edge_empty()),
        ("13_edge_thresholds", "boundary", "exact -100/100 and px 0/255 boundaries with off-by-one probes", edge_thresholds()),
        ("14_edge_zero_neg_extremes", "boundary", "zero and negative extrema through the pixel stages", edge_extremes()),
        ("15_edge_single_and_ties", "boundary", "single preset and perfectly tied scores", edge_single_ties()),
        ("16_cf_early_exits", "control_flow", "blank lines, guarded EXIT with args, QUIT short-circuit", cf_early_exits()),
        ("17_cf_loop_continue_break", "control_flow", "interleaved blank lines, guards and inverted ranges", cf_loop_continue_break()),
        ("18_err_syntax_args", "error_handling", "syntax and argument errors each followed by recovery", err_syntax_args()),
        ("19_err_domain_recovery", "error_handling", "domain range failures followed by valid mutations", err_domain_recovery()),
        ("20_err_types_unknown", "error_handling", "unknown verbs, padded integers and case folding recovery", err_types_and_unknown()),
        ("21_stress_scale", "stress", "600 deterministic create/adjust/apply commands at scale", stress_scale(rng)),
        ("22_stress_adversarial_churn", "stress", "interleaved create/update/apply/rollback/remove churn cycles", stress_churn(rng)),
    ]
    manifest = {
        "schema_version": "2.0",
        "task_id": "p359_custom_filter_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    os.makedirs(CASES, exist_ok=True)
    for case_id, tag, description, lines in entries:
        in_name = case_id + ".in"
        path = os.path.join(CASES, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + case_id + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


if __name__ == "__main__":
    count = build()
    print("generated %d cases" % count)
