import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
SEED = 2026


def assemble(parts):
    body = "\n".join(parts)
    if not body.endswith("\n"):
        body += "\n"
    return body


def basic_case():
    return assemble([
        "NEW portrait 8 8 paper",
        "SUBJECT portrait 2 2 4 4",
        "SHOW portrait",
        "APPLY portrait mint",
        "SHOW portrait",
    ])


def workflow_case():
    return assemble([
        "NEW hero 10 6 white",
        "SUBJECT hero 1 1 3 3",
        "SUBJECT hero 6 2 2 2",
        "REFINE hero grow 1",
        "SHOW hero",
        "APPLY hero cobalt",
        "STATS",
        "RANK 3",
    ])


def create_show_case():
    lines = ["NEW a 4 3 ivory", "NEW bb 6 2 slate", "NEW c_01 1 1 ink",
             "NEW c_01 3 3 ink", "SHOW a", "SHOW bb", "SHOW c_01", "SHOW zz",
             "RANK 9", "STATS"]
    return assemble(lines)


def subject_union_case():
    lines = ["NEW u 5 5 snow", "SUBJECT u 0 0 2 2", "SHOW u",
             "SUBJECT u 1 1 2 2", "SHOW u", "SUBJECT u 3 3 2 2",
             "SUBJECT u 0 0 1 1", "SUBJECT u 5 5 1 1", "SHOW u", "STATS"]
    return assemble(lines)


def refine_case():
    lines = ["NEW r 7 7 cream", "SUBJECT r 3 3 1 1", "SHOW r",
             "REFINE r grow 2", "SHOW r", "REFINE r grow 16", "SHOW r",
             "REFINE r shrink 1", "SHOW r", "REFINE r shrink 16", "SHOW r",
             "RANK 2", "STATS"]
    return assemble(lines)


def apply_gate_case():
    lines = ["NEW p 4 4 sky", "APPLY p teal", "SHOW p",
             "SUBJECT p 1 1 1 1", "APPLY p teal", "APPLY p teal",
             "SHOW p", "NEW q 2 2 sky", "REFINE q grow 1", "STATS",
             "UNDO", "SHOW p", "UNDO", "SHOW p"]
    return assemble(lines)


def rank_tie_case():
    lines = ["NEW zeta 10 10 ash", "NEW alpha 10 10 ash",
             "NEW mid 20 20 ash"]
    for cid in ("zeta", "alpha"):
        lines.append("SUBJECT " + cid + " 0 0 5 5")
    lines += ["SUBJECT mid 0 0 10 10", "SHOW zeta", "SHOW alpha",
              "SHOW mid", "RANK 3", "RANK 2", "STATS"]
    return assemble(lines)


def rank_filter_case():
    lines = ["NEW s1 8 8 linen", "SUBJECT s1 0 0 2 2",
             "NEW s2 4 4 linen", "SUBJECT s2 1 1 2 2",
             "NEW s3 6 6 linen", "SUBJECT s3 2 2 2 2",
             "RANK 5 0", "RANK 5 1000", "RANK 5 2500", "RANK 5 9999",
             "RANK 5 10000", "STATS"]
    return assemble(lines)


def undo_replay_case():
    lines = ["NEW m 6 6 bone", "SUBJECT m 1 1 2 2", "SHOW m",
             "REFINE m grow 1", "SHOW m", "APPLY m olive", "SHOW m",
             "UNDO", "SHOW m", "UNDO", "SHOW m", "SUBJECT m 0 0 3 3",
             "REFINE m shrink 2", "SHOW m", "UNDO", "UNDO", "SHOW m",
             "UNDO", "UNDO", "UNDO", "SHOW m", "UNDO", "STATS"]
    return assemble(lines)


def drop_restore_case():
    lines = ["NEW d1 3 3 coal", "SUBJECT d1 0 0 3 3", "APPLY d1 rust",
             "NEW d2 2 2 coal", "SUBJECT d2 0 0 1 1", "SHOW d1",
             "DROP d1", "SHOW d1", "RANK 4", "STATS", "UNDO", "SHOW d1",
             "RANK 4", "DROP d2", "UNDO", "SHOW d2", "STATS"]
    return assemble(lines)


def edge_empty_case():
    return assemble(["", "   ", "\t", "", "# not a command", "show",
                     "   \t   ", "\n", "STATS", ""])


def edge_threshold_case():
    lines = ["NEW one 1 1 seed", "SUBJECT one 0 0 1 1", "SHOW one",
             "NEW big 64 64 seed", "SUBJECT big 0 0 1 1", "SHOW big",
             "SUBJECT big 0 0 64 64", "SHOW big", "REFINE big shrink 3",
             "SHOW big", "RANK 4 10000", "RANK 4 19", "RANK 4 20",
             "NEW bad 65 1 seed", "NEW bad2 1 0 seed", "NEW huge 64 64 seed",
             "SUBJECT huge 0 0 1 1", "SHOW huge", "STATS"]
    return assemble(lines)


