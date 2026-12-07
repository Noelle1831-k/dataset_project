"""Generate deterministic semantic-preservation cases for FriendMatch."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
TAGS = [
    "art", "music", "travel", "chess", "hiking",
    "books", "games", "photo", "cook", "run", "film", "garden",
]


def case_lines(*groups):
    lines = []
    for group in groups:
        if isinstance(group, str):
            lines.extend(group.strip("\n").splitlines())
        else:
            lines.extend(group)
    return "\n".join(lines) + "\n"


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for i in range(200):
        tags = rng.sample(TAGS, rng.randint(1, 3))
        lines.append("ADD u{:03d} User{} {} city{} {}".format(
            i, i, rng.randint(18, 70), rng.randint(0, 11), ",".join(tags)))
    for i in range(160):
        target = rng.randrange(200)
        field = rng.choice(["age", "city", "interests"])
        if field == "age":
            value = str(rng.randint(18, 75))
        elif field == "city":
            value = "city" + str(rng.randint(0, 11))
        else:
            value = ",".join(rng.sample(TAGS, rng.randint(1, 4)))
        lines.append("UPDATE u{:03d} {} {}".format(target, field, value))
    for _ in range(80):
        target = rng.randrange(200)
        lines.append("MATCH u{:03d} {}".format(target, rng.randint(1, 5)))
    for _ in range(60):
        query = ",".join(rng.sample(TAGS, rng.randint(1, 3)))
        low = rng.randint(18, 55)
        high = low + rng.randint(0, 25)
        lines.append("SEARCH {} {} {}".format(query, low, high))
    for _ in range(40):
        lines.append("UNDO")
    for _ in range(20):
        lines.append("STATS")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def stress_churn():
    rng = random.Random(2027)
    lines = []
    active = []
    for step in range(640):
        op = step % 8
        if op in (0, 2):
            ident = "n{:03d}".format(step)
            tags = rng.sample(TAGS, rng.randint(1, 3))
            lines.append("ADD {} Name{} {} c{} {}".format(
                ident, step, rng.randint(18, 65), rng.randint(0, 7), ",".join(tags)))
            active.append(ident)
        elif op == 1 and active:
            ident = active[rng.randrange(len(active))]
            lines.append("UPDATE {} age {}".format(ident, rng.randint(18, 80)))
        elif op == 3 and active:
            ident = active[rng.randrange(len(active))]
            lines.append("DELETE " + ident)
            active = [item for item in active if item != ident]
        elif op == 4:
            lines.append("UNDO")
        elif op == 5 and active:
            ident = active[rng.randrange(len(active))]
            lines.append("MATCH {} {}".format(ident, rng.randint(1, 4)))
        elif op == 6:
            tags = ",".join(rng.sample(TAGS, rng.randint(1, 2)))
            low = rng.randint(18, 50)
            lines.append("SEARCH {} {} {}".format(tags, low, low + rng.randint(5, 30)))
        elif op == 7:
            lines.append("STATS")
        else:
            lines.append("DELETE missing")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_cases():
    data = []
    data.append(("01_smoke_basic", "smoke", case_lines(
        "ADD alice Alice 25 Paris reading,music",
        "ADD bob Bob 27 Paris music,chess",
        "ADD carol Carol 31 Rome reading,chess",
        "MATCH alice 3",
        "STATS",
        "QUIT"), "Core add, match and statistics flow."))
    data.append(("02_smoke_workflow", "smoke", case_lines(
        "ADD dave Dave 40 Berlin hiking,music",
        "ADD erin Erin 38 Berlin hiking,chess",
        "UPDATE dave city Paris",
        "DELETE erin",
        "UNDO",
        "MATCH dave 2",
        "STATS",
        "QUIT"), "Update, delete, undo workflow."))
    data.append(("03_func_add_update", "functional", case_lines(
        "ADD u1 Una 22 Lisbon art,music,travel",
        "ADD u2 Vic 24 Lisbon music,travel",
        "ADD u3 Wes 30 Oslo art,chess",
        "UPDATE u1 age 26",
        "UPDATE u1 city Oslo",
        "UPDATE u2 interests chess,travel",
        "UPDATE u2 name Victor",
        "MATCH u1 3",
        "STATS",
        "QUIT"), "Every update field and post-update matching."))
    data.append(("04_func_delete_undo", "functional", case_lines(
        "ADD a Ada 34 Paris art,music",
        "ADD b Ben 33 Paris art,chess",
        "DELETE a",
        "STATS",
        "UNDO",
        "MATCH b 2",
        "DELETE b",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT"), "Delete, restore, and reverse add ordering."))
    data.append(("05_func_match_ranking", "functional", case_lines(
        "ADD p1 Pat 30 Paris art,music,travel",
        "ADD p2 Quinn 30 Paris art,travel",
        "ADD p3 Rae 35 Paris music",
        "ADD p4 Sam 50 Lyon art",
        "ADD p5 Tara 30 Rome travel",
        "ADD p6 Uma 18 Paris art,music,travel",
        "MATCH p1 6",
        "STATS",
        "QUIT"), "Score ordering across city, age and interest keys."))
    data.append(("06_func_match_ties", "functional", case_lines(
        "ADD t Target 30 Paris art",
        "ADD a2 T2 32 Paris art",
        "ADD a1 T1 28 Paris art",
        "ADD a3 T3 28 Lyon art",
        "ADD a4 T4 35 Paris music",
        "MATCH t 4",
        "MATCH t 1",
        "QUIT"), "Identical numeric keys resolved by id."))
    data.append(("07_func_search_filter", "functional", case_lines(
        "ADD s1 S1 25 Rome music",
        "ADD s2 S2 35 Rome chess",
        "ADD s3 S3 24 Rome music",
        "ADD s4 S4 36 Rome chess",
        "ADD s5 S5 30 Rome music,chess",
        "ADD s6 S6 30 Rome art",
        "ADD s7 S7 30 Rome chess,music",
        "SEARCH music,chess 25 35",
        "SEARCH music 20 99",
        "SEARCH art 0 120",
        "SEARCH nope 18 99",
        "QUIT"), "Inclusive age filters and multi-tag search."))
    data.append(("08_func_search_coverage", "functional", case_lines(
        "ADD c1 C1 20 Alpha a,b,c,d",
        "ADD c2 C2 21 Alpha a,b,c",
        "ADD c3 C3 22 Alpha a,b",
        "ADD c4 C4 23 Alpha a",
        "ADD c5 C5 24 Alpha d,z",
        "SEARCH a,b,c,d 18 99",
        "SEARCH c,d 18 99",
        "QUIT"), "Coverage-first search with age/id tie-breaking."))
    data.append(("09_func_cross_state", "functional", case_lines(
        "ADD x1 X1 28 City art,books",
        "ADD x2 X2 31 City art,music",
        "ADD x3 X3 29 Town books,games",
        "ADD x4 X4 45 City film",
        "UPDATE x2 age 41",
        "DELETE x3",
        "MATCH x1 4",
        "SEARCH art,books 18 99",
        "UNDO",
        "MATCH x1 4",
        "STATS",
        "QUIT"), "Command state carried across match/search/undo."))
    data.append(("10_func_undo_chain", "functional", case_lines(
        "ADD h1 H1 20 Home art",
        "ADD h2 H2 21 Home art,music",
        "UPDATE h1 age 50",
        "DELETE h2",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT"), "Deep undo chain followed by empty-history error."))
    data.append(("11_edge_empty", "boundary", "\n   \n\t\nQUIT\n",
                 "Whitespace-only input with explicit quit."))
    data.append(("12_edge_thresholds", "boundary", case_lines(
        "ADD p Point 40 Paris art",
        "ADD a1 A1 60 Paris art",
        "ADD a2 A2 59 Paris art",
        "ADD a3 A3 20 Paris art",
        "ADD a4 A4 21 Paris art",
        "MATCH p 10",
        "SEARCH art 40 40",
        "SEARCH art 60 60",
        "QUIT"), "Age-gap 19/20 and inclusive search boundaries."))
    data.append(("13_edge_zero_neg_extremes", "boundary", case_lines(
        "ADD z0 Zero 0 X art",
        "ADD z1 Zero -5 X art",
        "ADD z2 Zero 18 X art",
        "ADD z3 Zero 99 X art",
        "ADD z4 Zero 100 X art",
        "MATCH z2 0",
        "MATCH z2 -1",
        "SEARCH art -1 99",
        "SEARCH art 18 121",
        "SEARCH art 80 20",
        "MATCH z2 99",
        "STATS",
        "QUIT"), "Zero, negative, minimum and maximum domain sweeps."))
    data.append(("14_edge_single_and_ties", "boundary", case_lines(
        "ADD solo Solo 30 City art",
        "MATCH solo 10",
        "STATS",
        "DELETE solo",
        "STATS",
        "UNDO",
        "SEARCH art 30 30",
        "MATCH solo 1",
        "QUIT"), "Single-profile stores, empty stats and self exclusion."))
    data.append(("15_cf_early_exits", "control_flow", case_lines(
        "ADD e1 E1 30 City art",
        "MATCH ghost 3",
        "UPDATE e1 age",
        "QUIT",
        "ADD after After 20 City art",
        "STATS"), "Guard exits, no-user branch and early QUIT."))
    data.append(("16_cf_loop_continue_break", "control_flow", case_lines(
        "ADD f1 F1 22 City art,music",
        "",
        "ADD f2 F2 24 City music,chess",
        "UPDATE f1 bogus x",
        "UPDATE f2 age 18",
        "MATCH f1 1",
        "SEARCH zzz 18 99",
        "DELETE f1",
        "DELETE f2",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT"), "Continue-style skips, empty search and undo exhaustion."))
    data.append(("17_err_syntax_args", "error_handling", case_lines(
        "ADD",
        "ADD a",
        "ADD a A 30 City",
        "ADD a A x City art",
        "ADD a A 30 City a,b,c,d,e,f,g",
        "UPDATE x",
        "DELETE",
        "MATCH",
        "MATCH m 3 4",
        "SEARCH",
        "SEARCH a",
        "SEARCH a 18",
        "UNDO x",
        "STATS x",
        "FOO",
        "QUIT x",
        "ADD good Good 30 City art",
        "STATS",
        "QUIT"), "Arity, numeric type and unknown-command diagnostics."))
    data.append(("18_err_domain_recovery", "error_handling", case_lines(
        "ADD !bad Bad 30 City art",
        "ADD u1 U1 17 City art",
        "ADD u1 U1 30 City art",
        "ADD u1 Dup 22 City art",
        "UPDATE u1 age 100",
        "UPDATE u1 city 9bad",
        "UPDATE u1 interests art,art",
        "UPDATE nope age 30",
        "DELETE nope",
        "MATCH nope 2",
        "SEARCH art,art 18 99",
        "SEARCH art 30 20",
        "ADD u2 U2 22 City music",
        "MATCH u1 5",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT"), "Domain errors followed by valid recovery commands."))
    data.append(("19_stress_scale", "stress", stress_scale(),
                 "530 deterministic mixed operations over 200 profiles."))
    data.append(("20_stress_adversarial_churn", "stress", stress_churn(),
                 "640 interleaved add/update/delete/undo/query operations."))
    return data


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p500_friendmatch",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, text, description in build_cases():
        in_name = cid + ".in"
        out_name = cid + ".out"
        (CASES / in_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
