"""Deterministic case generator for the verb conjugator (21 cases, all tags)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")

LANGS = ["es", "fr", "it", "pt"]
GROUPS = ["ar", "er", "ir", "irr"]
TENSES = ["pres", "pret", "fut", "impf", "subj"]
PERSONS = ["1s", "2s", "3s", "1p", "2p", "3p"]


def case(cid, tag, desc, lines):
    return {"id": cid, "tag": tag, "desc": desc, "lines": lines}


def functional_cases():
    out = []
    out.append(case("03_func_crud_lifecycle", "functional",
                    "Add, update every field, delete and re-add a paradigm.", [
        "ADD v01 es hablar ar habl",
        "ADD v02 it credere er cred",
        "ADD v03 pt partir ir part",
        "SET v01 stem habl",
        "CONJ v01 pres 2p",
        "SET v01 inf hablarx",
        "LIST es ar",
        "SET v02 group irr",
        "CONJ v02 pret 3p",
        "SET v03 stem partir",
        "CONJ v03 subj 1s",
        "DEL v02",
        "LIST * *",
        "ADD v02 fr finir irr fin",
        "CONJ v02 impf 1p",
        "STATS",
    ]))
    rows = []
    for t in TENSES:
        for p in PERSONS:
            rows.append("CONJ v01 %s %s" % (t, p))
    out.append(case("04_func_conj_tenses", "functional",
                    "Full tense/person grid of one -ar verb.", [
        "ADD v01 es cantar ar cant",
    ] + rows + [
        "OVR v01 fut 3s cantara",
        "CONJ v01 fut 3s",
        "STATS",
    ]))
    body = ["ADD e01 es beber er beb", "ADD i01 es vivir ir viv",
            "ADD x01 es tener irr ten", "CONJ e01 pret 3s", "CONJ i01 pret 3s",
            "CONJ x01 pret 3s", "CONJ e01 impf 2s", "CONJ i01 impf 2s",
            "CONJ x01 impf 2s", "CONJ e01 pres 1p", "CONJ i01 pres 1p",
            "CONJ x01 pres 1p", "CONJ e01 subj 3p", "CONJ i01 subj 3p",
            "CONJ x01 subj 3p", "CONJ e01 fut 1s", "CONJ i01 fut 1s",
            "CONJ x01 fut 1s"]
    out.append(case("05_func_conj_groups", "functional",
                    "Group-specific endings across er/ir/irr.", body))
    out.append(case("06_func_override_precedence", "functional",
                    "Explicit overrides shadow derived forms per slot.", [
        "ADD v01 es ir irr va",
        "CONJ v01 pres 1s",
        "OVR v01 pres 1s voy",
        "OVR v01 pres 2s vas",
        "OVR v01 fut 3p iran",
        "CONJ v01 pres 1s",
        "CONJ v01 pres 2s",
        "CONJ v01 pres 3s",
        "CONJ v01 fut 3p",
        "RANK pres 1s 5",
        "OVR v01 pres 1s vamos",
        "CONJ v01 pres 1s",
        "STATS",
        "UNDO",
        "CONJ v01 pres 1s",
    ]))
    out.append(case("07_func_list_filters", "functional",
                    "Language, group and prefix filters composed.", [
        "ADD a1 es amar ar am",
        "ADD a2 es andar ar and",
        "ADD a3 es cantar ar cant",
        "ADD b1 fr parler ar parl",
        "ADD b2 fr finir irr fin",
        "ADD c1 it amare ar am",
        "ADD c2 it credere er cred",
        "LIST es *",
        "LIST * ar",
        "LIST es ar a",
        "LIST * * am",
        "LIST fr * f",
        "LIST * irr",
        "LIST pt *",
    ]))
    out.append(case("08_func_rank_ties", "functional",
                    "Score ordering with explicit form and id tie-breaks.", [
        "ADD t1 es amar ar am",
        "ADD t2 es amar ar am",
        "ADD t3 es amar ar am",
        "ADD t4 es amar ar ama",
        "ADD t5 it amar ar am",
        "RANK pres 1s 10",
        "RANK pret 2s 2",
        "RANK subj 3p 1",
        "OVR t1 pres 1s amo",
        "RANK pres 1s 3",
        "RANK pres 1s 100",
    ]))
    out.append(case("09_func_undo_chain", "functional",
                    "LIFO rollback over add/set/override/delete frames.", [
        "ADD u1 es hablar ar habl",
        "ADD u2 es comer er com",
        "SET u1 stem habl",
        "OVR u1 pret 1s hable",
        "DEL u2",
        "LIST * *",
        "UNDO",
        "LIST * *",
        "UNDO",
        "CONJ u1 pret 1s",
        "UNDO",
        "CONJ u1 pret 1s",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ]))
    out.append(case("10_func_cross_state", "functional",
                    "Interleaved mutations keep derived views consistent.", [
        "ADD c1 es nadar ar nad",
        "ADD c2 es coser er cos",
        "ADD c3 es subir ir sub",
        "OVR c2 pret 1s cosi",
        "CONJ c2 pret 1s",
        "CONJ c2 pret 3s",
        "SET c1 group irr",
        "RANK pret 1s 3",
        "DEL c3",
        "RANK pret 1s 3",
        "SET c2 lang es",
        "STATS",
    ]))
    return out


def boundary_cases():
    out = []
    out.append(case("11_edge_empty", "boundary",
                    "Blank and whitespace-only input yields no output.", [
        "",
        "   ",
        "\t",
        "",
    ]))
    long_id = "abcdefghijklmnop"
    long_word = "abcdefghijklmnopqrstuvwx"
    out.append(case("12_edge_thresholds", "boundary",
                    "Exact length and range thresholds for ids, words, k.", [
        "ADD %s es aa ar a" % long_id,
        "ADD %s es %s ar %s" % ("z9", long_word, long_word),
        "ADD abcdefghijklmnopq es amar ar am",
        "CONJ %s fut 3p" % long_id,
        "LIST * * a",
        "RANK pres 1s 1",
        "RANK pres 1s 100",
        "STATS",
        "SET %s stem %s" % (long_id, long_word),
        "CONJ %s subj 2s" % long_id,
        "OVR %s pret 3p %s" % (long_id, long_word),
        "CONJ %s pret 3p" % long_id,
        "LIST * * abcdefghijklmnopqrstuvwxy",
    ]))
    out.append(case("13_edge_zero_neg_extremes", "boundary",
                    "Zero, negative and oversized numeric arguments.", [
        "ADD n1 es amar ar am",
        "RANK pres 1s 0",
        "RANK pres 1s -1",
        "RANK pres 1s 101",
        "RANK pres 1s 9999999999999",
        "RANK pres 1s +1",
        "RANK pres 1s 1.5",
        "DEL -1",
        "CONJ -1 pres 1s",
        "STATS zz",
        "LIST zz *",
        "RANK pres 1s 1",
        "STATS",
    ]))
    out.append(case("14_edge_single_and_ties", "boundary",
                    "Single-element store, tie clusters and empty ranges.", [
        "ADD only es amar ar am",
        "LIST * *",
        "RANK pres 1s 5",
        "STATS",
        "DEL only",
        "LIST * *",
        "RANK pres 1s 5",
        "STATS",
        "ADD p1 es amar ar am",
        "ADD p2 es amar ar am",
        "RANK fut 2p 2",
        "UNDO",
        "RANK fut 2p 2",
        "STATS es",
    ]))
    return out


def control_flow_cases():
    out = []
    out.append(case("15_cf_early_exits", "control_flow",
                    "Guard clauses reject early; QUIT stops the stream.", [
        "ADD x1 es amar ar am",
        "ADD x1 es amar ar am",
        "CONJ x1 pres",
        "OVR x1 mmm 1s hable",
        "SET x1 bogus xx",
        "DEL x2",
        "LIST * * *",
        "ADD x2 fr finir irr fin",
        "CONJ x2 pres 1s",
        "QUIT",
        "ADD x3 es cantar ar cant",
        "LIST * *",
    ]))
    out.append(case("16_cf_loop_continue_break", "control_flow",
                    "Filter loops skip rows, ranking trims and prefix misses.", [
        "ADD k1 es amar ar am",
        "ADD k2 es andar ar and",
        "ADD k3 es cantar ar cant",
        "ADD k4 fr parler ar parl",
        "ADD k5 it amare ar am",
        "ADD k6 pt amar ar am",
        "LIST * * a",
        "LIST * ar a",
        "LIST * * az",
        "LIST * * amarr",
        "RANK subj 3p 2",
        "RANK subj 3p 4",
        "LIST es ar an",
        "STATS it",
        "UNDO",
        "STATS",
    ]))
    return out


def error_cases():
    out = []
    out.append(case("17_err_syntax_args", "error_handling",
                    "Malformed arity, unknown verbs and lowercase commands.", [
        "add v1 es amar ar am",
        "ADD v1 es amar ar",
        "ADD v1 es amar ar am extra",
        "CONJ v1 pres",
        "OVR v1 pres 1s",
        "SET v1 stem",
        "DEL",
        "UNDO extra",
        "STATS es fr",
        "LIST es",
        "RANK pres 1s",
        "",
        "ADD v1 es amar ar am",
        "CONJ v1 pres 1s",
    ]))
    out.append(case("18_err_domain_recovery", "error_handling",
                    "Domain rejections each followed by a valid recovery.", [
        "ADD i1 ES amar ar am",
        "ADD i1 es amar xx am",
        "ADD i1 es a ar am",
        "ADD i1 es amar ar 1am",
        "ADD i1 es amar ar am",
        "ADD i1 es amar ar am",
        "CONJ i1 pres 1x",
        "CONJ i1 pres 1s",
        "SET i1 inf z",
        "SET i1 group zz",
        "SET i1 stem AM",
        "SET i1 stem am",
        "OVR i1 pres 1s AB",
        "OVR i1 pres 1s ama",
        "CONJ i1 pres 1s",
        "DEL i1",
        "DEL i1",
        "CONJ i1 pres 1s",
        "UNDO",
        "CONJ i1 pres 1s",
        "STATS",
    ]))
    return out


def stress_cases():
    rng = random.Random(2026)
    letters = "abcdefghijklmnopqrstuvwxyz"
    lines = []
    live = []
    for i in range(150):
        vid = "s%03d" % i
        n = rng.randint(3, 12)
        inf = "".join(rng.choice(letters) for _ in range(n))
        stem = inf[:rng.randint(2, n)]
        lines.append("ADD %s %s %s %s %s" % (vid, rng.choice(LANGS), inf,
                                             rng.choice(GROUPS), stem))
        live.append((vid, inf))
    for step in range(450):
        vid, inf = live[rng.randrange(len(live))]
        pick = rng.randint(0, 6)
        tense = rng.choice(TENSES)
        person = rng.choice(PERSONS)
        if pick == 0:
            lines.append("CONJ %s %s %s" % (vid, tense, person))
        elif pick == 1:
            lines.append("SET %s stem %s" % (vid, inf[:rng.randint(2, len(inf))]))
        elif pick == 2:
            lines.append("OVR %s %s %s %s" % (vid, tense, person, inf))
        elif pick == 3:
            lines.append("RANK %s %s %d" % (tense, person, rng.randint(1, 20)))
        elif pick == 4:
            lines.append("LIST %s %s %s" % (rng.choice(LANGS), "*",
                                            inf[:rng.randint(1, 2)]))
        elif pick == 5:
            lines.append("UNDO")
        else:
            lines.append("STATS %s" % rng.choice(LANGS))
    out = [case("19_stress_scale", "stress",
                "Six hundred deterministic add/compute/report commands.", lines)]

    rng2 = random.Random(2026)
    churn = ["ADD w00 es amar ar am", "ADD w01 es beber er beb",
             "ADD w02 fr finir irr fin", "RANK pres 1s 3"]
    for step in range(70):
        vid = "w%02d" % rng2.randint(0, 9)
        op = rng2.randint(0, 6)
        if op == 0:
            churn.append("ADD %s %s %s %s %s" % (vid, rng2.choice(LANGS),
                         "".join(rng2.choice(letters) for _ in range(4)),
                         rng2.choice(GROUPS), "am"))
        elif op == 1:
            churn.append("OVR %s pret 1s %s" % (vid, "x" * rng2.randint(1, 6)))
        elif op == 2:
            churn.append("DEL %s" % vid)
        elif op == 3:
            churn.append("UNDO")
        elif op == 4:
            churn.append("CONJ %s %s %s" % (vid, rng2.choice(TENSES), rng2.choice(PERSONS)))
        elif op == 5:
            churn.append("LIST * * %s" % rng2.choice(["a", "w", "am"]))
        else:
            churn.append("STATS")
    out.append(case("20_stress_adversarial_churn", "stress",
                    "Add/override/delete/undo churn with dense lookups.", churn))
    return out


def paradigm_case():
    body = []
    stems = {"ar": ("amar", "am"), "er": ("beber", "beb"),
             "ir": ("vivir", "viv"), "irr": ("tener", "ten")}
    for g in GROUPS:
        body.append("ADD p_%s es %s %s %s" % (g, stems[g][0], g, stems[g][1]))
    for g in GROUPS:
        for t in TENSES:
            for p in PERSONS:
                body.append("CONJ p_%s %s %s" % (g, t, p))
    body.append("STATS")
    body.append("SET p_irr stem ten")
    body.append("LIST * irr")
    return case("21_func_paradigm_parity", "functional",
                "Every group x tense x person cell of the engine.", body)


def smoke_cases():
    return [
        case("01_smoke_basic", "smoke", "Minimal add/conjugate/list report.", [
            "ADD v01 es amar ar am",
            "ADD v02 es temer er tem",
            "CONJ v01 pres 1s",
            "CONJ v02 fut 2p",
            "LIST es *",
            "STATS",
            "QUIT",
        ]),
        case("02_smoke_workflow", "smoke", "Short workflow with override and undo.", [
            "ADD v01 fr parler ar parl",
            "CONJ v01 pres 2s",
            "OVR v01 pres 1s parle",
            "CONJ v01 pres 1s",
            "DEL v02",
            "UNDO",
            "STATS fr",
            "QUIT",
        ]),
    ]


def build_all():
    cases = smoke_cases()
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_flow_cases())
    cases.extend(error_cases())
    cases.extend(stress_cases())
    cases.append(paradigm_case())
    return cases


def main():
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    cases = build_all()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p337_language_verb_conjugator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in cases:
        in_name = item["id"] + ".in"
        in_path = os.path.join(CASES_DIR, in_name)
        body = "\n".join(item["lines"])
        if body:
            body = body + "\n"
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["desc"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
