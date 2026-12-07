"""Generate 20 deterministic protocol cases and their manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
MANIFEST = []
CASES.mkdir(parents=True, exist_ok=True)


def add(case_id, tag, text, description):
    """Write one input file and register it in the manifest."""
    data = text if text.endswith("\n") else text + "\n"
    (CASES / (case_id + ".in")).write_text(data, encoding="utf-8")
    MANIFEST.append({
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def reg(ident, lemma, lang, group, stem, irregular=0):
    return "REGISTER id={} verb={} lang={} group={} stem={} irregular={}".format(
        ident, lemma, lang, group, stem, int(irregular))


add("01_smoke_basic", "smoke", "\n".join([
    reg("V1", "hablar", "es", "ar", "habl"),
    "CONJUGATE id=V1 tense=PRESENT person=2",
    "SEARCH mode=view id=V1",
    "REPORT", "", "EXIT",
]), "Register, drill, inspect and report")

add("02_smoke_workflow", "smoke", "\n".join([
    reg("A1", "cantar", "es", "ar", "cant"),
    reg("B2", "comer", "es", "er", "com"),
    reg("C3", "vivre", "fr", "re", "viv"),
    "CONJUGATE id=A1 tense=PAST person=1",
    "UPDATE id=B2 field=stem value=com",
    "SEARCH mode=rank k=3",
    "SEARCH mode=filter lang=es",
    "ROLLBACK", "REMOVE id=C3", "REPORT", "EXIT",
]), "Multi-command sampled workflow")

add("03_func_registry_crud", "functional", "\n".join([
    reg("V1", "hablar", "es", "ar", "habl"),
    reg("V2", "beber", "es", "er", "beb", 1),
    reg("V3", "ouvrir", "fr", "ir", "ouvr"),
    "CONJUGATE id=V1 tense=PRESENT person=3",
    "UPDATE id=V1 field=stem value=habl",
    "UPDATE id=V2 field=verb value=beber",
    "REMOVE id=V3",
    reg("V1", "hablar", "es", "ar", "habl"),
    "CONJUGATE id=V3 tense=PAST person=1",
    "SEARCH mode=filter lang=es",
    "REPORT", "EXIT",
]), "Create, update, duplicate, remove and lookup")

add("04_func_conjugation_tenses", "functional", "\n".join([
    reg("E1", "hablar", "es", "ar", "habl"),
    reg("E2", "comer", "es", "er", "com"),
    reg("E3", "vivir", "es", "ir", "viv"),
    reg("F1", "parler", "fr", "er", "parl"),
    "CONJUGATE id=E1 tense=PRESENT person=1",
    "CONJUGATE id=E1 tense=PRESENT person=6",
    "CONJUGATE id=E1 tense=PAST person=2",
    "CONJUGATE id=E2 tense=PRESENT person=4",
    "CONJUGATE id=E3 tense=PAST person=5",
    "CONJUGATE id=F1 tense=PAST person=3",
    "CONJUGATE id=F1 tense=PAST person=6",
    "SEARCH mode=view id=E1 tense=PAST",
    "EXIT",
]), "Every tense, group and selected persons")

add("05_func_update_invariants", "functional", "\n".join([
    reg("U1", "hablar", "es", "ar", "habl"),
    reg("U2", "dormir", "es", "ir", "dorm", 1),
    "UPDATE id=U1 field=lang value=fr",
    "UPDATE id=U1 field=group value=er",
    "CONJUGATE id=U1 tense=PRESENT person=2",
    "UPDATE id=U2 field=irregular value=0",
    "UPDATE id=U2 field=field value=stem",
    "UPDATE id=U2 field=stem value=dorm",
    "CONJUGATE id=U2 tense=PRESENT person=3",
    "SEARCH mode=view id=U2",
    "EXIT",
]), "Field changes preserve language/group invariants")

add("06_func_remove_lookup", "functional", "\n".join([
    reg("R1", "saltar", "es", "ar", "salt"),
    reg("R2", "vendre", "fr", "re", "vend"),
    "CONJUGATE id=R2 tense=PRESENT person=1",
    "REMOVE id=R1",
    "CONJUGATE id=R1 tense=PRESENT person=1",
    "SEARCH mode=view id=R1",
    "UPDATE id=R1 field=stem value=salt",
    "SEARCH mode=filter",
    "ROLLBACK",
    "SEARCH mode=filter",
    "REPORT", "EXIT",
]), "Removal, stale lookup and rollback resurrection")

add("07_func_filter_predicates", "functional", "\n".join([
    reg("P1", "hablar", "es", "ar", "habl"),
    reg("P2", "beber", "es", "er", "beb", 1),
    reg("P3", "parler", "fr", "er", "parl"),
    reg("P4", "finir", "fr", "ir", "fin"),
    "CONJUGATE id=P1 tense=PRESENT person=3",
    "CONJUGATE id=P2 tense=PRESENT person=6",
    "CONJUGATE id=P3 tense=PRESENT person=1",
    "SEARCH mode=filter lang=es",
    "SEARCH mode=filter group=er",
    "SEARCH mode=filter irregular=1",
    "SEARCH mode=filter min_score=90",
    "SEARCH mode=filter lang=fr min_score=95",
    "SEARCH mode=filter lang=fr group=ir irregular=0",
    "EXIT",
]), "Conjunctive predicate filtering")

add("08_func_rank_ties", "functional", "\n".join([
    reg("K3", "hablar", "es", "ar", "habl"),
    reg("K1", "comer", "es", "er", "com"),
    reg("K2", "partir", "es", "ir", "part"),
    "CONJUGATE id=K3 tense=PRESENT person=3",
    "CONJUGATE id=K1 tense=PRESENT person=3",
    "CONJUGATE id=K2 tense=PRESENT person=3",
    "SEARCH mode=rank k=3",
    "CONJUGATE id=K3 tense=PAST person=3",
    "SEARCH mode=rank k=2",
    "SEARCH mode=rank k=50 lang=es",
    "EXIT",
]), "Score ordering with deterministic ID tie-breaks")

add("09_func_rollback_chain", "functional", "\n".join([
    reg("H1", "hablar", "es", "ar", "habl"),
    "CONJUGATE id=H1 tense=PRESENT person=1",
    "UPDATE id=H1 field=irregular value=1",
    "REMOVE id=H1",
    reg("H2", "parler", "fr", "er", "parl"),
    "ROLLBACK", "ROLLBACK", "ROLLBACK",
    "SEARCH mode=view id=H1",
    "SEARCH mode=filter",
    "ROLLBACK", "ROLLBACK", "REPORT", "EXIT",
]), "Layered snapshots restore exact earlier states")

add("10_func_view_format", "functional", "\n".join([
    reg("W1", "vivre", "fr", "re", "viv"),
    reg("W2", "finir", "fr", "ir", "fin", 1),
    "CONJUGATE id=W1 tense=PRESENT person=3",
    "CONJUGATE id=W2 tense=PAST person=6",
    "SEARCH mode=view id=W1 tense=PRESENT",
    "SEARCH mode=view id=W2 tense=PAST",
    "SEARCH mode=view id=W2 tense=FUTURE",
    "EXIT",
]), "Six-line view rendering and tense validation")

add("11_edge_empty", "boundary",
    "\n\nREPORT\nROLLBACK\n\nSEARCH mode=filter\nSEARCH mode=rank k=1\nEXIT\n",
    "Blank lines, empty registry, empty journal and empty filters")

threshold = [reg("T1", "hablar", "es", "ar", "habl"),
             "CONJUGATE id=T1 tense=PRESENT person=3",
             "CONJUGATE id=T1 tense=PRESENT person=6",
             "SEARCH mode=view id=T1",
             reg("T2", "beber", "es", "er", "beb"),
             "CONJUGATE id=T2 tense=PRESENT person=4",
             "UPDATE id=T2 field=irregular value=1",
             "CONJUGATE id=T2 tense=PRESENT person=1",
             "SEARCH mode=view id=T2",
             reg("T3", "partir", "es", "ir", "part"),
             "CONJUGATE id=T3 tense=PRESENT person=6",
             "CONJUGATE id=T3 tense=PRESENT person=6",
             "CONJUGATE id=T3 tense=PRESENT person=6",
             "CONJUGATE id=T3 tense=PRESENT person=6",
             "UPDATE id=T3 field=irregular value=1",
             "CONJUGATE id=T3 tense=PRESENT person=6",
             "SEARCH mode=view id=T3",
             reg("T4", "parler", "fr", "er", "parl", 1),
             "CONJUGATE id=T4 tense=PRESENT person=3",
             "CONJUGATE id=T4 tense=PRESENT person=3",
             "UPDATE id=T4 field=irregular value=0",
             "CONJUGATE id=T4 tense=PRESENT person=3",
             "SEARCH mode=view id=T4",
             "SEARCH mode=filter min_score=400",
             "SEARCH mode=filter min_score=395",
             "SEARCH mode=rank k=4",
             "REPORT", "EXIT"]
add("12_edge_thresholds", "boundary", "\n".join(threshold),
    "Exact 195/200/395/400 mastery boundary sweep")

add("13_edge_zero_neg_extremes", "boundary", "\n".join([
    reg("X1", "hablar", "es", "ar", "habl", -1),
    "CONJUGATE id=X1 tense=PRESENT person=0",
    "CONJUGATE id=X1 tense=PRESENT person=7",
    "SEARCH mode=rank k=0",
    "SEARCH mode=rank k=51",
    "SEARCH mode=filter min_score=-1",
    "REGISTER id=X1 verb=hablar lang=fr group=ar stem=habl irregular=0",
    reg("X1", "hablar", "es", "ar", "habl"),
    "CONJUGATE id=X1 tense=PRESENT person=1",
    "CONJUGATE id=X1 tense=PRESENT person=6",
    "SEARCH mode=rank k=1",
    "EXIT",
]), "Zero, negative, overflow-range and invalid-pair boundaries")

add("14_edge_single_and_ties", "boundary", "\n".join([
    reg("S1", "hablar", "es", "ar", "habl"),
    "CONJUGATE id=S1 tense=PRESENT person=3",
    "SEARCH mode=rank k=50",
    "SEARCH mode=filter min_score=120",
    reg("S2", "beber", "es", "er", "beb"),
    reg("S0", "partir", "es", "ir", "part"),
    "CONJUGATE id=S0 tense=PRESENT person=3",
    "CONJUGATE id=S2 tense=PRESENT person=3",
    "SEARCH mode=rank k=2",
    "SEARCH mode=filter min_score=120",
    "SEARCH mode=view id=S1",
    "EXIT",
]), "Single record, k saturation and three-way score tie")

add("15_cf_early_exits", "control_flow", "\n".join([
    "EXIT bad=1",
    "REPORT extra=1",
    "ROLLBACK x=1",
    reg("C1", "hablar", "es", "ar", "habl"),
    "CONJUGATE id=C1 tense=PRESENT person=3",
    "QUIT bad=1",
    "SEARCH mode=filter lang=es",
    "EXIT",
    "CONJUGATE id=C1 tense=PRESENT person=3",
]), "Guard clauses, arg rejection and terminated tail")

add("16_cf_loop_continue_break", "control_flow", "\n".join([
    reg("L1", "hablar", "es", "ar", "habl"),
    reg("L2", "beber", "es", "er", "beb", 1),
    reg("L3", "partir", "es", "ir", "part"),
    reg("L4", "parler", "fr", "er", "parl"),
    "CONJUGATE id=L1 tense=PRESENT person=3",
    "CONJUGATE id=L2 tense=PRESENT person=6",
    "CONJUGATE id=L3 tense=PAST person=1",
    "CONJUGATE id=L4 tense=PRESENT person=2",
    "SEARCH mode=filter lang=es min_score=75",
    "SEARCH mode=filter group=ar",
    "SEARCH mode=filter lang=fr irregular=0",
    "SEARCH mode=rank k=1 group=er",
    "REPORT", "ROLLBACK", "REPORT", "EXIT",
]), "Continue/break paths in scans, filters and rank limits")

add("17_err_syntax_args", "error_handling", "\n".join([
    "",
    "BOGUS x=1",
    "REGISTER id=V1 verb=hablar lang=es group=ar stem=habl",
    "REGISTER id=V1 verb=hablar lang=es group=ar stem=habl irregular=0 extra=1",
    "REGISTER id=V1 verb=Hablar lang=fr group=ar stem=habl irregular=0",
    "REGISTER id=V1 verb=hablar lang=es group=ar stem=habl irregular=2",
    "CONJUGATE id=V1 tense=PRESENT person=two",
    "UPDATE id=V1 field=nope value=x",
    "SEARCH mode=rank k=0",
    "ROLLBACK extra=1",
    "REPORT x=1",
    reg("V1", "hablar", "es", "ar", "habl"),
    "CONJUGATE id=V1 tense=PRESENT person=2",
    "EXIT",
]), "Malformed syntax/arity/types followed by recovery")

add("18_err_domain_recovery", "error_handling", "\n".join([
    reg("D1", "hablar", "fr", "ar", "habl"),
    "UPDATE id=D9 field=stem value=x",
    "REMOVE id=D1",
    "REMOVE id=D1",
    "REGISTER id=D1 verb=aller lang=fr group=er stem=all irregular=1",
    "CONJUGATE id=D1 tense=PAST person=4",
    "UPDATE id=D1 field=group value=ir",
    "UPDATE id=D1 field=group value=re",
    "SEARCH mode=view id=D1 tense=PAST",
    "ROLLBACK", "ROLLBACK",
    "SEARCH mode=view id=D1",
    "REPORT", "EXIT",
]), "Domain-invalid requests recover without corrupting state")

scale = []
for number in range(1, 41):
    ident = "Z{:03d}".format(number)
    lang = "es" if number % 3 else "fr"
    group = ["ar", "er", "ir"][number % 3] if lang == "es" else ["er", "ir", "re"][number % 3]
    stem = "rad" + "abcdefghijklmnopqrstuvwxyz"[number % 26] + "abcdefghijklmnopqrstuvwxyz"[number // 26]
    scale.append(reg(ident, stem + "ar", lang, group, stem, number % 4 == 0))
    for turn in range(12):
        tense = "PAST" if (number + turn) % 4 == 0 else "PRESENT"
        person = 1 + RNG.randrange(6)
        scale.append("CONJUGATE id={} tense={} person={}".format(ident, tense, person))
    if number % 10 == 0:
        scale.extend(["SEARCH mode=filter lang=" + lang,
                      "SEARCH mode=rank k=5",
                      "REPORT"])
scale.append("SEARCH mode=rank k=50")
scale.append("REPORT")
scale.append("EXIT")
add("19_stress_scale", "stress", "\n".join(scale),
    "40 verbs and 480 deterministic drills plus aggregates")

churn = []
stems = ["habl", "beb", "part", "parl", "fin", "viv"]
for step in range(600):
    ident = "Q{:02d}".format(1 + step % 30)
    pick = RNG.randrange(11)
    if pick < 3:
        lang = "es" if step % 2 else "fr"
        group = "ar" if lang == "es" else "er"
        churn.append(reg(ident, stems[step % len(stems)] + "ar", lang, group,
                         stems[step % len(stems)], step % 5 == 0))
    elif pick < 5:
        churn.append("CONJUGATE id={} tense={} person={}".format(
            ident, "PAST" if step % 3 == 0 else "PRESENT", 1 + step % 6))
    elif pick == 5:
        field = ["stem", "verb", "lang", "group", "irregular"][step % 5]
        value = ["radx", "agax", "es", "er", str(step % 2)][step % 5]
        churn.append("UPDATE id={} field={} value={}".format(ident, field, value))
    elif pick == 6:
        churn.append("REMOVE id=" + ident)
    elif pick == 7:
        churn.append("ROLLBACK")
    elif pick == 8:
        churn.append("SEARCH mode=filter lang=" + ("es" if step % 2 else "fr"))
    elif pick == 9:
        churn.append("SEARCH mode=rank k=" + str(1 + step % 9))
    else:
        churn.append("REPORT" if step % 2 else "SEARCH mode=view id=" + ident)
churn.extend(["SEARCH mode=rank k=10", "REPORT", "EXIT"])
add("20_stress_adversarial_churn", "stress", "\n".join(churn),
    "600 interleaved mutations, rollbacks and queries")

CASES.mkdir(parents=True, exist_ok=True)
manifest = {"schema_version": "2.0", "task_id": "p337_language_verb_conjugator",
            "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
