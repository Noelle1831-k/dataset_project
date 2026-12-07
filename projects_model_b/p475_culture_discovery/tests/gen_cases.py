"""Generate the deterministic Model-B case corpus (seed 7777)."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"
RNG = random.Random(7777)
CASES = []


def note(case_id, tag, description, lines):
    """Register one case and normalize its trailing newline."""
    CASES.append((case_id, tag, description, "\n".join(lines) + "\n"))


def reg(ident, region, medium, title, score, year, tags="-"):
    return "REGISTER id={} region={} medium={} title={} score={} year={} tags={}".format(
        ident, region, medium, title, score, year, tags
    )


note("01_smoke_basic", "smoke", "Register, inspect via search and report.", [
    reg("C001", "asia", "food", "tea", 8000, 2020, "brew,leaf"),
    reg("C002", "europe", "fashion", "silk", 7200, 1990, "weave"),
    "SEARCH",
    "REPORT group=region",
    "EXIT",
])
note("02_smoke_workflow", "smoke", "Complete mutation workflow ending in rollback.", [
    reg("W001", "north", "music", "choir", 6400, 2015, "voice"),
    reg("W002", "south", "tradition", "harvest", 8100, 2008, "season"),
    "UPDATE id=W001 score=9100 tags=voice,anthem",
    "REMOVE id=W002",
    "SEARCH sort=score_desc",
    "ROLLBACK version=1",
    "REPORT group=medium",
    "EXIT",
])

note("03_func_register", "functional", "Registration tiers, optional tags and conflict.", [
    reg("C001", "asia", "food", "tea", 8000, 2018, "brew,leaf"),
    reg("C002", "europe", "fashion", "silk", 7200, 1990, "weave"),
    reg("C003", "africa", "music", "drum", 9100, 2005, "rhythm"),
    reg("C004", "americas", "tradition", "festival", 6999, 2021),
    reg("C005", "oceania", "food", "sea", 10000, 1975, "salt"),
    reg("C001", "asia", "food", "tea2", 5000, 2022),
    "SEARCH sort=id_asc",
    "REPORT group=region",
    "EXIT",
])
note("04_func_update", "functional", "Every mutable field including tag replacement.", [
    reg("U001", "asia", "food", "noodle", 5000, 2001, "wheat"),
    reg("U002", "europe", "fashion", "coat", 6100, 1988, "wool"),
    "UPDATE id=U001 region=west",
    "UPDATE id=U001 medium=tradition",
    "UPDATE id=U001 title=broth",
    "UPDATE id=U001 score=8800",
    "UPDATE id=U001 year=1999",
    "UPDATE id=U001 tags=wheat,soup",
    "UPDATE id=U002 tags=-",
    "UPDATE id=U002 region=north score=7000 medium=music",
    "SEARCH sort=id_asc",
    "REPORT group=medium",
    "EXIT",
])
note("05_func_remove", "functional", "Removal, missing-id recovery and re-registration.", [
    reg("R001", "asia", "food", "rice", 7600, 2010, "grain"),
    reg("R002", "europe", "music", "violin", 8300, 1750, "strings"),
    "REMOVE id=R001",
    "SEARCH",
    "REMOVE id=R001",
    reg("R001", "asia", "tradition", "rice", 6500, 2012, "grain"),
    "REMOVE id=R002",
    "REPORT group=medium",
    "EXIT",
])
note("06_func_rollback", "functional", "Rollback chains followed by a new commit.", [
    reg("J001", "asia", "food", "tea", 8000, 2018, "brew"),
    reg("J002", "europe", "fashion", "silk", 7200, 1990, "weave"),
    reg("J003", "africa", "music", "drum", 9100, 2005, "rhythm"),
    "ROLLBACK version=1",
    "SEARCH",
    "ROLLBACK version=0",
    "REPORT group=region",
    reg("J004", "oceania", "tradition", "voyage", 8700, 1700),
    "SEARCH sort=id_asc",
    "EXIT",
])
note("07_func_search_filters", "functional", "Combined region, medium, score, year and tag filters.", [
    reg("S001", "asia", "food", "miso", 7500, 2004, "ferment"),
    reg("S002", "asia", "music", "gong", 6100, 1980, "metal"),
    reg("S003", "asia", "food", "tea", 8200, 2016, "brew,leaf"),
    reg("S004", "europe", "fashion", "lace", 8800, 1900, "thread"),
    reg("S005", "africa", "tradition", "mask", 9400, 1950, "carve"),
    "SEARCH region=asia",
    "SEARCH region=asia medium=food",
    "SEARCH min_score=8000 max_score=9000",
    "SEARCH year_from=1900 year_to=2005 tag=thread",
    "SEARCH tag=brew limit=1 sort=score_desc",
    "SEARCH region=mars",
    "REPORT group=region",
    "EXIT",
])
note("08_func_sorting", "functional", "All four sort modes with stable tie breaks.", [
    reg("T003", "north", "food", "berry", 8000, 2000, "fruit"),
    reg("T001", "south", "music", "bell", 8000, 1999, "metal"),
    reg("T002", "east", "tradition", "lantern", 8000, 2001, "light"),
    reg("T004", "west", "fashion", "boot", 5000, 1999, "leather"),
    "SEARCH sort=id_asc",
    "SEARCH sort=score_desc limit=3",
    "SEARCH sort=score_asc limit=2",
    "SEARCH sort=year_asc limit=2",
    "SEARCH year_from=2000 year_to=2001 sort=year_asc",
    "EXIT",
])
note("09_func_report_metrics", "functional", "Even median, floor mean and nearest-rank p90.", [
    reg("M001", "north", "food", "grains", 1000, 2000),
    reg("M002", "north", "food", "roots", 2000, 2001),
    reg("M003", "north", "food", "fish", 3000, 2002),
    reg("M004", "north", "food", "fruit", 4000, 2003),
    reg("M005", "south", "music", "chant", 9000, 1980, "voice"),
    "REPORT group=region",
    "REPORT group=medium",
    "EXIT",
])
note("10_func_topk_limit", "functional", "Top-K windows across score and year order.", [
    reg("K001", "a", "food", "one", 1000, 2020),
    reg("K002", "a", "food", "two", 7000, 2010),
    reg("K003", "a", "food", "three", 7000, 2010),
    reg("K004", "a", "food", "four", 9500, 1990),
    reg("K005", "a", "food", "five", 4000, 2005),
    "SEARCH sort=score_desc limit=2",
    "SEARCH sort=score_desc limit=5",
    "SEARCH sort=year_asc limit=1",
    "SEARCH limit=100",
    "REPORT group=region",
    "EXIT",
])

note("11_edge_empty", "boundary", "Empty corpus queries, blank lines and version zero.", [
    "",
    "   ",
    "SEARCH",
    "REPORT group=region",
    "REPORT group=medium",
    "REMOVE id=NONE",
    "UPDATE id=NONE score=1",
    "ROLLBACK version=0",
    "SEARCH",
    "EXIT",
])
note("12_edge_thresholds", "boundary", "Exact tier and alert threshold sweeps.", [
    reg("H6999", "n", "food", "low", 6999, 2000),
    reg("H7000", "n", "food", "featured", 7000, 2000),
    reg("H8999", "n", "food", "near", 8999, 2000),
    reg("H9000", "n", "food", "landmark", 9000, 2000),
    reg("H10000", "n", "food", "max", 10000, 2000),
    "UPDATE id=H9000 score=8999",
    "REPORT group=region",
    "SEARCH min_score=9000",
    "SEARCH max_score=6999",
    "EXIT",
])
note("13_edge_zero_neg_extremes", "boundary", "Zero, minima, maxima and rejected bounds.", [
    reg("Z000", "zero", "music", "silence", 0, 1000),
    reg("ZMAX", "zero", "music", "peak", 10000, 2100),
    reg("ZNEG", "zero", "music", "minus", -1, 2000),
    "SEARCH min_score=0 max_score=0",
    "SEARCH min_score=10000 max_score=10000",
    "SEARCH year_from=1000 year_to=1000",
    "SEARCH limit=0",
    "SEARCH limit=101",
    "UPDATE id=ZMAX score=10001",
    "ROLLBACK version=-1",
    "REPORT group=medium",
    "EXIT",
])
note("14_edge_single_and_ties", "boundary", "Single-item corpus then an identity tie.", [
    reg("X001", "only", "tradition", "solo", 5000, 2020, "one"),
    "SEARCH",
    "REPORT group=region",
    "SEARCH limit=1 sort=score_desc",
    reg("X002", "only", "tradition", "duet", 5000, 2020, "one"),
    "SEARCH sort=score_desc limit=2",
    "REPORT group=region",
    "EXIT",
])

note("15_cf_early_exits", "control_flow", "Bad exit argument, unknown command, then QUIT.", [
    reg("Q001", "north", "food", "cake", 7000, 2000),
    "EXIT reason=done",
    "FLY",
    "SEARCH",
    "QUIT",
    "REGISTER id=AFTER region=n media=food title=late score=1 year=2000",
])
note("16_cf_loop_continue_break", "control_flow", "Guard clauses, continues and alternating recovery.", [
    "",
    reg("L001", "north", "music", "flute", 4200, 2010, "wind"),
    "UPDATE",
    "UPDATE id=L001",
    "SEARCH sort=nope",
    reg("L002", "south", "food", "pepper", 8800, 2015, "spice"),
    "SEARCH tag=wind",
    "REPORT group=medium",
    "REMOVE id=L001",
    "SEARCH",
    "EXIT",
])

note("17_err_syntax_args", "error_handling", "Tokenizer and argument failures do not stop the loop.", [
    "REGISTER id",
    "REGISTER id=E1 id=E2 region=n medium=food title=x score=1 year=2000",
    "FLY",
    "REGISTER id=E1 region=n medium=food title=x score=abc year=2000",
    "REGISTER id=E1 region=n medium=opera title=x score=5 year=2000",
    "REGISTER id=E1 region=n medium=food title=x score=5 year=2000 extra=z",
    "UNKNOWN id=E1",
    "SEARCH sort=sideways",
    "ROLLBACK version=+1",
    "SEARCH",
    "EXIT",
])
note("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery commands.", [
    reg("E001", "north", "food", "bread", 6500, 2000, "grain"),
    reg("E001", "north", "food", "bread2", 6000, 2001),
    "UPDATE id=MISSING score=9000",
    "REMOVE id=MISSING",
    "ROLLBACK version=99",
    "UPDATE id=E001",
    "SEARCH sort=nope",
    reg("E002", "south", "music", "song", 9200, 1985, "voice"),
    "UPDATE id=E002 score=5400 tags=voice,choir",
    "REMOVE id=E001",
    "ROLLBACK version=1",
    "SEARCH",
    "REPORT group=region",
    "EXIT",
])

stress_lines = [reg("P{:03d}".format(i), RNG.choice(["asia", "europe", "africa", "americas"]),
                     RNG.choice(["food", "fashion", "tradition", "music"]),
                     "piece{}".format(i), RNG.randrange(0, 10001), RNG.randrange(1000, 2101))
                for i in range(20)]
live = ["P{:03d}".format(i) for i in range(20)]
next_id = 20
for step in range(580):
    roll = RNG.random()
    if roll < 0.52:
        ident = "P{:03d}".format(next_id)
        next_id += 1
        stress_lines.append(reg(ident, RNG.choice(["asia", "europe", "africa", "americas"]),
                                RNG.choice(["food", "fashion", "tradition", "music"]),
                                "piece{}".format(next_id), RNG.randrange(0, 10001),
                                RNG.randrange(1000, 2101)))
        live.append(ident)
    elif roll < 0.70:
        target = RNG.choice(live)
        stress_lines.append("UPDATE id={} score={} tags=t{}".format(
            target, RNG.randrange(0, 10001), RNG.randrange(0, 8)))
    elif roll < 0.80:
        target = RNG.choice(live)
        stress_lines.append("REMOVE id={}".format(target))
        live.remove(target)
    elif roll < 0.94:
        stress_lines.append("SEARCH region={} sort={} limit={}".format(
            RNG.choice(["asia", "europe", "africa", "americas"]),
            RNG.choice(["score_desc", "score_asc", "year_asc", "id_asc"]),
            RNG.choice([1, 5, 20, 100])))
    else:
        stress_lines.append("REPORT group={}".format(RNG.choice(["region", "medium"])) if step % 2 else "REPORT")
stress_lines.append("EXIT")
note("19_stress_scale", "stress", "580 deterministic mutations and queries over a growing corpus.", stress_lines)

churn = []
version = 0
for cycle in range(60):
    ident = "V{:03d}".format(cycle)
    base_version = version
    churn.append(reg(ident, "region{}".format(cycle % 4), ["food", "music", "fashion", "tradition"][cycle % 4],
                     "churn{}".format(cycle), (cycle * 137) % 10001, 1000 + (cycle * 17) % 1101,
                     "c{}".format(cycle % 5)))
    version += 1
    churn.append("UPDATE id={} score={} region=region{} tags=c{},x".format(
        ident, (cycle * 911) % 10001, (cycle + 1) % 4, (cycle + 1) % 5))
    version += 1
    churn.append("SEARCH region=region{} limit={}".format(cycle % 4, 1 + cycle % 7))
    churn.append("REMOVE id={}".format(ident))
    version += 1
    target = max(0, base_version)
    churn.append("ROLLBACK version={}".format(target))
    version += 1
    if cycle % 10 == 0:
        churn.append("REPORT group=region")
churn.append("SEARCH sort=score_desc limit=10")
churn.append("EXIT")
note("20_stress_adversarial_churn", "stress", "Sixty interleaved create/update/remove/rollback/query cycles.", churn)


def main():
    """Write all input files and a schema-2 manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, text in CASES:
        (CASES_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p475_culture_discovery",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