def edge_extremes_case():
    lines = ["NEW a 1 1 x", "SUBJECT a +0 0 1 1", "SHOW a",
             "SUBJECT a -1 0 1 1", "SUBJECT a 0 0 0 1",
             "SUBJECT a 0 0 2 0", "NEW b 0004 4 x", "SUBJECT b 0 0 4 4",
             "SHOW b", "REFINE b grow 0", "REFINE b shrink -1",
             "REFINE b rotate 1", "RANK 1000", "RANK 0", "RANK 1 20000",
             "RANK 1 -5", "STATS", "UNDO", "STATS"]
    return assemble(lines)


def edge_single_ties_case():
    lines = ["NEW solo 5 5 wash", "SUBJECT solo 0 0 1 1",
             "NEW solo2 5 5 wash", "SUBJECT solo2 0 0 1 1",
             "SUBJECT solo2 1 0 1 1", "SUBJECT solo2 2 0 1 1",
             "SUBJECT solo2 3 0 1 1", "SUBJECT solo2 4 0 1 1",
             "NEW solo3 5 5 wash", "SUBJECT solo3 0 0 5 1",
             "RANK 1", "RANK 2", "RANK 3", "SHOW solo2", "STATS"]
    return assemble(lines)


def control_early_case():
    lines = ["NEW e1 4 4 sand", "SUBJECT e1 1 1 1 1",
             "APPLY e1 fern", "REFINE e1 grow 1", "SHOW e1",
             "DROP e1", "QUIT", "NEW e2 3 3 sand", "SHOW e2", "STATS"]
    return assemble(lines)


def control_loop_case():
    lines = ["NEW l1 8 8 pulse", "SUBJECT l1 3 3 2 2"]
    for step in range(1, 9):
        lines.append("REFINE l1 grow " + str(step))
        lines.append("SHOW l1")
    for step in range(1, 13):
        lines.append("REFINE l1 shrink " + str(step))
    lines += ["SHOW l1", "REFINE l1 grow 16", "SHOW l1",
              "SUBJECT l1 0 0 8 8", "SHOW l1", "RANK 2", "STATS"]
    return assemble(lines)


def err_syntax_case():
    lines = ["NEW", "NEW a 4", "NEW a four 4 ink", "NEW a 4 4 in k",
             "NEW a 4 4 ink extra", "SUBJECT", "SUBJECT a 1 1",
             "SUBJECT a one 1 1 1", "SUBJECT a 0 0 0 1",
             "APPLY", "APPLY a", "APPLY a c o", "SHOW", "SHOW a b",
             "RANK", "RANK 1 2 3", "RANK x", "DROP", "UNDO 1",
             "STATS 1", "FROB a", "new a 4 4 ink", "SHOW a"]
    return assemble(lines)


def err_domain_case():
    lines = ["SHOW ghost", "APPLY ghost red", "REFINE ghost grow 1",
             "DROP ghost", "SUBJECT ghost 0 0 1 1",
             "NEW t 6 6 no", "SUBJECT t 5 5 2 2", "SUBJECT t 6 0 1 1",
             "REFINE t shrink 4", "APPLY t red", "SHOW t",
             "UNDO", "SHOW t", "UNDO", "SHOW t", "APPLY t aqua",
             "NEW t 2 2 no", "SHOW t", "RANK 3", "STATS"]
    return assemble(lines)


def stress_scale():
    rng = random.Random(SEED)
    ids = ["c%d" % i for i in range(14)]
    dims = {}
    lines = []
    for step in range(600):
        cid = ids[rng.randrange(len(ids))]
        roll = rng.randrange(100)
        if roll < 22 or cid not in dims:
            w = rng.choice([1, 2, 3, 4, 6, 8, 12, 16])
            h = rng.choice([1, 2, 3, 4, 6, 8])
            dims[cid] = (w, h)
            lines.append("NEW " + cid + " " + str(w) + " " + str(h) +
                         " " + rng.choice(["sky", "ash", "sand", "mint"]))
        elif roll < 55:
            w, h = dims[cid]
            x = rng.randrange(w + 1)
            y = rng.randrange(h + 1)
            rw = rng.randrange(1, w + 1)
            rh = rng.randrange(1, h + 1)
            lines.append("SUBJECT %s %d %d %d %d" % (cid, x, y, rw, rh))
        elif roll < 70:
            lines.append("REFINE %s %s %d" % (cid, rng.choice(["grow", "shrink"]),
                                              rng.randrange(0, 4)))
        elif roll < 80:
            lines.append("APPLY %s %s" % (cid, rng.choice(["teal", "plum", "oak"])))
        elif roll < 88:
            lines.append("SHOW " + cid)
        elif roll < 93:
            lines.append("RANK %d %d" % (rng.randrange(1, 6), rng.randrange(0, 10001)))
        elif roll < 97:
            lines.append("DROP " + cid)
        else:
            lines.append("UNDO")
    lines += ["STATS", "RANK 5", "STATS"]
    return assemble(lines)


