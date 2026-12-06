"""Deterministic case generator for p125_office_file_converter.

Every input is written to tests/cases/*.in with a matching manifest entry.
Expected outputs are produced later by `smoke_runner.py --record-oracle`.
"""

import json
import os
import random

PAIRS = [
    ("DOCX", "PDF"), ("DOCX", "TXT"), ("DOCX", "PNG"),
    ("XLSX", "CSV"), ("XLSX", "PDF"),
    ("CSV", "XLSX"), ("CSV", "PDF"),
    ("PPTX", "PDF"), ("PPTX", "PNG"),
    ("PNG", "JPG"), ("PNG", "PDF"),
    ("JPG", "PNG"), ("JPG", "PDF"),
    ("PDF", "DOCX"), ("PDF", "TXT"), ("PDF", "PNG"), ("PDF", "JPG"),
]

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")


def smoke_basic():
    return "\n".join([
        "ADD doc1 DOCX PDF 8192 5",
        "LIST ALL",
        "STATS",
        "QUIT",
    ])


def smoke_workflow():
    return "\n".join([
        "ADD a DOCX PDF 1024 2",
        "ADD b PPTX PDF 4096 8",
        "SET a 70",
        "RUN b",
        "LIST ALL",
        "RANK 3",
        "STATS",
        "QUIT",
    ])


def func_add_list():
    return "\n".join([
        "ADD j1 DOCX PDF 100 1",
        "ADD j2 XLSX CSV 200 2",
        "ADD j3 CSV PDF 300 3",
        "ADD j4 PDF TXT 400 4",
        "ADD j5 PNG JPG 500 5",
        "LIST PDF",
        "LIST CSV",
        "LIST txt",
        "LIST ALL",
        "STATS",
        "QUIT",
    ])


def func_matrix():
    lines = []
    for index, pair in enumerate(PAIRS):
        lines.append("ADD m%02d %s %s %d %d" % (index + 1, pair[0], pair[1], 1000 + index, index + 1))
    lines.append("LIST ALL")
    lines.append("RANK 20")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def func_cost_quality():
    return "\n".join([
        "ADD c1 DOCX PDF 4095 1",
        "ADD c2 DOCX TXT 4096 2",
        "ADD c3 XLSX CSV 5000000 3",
        "ADD c4 PPTX PNG 5000001 4",
        "ADD c5 PDF DOCX 100000 10",
        "ADD c6 JPG PDF 1 10000",
        "RUN c1",
        "RUN c2",
        "RUN c3",
        "RUN c4",
        "RUN c5",
        "RUN c6",
        "STATS",
        "QUIT",
    ])


def func_ranking_ties():
    return "\n".join([
        "ADD r1 CSV PDF 1000 2",
        "ADD r2 CSV PDF 1000 2",
        "ADD r3 CSV PDF 1000 2",
        "ADD r4 CSV PDF 500 2",
        "ADD r5 CSV PDF 500 2",
        "SET r3 90",
        "SET r5 90",
        "SET r2 10",
        "RANK 3",
        "RANK 50",
        "STATS",
        "QUIT",
    ])


def func_set_priority():
    return "\n".join([
        "ADD s1 DOCX PDF 10 1",
        "ADD s2 DOCX TXT 20 2",
        "ADD s3 PDF PNG 30 3",
        "SET s1 0",
        "SET s2 100",
        "SET s3 55",
        "SET missing 20",
        "RANK 3",
        "LIST ALL",
        "SET s1 100",
        "RANK 3",
        "QUIT",
    ])


