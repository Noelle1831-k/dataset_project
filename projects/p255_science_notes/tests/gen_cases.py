import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = [
    ("01_smoke_basic", "smoke", "new book, add note, stats\nNEW bio biology\nADD n1 bio cells 70 cell theory\nSTATS\n"),
    ("02_smoke_workflow", "smoke", "add, mark, find, top\nNEW bio biology\nADD n1 bio dna 90 double helix\nADD n2 bio cells 70 membrane\nMARK n1\nFIND dna\nTOP 2\nSTATS\n"),
    ("03_func_new_books", "functional", "book lifecycle\nNEW bio biology\nNEW chem chemistry\nNEW bio duplicate\nNEW q1 quantum\nSTATS\n"),
    ("04_func_add_notes", "functional", "note validation\nNEW bio biology\nADD n1 bio cells 70 cell structure\nADD n2 bio dna 90 double helix\nADD n1 bio dup 50 repeat\nADD n3 ghost atoms 50 no book\nSTATS\n"),
    ("05_func_update_delete", "functional", "update and delete\nNEW bio biology\nADD n1 bio cells 70 old text\nADD n2 bio dna 80 helix\nUPD n1 85 genetics revised text\nUPD n9 40 none\nDEL n2\nDEL n2\nSTATS\n"),
    ("06_func_mark", "functional", "bookmark toggles\nNEW bio biology\nADD n1 bio cells 70 membrane\nADD n2 bio dna 90 helix\nMARK n1\nMARK n1\nMARK n2\nMARK n9\nSTATS\n"),
    ("07_func_find", "functional", "tag filtering\nNEW bio biology\nNEW phys physics\nADD n1 bio cells 60 membrane\nADD n2 bio dna 90 helix\nADD n3 phys motion 77 force\nADD n4 phys dna 40 compare\nFIND dna\nFIND cells\nFIND none\n"),
    ("08_func_top_ranking", "functional", "ranking and ties\nNEW bio biology\nADD n1 bio cells 90 alpha\nADD n2 bio dna 70 beta\nADD n3 bio cells 90 gamma\nADD n4 bio cells 90 delta\nADD n5 bio dna 50 epsilon\nTOP 3\nTOP 10\nTOP 1\n"),
    ("09_func_stats", "functional", "aggregate statistics\nNEW a biology\nNEW b physics\nADD n1 a cells 10 x\nADD n2 a dna 20 y\nADD n3 b force 40 z\nMARK n1\nSTATS\n"),
    ("10_func_undo", "functional", "undo stack\nNEW bio biology\nADD n1 bio cells 70 membrane\nUPD n1 90 genetics\nMARK n1\nUNDO\nUNDO\nUNDO\nUNDO\nUNDO\nSTATS\n"),
    ("11_edge_empty", "boundary", "blank and quit input\n\n   \n\t\nQUIT\nNEW bio biology\n"),
    ("12_edge_thresholds", "boundary", "score thresholds\nNEW bio biology\nADD a bio x 0 low\nADD b bio x 1000 high\nADD c bio x 1001 over\nADD d bio x -1 under\nADD e bio x 999 almost\nSTATS\n"),
    ("13_edge_zero_neg_extremes", "boundary", "zero values and invalid keys\nNEW b bio\nADD z b z 0 empty-ish\nUPD z 0 z zero\nFIND z\nTOP 2\nSTATS\nUNDO\nUNDO\n"),
    ("14_edge_single_and_ties", "boundary", "single item and lexical ties\nNEW s science\nADD z s t 50 zed\nADD a s t 50 aye\nADD m s t 50 em\nTOP 3\nFIND t\nSTATS\n"),
    ("15_cf_early_exits", "control_flow", "guard clauses and unknown commands\nBOGUS x\nADD n1 ghost t 9 x\nNEW b bio\nUPD n1 9 t x\nDEL n1\nFIND t\nSTATS\nQUIT\n"),
    ("16_cf_loop_continue_break", "control_flow", "empty scans and early breaks\nNEW b bio\nFIND absent\nTOP 1\nNEW c chemistry\nADD n1 b t 80 one\nADD n2 c t 20 two\nADD n3 b u 60 three\nFIND t\nTOP 2\nDEL n2\nSTATS\n"),
    ("17_err_syntax_args", "error_handling", "syntax and argument errors\nNEW\nNEW a b c\nADD\nADD n1 b t x text\nADD n1 b t 5\nUPD\nUPD n1 bad t text\nMARK\nMARK a b\nFIND\nTOP\nTOP x\nTOP 0\nSTATS extra\n"),
    ("18_err_domain_recovery", "error_handling", "domain errors then recovery\nADD n0 no t 5 x\nNEW b biology\nADD n1 b t 5 first\nADD n1 b t 6 dup\nUPD n1 1001 t bad\nUPD n1 60 t fixed\nDEL n1\nUNDO\nSTATS\nUNDO\nSTATS\n"),
    ("19_stress_scale", "stress", "large deterministic workload\n"),
    ("20_stress_adversarial_churn", "stress", "interleaved churn and undo\n"),
]


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for b in range(8):
        lines.append("NEW book{0} subject{0}".format(b))
    for i in range(120):
        b = i % 8
        tag = ["cells", "dna", "force", "atoms"][i % 4]
        lines.append("ADD n{0} book{1} {2} {3} note number {0}".format(i, b, tag, rng.randrange(0, 1001)))
    for i in range(80):
        note = rng.randrange(0, 120)
        lines.append("UPD n{0} {1} {2} revised {0}".format(note, rng.randrange(0, 1001), ["cells", "dna"][i % 2]))
    for i in range(40):
        note = rng.randrange(0, 120)
        lines.append("MARK n{0}".format(note))
    for i in range(30):
        lines.append("FIND {0}".format(["cells", "dna", "force"][i % 3]))
    for i in range(20):
        lines.append("TOP {0}".format((i % 15) + 1))
    for i in range(10):
        lines.append("UNDO")
    for i in range(10):
        lines.append("DEL n{0}".format(i * 11))
    lines.append("STATS")
    return "\n".join(lines) + "\n"


