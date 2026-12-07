"""Deterministic case generator: 20 cases across six required tags."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
MANIFEST = []

def add(case_id, tag, lines, description):
    text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })

add("01_smoke_basic", "smoke", [
    "REGISTER alpha a b c", "REGISTER beta b c d",
    "COMPARE alpha beta jaccard", "INSPECT alpha", "EXIT",
], "Register two sets and inspect one similarity score.")

add("02_smoke_workflow", "smoke", [
    "REGISTER red x y", "REGISTER blue y z", "REGISTER green x z",
    "LEADERBOARD red cosine 2", "FILTER red jaccard 3000 10000",
    "MATRIX cosine", "ROLLBACK 1", "MATRIX cosine", "EXIT",
], "Multi-command workflow with ranking, filtering, matrix, and undo.")

add("03_func_register_inspect", "functional", [
    "register d1 z a m a", "REGISTER d2 b", "INSPECT d1",
    "INSPECT d1", "INSPECT d2", "EXIT",
], "Case-insensitive registration, duplicate collapse, and inspection.")

add("04_func_update_remove", "functional", [
    "REGISTER a x y", "UPDATE a y z w", "INSPECT a",
    "REMOVE a", "REMOVE a", "INSPECT a", "EXIT",
], "Replacement update, removal, and missing-entity diagnostics.")

add("05_func_compare_metrics", "functional", [
    "REGISTER p a b c d", "REGISTER q b c d e", "REGISTER r a b",
    "COMPARE p q jaccard", "COMPARE p q cosine",
    "COMPARE p p cosine", "COMPARE q r jaccard", "EXIT",
], "Both metrics including self-comparison and asymmetric set sizes.")

add("06_func_matrix", "functional", [
    "REGISTER m1 a b c", "REGISTER m2 b c d", "REGISTER m3 a d",
    "MATRIX jaccard", "MATRIX cosine", "EXIT",
], "Aligned pairwise matrix rows under both metrics.")

add("07_func_leaderboard_ties", "functional", [
    "REGISTER t x", "REGISTER a x y", "REGISTER b x z",
    "REGISTER c y z", "REGISTER d x y z",
    "LEADERBOARD t jaccard 2", "LEADERBOARD t jaccard 4", "EXIT",
], "Top-K ordering with deterministic score then id tie breaks.")

add("08_func_filter_ranges", "functional", [
    "REGISTER target a b", "REGISTER e1 a b c", "REGISTER e2 a c",
    "REGISTER e3 b c d", "REGISTER e4 c d e",
    "FILTER target jaccard 0 10000", "FILTER target jaccard 3000 6000",
    "FILTER target jaccard 6000 10000", "FILTER target cosine 0 5000", "EXIT",
], "Inclusive score bands and summary statistics over filtered rows.")

add("09_func_rollback_chain", "functional", [
    "REGISTER a x", "REGISTER b y", "UPDATE b y z",
    "REMOVE a", "INSPECT b", "ROLLBACK 1", "INSPECT a",
    "ROLLBACK 2", "INSPECT b", "ROLLBACK 0", "EXIT",
], "Chained snapshots, truncation on undo, and history version output.")

add("10_func_cross_state", "functional", [
    "REGISTER one a b", "REGISTER two b c", "REGISTER three c d",
    "UPDATE two a c", "COMPARE one two cosine",
    "ROLLBACK 1", "COMPARE one two cosine",
    "MATRIX jaccard", "LEADERBOARD three jaccard 3", "EXIT",
], "Queries observe mutations and rollback restores prior scores.")

add("11_edge_empty", "boundary", [
    "MATRIX jaccard", "MATRIX cosine",
    "LEADERBOARD ghost jaccard 2", "FILTER ghost cosine 0 10000",
    "REGISTER solo a", "LEADERBOARD solo jaccard 2",
    "FILTER solo jaccard 0 10000", "MATRIX cosine", "EXIT",
], "Empty repository, singleton repository, and empty result sets.")

add("12_edge_thresholds", "boundary", [
    "REGISTER target a b c", "REGISTER t0 a b c", "REGISTER t1 a b",
    "REGISTER t2 a b d", "REGISTER t3 a d e", "REGISTER t4 d e f",
    "FILTER target jaccard 5000 5000", "FILTER target jaccard 6666 6666",
    "FILTER target jaccard 6667 10000", "FILTER target jaccard 0 1999",
    "FILTER target jaccard 2000 2000", "EXIT",
], "Exact equality versus strict band boundaries.")

add("13_edge_zero_neg_extremes", "boundary", [
    "ROLLBACK 0", "ROLLBACK -1", "ROLLBACK 999999999999999999999",
    "REGISTER zeros z z z", "REGISTER ones a b c d e",
    "COMPARE zeros ones jaccard", "COMPARE zeros ones cosine",
    "FILTER zeros jaccard 0 0", "ROLLBACK 1", "INSPECT zeros",
    "EXIT",
], "Zero scores, invalid signed/huge integers, and rollback extremes.")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER only a", "REGISTER tie1 a b", "REGISTER tie2 a c",
    "LEADERBOARD only jaccard 1", "MATRIX jaccard",
    "COMPARE only only jaccard", "COMPARE tie1 tie2 cosine",
    "ROLLBACK 0", "EXIT",
], "Singleton ranking and equal-score tie ordering.")

add("15_cf_early_exits", "control_flow", [
    "EXIT now", "REGISTER early a", "INSPECT early", "QUIT",
    "REGISTER ignored b", "EXIT",
], "Guard on EXIT arity and stop before trailing input.")

add("16_cf_loop_continue_break", "control_flow", [
    "   ", "REGISTER a x y", "", "COMPARE a missing jaccard",
    "COMPARE missing a cosine", "UPDATE a z", "INSPECT a",
    "FILTER a jaccard 0 9999", "LEADERBOARD a cosine 9",
    "ROLLBACK 1", "REMOVE a", "REGISTER a q", "QUIT now", "EXIT",
], "Blank lines, repeated guards, alternating branches, and stop control.")

add("17_err_syntax_args", "error_handling", [
    "REGISTER", "REGISTER bad! a", "REGISTER too many",
    "UPDATE", "REMOVE", "COMPARE a", "MATRIX",
    "LEADERBOARD a jaccard zero", "FILTER a jaccard 9000 1000",
    "ROLLBACK x", "ROLLBACK 1 2", "NOTACOMMAND", "EXIT",
], "Syntax, arity, numeric, metric, and unknown-command errors.")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER a", "REGISTER a x", "REGISTER a y", "UPDATE ghost q",
    "REMOVE ghost", "COMPARE a ghost jaccard", "ROLLBACK 5",
    "REGISTER b x y", "UPDATE a q", "COMPARE a b cosine",
    "REMOVE b", "INSPECT a", "ROLLBACK 2", "INSPECT a", "EXIT",
], "Domain errors followed by valid recovery and rollback.")

stress = [
    "REGISTER seed00 " + " ".join("t%02d" % k for k in range(12)),
    "REGISTER seed01 " + " ".join("t%02d" % k for k in range(2, 16)),
]
words = ["w%02d" % k for k in range(40)]
for index in range(16):
    chosen = words[(index * 3) % 32:(index * 3) % 32 + (5 + index % 7)]
    if len(chosen) < 2:
        chosen = words[-3:]
    stress.append("REGISTER ds%02d " % index + " ".join(chosen))
ids = ["seed00", "seed01"] + ["ds%02d" % i for i in range(16)]
for step in range(520):
    pick = RNG.randrange(100)
    target = ids[RNG.randrange(len(ids))]
    other = ids[RNG.randrange(len(ids))]
    if pick < 34:
        token_count = RNG.randrange(3, 13)
        tokens = [words[RNG.randrange(len(words))] for _ in range(token_count)]
        stress.append("UPDATE %s %s" % (target, " ".join(tokens)))
    elif pick < 58:
        stress.append("COMPARE %s %s %s" % (target, other, RNG.choice(["jaccard", "cosine"])))
    elif pick < 76:
        low = RNG.choice([0, 2000, 4000, 5000, 7000])
        high = RNG.choice([low, 10000, 8000])
        stress.append("FILTER %s jaccard %d %d" % (target, low, high))
    elif pick < 92:
        stress.append("LEADERBOARD %s cosine %d" % (target, RNG.randrange(1, 10)))
    elif pick < 97:
        stress.append("INSPECT %s" % target)
    else:
        stress.append("MATRIX %s" % RNG.choice(["jaccard", "cosine"]))
    if step % 55 == 0:
        stress.append("ROLLBACK %d" % RNG.randrange(0, 4))
stress.append("EXIT")
add("19_stress_scale", "stress", stress, "520 mixed operations over 18 datasets.")

churn = ["REGISTER c%02d " % i + " ".join(words[i * 2:i * 2 + 5]) for i in range(11)]
pool = ["c%02d" % i for i in range(11)]
for step in range(430):
    pick = RNG.randrange(100)
    name = pool[RNG.randrange(len(pool))]
    if pick < 24:
        churn.append("UPDATE %s %s" % (name, " ".join(
            [words[RNG.randrange(40)] for _ in range(RNG.randrange(2, 9))])))
    elif pick < 42:
        churn.append("REMOVE %s" % name)
    elif pick < 62:
        churn.append("REGISTER %s %s" % (name, " ".join(
            [words[RNG.randrange(40)] for _ in range(RNG.randrange(2, 9))])))
    elif pick < 78:
        churn.append("ROLLBACK %d" % RNG.randrange(0, 5))
    elif pick < 90:
        churn.append("LEADERBOARD %s jaccard 3" % name)
    else:
        churn.append("FILTER %s cosine 0 10000" % name)
churn.append("MATRIX cosine")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn, "430 interleaved create/update/remove/undo cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p345_data_similarity_analyzer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
