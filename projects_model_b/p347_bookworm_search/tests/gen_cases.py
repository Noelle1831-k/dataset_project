"""Deterministic case generator for BookWorm Search (Model B cohort)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(7777)

POOL = [
    ("The Silent Library", "Ada Corwin", "fiction", "memory;silence", 870, 412),
    ("Cartography of Dust", "Noor Vane", "history", "maps;dust", 640, 288),
    ("Ledger of Small Hours", "Emil Rask", "fiction", "time;ledger", 720, 196),
    ("A Field Guide to Fog", "Perrin Loy", "science", "fog;weather", 560, 340),
    ("The Cartographer's Wife", "Ines Hallow", "history", "maps;marriage", 910, 504),
    ("Notes on Ordinary Light", "Tomas Reed", "science", "light;optics", 480, 220),
    ("Harbour Arithmetic", "June Pell", "fiction", "sea;numbers", 1000, 368),
    ("The Borrowed Atlas", "Cato Wren", "reference", "atlas;lending", 300, 150),
    ("Marginalia", "Vera Sable", "reference", "notes;margins", 660, 120),
    ("Winter Ledger", "Ansel Frost", "history", "winter;accounts", 250, 275),
]


def reg(bid, idx):
    """Build a REGISTER line from the deterministic content pool."""
    title, author, genre, kw, rating, pages = POOL[idx % len(POOL)]
    return "REGISTER {}|{}|{}|1900|{}|{}|{}|{}".format(
        bid, title, author, genre, kw, rating, pages)


def reg_year(bid, idx, year):
    """Build a REGISTER line with an explicit publication year."""
    title, author, genre, kw, rating, pages = POOL[idx % len(POOL)]
    return "REGISTER {}|{}|{}|{}|{}|{}|{}|{}".format(
        bid, title, author, year, genre, kw, rating, pages)


def case_smoke_basic():
    return [
        reg("b001", 0),
        reg("b002", 1),
        "SEARCH",
        "EXIT",
    ]


def case_smoke_workflow():
    return [
        reg("w001", 2),
        reg("w002", 3),
        reg("w003", 4),
        "UPDATE w001 rating=990 status=borrowed",
        "LEADERBOARD k=3",
        "REPORT",
        "ROLLBACK n=1",
        "SEARCH rating_min=900",
        "EXIT",
    ]


def case_func_register():
    return [
        reg("r001", 0),
        reg("r002", 1),
        "REGISTER r003|Marginalia Two|Vera Sable|2011|reference|-|500|99",
        "REGISTER r004|Winter Ledger II|Ansel Frost|1999|history|winter;ledger;frost|250|275",
        "SEARCH q=ledger",
        "SEARCH q=frost",
        "SEARCH q=notes",
        "SEARCH limit=2",
        "EXIT",
    ]


def case_func_update():
    return [
        reg("u001", 0),
        reg("u002", 1),
        "UPDATE u001 year=2020 genre=science",
        "UPDATE u001 keywords=fog;optics rating=455",
        "UPDATE u001 pages=77 status=wishlist title=SilentLibraryRevised",
        "SEARCH genre=science sort=title_asc",
        "SEARCH rating_min=455 rating_max=455",
        "REPORT status=wishlist",
        "EXIT",
    ]


def case_func_remove():
    return [
        reg("d001", 0),
        reg("d002", 1),
        reg("d003", 2),
        "REMOVE d002",
        "SEARCH",
        "ROLLBACK n=1",
        "SEARCH genre=history",
        "REMOVE d404",
        "REGISTER d002|Dust Returned|Noor Vane|2004|history|maps;dust|640|288",
        "SEARCH q=dust",
        "EXIT",
    ]


def case_func_filters():
    lines = [reg_year("f001", 0, 1998), reg_year("f002", 1, 2004),
             reg_year("f003", 2, 2012), reg_year("f004", 3, 1980),
             reg_year("f005", 4, 2021), reg_year("f006", 5, 1975)]
    lines += [
        "SEARCH genre=science",
        "SEARCH year_min=1990 year_max=2010",
        "SEARCH rating_min=600 rating_max=900",
        "SEARCH pages_max=200",
        "SEARCH genre=fiction q=ledger",
        "SEARCH status=available rating_min=900 limit=2",
        "SEARCH year_min=2020 year_max=1980",
        "EXIT",
    ]
    return lines


def case_func_sorting():
    lines = [reg_year("s001", 0, 1998), reg_year("s002", 5, 2004),
             reg_year("s003", 2, 2012), reg_year("s004", 7, 1980)]
    lines += [
        "SEARCH sort=rating_asc",
        "SEARCH sort=year_desc",
        "SEARCH sort=year_asc limit=2",
        "SEARCH sort=title_asc",
        "SEARCH sort=pages_asc limit=3",
        "SEARCH sort=rating_desc limit=1",
        "SEARCH sort=bogus",
        "EXIT",
    ]
    return lines


def case_func_leaderboard():
    lines = [
        reg("l001", 0), reg("l002", 1), reg("l003", 2), reg("l004", 3), reg("l005", 4),
        "LEADERBOARD k=3",
        "LEADERBOARD k=5 genre=fiction",
        "LEADERBOARD k=1",
        "UPDATE l002 rating=1000",
        "LEADERBOARD k=2",
        "LEADERBOARD k=0",
        "LEADERBOARD",
        "LEADERBOARD k=2 genre=poetry",
        "EXIT",
    ]
    return lines


def case_func_report():
    lines = [reg_year("m001", 0, 1998), reg_year("m002", 1, 2004),
             reg_year("m003", 2, 2012)]
    lines += ["REPORT", "UPDATE m001 rating=0", "REPORT",
              "REGISTER m004|Bright Anchor|Iris Vale|2015|reference|anchor;light|1000|640",
              "REPORT genre=reference", "REPORT genre=poetry",
              "ROLLBACK n=3", "REPORT"]
    lines.append("EXIT")
    return lines


def case_func_rollback():
    return [
        reg("c001", 0),
        "UPDATE c001 rating=120 pages=9",
        reg("c002", 1),
        "REMOVE c001",
        "UPDATE c002 status=lost",
        "ROLLBACK n=3",
        "SEARCH sort=rating_desc",
        "ROLLBACK n=2",
        "SEARCH",
        "ROLLBACK n=99",
        "REPORT",
        "EXIT",
    ]


def case_edge_empty():
    return [
        "SEARCH",
        "SEARCH q=ghost",
        "LEADERBOARD k=3",
        "REPORT",
        "ROLLBACK n=1",
        "REGISTER e001|Solitary|Nia Quill|2001|reference|-|0|1",
        "SEARCH",
        "REPORT",
        "LEADERBOARD k=1",
        "EXIT",
    ]


def case_edge_thresholds():
    return [
        "REGISTER t000|Zero Rating|Ann Null|2000|reference|-|0|100",
        "REGISTER t200|Band Edge|Bo Kreis|2001|reference|-|200|200",
        "REGISTER t500|Half Way|Cy Marn|2002|reference|-|500|300",
        "REGISTER t800|Upper Band|Dee Lorne|2003|reference|-|800|400",
        "REGISTER t1000|Perfect Score|Eli Vance|2004|reference|-|1000|500",
        "SEARCH rating_min=0 rating_max=0",
        "SEARCH rating_min=200 rating_max=500",
        "SEARCH rating_min=501",
        "SEARCH rating_max=199",
        "SEARCH pages_max=200",
        "SEARCH pages_min=200 pages_max=400",
        "SEARCH limit=1",
        "REPORT",
        "EXIT",
    ]


def case_edge_extremes():
    return [
        "REGISTER z001|Floor Book|Min Author|1000|reference|-|0|1",
        "REGISTER z002|Ceiling Book|Max Author|2100|reference|-|1000|100000",
        "SEARCH sort=pages_asc",
        "REPORT",
        "REGISTER z003|Bad Rating|Nan Writer|2000|reference|-|-1|10",
        "REGISTER z004|Bad Pages|Nan Writer|2000|reference|-|500|0",
        "REGISTER z005|Bad Year|Nan Writer|999|reference|-|500|10",
        "REGISTER z006|Too High|Nan Writer|2000|reference|-|1001|10",
        "SEARCH limit=0",
        "SEARCH q=",
        "LEADERBOARD k=0",
        "ROLLBACK n=0",
        "REGISTER z007|Recovered|Rae Sol|2020|fiction|-|500|50",
        "SEARCH sort=year_asc",
        "EXIT",
    ]


def case_edge_single_ties():
    return [
        "REGISTER q001|Only Book|Solo Writer|2000|fiction|-|700|240",
        "SEARCH",
        "REPORT",
        "LEADERBOARD k=3",
        "REGISTER q002|Alpha Title|Zed Writer|2000|fiction|-|700|240",
        "REGISTER q003|Alpha Title|Amy Writer|2000|fiction|-|700|240",
        "REGISTER q000|Alpha Title|Amy Writer|2000|fiction|-|700|240",
        "SEARCH sort=rating_desc",
        "LEADERBOARD k=4",
        "REPORT",
        "EXIT",
    ]


def case_cf_exits():
    return [
        reg("x001", 0),
        "searches are case insensitive",
        "search limit=1",
        "",
        "LeAdErBoArD k=2",
        "EXIT",
        reg("x002", 1),
        "SEARCH",
        "QUIT",
    ]


def case_cf_loops():
    return [
        "",
        reg("y001", 0),
        "",
        "UPDATE y001 rating=901",
        "UPDATE y001 rating=x",
        "UPDATE y001 status=available",
        "UPDATE y001 status=nope",
        "SEARCH rating_min=900",
        "SEARCH rating_min=901 rating_max=900",
        "LEADERBOARD k=1",
        "REPORT",
        "quit",
    ]


def case_err_syntax():
    return [
        "NOPE",
        "REGISTER a|b|c|d|e|f|g",
        "REGISTER a|b|c|2000|g|k|500|10|extra",
        "UPDATE u001 rating",
        "UPDATE u001 rating=500 rating=600",
        "UPDATE u001 bogus=1",
        "REMOVE",
        "REMOVE a b",
        "LEADERBOARD k=abc",
        "SEARCH sort=fast",
        "SEARCH status=missing",
        "EXIT now",
    ]


def case_err_recovery():
    return [
        reg("g001", 0),
        "REGISTER g001|Duplicate|Copy Cat|2000|fiction|-|500|10",
        "UPDATE g999 rating=500",
        "REMOVE g999",
        "UPDATE g001 year=abc",
        "UPDATE g001 rating=1001",
        "REGISTER g002|Good Book|Real Author|2010|science|-|800|120",
        "SEARCH sort=rating_desc",
        "REMOVE g001",
        "ROLLBACK n=2",
        "REPORT",
        "EXIT",
    ]


def case_stress_scale():
    lines = []
    for i in range(1, 401):
        lines.append(reg("k{:04d}".format(i), i))
        if i % 3 == 0:
            lines.append("SEARCH q=ledger limit=4")
        if i % 7 == 0 and i > 7:
            lines.append("UPDATE k{:04d} rating={}".format(i - 1, (i * 7) % 1001))
        if i % 13 == 0:
            lines.append("LEADERBOARD k=5")
        if i % 29 == 0:
            lines.append("REPORT")
        if i % 41 == 0:
            lines.append("SEARCH year_min=1950 year_max=2010 pages_max=300 sort=title_asc limit=6")
    lines.append("REPORT")
    lines.append("LEADERBOARD k=10")
    lines.append("EXIT")
    return lines


def case_stress_churn():
    lines = []
    live = []
    for i in range(360):
        sel = i % 12
        if sel in (0, 1, 2, 3) or not live:
            bid = "n{:03d}".format(i)
            lines.append(reg_year(bid, i, 1950 + (i % 60)))
            live.append(bid)
        elif sel in (4, 5):
            bid = live[i % len(live)]
            lines.append("UPDATE {} rating={} pages={}".format(bid, (i * 13) % 1001, 50 + i))
        elif sel == 6:
            bid = live.pop(i % len(live))
            lines.append("REMOVE " + bid)
        elif sel == 7:
            lines.append("SEARCH q=ledger rating_min={} limit=3".format(i % 700))
        elif sel == 8:
            lines.append("LEADERBOARD k={}".format(1 + (i % 5)))
        elif sel == 9:
            lines.append("ROLLBACK n={}".format(1 + (i % 2)))
        elif sel == 10:
            lines.append("REPORT")
        else:
            lines.append("UPDATE ghost999 rating=1")
    lines += ["SEARCH limit=10", "REPORT", "LEADERBOARD k=3", "EXIT"]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", case_smoke_basic,
     "Two registrations followed by an unfiltered catalogue scan."),
    ("02_smoke_workflow", "smoke", case_smoke_workflow,
     "Register, patch, rank, report and one-step rollback in a single session."),
    ("03_func_register_inspect", "functional", case_func_register,
     "Registration variants including empty keyword lists and keyword search."),
    ("04_func_update_patch", "functional", case_func_update,
     "Multi-field patches, status transitions and post-patch filtering."),
    ("05_func_remove_recovery", "functional", case_func_remove,
     "Removal, undo resurrection and re-registration of a freed identifier."),
    ("06_func_search_filters", "functional", case_func_filters,
     "Conjunctive filters across genre, year, rating, pages and status."),
    ("07_func_search_sorting", "functional", case_func_sorting,
     "Every sort mode plus an invalid sort key."),
    ("08_func_leaderboard_ties", "functional", case_func_leaderboard,
     "Top-K ranking with tie-breaks, genre scoping and empty genre probes."),
    ("09_func_report_metrics", "functional", case_func_report,
     "Median, percentile and outlier recomputation after mutations."),
    ("10_func_rollback_chain", "functional", case_func_rollback,
     "Long rollback chains restoring removes, patches and inserts."),
    ("11_edge_empty", "boundary", case_edge_empty,
     "All query commands against an empty catalogue then a one-book library."),
    ("12_edge_thresholds", "boundary", case_edge_thresholds,
     "Exact rating and page band edges including strict vs inclusive bounds."),
    ("13_edge_zero_neg_extremes", "boundary", case_edge_extremes,
     "Zero/ceiling extremes and rejected negative or out-of-range arguments."),
    ("14_edge_single_and_ties", "boundary", case_edge_single_ties,
     "Single-record metrics and identifier/title tie-break ordering."),
    ("15_cf_early_exits", "control_flow", case_cf_exits,
     "Case-insensitive verbs, blank lines and EXIT/QUIT short-circuits."),
    ("16_cf_loop_continue_break", "control_flow", case_cf_loops,
     "Alternating valid/invalid guards that continue the loop without dying."),
    ("17_err_syntax_args", "error_handling", case_err_syntax,
     "Malformed arity, duplicate keys, bad enumerations and stray arguments."),
    ("18_err_domain_recovery", "error_handling", case_err_recovery,
     "Duplicate/unknown identifiers followed by fully valid recovery commands."),
    ("19_stress_scale", "stress", case_stress_scale,
     "Six hundred plus deterministic commands over a growing catalogue."),
    ("20_stress_adversarial_churn", "stress", case_stress_churn,
     "Interleaved create/update/remove/rollback/query churn cycles."),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p347_bookworm_search",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for name, tag, builder, desc in CASES:
        lines = builder()
        text = "\n".join(lines) + "\n"
        with open(os.path.join(CASES_DIR, name + ".in"), "w", encoding="utf-8") as fh:
            fh.write(text)
        manifest["cases"].append({
            "id": name,
            "tag": tag,
            "in_file": "cases/{}.in".format(name),
            "out_file": "cases/{}.out".format(name),
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2, sort_keys=True)
        fh.write("\n")
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
