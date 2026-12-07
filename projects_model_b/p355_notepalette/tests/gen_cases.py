"""Generate deterministic NotePalette protocol cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CATS = ("warm", "cool", "pastel", "neutral", "vivid")
LAYOUTS = ("grid", "row", "mosaic")
ROLES = ("base", "accent", "neutral")


def create(pid, name, cat, layout):
    return "CREATE id=%s name=%s category=%s layout=%s" % (pid, name, cat, layout)


def add(pid, token, role, note):
    return "ADD id=%s hex=%s role=%s note=%s" % (pid, token, role, note)


def hexcolor():
    return "%02X%02X%02X" % (RNG.randrange(256), RNG.randrange(256), RNG.randrange(256))


def stress_lines():
    lines = []
    ids = ["p%02d" % i for i in range(10)]
    for i, pid in enumerate(ids):
        lines.append(create(pid, "Note" + str(i), CATS[i % 5], LAYOUTS[i % 3]))
    for i in range(80):
        pid = ids[i % 10]
        lines.append(add(pid, hexcolor(), ROLES[i % 3], "n%d" % (i % 9)))
    ops = 0
    while len(lines) < 640:
        pid = ids[ops % 10]
        kind = ops % 10
        if kind <= 3:
            lines.append(add(pid, hexcolor(), ROLES[ops % 3], "s%d" % (ops % 12)))
        elif kind == 4:
            lines.append("UPDATE id=%s idx=%d field=hex value=%s" % (pid, ops % 9 + 1, hexcolor()))
        elif kind == 5:
            lines.append("REMOVE id=%s idx=%d" % (pid, ops % 8 + 1))
        elif kind == 6:
            lines.append("REORDER id=%s from=%d to=%d" % (pid, ops % 6 + 1, ops % 7 + 1))
        elif kind == 7:
            lines.append("ROLLBACK id=%s steps=%d" % (pid, ops % 3 + 1))
        elif kind == 8:
            lines.append("REPORT mode=detail id=%s" % pid)
        else:
            if ops % 20 == 9:
                lines.append("REPORT mode=filter category=%s sort=%s limit=3" % (
                    CATS[ops % 5], ("name", "count", "balance", "contrast")[ops % 4]))
            else:
                lines.append("REPORT mode=rank metric=%s limit=5" % (
                    ("count", "contrast", "balance")[ops % 3]))
        ops += 1
    return lines


def churn_lines():
    lines = []
    for i in range(8):
        lines.append(create("q%d" % i, "Q" + str(i), CATS[i % 5], LAYOUTS[i % 3]))
    for i in range(220):
        pid = "q%d" % (i % 8)
        kind = i % 9
        if kind == 0:
            lines.append(create("r%03d" % i, "R" + str(i), CATS[i % 5], LAYOUTS[i % 3]))
        elif kind == 1:
            lines.append(add(pid, hexcolor(), ROLES[i % 3], "c%d" % (i % 15)))
        elif kind == 2:
            lines.append("UPDATE id=%s idx=%d field=role value=%s" % (pid, i % 6 + 1, ROLES[i % 3]))
        elif kind == 3:
            lines.append("REMOVE id=%s idx=%d" % (pid, i % 5 + 1))
        elif kind == 4:
            lines.append("REORDER id=%s from=%d to=%d" % (pid, i % 4 + 1, i % 3 + 1))
        elif kind == 5:
            lines.append("ROLLBACK id=%s steps=%d" % (pid, i % 3 + 1))
        elif kind == 6:
            lines.append("REPORT mode=detail id=%s" % pid)
        elif kind == 7:
            lines.append("REPORT mode=filter category=%s sort=count limit=4" % CATS[i % 5])
        else:
            lines.append("REPORT mode=rank metric=balance limit=6")
    return lines


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Basic create, append and report cycle.", [
        create("sun", "Solar", "warm", "grid"),
        add("sun", "FFAA00", "base", "dawn"),
        add("sun", "FF5500", "accent", "ember"),
        "REPORT mode=detail id=sun", "REPORT mode=rank metric=count limit=3", "EXIT"]))
    cases.append(("02_smoke_workflow", "smoke", "Two palettes with reorder, rollback and filtering.", [
        create("aur", "Aurora", "cool", "row"), add("aur", "00AAFF", "base", "sky"),
        add("aur", "7733CC", "accent", "dusk"), add("aur", "CCEEFF", "neutral", "mist"),
        create("moss", "Moss", "neutral", "mosaic"), add("moss", "335533", "base", "leaf"),
        "REORDER id=aur from=3 to=1", "UPDATE id=aur idx=2 field=note value=night",
        "ROLLBACK id=aur steps=2", "REPORT mode=filter category=cool sort=name limit=3",
        "REPORT mode=detail id=aur", "QUIT"]))
    lines = []
    for i, cat in enumerate(CATS):
        lines.append(create("c" + str(i), "Choice" + str(i), cat, LAYOUTS[i % 3]))
        lines.append(add("c" + str(i), "112233", ROLES[i % 3], "tag" + str(i)))
    lines += ["REPORT mode=filter category=all sort=name limit=20",
              "REPORT mode=rank metric=count limit=6", "EXIT"]
    cases.append(("03_func_create_choices", "functional", "All categories and layouts are accepted.", lines))
    cases.append(("04_func_swatch_cycle", "functional", "Add every role including a default note.", [
        create("mix", "Mixture", "vivid", "grid"), add("mix", "FF0000", "base", "red"),
        add("mix", "00FF00", "accent", "green"), add("mix", "0000FF", "neutral", "-"),
        "ADD id=mix hex=FFFFFF role=base", "REPORT mode=detail id=mix",
        "REPORT mode=rank metric=contrast limit=2", "EXIT"]))
    cases.append(("05_func_update_fields", "functional", "Update hex, role and note independently.", [
        create("up", "Updater", "pastel", "row"), add("up", "AABBCC", "base", "first"),
        "UPDATE id=up idx=1 field=hex value=010203",
        "UPDATE id=up idx=1 field=role value=accent",
        "UPDATE id=up idx=1 field=note value=revised",
        "REPORT mode=detail id=up", "ROLLBACK id=up steps=2",
        "REPORT mode=detail id=up", "EXIT"]))
    cases.append(("06_func_reorder_remove", "functional", "Move swatches and remove by stable index.", [
        create("ord", "Order", "warm", "mosaic"),
        add("ord", "FF0000", "base", "a"), add("ord", "00FF00", "base", "b"),
        add("ord", "0000FF", "base", "c"), add("ord", "FFFF00", "base", "d"),
        "REORDER id=ord from=1 to=4", "REORDER id=ord from=2 to=1",
        "REMOVE id=ord idx=3", "REPORT mode=detail id=ord",
        "ROLLBACK id=ord steps=3", "REPORT mode=detail id=ord", "EXIT"]))
    cases.append(("07_func_rollback_chain", "functional", "Rollback exact and partial mutation chains.", [
        create("rb", "Rewind", "cool", "grid"), add("rb", "101010", "base", "one"),
        add("rb", "202020", "base", "two"), add("rb", "303030", "base", "three"),
        "UPDATE id=rb idx=2 field=note value=changed", "REMOVE id=rb idx=1",
        "ROLLBACK id=rb steps=2", "REPORT mode=detail id=rb",
        "ROLLBACK id=rb steps=1", "ADD id=rb hex=ABCDEF role=neutral note=new",
        "REPORT mode=rank metric=balance limit=2", "EXIT"]))
    cases.append(("08_func_detail_sort", "functional", "Hue ordering uses luminance and hex tie-breaks.", [
        create("hue", "HueSort", "vivid", "row"),
        add("hue", "FFFFFF", "base", "white"), add("hue", "000000", "base", "black"),
        add("hue", "FF0000", "base", "red"), add("hue", "00FF00", "base", "green"),
        add("hue", "0000FF", "base", "blue"), add("hue", "FF00FF", "base", "magenta"),
        "REPORT mode=detail id=hue", "EXIT"]))
    cases.append(("09_func_filter_sort", "functional", "Filter and order by count, balance and contrast.", [
        create("f1", "Alpha", "warm", "grid"), create("f2", "Beta", "warm", "row"),
        create("f3", "Gamma", "cool", "mosaic"),
        add("f1", "AA0000", "base", "a"), add("f1", "DD8800", "accent", "b"),
        add("f2", "FFFFFF", "neutral", "c"), add("f3", "0000AA", "base", "d"),
        add("f3", "00CCFF", "accent", "e"), add("f3", "001122", "neutral", "f"),
        "REPORT mode=filter category=warm sort=count limit=2",
        "REPORT mode=filter category=all sort=balance limit=3",
        "REPORT mode=filter category=all sort=contrast limit=3", "EXIT"]))
    cases.append(("10_func_rank_ties", "functional", "Leaderboard metric ordering with id ties.", [
        create("t2", "TieTwo", "neutral", "grid"), create("t1", "TieOne", "neutral", "row"),
        add("t2", "123456", "base", "a"), add("t1", "654321", "base", "b"),
        "REPORT mode=rank metric=count limit=5",
        "REPORT mode=rank metric=contrast limit=5",
        "REPORT mode=rank metric=balance limit=1", "EXIT"]))
    cases.append(("11_edge_empty", "boundary", "Empty palettes and empty leaderboards.", [
        create("void", "Void", "neutral", "grid"),
        "REPORT mode=detail id=void",
        "REPORT mode=filter category=vivid sort=name limit=5",
        "REPORT mode=rank metric=balance limit=20",
        "ADD id=void hex=000000 role=neutral note=zero",
        "REPORT mode=detail id=void", "EXIT"]))
    lines = [create("lim", "Limit", "pastel", "grid")]
    for i in range(32):
        lines.append(add("lim", "%02X%02X%02X" % (i, 255 - i, (i * 3) % 256),
                         ROLES[i % 3], "p%d" % i))
    lines += ["ADD id=lim hex=FFFFFF role=base note=overflow",
              "UPDATE id=lim idx=32 field=note value=last",
              "UPDATE id=lim idx=33 field=note value=over",
              "ROLLBACK id=lim steps=32", "REPORT mode=filter category=all sort=count limit=1",
              "REPORT mode=filter category=all sort=count limit=20",
              "REPORT mode=filter category=all sort=count limit=21", "EXIT"]
    cases.append(("12_edge_thresholds", "boundary", "Capacity, index and page-size boundaries.", lines))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero, negative, malformed and immense numbers.", [
        create("ext", "Extremes", "vivid", "grid"),
        add("ext", "000000", "base", "black"), add("ext", "FFFFFF", "neutral", "white"),
        add("ext", "7F7F7F", "accent", "gray"),
        "UPDATE id=ext idx=0 field=note value=zero",
        "UPDATE id=ext idx=-1 field=note value=negative",
        "REMOVE id=ext idx=999999999",
        "ADD id=ext hex=GGGGGG role=base note=badhex",
        "ADD id=ext hex=123456 role=base note=badrole",
        "REPORT mode=filter category=all sort=count limit=1", "EXIT"]))
    cases.append(("14_edge_single_and_ties", "boundary", "Single swatch, duplicate color and equal metrics.", [
        create("one", "Only", "neutral", "row"), add("one", "ABCDEF", "base", "solo"),
        add("one", "ABCDEF", "accent", "copy"),
        "UPDATE id=one idx=2 field=role value=base",
        "REPORT mode=detail id=one", "REPORT mode=rank metric=balance limit=3",
        "REPORT mode=filter category=neutral sort=balance limit=3", "EXIT"]))
    cases.append(("15_cf_early_exits", "control_flow", "Comments, blanks and a mid-stream QUIT.", [
        "# leading comment", "", create("go", "Go", "warm", "grid"),
        add("go", "FFAA00", "base", "run"), "QUIT",
        add("go", "000000", "base", "unreachable"), "EXIT"]))
    cases.append(("16_cf_recovery_alternation", "control_flow", "Interleaved guards, errors and valid work.", [
        "", "# alternating branch exercise", "REPORT mode=detail id=absent",
        create("cf", "Flow", "cool", "grid"), "BOGUS key=value",
        add("cf", "112233", "base", "a"), "UPDATE id=cf idx=9 field=note value=x",
        add("cf", "445566", "accent", "b"), "REORDER id=cf from=1 to=2",
        "REPORT mode=detail id=cf", "ROLLBACK id=cf steps=9", "REPORT mode=rank metric=count limit=1",
        "EXIT", "ADD id=cf hex=000000 role=base note=after"]))
    cases.append(("17_err_syntax_args", "error_handling", "Malformed tokens followed by valid recovery.", [
        "NOPE", "CREATE id=x name=y category=warm layout=grid extra=1",
        "CREATE id=x name=y category=alien layout=grid",
        "ADD id=x hex=12345 role=base note=n", "ADD id=x hex=123456 role=base note=n note=m",
        "CREATE id=x name=y category=warm", "UPDATE id=missing idx=1 field=note value=z",
        create("ok", "Okay", "warm", "grid"), add("ok", "123456", "base", "n"),
        "REPORT mode=detail id=ok", "EXIT"]))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain failures never prevent later valid commands.", [
        create("d", "Domain", "pastel", "row"), "CREATE id=d name=Again category=warm layout=grid",
        add("d", "000000", "base", "zero"), "REMOVE id=d idx=2",
        "UPDATE id=d idx=1 field=role value=wrong", "ROLLBACK id=d steps=0",
        "ROLLBACK id=d steps=2", "ADD id=d hex=FFFFFF role=neutral note=white",
        "REPORT mode=detail id=d", "REPORT mode=filter category=all sort=contrast limit=2",
        "REPORT mode=rank metric=count limit=2", "EXIT"]))
    cases.append(("19_stress_scale", "stress", "Layered palette churn over more than 600 commands.", stress_lines() + ["EXIT"]))
    cases.append(("20_stress_adversarial_churn", "stress", "Interleaved create/edit/remove/rollback/query cycles.", churn_lines() + ["EXIT"]))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p355_notepalette",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for cid, tag, desc, lines in build_cases():
        text = "\n".join(lines) + "\n"
        (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": cid, "tag": tag, "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": desc})
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
