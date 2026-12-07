"""Deterministic case generator for the Knowledge Source protocol suite."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"


def emit(name, tag, description, lines):
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    text = ""
    if lines:
        text = "\n".join(lines) + "\n"
    (CASES_DIR / (name + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": name,
        "tag": tag,
        "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def basic_cases():
    cases = []
    one = [
        "",
        "ADD k1 CleanCode tech 2008 95",
        "ADD k2 DataAtlas data 2015 82",
        "ADD k3 WorldHistory hist 1999 71",
        "SEARCH clean",
        "RANK 2",
        "STATS",
        "",
    ]
    cases.append(emit("01_smoke_basic", "smoke", "Create sources, search, rank, and summarize.", one))
    two = [
        "ADD a1 CompilerDesign cs 2006 88",
        "EDIT a1 rating 91",
        "EDIT a1 bookmark 1",
        "EDIT a1 note classic",
        "RANK 3",
        "STATS cs",
        "UNDO",
        "QUIT",
    ]
    cases.append(emit("02_smoke_workflow", "smoke", "Annotate, rank, then roll back the last mutation.", two))

    f3 = [
        "ADD k1 CleanCode tech 2008 95",
        "ADD k2 clean_patterns tech 2007 88",
        "ADD k3 HistoryWorld hist 1999 70",
        "EDIT k2 title clean_code",
        "EDIT k2 note patterns",
        "EDIT k2 bookmark 1",
        "EDIT k3 category reference",
        "SEARCH clean",
        "SEARCH clean tech 90",
        "SEARCH world",
        "RANK 4",
        "RANK 2 tech",
        "STATS",
        "STATS tech",
        "UNDO",
        "STATS",
    ]
    cases.append(emit("03_func_search_edit", "functional", "Search relevance changes after edits and an undo.", f3))
    f4 = [
        "ADD z9 Alpha tech 2000 85",
        "ADD a1 Alpha tech 2000 85",
        "ADD m4 Alpha tech 2000 85",
        "ADD q7 Beta tech 1980 85",
        "EDIT z9 bookmark 1",
        "EDIT q7 bookmark 1",
        "EDIT q7 highlight 1",
        "RANK 6",
        "RANK 3 tech",
        "STATS tech",
        "UNDO",
        "UNDO",
        "RANK 4",
    ]
    cases.append(emit("04_func_ranking_ties", "functional", "Multi-key ranking and deterministic identifier tie breaks.", f4))
    f5 = [
        "ADD s1 clean tech 2001 60",
        "ADD s2 CleanCode tech 2002 90",
        "ADD s3 cleanroom craft 2010 75",
        "ADD s4 handbook craft 2011 45",
        "EDIT s4 note clean",
        "SEARCH CLEAN",
        "SEARCH clean tech",
        "SEARCH clean tech 70",
        "SEARCH clean craft 80",
        "SEARCH absent",
        "RANK 2 craft",
        "STATS craft",
    ]
    cases.append(emit("05_func_filter_matrix", "functional", "Case folding plus category and rating filter combinations.", f5))
    f6 = [
        "ADD n1 One math 1990 10",
        "ADD n2 Two math 1991 20",
        "ADD n3 Three math 1992 30",
        "ADD n4 Four math 1993 40",
        "ADD n5 Five math 1994 50",
        "ADD n6 Six math 1995 70",
        "EDIT n2 bookmark 1",
        "EDIT n5 bookmark 1",
        "EDIT n5 highlight 1",
        "EDIT n1 note alpha",
        "EDIT n1 note beta",
        "STATS math",
        "STATS",
        "RANK 4",
    ]
    cases.append(emit("06_func_stats_aggregate", "functional", "Odd and even medians, flags, notes, and year spans.", f6))
    f7 = [
        "ADD u1 First tech 2001 10",
        "EDIT u1 rating 30",
        "ADD u2 Second tech 2002 20",
        "DEL u1",
        "RANK 4",
        "UNDO",
        "RANK 4",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "RANK 2",
    ]
    cases.append(emit("07_func_undo_chain", "functional", "Nested add, edit, and delete snapshots replay in reverse.", f7))
    f8 = [
        "ADD d1 Temporary sci 2000 50",
        "ADD d2 Stable sci 2001 60",
        "DEL d1",
        "SEARCH temporary",
        "ADD d1 Replacement sci 2012 77",
        "SEARCH replacement",
        "DEL d1",
        "DEL d1",
        "UNDO",
        "STATS sci",
        "UNDO",
        "STATS sci",
    ]
    cases.append(emit("08_func_delete_recovery", "functional", "Deletion, duplicate deletion errors, and exact restoration.", f8))
    notes = ["ADD g1 Guide ref 2000 60", "EDIT g1 note intro", "EDIT g1 note alpha"]
    for index in range(2, 17):
        notes.append("EDIT g1 note tag{}".format(index))
    notes.extend([
        "EDIT g1 note overflow",
        "EDIT g1 rating 80",
        "SEARCH tag9",
        "SEARCH intro",
        "RANK 2",
        "STATS",
        "UNDO",
        "UNDO",
        "RANK 2",
    ])
    cases.append(emit("09_func_note_capacity", "functional", "Append, matching, capacity guard, and rollback of notes.", notes))
    f10 = [
        "ADD c1 Networks cs 2001 72",
        "ADD c2 Algorithms cs 2004 91",
        "ADD c3 Economics eco 1998 64",
        "EDIT c1 highlight 1",
        "EDIT c1 note graph",
        "EDIT c2 bookmark 1",
        "EDIT c2 note graphs",
        "EDIT c3 year 2020",
        "SEARCH graph",
        "SEARCH graph cs 80",
        "RANK 5",
        "STATS cs",
        "UNDO",
        "STATS cs",
        "UNDO",
        "RANK 5",
        "STATS",
    ]
    cases.append(emit("10_func_cross_state", "functional", "Cross-command state changes, filtering, and rollback.", f10))

    b11 = ["", "   ", "\t", ""]
    cases.append(emit("11_edge_empty", "boundary", "Whitespace-only stdin reaches EOF without output.", b11))
    b12 = [
        "ADD a123456789012345678901234 LongTitleCategory tech 0 0",
        "ADD maxed Bound ref 2100 100",
        "EDIT a123456789012345678901234 bookmark 0",
        "EDIT a123456789012345678901234 highlight 1",
        "SEARCH a123456789012345678901234 tech 0",
        "SEARCH maxed ref 100",
        "RANK 100",
        "RANK 1",
        "STATS",
        "STATS missing",
        "UNDO",
        "RANK 100",
    ]
    cases.append(emit("12_edge_thresholds", "boundary", "Exact zero, maximum, and rank-bound threshold sweeps.", b12))
    b13 = [
        "ADD bad!id Title tech 2000 50",
        "ADD abcdefghijklmnopqrstuvwxy Long tech 2000 50",
        "ADD neg Year tech -1 50",
        "ADD over Year tech 2101 50",
        "ADD high Year tech 2000 101",
        "ADD low Year tech 2000 -1",
        "ADD ok1 " + "t" * 48 + " tech 2000 50",
        "ADD ok2 " + "u" * 49 + " tech 2000 50",
        "ADD ok3 Title " + "c" * 25 + " 2000 50",
        "ADD ok4 Title tech +2001 +050",
        "EDIT ok4 note " + "n" * 48,
        "EDIT ok4 note " + "m" * 49,
        "EDIT ok4 year 0000",
        "EDIT ok4 rating 100",
        "RANK 2",
        "STATS",
    ]
    cases.append(emit("13_edge_zero_neg_extremes", "boundary", "Negative, oversized, signed, and lexical boundary inputs.", b13))
    b14 = [
        "ADD only Solo ref 2020 50",
        "SEARCH solo",
        "RANK 1",
        "STATS",
        "DEL only",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "RANK 1",
        "SEARCH solo",
    ]
    cases.append(emit("14_edge_single_and_ties", "boundary", "Single entity lifecycle followed by an empty store.", b14))

    c15 = [
        "UNDO",
        "EDIT ghost rating 10",
        "SEARCH onlyone two three four",
        "RANK 101",
        "STATS tech extra",
        "ADD okay Fine tech 2000 50",
        "EDIT okay bookmark 2",
        "EDIT okay year nope",
        "SEARCH fine tech 0",
        "QUIT now",
        "RANK 1",
        "STATS",
        "QUIT",
        "RANK 1",
    ]
    cases.append(emit("15_cf_early_exits", "control_flow", "Guard clauses, early error exits, and QUIT termination.", c15))
    c16 = []
    for index in range(24):
        c16.append("ADD loop{} Item{} cat{} {} {}".format(index, index % 5, index % 3, 1990 + index, index * 4))
        if index % 4 == 0:
            c16.append("EDIT loop{} note marker{}".format(index, index))
        elif index % 4 == 1:
            c16.append("EDIT loop{} bookmark 1".format(index))
        elif index % 4 == 2:
            c16.append("SEARCH marker{}".format(index))
        else:
            c16.append("RANK 3 cat{}".format(index % 3))
        c16.append("")
        c16.append("STATS cat{}".format(index % 3))
    c16.extend(["UNDO", "UNDO", "RANK 4", "STATS", "STATS cat1"])
    cases.append(emit("16_cf_loop_continue_break", "control_flow", "Alternating branches, blanks, and filtered loops.", c16))

    e17 = [
        "NOPE",
        "ADD",
        "ADD a",
        "ADD a b c d",
        "ADD a b c x 10",
        "ADD a b c 10 x",
        "ADD bad/id b c 2000 10",
        "EDIT a",
        "EDIT a nope 10",
        "EDIT a rating x",
        "DEL",
        "DEL a b",
        "SEARCH",
        "SEARCH a b c d",
        "SEARCH a b x",
        "RANK",
        "RANK x",
        "RANK 0",
        "STATS a b",
        "UNDO x",
        "ADD good Good tech 2000 50",
        "EDIT good title Better",
        "SEARCH better",
        "RANK 1",
        "STATS",
    ]
    cases.append(emit("17_err_syntax_args", "error_handling", "Malformed commands and types followed by valid recovery.", e17))
    e18 = [
        "ADD dup One tech 2000 50",
        "ADD dup Two tech 2001 60",
        "EDIT ghost rating 99",
        "DEL ghost",
        "EDIT dup bookmark 4",
        "EDIT dup highlight -1",
        "EDIT dup year -5",
        "EDIT dup category " + "q" * 25,
        "SEARCH missing",
        "RANK 3 missing",
        "STATS missing",
        "ADD fresh Fresh ref 2010 80",
        "EDIT fresh note recovered",
        "SEARCH recovered",
        "DEL dup",
        "STATS",
        "UNDO",
        "RANK 2",
    ]
    cases.append(emit("18_err_domain_recovery", "error_handling", "Duplicate, missing, range, and field errors with recovery.", e18))

    rng = random.Random(2026)
    rng2 = random.Random(2027)
    categories = ["tech", "science", "history", "craft", "reference"]
    s19 = []
    ids = []
    for index in range(90):
        ident = "s{:03d}".format(index)
        title = "Volume{}".format(index)
        category = categories[index % len(categories)]
        year = rng.randint(1940, 2024)
        rating = rng.randint(0, 100)
        s19.append("ADD {} {} {} {} {}".format(ident, title, category, year, rating))
        ids.append(ident)
    words = ["Volume", "guide", "data", "atlas", "review", "missing", "handbook"]
    next_id = 90
    for step in range(510):
        pick = rng.randint(0, 11)
        if pick <= 3:
            ident = ids[rng.randrange(len(ids))]
            field = ["rating", "year", "bookmark", "highlight", "note", "title", "category"][step % 7]
            if field == "rating":
                value = str(rng.randint(0, 100))
            elif field == "year":
                value = str(rng.randint(1800, 2100))
            elif field in ("bookmark", "highlight"):
                value = str(rng.randint(0, 1))
            elif field == "note":
                value = "note" + str(step)
            else:
                value = field + str(step)
            s19.append("EDIT {} {} {}".format(ident, field, value))
        elif pick == 4:
            ident = "s{:03d}".format(next_id)
            next_id += 1
            s19.append("ADD {} Extra{} {} {} {}".format(ident, step, categories[step % 5], rng.randint(1900, 2025), rng.randint(0, 100)))
            ids.append(ident)
        elif pick == 5:
            s19.append("DEL " + ids[rng.randrange(len(ids))])
        elif pick == 6:
            s19.append("UNDO")
        elif pick in (7, 8):
            s19.append("SEARCH {} {} {}".format(words[step % len(words)], categories[step % 5], rng.randint(0, 100)))
        elif pick == 9:
            s19.append("RANK {} {}".format(rng.randint(1, 12), categories[step % 5]))
        elif pick == 10:
            s19.append("STATS " + categories[step % 5])
        else:
            s19.append("STATS")
    s19.append("QUIT")
    cases.append(emit("19_stress_scale", "stress", "Six hundred ordered state and query operations at scale.", s19))

    s20 = []
    ids20 = []
    for index in range(40):
        ident = "c{:03d}".format(index)
        s20.append("ADD {} Churn{} {} {} {}".format(ident, index, categories[index % 5], 1980 + index, (index * 7) % 101))
        ids20.append(ident)
    next20 = 40
    for step in range(600):
        pick = rng2.randint(0, 12)
        if pick <= 4:
            ident = ids20[rng2.randrange(len(ids20))]
            field = ["rating", "bookmark", "highlight", "note", "year"][rng2.randrange(5)]
            if field == "rating":
                value = str(rng2.randint(0, 100))
            elif field == "year":
                value = str(rng2.randint(1900, 2100))
            elif field in ("bookmark", "highlight"):
                value = str(rng2.randint(0, 1))
            else:
                value = "memo" + str(step)
            s20.append("EDIT {} {} {}".format(ident, field, value))
        elif pick == 5:
            ident = "c{:03d}".format(next20)
            next20 += 1
            s20.append("ADD {} More{} {} {} {}".format(ident, step, categories[step % 5], 1950 + step % 100, step % 101))
            ids20.append(ident)
        elif pick == 6:
            s20.append("DEL " + ids20[rng2.randrange(len(ids20))])
        elif pick == 7:
            s20.append("UNDO")
        elif pick == 8:
            s20.append("SEARCH memo{}".format(step))
        elif pick == 9:
            s20.append("SEARCH Churn {}".format(categories[step % 5]))
        elif pick == 10:
            s20.append("RANK {} {}".format(rng2.randint(1, 10), categories[step % 5]))
        elif pick == 11:
            s20.append("STATS " + categories[step % 5])
        else:
            s20.append("STATS")
    s20.append("QUIT")
    cases.append(emit("20_stress_adversarial_churn", "stress", "Interleaved mutation, deletion, undo, and query churn.", s20))
    return cases


def main():
    cases = basic_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p368_knowledge_source",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8"
    )
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
