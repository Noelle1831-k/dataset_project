"""Generate deterministic NoteSync+ conformance cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
OWNERS = ["alice", "bob", "carol", "dave", "erin", "frank"]
TAGS = ["work", "home", "ideas", "sync", "archive"]


def case(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def basic_cases():
    entries = []
    entries.append(case("01_smoke_basic", "smoke", [
        "CREATE n1 alice 40 work",
        "SHARE n1 bob",
        "EDIT n1 25 alice",
        "FILTER owner=alice",
        "REPORT id=n1",
        "EXIT",
    ], "Create, collaborate, edit, filter and inspect one note."))
    entries.append(case("02_smoke_workflow", "smoke", [
        "CREATE daily bob 120 home",
        "CREATE sprint alice 800 work",
        "CREATE inbox carol 5 sync",
        "EDIT daily 80 bob",
        "SHARE sprint dave",
        "FILTER sort=words order=desc top=3",
        "REPORT",
        "QUIT",
    ], "Multi-note workflow with ranking and statistics."))
    return entries


def functional_cases():
    entries = []
    entries.append(case("03_func_crud_lifecycle", "functional", [
        "CREATE note1 alice 12 work",
        "EDIT note1 30 alice",
        "SHARE note1 bob",
        "SHARE note1 carol",
        "REPORT id=note1",
        "REMOVE note1",
        "FILTER tag=work",
        "REPORT id=note1",
        "EXIT",
    ], "CRUD lifecycle with tombstone inspection."))
    entries.append(case("04_func_thresholds", "functional", [
        "CREATE t1 alice 99 work",
        "CREATE t2 bob 100 work",
        "CREATE t3 carol 101 work",
        "CREATE t4 dave 1000 work",
        "EDIT t1 2 alice",
        "EDIT t4 1 dave",
        "CREATE t5 erin 1001 work",
        "FILTER tag=work sort=words order=asc",
        "EXIT",
    ], "Exercise inclusive size-policy thresholds."))
    entries.append(case("05_func_share_policy", "functional", [
        "CREATE crew alice 20 work",
        "SHARE crew b1",
        "SHARE crew b2",
        "SHARE crew b3",
        "SHARE crew b4",
        "SHARE crew b5",
        "SHARE crew b6",
        "SHARE crew b7",
        "SHARE crew b8",
        "SHARE crew b9",
        "SHARE crew b1",
        "REPORT id=crew",
        "EXIT",
    ], "Collaborator capacity and duplicate rejection."))
    entries.append(case("06_func_filter_sort_ties", "functional", [
        "CREATE n2 alice 75 work",
        "CREATE n1 bob 75 work",
        "CREATE n3 carol 20 home",
        "CREATE n4 dave 20 home",
        "CREATE n5 erin 90 work",
        "SHARE n5 alice",
        "FILTER tag=work sort=words order=desc",
        "FILTER sort=words order=asc top=2",
        "FILTER sort=id order=desc",
        "FILTER min_words=20 sort=version order=asc",
        "EXIT",
    ], "Predicate combinations and stable tie ordering."))
    entries.append(case("07_func_leaderboard", "functional", [
        "CREATE a1 alice 10 x",
        "CREATE a2 alice 30 x",
        "CREATE b1 bob 40 x",
        "CREATE c1 carol 40 x",
        "REMOVE b1",
        "REPORT top=4",
        "REPORT",
        "EXIT",
    ], "Owner aggregation, deletion exclusion and rank ties."))
    entries.append(case("08_func_restore_chain", "functional", [
        "CREATE hist alice 10 draft",
        "EDIT hist 90 alice",
        "EDIT hist 50 bob",
        "RESTORE hist 1",
        "EDIT hist 5 carol",
        "RESTORE hist 2",
        "REPORT id=hist",
        "FILTER sort=version order=desc",
        "EXIT",
    ], "Chained snapshots, rollback and revision growth."))
    entries.append(case("09_func_report_history", "functional", [
        "CREATE r1 alice 300 work",
        "CREATE r2 bob 0 empty",
        "EDIT r1 200 alice",
        "SHARE r1 zed",
        "REMOVE r2",
        "RESTORE r2 1",
        "REPORT id=r1",
        "REPORT id=r2",
        "REPORT top=2",
        "EXIT",
    ], "History rendering, empty notes and targeted reports."))
    entries.append(case("10_func_cross_command_state", "functional", [
        "CREATE c1 alice 4 work",
        "CREATE c2 carol 16 work",
        "SHARE c1 bob",
        "EDIT c2 -6 carol",
        "REMOVE c1",
        "FILTER tag=work",
        "RESTORE c1 1",
        "SHARE c1 dave",
        "REPORT",
        "EXIT",
    ], "Cross-command state where restore revives a tombstone."))
    return entries


def boundary_cases():
    entries = []
    entries.append(case("11_edge_empty", "boundary", [
        "",
        "REPORT",
        "FILTER owner=nobody",
        "CREATE zero alice 0 blank",
        "FILTER min_words=0",
        "REPORT id=zero",
        "EDIT zero 0 alice",
        "EXIT",
    ], "Blank input, empty repository and zero-word note."))
    entries.append(case("12_edge_thresholds", "boundary", [
        "CREATE s100 alice 100 small",
        "CREATE s101 bob 101 small",
        "CREATE m1000 carol 1000 medium",
        "CREATE m1001 dave 1001 medium",
        "FILTER tag=small sort=words order=asc",
        "FILTER min_words=100 tag=small",
        "FILTER min_words=101 tag=medium",
        "FILTER min_words=1001",
        "REPORT",
        "EXIT",
    ], "Exact 100/101 and 1000/1001 threshold sweeps."))
    entries.append(case("13_edge_zero_neg_extremes", "boundary", [
        "CREATE max alice 1000000000 huge",
        "EDIT max -1000000000 alice",
        "CREATE tiny bob 0 tiny",
        "EDIT tiny -1 bob",
        "EDIT max 1000000001 alice",
        "CREATE over carol 1000000001 huge",
        "RESTORE tiny 1",
        "FILTER sort=words order=asc",
        "EXIT",
    ], "Non-negative extremes and overflow rejection."))
    entries.append(case("14_edge_single_and_ties", "boundary", [
        "CREATE one alice 50 solo",
        "REPORT id=one",
        "CREATE two bob 50 pair",
        "CREATE three carol 50 pair",
        "FILTER sort=id order=desc",
        "FILTER sort=id order=asc top=1",
        "REPORT top=3",
        "EXIT",
    ], "Single-note reports and equal-value tie breaks."))
    return entries


def control_cases():
    entries = []
    entries.append(case("15_cf_early_exits", "control_flow", [
        "CREATE before alice 9 work",
        "FILTER tag=work",
        "EXIT",
        "CREATE after bob 9 work",
        "REPORT",
        "EXIT trailing",
        "BOGUS command",
    ], "EXIT short-circuits all later input."))
    entries.append(case("16_cf_loop_continue_break", "control_flow", [
        "",
        "CREATE k1 alice 5 work",
        "BOGUS ignored",
        "CREATE k1 bob 6 work",
        "CREATE k2 alice 7 home",
        "",
        "FILTER sort=words order=desc top=1",
        "FILTER sort=words order=asc top=0",
        "REMOVE k1",
        "FILTER",
        "FILTER owner=alice min_words=5 top=1",
        "QUIT",
    ], "Blank lines, guards, continue recovery and short-circuit filters."))
    return entries


def error_cases():
    entries = []
    entries.append(case("17_err_syntax_args", "error_handling", [
        "CREATE",
        "CREATE a b c",
        "CREATE e1 alice -1 tag",
        "CREATE e1 alice 5 bad!",
        "EDIT e1 x alice",
        "SHARE e1",
        "REMOVE",
        "RESTORE e1 nope",
        "FILTER owner=",
        "FILTER sort=title",
        "FILTER top=0",
        "REPORT id=e1 top=2",
        "REPORT extra",
        "CREATE ok alice 5 work",
        "EDIT ok 1 alice",
        "EXIT",
    ], "Syntax, type, range and option errors followed by recovery."))
    entries.append(case("18_err_domain_recovery", "error_handling", [
        "EDIT ghost 1 alice",
        "REMOVE ghost",
        "RESTORE ghost 1",
        "CREATE dup alice 4 work",
        "CREATE dup bob 3 work",
        "SHARE dup bob",
        "SHARE dup bob",
        "RESTORE dup 1",
        "EDIT dup -9 bob",
        "REMOVE dup",
        "RESTORE dup 1",
        "REPORT id=dup",
        "EDIT dup 2 carol",
        "EXIT",
    ], "Domain errors interleaved with valid recovery paths."))
    return entries


def build_stress(limit=640):
    notes = {}
    lines = []
    for index in range(120):
        note_id = "n%03d" % index
        owner = OWNERS[index % len(OWNERS)]
        tag = TAGS[index % len(TAGS)]
        words = RNG.randint(0, 1500)
        notes[note_id] = {"words": words, "version": 1,
                          "active": True, "collabs": []}
        lines.append("CREATE %s %s %d %s" % (note_id, owner, words, tag))
    ids = sorted(notes)
    for _ in range(120):
        note_id = RNG.choice(ids)
        note = notes[note_id]
        delta = RNG.randint(-250, 250)
        if delta == 0:
            delta = 1
        target = note["words"] + delta
        if target < 0:
            delta = -note["words"]
        if not note["active"]:
            continue
        note["words"] += delta
        note["version"] += 1
        lines.append("EDIT %s %d %s" % (note_id, delta, RNG.choice(OWNERS)))
    for _ in range(60):
        note_id = RNG.choice(ids)
        note = notes[note_id]
        actor = "collab%d" % RNG.randint(0, 5)
        if actor in note["collabs"]:
            actor = "extra"
        note["collabs"].append(actor)
        lines.append("SHARE %s %s" % (note_id, actor))
    sorts = ["words", "id", "version"]
    for _ in range(100):
        query = "FILTER sort=%s order=%s" % (
            RNG.choice(sorts), RNG.choice(["asc", "desc"]))
        if RNG.random() < 0.45:
            query += " tag=" + RNG.choice(TAGS)
        if RNG.random() < 0.35:
            query += " owner=" + RNG.choice(OWNERS)
        if RNG.random() < 0.30:
            query += " min_words=%d" % RNG.randint(0, 800)
        if RNG.random() < 0.40:
            query += " top=%d" % RNG.randint(1, 10)
        lines.append(query)
    for _ in range(80):
        lines.append("REPORT top=%d" % RNG.randint(1, 6))
    for _ in range(60):
        note_id = RNG.choice(ids)
        if notes[note_id]["active"]:
            notes[note_id]["active"] = False
            lines.append("REMOVE " + note_id)
    for _ in range(60):
        note_id = RNG.choice(ids)
        note = notes[note_id]
        if note["version"] > 1:
            target = RNG.randint(1, note["version"] - 1)
            note["version"] += 1
            note["active"] = True
            lines.append("RESTORE %s %d" % (note_id, target))
    for _ in range(40):
        lines.append("REPORT id=" + RNG.choice(ids))
    lines.append("REPORT")
    lines.append("EXIT")
    return lines[:limit] + ["EXIT"]


def stress_cases():
    lines = build_stress()
    entries = [case("19_stress_scale", "stress", lines,
                    "640 deterministic operations over 120 notes.")]
    churn = []
    for index in range(12):
        churn.append("CREATE c%02d %s %d %s" % (
            index, OWNERS[index % 6], RNG.randint(0, 900), TAGS[index % 5]))
    for cycle in range(70):
        target = "c%02d" % (cycle % 12)
        churn.append("EDIT %s %d actor%d" % (
            target, RNG.choice([-30, -7, 1, 9, 45]), cycle % 4))
        churn.append("SHARE %s guest%d" % (target, cycle % 7))
        if cycle % 3 == 0:
            churn.append("REMOVE " + target)
        if cycle % 4 == 0:
            churn.append("RESTORE %s %d" % (target, 1 + cycle % 4))
        churn.append("FILTER owner=%s sort=version order=%s top=3" % (
            RNG.choice(OWNERS), RNG.choice(["asc", "desc"])))
        churn.append("REPORT id=" + target)
    churn.extend(["REPORT", "FILTER", "EXIT"])
    entries.append(case("20_stress_adversarial_churn", "stress", churn,
                        "Interleaved create/edit/share/remove/restore/query churn."))
    return entries


def main():
    entries = basic_cases() + functional_cases() + boundary_cases()
    entries += control_cases() + error_cases() + stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p339_notesync",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