def stress_churn():
    rng = random.Random(2026)
    lines = ["NEW core science", "NEW lab methods"]
    for i in range(180):
        choice = rng.randrange(0, 8)
        note = "n{0}".format(rng.randrange(0, 60))
        if choice == 0:
            lines.append("ADD z{0} {1} tag{2} {3} text {0}".format(i, ["core", "lab"][i % 2], i % 5, rng.randrange(0, 101)))
        elif choice == 1:
            lines.append("UPD {0} {1} tag{2} changed".format(note, rng.randrange(0, 101), i % 5))
        elif choice == 2:
            lines.append("MARK {0}".format(note))
        elif choice == 3:
            lines.append("DEL {0}".format(note))
        elif choice == 4:
            lines.append("UNDO")
        elif choice == 5:
            lines.append("FIND tag{0}".format(i % 5))
        elif choice == 6:
            lines.append("TOP {0}".format((i % 10) + 1))
        else:
            lines.append("STATS")
    lines.append("STATS")
    return "\n".join(lines) + "\n"


def main():
    CASES[18] = (CASES[18][0], CASES[18][1], CASES[18][2] + "\n" + stress_scale())
    CASES[19] = (CASES[19][0], CASES[19][1], CASES[19][2] + "\n" + stress_churn())
    manifest = {"schema_version": "2.0", "task_id": "p255_science_notes",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for index, (case_id, tag, payload) in enumerate(CASES):
        desc, _, text = payload.partition("\n")
        in_name = "cases/{0}.in".format(case_id)
        (ROOT / in_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": case_id, "tag": tag, "in_file": in_name,
            "out_file": "cases/{0}.out".format(case_id),
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": desc})
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