def stress_churn():
    rng = random.Random(SEED + 7)
    ids = ["k%d" % i for i in range(6)]
    lines = []
    for step in range(260):
        cid = ids[step % len(ids)]
        mode = rng.randrange(6)
        if mode == 0:
            lines.append("NEW " + cid + " 5 5 wash")
            lines.append("SUBJECT " + cid + " 1 1 2 2")
        elif mode == 1:
            lines.append("SUBJECT %s %d %d 2 2" % (cid, rng.randrange(4),
                                                   rng.randrange(4)))
        elif mode == 2:
            lines.append("REFINE %s grow %d" % (cid, rng.randrange(0, 3)))
        elif mode == 3:
            lines.append("APPLY %s %s" % (cid, rng.choice(["jade", "rose"])))
        elif mode == 4:
            lines.append("SHOW " + cid)
        else:
            lines.append("UNDO")
            lines.append("RANK 3 %d" % rng.randrange(0, 6000))
    lines += ["STATS", "RANK 6", "DROP k0", "UNDO", "STATS"]
    return assemble(lines)


def rank_after_churn():
    lines = ["NEW r1 4 4 egg", "SUBJECT r1 0 0 1 1",
             "NEW r2 4 4 egg", "SUBJECT r2 0 0 2 2",
             "NEW r3 4 4 egg", "SUBJECT r3 0 0 3 3",
             "REFINE r1 grow 1", "REFINE r3 shrink 1",
             "APPLY r2 lime", "RANK 3", "UNDO", "RANK 3",
             "SUBJECT r2 0 0 4 4", "RANK 3", "STATS"]
    return assemble(lines)


def capacity_case():
    lines = []
    for i in range(34):
        lines.append("NEW cap%02d 2 2 ink" % i)
    lines += ["SHOW cap32", "STATS", "DROP cap00", "NEW cap32 3 3 ink",
              "SUBJECT cap32 0 0 3 3", "SHOW cap32", "RANK 4", "STATS"]
    return assemble(lines)


CASES = [
    ("01_smoke_basic", "smoke", "create, paint, show", basic_case()),
    ("02_smoke_workflow", "smoke", "full edit workflow", workflow_case()),
    ("03_func_create_show", "functional", "create/duplicate/query", create_show_case()),
    ("04_func_subject_union", "functional", "overlapping subject rectangles", subject_union_case()),
    ("05_func_refine_morph", "functional", "grow and shrink selection", refine_case()),
    ("06_func_apply_gate", "functional", "apply gated on non-empty mask", apply_gate_case()),
    ("07_func_rank_tiebreak", "functional", "multi-key ranking ties", rank_tie_case()),
    ("08_func_rank_filter", "functional", "coverage floor filtering", rank_filter_case()),
    ("09_func_undo_replay", "functional", "undo chain replay", undo_replay_case()),
    ("10_func_drop_restore", "functional", "drop then undo restore", drop_restore_case()),
    ("11_edge_empty", "boundary", "empty and whitespace input", edge_empty_case()),
    ("12_edge_thresholds", "boundary", "dimension and coverage thresholds", edge_threshold_case()),
    ("13_edge_zero_neg_extremes", "boundary", "zero, negative and extreme args", edge_extremes_case()),
    ("14_edge_single_ties", "boundary", "single canvas and rank ties", edge_single_ties_case()),
    ("15_cf_early_exits", "control_flow", "QUIT early exit and guards", control_early_case()),
    ("16_cf_loop_morph", "control_flow", "repeated morph convergence", control_loop_case()),
    ("17_err_syntax_args", "error_handling", "malformed commands then recovery", err_syntax_case()),
    ("18_err_domain_recovery", "error_handling", "domain errors then recovery", err_domain_case()),
    ("19_stress_scale", "stress", "600 deterministic operations", stress_scale()),
    ("20_stress_adversarial_churn", "stress", "interleaved churn with undo", stress_churn()),
    ("21_func_rank_after_undo", "functional", "rank shifts after undo", rank_after_churn()),
    ("22_edge_capacity_limit", "boundary", "canvas capacity limit", capacity_case()),
]


def main():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p385_photo_background_changer",
        "default_timeout_ms": 4000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, body in CASES:
        name = cid + ".in"
        with open(os.path.join(CASE_DIR, name), "w") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 4000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(CASES)


if __name__ == "__main__":
    print("cases:", main())
