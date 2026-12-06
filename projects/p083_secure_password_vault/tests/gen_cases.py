"""Deterministic generator for the 22-case semantic preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
RFIELDS = ("id", "tag", "description", "lines", "timeout")
CASES = []

LOWER = "abcdefghijkmnopqrstuvwxyz"
UPPER = "ABCDEFGHJKLMNPQRSTUVWXYZ"
DIGITS = "23456789"
SYMBOLS = "!@#$%^&*()-_=+"
ALL_CHARS = LOWER + UPPER + DIGITS + SYMBOLS


def score_password(text):
    flags = [False, False, False, False]
    repeats = 0
    unique = set()
    for index, ch in enumerate(text):
        if "a" <= ch <= "z":
            cid = 0
        elif "A" <= ch <= "Z":
            cid = 1
        elif "0" <= ch <= "9":
            cid = 2
        else:
            cid = 3
        flags[cid] = True
        if index > 0 and ch == text[index - 1]:
            repeats += 1
        unique.add(ch)
    value = min(len(text), 20) * 3 + sum(flags) * 6 + min(len(unique), 8)
    value -= min(repeats, 8)
    return max(0, min(100, value))


def add(cid, tag, description, lines, timeout=2000):
    assert len(lines) >= 1
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "description": description,
            "lines": lines,
            "timeout": timeout,
        }
    )


def pwd(rng, size):
    chars = []
    for index in range(size):
        pool = ALL_CHARS if index >= 4 else (LOWER, UPPER, DIGITS, SYMBOLS)[index]
        chars.append(pool[rng.randrange(len(pool))])
    return "".join(chars)


def base_static():
    add(
        "01_smoke_basic",
        "smoke",
        "Create a vault, add two entries, search, rank and report stats.",
        [
            "VAULT Personal",
            "ADD Personal github.com Tr0ub4dor&3",
            "ADD Personal mail.google.com gmailPass!2024",
            "SEARCH Personal *",
            "STATS Personal",
            "RANK 2",
            "QUIT",
        ],
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Two vaults, edit, delete, undo and ranked listing.",
        [
            "VAULT Work",
            "VAULT Archive",
            "ADD Work gitlab.com Token#8842",
            "ADD Work jira.atlassian.com Sprint!2025",
            "EDIT 1 Rotated#Key99",
            "SEARCH Work jira",
            "DEL 2",
            "UNDO",
            "STATS Work",
            "RANK 4",
        ],
    )
    add(
        "03_func_vault_lifecycle",
        "functional",
        "Vault creation, duplicates, invalid names and the eight-vault limit.",
        [
            "VAULT Alpha",
            "VAULT Alpha",
            "VAULT beta_2",
            "VAULT bad-name",
            "VAULT Alpha2 Alpha3",
            "VAULT",
            "ADD Missing site pass1",
            "VAULT Gamma",
            "VAULT Delta",
            "VAULT Epsilon",
            "VAULT Zeta",
            "VAULT Eta",
            "VAULT Theta",
            "VAULT Iota",
            "STATS Iota",
        ],
    )
    add(
        "04_func_strength_grades",
        "functional",
        "Grade coverage across F, D, C, B and A passwords with stats rollup.",
        [
            "VAULT Grades",
            "ADD Grades f.example aaaa",
            "ADD Grades d.example abc123",
            "ADD Grades c.example abcd1234!",
            "ADD Grades b.example Aabcde1!Ghij2",
            "ADD Grades a.example Abcdefgh1234!@#$%^&*",
            "SEARCH Grades *",
            "STATS Grades",
            "RANK 5",
            "EDIT 3 CorrectHorse!Battery9",
            "STATS Grades",
        ],
    )
    add(
        "05_func_search_rank",
        "functional",
        "Case-insensitive substring search and score/id ordered ranking.",
        [
            "VAULT Web",
            "ADD Web GitHub.COM Gh#7x2Lq",
            "ADD Web gitlab.com Gl#7x2Lq",
            "ADD Web news.ycombinator.com YC!2026",
            "ADD Web bank.example.com Vault!Money7",
            "ADD Web hub.example.net Hub#Pass12",
            "SEARCH Web git",
            "SEARCH Web HUB",
            "SEARCH Web .com",
            "SEARCH Web nomatch",
            "SEARCH Web *",
            "RANK 10",
        ],
    )
    add(
        "06_func_edit_undo",
        "functional",
        "Edit and delete transitions rolled back through the undo stack.",
        [
            "VAULT Ops",
            "ADD Ops alpha.example First#Pass1",
            "ADD Ops beta.example Second#Pass2",
            "EDIT 1 aaaa",
            "EDIT 1 Third#Pass3",
            "DEL 2",
            "UNDO",
            "UNDO",
            "SEARCH Ops *",
            "STATS Ops",
            "UNDO",
            "STATS Ops",
            "UNDO",
            "STATS Ops",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS Ops",
        ],
    )
    add(
        "07_func_generation_modes",
        "functional",
        "Seeded password generation for every character-class mode.",
        [
            "GEN 8 L",
            "GEN 8 U",
            "GEN 8 D",
            "GEN 8 S",
            "GEN 12 LUDS",
            "GEN 4 LD",
            "GEN 64 S",
            "GEN 20 LUDS",
            "GEN 6 UD",
            "GEN 5 LUS",
            "GEN 8 LUDS",
            "GEN 3 LUDS",
            "GEN abc L",
            "GEN 10 X",
            "GEN 4",
        ],
    )
    add(
        "08_func_stats_report",
        "functional",
        "Integer average, lower median, extremes, weak count and grade buckets.",
        [
            "VAULT Report",
            "VAULT Empty",
            "STATS Empty",
            "ADD Report one.example aaaa",
            "ADD Report two.example abcd1234",
            "ADD Report three.example Abcdefgh1234!@#$%^&*",
            "ADD Report four.example ab12",
            "ADD Report five.example Aabcde1!Ghij2",
            "STATS Report",
            "EDIT 1 Correct#Horse9!",
            "STATS Report",
            "DEL 3",
            "STATS Report",
            "STATS Missing",
            "STATS bad-name",
        ],
    )
    add(
        "09_func_cross_command_state",
        "functional",
        "Edits and deletes propagate consistently to search, rank and stats.",
        [
            "VAULT Cross",
            "ADD Cross low.example aaaa",
            "ADD Cross mid.example abcd1234",
            "ADD Cross high.example Abcdefgh1234!@#$%^&*",
            "RANK 3",
            "EDIT 1 Stronger#Pass1",
            "RANK 3",
            "SEARCH Cross low",
            "SEARCH Cross *",
            "DEL 3",
            "SEARCH Cross *",
            "STATS Cross",
            "UNDO",
            "RANK 2",
            "EDIT 3 Weak",
            "STATS Cross",
        ],
    )
    capacity = ["VAULT Cap"]
    for index in range(1, 202):
        capacity.append("ADD Cap site%03d.example Pw%d!Aa" % (index, index))
    capacity += ["STATS Cap", "RANK 3", "SEARCH Cap site200", "DEL 200", "UNDO"]
    add("10_func_capacity_limits", "functional", "Per-vault capacity guard and cap recovery.", capacity)


def boundary_static():
    add(
        "11_edge_empty",
        "boundary",
        "Whitespace-only lines are ignored before a valid command.",
        ["   ", "", "\t\t", "   \t  ", "RANK 2", "  QUIT  "],
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact score-grade boundaries around 36, 53, 69/70/71 and 92.",
        [
            "VAULT Edges",
            "ADD Edges f14.example ab",
            "ADD Edges d36.example abc123",
            "ADD Edges c53.example abcd1234!",
            "ADD Edges c69.example Aabbccdef1!Gh",
            "ADD Edges b70.example Aabbcdef1!Ghi",
            "ADD Edges b71.example Aabcde1!Ghij2",
            "ADD Edges a92.example Abcdefgh1234!@#$%^&*",
            "STATS Edges",
            "RANK 7",
            "GEN 4 LUDS",
            "GEN 64 LUDS",
            "RANK 100",
            "DEL 1",
            "EDIT 1 Short",
        ],
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero, negative, overlong and out-of-range numeric arguments.",
        [
            "VAULT Zero",
            "DEL 0",
            "DEL -1",
            "DEL 999999999",
            "DEL 1000000000",
            "DEL 000000001",
            "EDIT 0 x",
            "EDIT 999999999 Abcd1234!",
            "RANK 0",
            "RANK 101",
            "RANK -2",
            "GEN 0 L",
            "GEN 1 L",
            "GEN 65 L",
            "GEN 04 LD",
            "GEN 4 LD",
            "ADD Zero site.example aaaa",
            "STATS Zero",
            "GEN 4 S",
        ],
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "Single-entry vault plus equal-score ties resolved by ascending id.",
        [
            "VAULT Solo",
            "ADD Solo only.example abcd1234",
            "STATS Solo",
            "SEARCH Solo *",
            "RANK 1",
            "VAULT Ties",
            "ADD Ties a.example abcd1234",
            "ADD Ties b.example abcd1234",
            "ADD Ties c.example abcd1234",
            "ADD Ties d.example abcdefgh",
            "RANK 4",
            "SEARCH Ties *",
            "STATS Ties",
            "DEL 2",
            "RANK 4",
        ],
    )
    add(
        "21_edge_gen_bounds",
        "boundary",
        "Generation length bounds, mode casing and duplicate mode letters.",
        [
            "GEN 4 L",
            "GEN 64 LUDS",
            "GEN 65 L",
            "GEN 1 L",
            "GEN 4 LUDS",
            "GEN 4 LL",
            "GEN 4 l",
            "GEN +4 L",
            "GEN 4 LUDSX",
            "GEN 4 S",
            "GEN 20 LUDS",
            "QUIT",
        ],
    )


def control_static():
    add(
        "15_cf_early_exits",
        "control_flow",
        "QUIT terminates immediately, trailing commands stay unread.",
        [
            "VAULT Early",
            "ADD Early first.example Pass#One1",
            "SEARCH Early first",
            "QUIT",
            "ADD Early ignored.example Never#Read1",
            "STATS Early",
            "BOGUS trailing",
        ],
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "Substring scans with prefix, suffix, miss and wildcard branches.",
        [
            "VAULT Scan",
            "ADD Scan api.alpha.com Alpha#Key1",
            "ADD Scan beta.api.com Beta#Key2",
            "ADD Scan gamma.example.net Gamma#Key3",
            "ADD Scan delta.example.net Delta#Key4",
            "ADD Scan epsilon.org Epsilon#Key5",
            "SEARCH Scan api",
            "SEARCH Scan .com",
            "SEARCH Scan example",
            "SEARCH Scan zzz",
            "SEARCH Scan org",
            "SEARCH Scan *",
            "SEARCH Scan api.alpha.com",
            "SEARCH Scan .",
            "RANK 2",
            "STATS Scan",
        ],
    )


def error_static():
    add(
        "17_err_syntax_args",
        "error_handling",
        "Unknown verbs, wrong arity, lowercase commands and malformed integers.",
        [
            "BOGUS",
            "RANK",
            "RANK 2 3",
            "UNDO x",
            "GEN 8",
            "SEARCH Work",
            "VAULT",
            "ADD Work site",
            "EDIT abc pass",
            "vault lower",
            "add lower site pass1",
            "rank 3",
            "stats lower",
            "DEL 1 2",
            "EOF",
            "VAULT after_exit",
        ],
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Domain failures followed by successful recovery commands.",
        [
            "VAULT Dom",
            "VAULT bad-name!",
            "VAULT " + "x" * 21,
            "ADD Dom site!bad pass1",
            "ADD Dom ok.example " + "p" * 65,
            "ADD Dom ok.example pässw0rd",
            "ADD Dom ok.example Good#Pass9",
            "ADD Dom ok.example Duplicate#1",
            "DEL 99",
            "EDIT 99 Good#Pass9",
            "ADD Missing site.example pass1",
            "SEARCH Missing *",
            "STATS Missing",
            "SEARCH Dom ok",
            "STATS Dom",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS Dom",
        ],
    )
    add(
        "22_err_undo_empty",
        "error_handling",
        "Undo on an empty history and after exhausting the recorded stack.",
        [
            "UNDO",
            "VAULT Stack",
            "UNDO",
            "ADD Stack one.example aaaa",
            "UNDO",
            "UNDO",
            "ADD Stack two.example abcd1234",
            "EDIT 1 Abcd1234!",
            "UNDO",
            "UNDO",
            "DEL 1",
            "UNDO",
            "UNDO",
            "STATS Stack",
            "UNDO",
        ],
    )


def stress_scale():
    rng = random.Random(2026)
    lines = ["VAULT Alpha", "VAULT Beta", "VAULT Gamma"]
    live = {"Alpha": [], "Beta": [], "Gamma": []}
    next_id = 1
    for step in range(690):
        vault = ("Alpha", "Beta", "Gamma")[rng.randrange(3)]
        op = rng.randrange(100)
        if op < 55 and len(live[vault]) < 120:
            site = "svc%04d.example.net" % next_id
            lines.append("ADD %s %s %s" % (vault, site, pwd(rng, 8 + rng.randrange(0, 12))))
            live[vault].append(next_id)
            next_id += 1
        elif op < 75 and live[vault]:
            eid = live[vault][rng.randrange(len(live[vault]))]
            lines.append("EDIT %d %s" % (eid, pwd(rng, 6 + rng.randrange(0, 14))))
        elif op < 92 and live[vault]:
            eid = live[vault].pop(rng.randrange(len(live[vault])))
            lines.append("DEL %d" % eid)
        elif op < 97:
            lines.append("STATS " + vault)
        else:
            lines.append("RANK %d" % (5 + rng.randrange(0, 20)))
    lines += ["SEARCH Alpha *", "RANK 30", "STATS Beta", "STATS Gamma", "QUIT"]
    add("19_stress_scale", "stress", "690 mixed mutations and queries over three vaults.", lines, 4000)


def stress_churn():
    rng = random.Random(2026)
    lines = ["VAULT Main", "VAULT Side"]
    live = {"Main": [], "Side": []}
    stack = []
    next_id = 1
    for step in range(640):
        vault = ("Main", "Side")[rng.randrange(2)]
        op = rng.randrange(100)
        if op < 38 and len(live[vault]) < 110:
            site = "host%04d.io" % next_id
            lines.append("ADD %s %s %s" % (vault, site, pwd(rng, 7 + rng.randrange(0, 10))))
            live[vault].append(next_id)
            stack.append(("ADD", next_id, vault))
            next_id += 1
        elif op < 58 and live[vault]:
            eid = live[vault][rng.randrange(len(live[vault]))]
            lines.append("EDIT %d %s" % (eid, pwd(rng, 8 + rng.randrange(0, 9))))
            stack.append(("EDIT", eid, vault))
        elif op < 76 and live[vault]:
            eid = live[vault].pop(rng.randrange(len(live[vault])))
            lines.append("DEL %d" % eid)
            stack.append(("DEL", eid, vault))
        elif op < 90 and stack:
            kind, eid, home = stack.pop()
            lines.append("UNDO")
            if kind == "ADD":
                if eid in live[home]:
                    live[home].remove(eid)
            elif kind == "DEL":
                live[home].append(eid)
        elif op < 95:
            lines.append("SEARCH Main " + ("*" if rng.randrange(2) == 0 else "host"))
        else:
            lines.append("RANK %d" % (3 + rng.randrange(0, 12)))
    lines += ["UNDO", "SEARCH Main *", "SEARCH Side *", "STATS Main", "STATS Side", "RANK 15", "QUIT"]
    add("20_stress_adversarial_churn", "stress", "Interleaved add/edit/delete/undo churn with stack replay.", lines, 4000)


def main():
    if not os.path.isdir(CASE_DIR):
        os.mkdir(CASE_DIR)
    base_static()
    boundary_static()
    control_static()
    error_static()
    stress_scale()
    stress_churn()
    for title, expect_score in (
        ("Aabbccdef1!Gh", 69),
        ("Aabbcdef1!Ghi", 70),
        ("Aabcde1!Ghij2", 71),
        ("Abcdefgh1234!@#$%^&*", 92),
        ("abc123", 36),
        ("abcd1234!", 53),
    ):
        assert score_password(title) == expect_score, (title, score_password(title))
    cases = []
    seen = set()
    for entry in CASES:
        assert entry["id"] not in seen
        seen.add(entry["id"])
        in_name = entry["id"] + ".in"
        out_name = entry["id"] + ".out"
        path = os.path.join(CASE_DIR, in_name)
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write("\n".join(entry["lines"]) + "\n")
        cases.append(
            {
                "id": entry["id"],
                "tag": entry["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + out_name,
                "expected_exit_code": 0,
                "timeout_ms": entry["timeout"],
                "description": entry["description"],
            }
        )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p083_secure_password_vault",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