def func_undo_chain():
    return "\n".join([
        "ADD u1 DOCX PDF 2048 4",
        "SET u1 88",
        "RUN u1",
        "LIST PDF",
        "UNDO",
        "LIST PDF",
        "UNDO",
        "ADD u2 PNG PDF 64 1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ])


def func_stats_median():
    return "\n".join([
        "ADD q1 DOCX PDF 100 1",
        "ADD q2 DOCX TXT 100 1",
        "ADD q3 XLSX CSV 100 1",
        "ADD q4 PNG JPG 100 1",
        "RUN q1",
        "RUN q2",
        "RUN q3",
        "RUN q4",
        "STATS",
        "ADD q5 PDF TXT 6000000 1",
        "RUN q5",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ])


def func_cross_state():
    return "\n".join([
        "ADD x1 DOCX PDF 300 3",
        "SET x1 77",
        "RUN x1",
        "DEL x1",
        "LIST ALL",
        "STATS",
        "RANK 2",
        "UNDO",
        "LIST ALL",
        "UNDO",
        "LIST ALL",
        "RUN x1",
        "ADD x1 PDF DOCX 300 3",
        "STATS",
        "QUIT",
    ])


def func_del_readd():
    return "\n".join([
        "ADD d1 XLSX PDF 1024 2",
        "SET d1 65",
        "DEL d1",
        "ADD d1 PDF DOCX 2048 4",
        "LIST ALL",
        "RUN d1",
        "UNDO",
        "UNDO",
        "UNDO",
        "LIST ALL",
        "UNDO",
        "STATS",
        "QUIT",
    ])


def edge_empty():
    return "\n   \n\t\n\n"


def edge_thresholds():
    return "\n".join([
        "ADD t1 DOCX PDF 1 1",
        "ADD t2 DOCX TXT 1000000000 10000",
        "SET t1 0",
        "SET t2 100",
        "RANK 1",
        "RANK 50",
        "ADD t3 DOCX PDF 0 1",
        "ADD t4 DOCX PDF 1 0",
        "ADD t5 DOCX PDF 1000000001 1",
        "ADD t6 DOCX PDF 1 10001",
        "SET t1 101",
        "SET t1 -1",
        "RANK 0",
        "RANK 51",
        "STATS",
        "QUIT",
    ])


def edge_zero_neg_extremes():
    return "\n".join([
        "ADD z1 DOCX PDF 0 0",
        "ADD z2 DOCX PDF -1 -1",
        "ADD z3 DOCX PDF 1 -5",
        "ADD z4 DOCX PDF 5 1",
        "SET z4 -1",
        "SET z4 +100",
        "RANK -1",
        "ADD z5 DOCX PDF 1.5 2",
        "ADD z6 DOCX PDF 12x 2",
        "LIST ALL",
        "STATS",
        "QUIT",
    ])


def edge_single_and_ties():
    return "\n".join([
        "ADD only DOCX PDF 1000 1",
        "LIST ALL",
        "RANK 5",
        "STATS",
        "ADD k1 CSV PDF 2000 2",
        "ADD k2 XLSX PDF 2000 2",
        "ADD k3 PDF PDF 2000 2",
        "ADD k4 PPTX PDF 2000 2",
        "RANK 10",
        "QUIT",
    ])


def cf_early_exits():
    return "\n".join([
        "ADD e1 DOCX PDF 100 1",
        "RUN e1",
        "QUIT",
        "ADD e2 DOCX PDF 100 1",
        "BOGUS COMMAND",
        "LIST ALL",
        "",
    ])


def cf_guard_recovery():
    lines = []
    for index in range(1, 13):
        if index % 3 == 0:
            lines.append("ADD g%02d DOCX PDF %d %d" % (index, 1000 + index, index))
        elif index % 3 == 1:
            lines.append("SET g%02d %d" % (index, 10 * index))
        else:
            lines.append("RUN g%02d" % index)
        lines.append("LIST %s" % ("ALL" if index % 2 == 0 else "pdf"))
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def err_syntax_args():
    return "\n".join([
        "ADD",
        "ADD onlyone",
        "ADD short DOCX PDF 100",
        "ADD long DOCX PDF 100 2 extra",
        "ADD bad!id DOCX PDF 100 2",
        "ADD UPPER DOCX PDF 100 2",
        "ADD thisidentifieriswaytoolongfortheprotocol DOCX PDF 1 1",
        "ADD f1 DOCX DOC 100 2",
        "ADD f2 DOCX PDF 1.5 2",
        "ADD f3 DOCX PDF 12x 2",
        "ADD f4 DOCX PDF ++3 2",
        "ADD f5 DOCX PDF - 2",
        "SET",
        "SET a 10 extra",
        "RUN",
        "RUN a b",
        "LIST",
        "LIST PDF CSV",
        "RANK",
        "RANK 2 3",
        "STATS extra",
        "UNDO extra",
        "FLY a b",
        "QUIT",
    ])


def err_domain_recovery():
    return "\n".join([
        "ADD e1 DOCX PDF 100 1",
        "ADD e1 DOCX PDF 100 1",
        "ADD e2 DOCX DOCX 100 1",
        "ADD e3 DOCX XLSX 100 1",
        "RUN ghost",
        "SET ghost 10",
        "DEL ghost",
        "UNDO",
        "RUN e1",
        "RUN e1",
        "UNDO",
        "ADD ok PDF Txt 100 1",
        "RUN ok",
        "DEL ok",
        "LIST ALL",
        "STATS",
        "QUIT",
    ])


def err_undo_empty_recovery():
    return "\n".join([
        "UNDO",
        "UNDO",
        "LIST ALL",
        "ADD w1 DOCX TXT 512 2",
        "UNDO",
        "UNDO",
        "ADD w2 CSV XLSX 700 7",
        "RUN w2",
        "UNDO",
        "RUN w2",
        "STATS",
        "QUIT",
    ])


def stress_scale():
    rng = random.Random(2026)
    ids = ["j%02d" % index for index in range(1, 41)]
    lines = []
    for step in range(600):
        roll = rng.randrange(100)
        jid = rng.choice(ids)
        if roll < 38:
            pair = rng.choice(PAIRS)
            nbytes = rng.randrange(1, 9000000)
            pages = rng.randrange(1, 400)
            lines.append("ADD %s %s %s %d %d" % (jid, pair[0], pair[1], nbytes, pages))
        elif roll < 52:
            lines.append("SET %s %d" % (jid, rng.randrange(0, 101)))
        elif roll < 72:
            lines.append("RUN %s" % jid)
        elif roll < 80:
            lines.append("DEL %s" % jid)
        elif roll < 88:
            lines.append("RANK %d" % rng.randrange(1, 13))
        elif roll < 96:
            lines.append("LIST %s" % rng.choice(["ALL", "PDF", "CSV", "TXT", "PNG"]))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines)


def stress_adversarial_churn():
    rng = random.Random(2026)
    ids = ["c%03d" % index for index in range(1, 31)]
    lines = []
    for step in range(420):
        roll = rng.randrange(100)
        jid = rng.choice(ids)
        if roll < 34:
            pair = rng.choice(PAIRS)
            lines.append("ADD %s %s %s %d %d" % (jid, pair[0], pair[1], rng.randrange(1, 4000000), rng.randrange(1, 90)))
        elif roll < 52:
            lines.append("DEL %s" % jid)
        elif roll < 74:
            lines.append("UNDO")
        elif roll < 84:
            lines.append("SET %s %d" % (jid, rng.choice([0, 25, 40, 60, 100])))
        elif roll < 92:
            lines.append("RUN %s" % jid)
        elif roll < 97:
            lines.append("RANK %d" % rng.choice([1, 3, 8, 20]))
        else:
            lines.append("LIST %s" % rng.choice(["ALL", "PDF", "JPG", "XLSX"]))
    lines.append("STATS")
    lines.append("LIST ALL")
    lines.append("QUIT")
    return "\n".join(lines)


CASES = [
    ("01_smoke_basic", "smoke", smoke_basic, "Register one job, list it, aggregate stats."),
    ("02_smoke_workflow", "smoke", smoke_workflow, "Add two jobs, prioritise, convert, rank."),
    ("03_func_add_list", "functional", func_add_list, "Filtered listings across four target formats."),
    ("04_func_matrix", "functional", func_matrix, "All seventeen supported conversion pairs."),
    ("05_func_cost_quality", "functional", func_cost_quality, "Integer cost and quality model at size thresholds."),
    ("06_func_ranking_ties", "functional", func_ranking_ties, "Priority ties broken by bytes then id."),
    ("07_func_set_priority", "functional", func_set_priority, "Priority update reorders ranking."),
    ("08_func_undo_chain", "functional", func_undo_chain, "Undo replays add, set, run and delete snapshots."),
    ("09_func_stats_median", "functional", func_stats_median, "Median parity for even and odd done counts."),
    ("10_func_cross_state", "functional", func_cross_state, "Delete, restore and re-register the same id."),
    ("11_edge_empty", "boundary", edge_empty, "Blank and whitespace-only lines produce no output."),
    ("12_edge_thresholds", "boundary", edge_thresholds, "Exact inclusive bounds and one-past-bound rejections."),
    ("13_edge_zero_neg_extremes", "boundary", edge_zero_neg_extremes, "Zero, negative and malformed numeric extremes."),
    ("14_edge_single_and_ties", "boundary", edge_single_and_ties, "Single job plus a four-way tie with same id length."),
    ("15_cf_early_exits", "control_flow", cf_early_exits, "QUIT short-circuits the remaining input."),
    ("16_cf_guard_recovery", "control_flow", cf_guard_recovery, "Interleaved guards and listings keep the loop alive."),
    ("17_err_syntax_args", "error_handling", err_syntax_args, "Wrong arities, malformed tokens and unknown commands."),
    ("18_err_domain_recovery", "error_handling", err_domain_recovery, "Domain errors followed by valid recovery commands."),
    ("21_func_del_readd", "functional", func_del_readd, "Re-add after delete with full undo unwind."),
    ("22_err_undo_empty_recovery", "error_handling", err_undo_empty_recovery, "Repeated domain errors and undo-empty recovery."),
    ("19_stress_scale", "stress", stress_scale, "600 deterministic mixed operations over 40 ids."),
    ("20_stress_adversarial_churn", "stress", stress_adversarial_churn, "420 churn operations with heavy undo pressure."),
]

TAG_ORDER = ["smoke", "functional", "boundary", "control_flow", "error_handling", "stress"]
MANIFEST_ORDER = [
    "01_smoke_basic", "02_smoke_workflow", "03_func_add_list", "04_func_matrix",
    "05_func_cost_quality", "06_func_ranking_ties", "07_func_set_priority",
    "08_func_undo_chain", "09_func_stats_median", "10_func_cross_state",
    "11_edge_empty", "12_edge_thresholds", "13_edge_zero_neg_extremes",
    "14_edge_single_and_ties", "15_cf_early_exits", "16_cf_guard_recovery",
    "17_err_syntax_args", "18_err_domain_recovery", "21_func_del_readd",
    "22_err_undo_empty_recovery", "19_stress_scale", "20_stress_adversarial_churn",
]


def build():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    lookup = {}
    for name, tag, builder, description in CASES:
        body = builder()
        if not body.endswith("\n"):
            body += "\n"
        path = os.path.join(CASE_DIR, name + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        lookup[name] = (tag, description)
    entries = []
    for name in MANIFEST_ORDER:
        tag, description = lookup[name]
        entries.append({
            "id": name,
            "tag": tag,
            "in_file": "cases/%s.in" % name,
            "out_file": "cases/%s.out" % name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p125_office_file_converter",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


if __name__ == "__main__":
    total = build()
    print("generated %d cases" % total)
