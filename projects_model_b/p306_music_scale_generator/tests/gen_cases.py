"""Generate the deterministic 20-case protocol suite and its manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
SCALES = ("major", "minor", "dorian", "pentatonic", "blues", "chromatic")
NOTES = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")


def random_scale() -> str:
    return RNG.choice(SCALES)


def random_note() -> str:
    return RNG.choice(NOTES)


def build_cases():
    """Return (id, tag, lines, description) tuples in canonical order."""
    cases = []
    cases.append(("01_smoke_basic", "smoke", [
        "CREATE id=alpha root=C scale=major tempo=90",
        "CREATE id=beta root=G scale=pentatonic",
        "INSPECT id=alpha",
        "FILTER scale=major",
        "EXIT",
    ], "Basic create, inspect and filter flow."))
    cases.append(("02_smoke_workflow", "smoke", [
        "CREATE id=theme root=A scale=minor tempo=140",
        "TRANSPOSE id=theme by=3",
        "INSPECT id=theme",
        "CREATE id=layer root=2 scale=blues tempo=80",
        "FILTER root=2",
        "LEADERBOARD scale=minor",
        "ROLLBACK steps=1",
        "FILTER",
        "REMOVE id=theme",
        "ROLLBACK steps=2",
        "EXIT",
    ], "Stateful workflow with transpose, query and rollback."))
    lines = []
    for index, scale in enumerate(SCALES):
        lines.append("CREATE id=cat{} root={} scale={} tempo={}".format(
            index, NOTES[(index * 3) % 12], scale, 70 + index * 25))
    lines.extend(["FILTER", "LEADERBOARD limit=20", "INSPECT id=cat0", "EXIT"])
    cases.append(("03_func_create_catalog", "functional", lines,
                  "Every supported scale is registered and enumerated."))
    cases.append(("04_func_transpose_wrap", "functional", [
        "CREATE id=wrap0 root=B scale=major",
        "CREATE id=wrap1 root=0 scale=chromatic tempo=240",
        "CREATE id=wrap2 root=F# scale=minor",
        "TRANSPOSE id=wrap0 by=13",
        "TRANSPOSE id=wrap1 by=-24",
        "TRANSPOSE id=wrap2 by=24",
        "TRANSPOSE id=wrap1 by=-1",
        "INSPECT id=wrap0",
        "INSPECT id=wrap1",
        "LEADERBOARD limit=3",
        "EXIT",
    ], "Signed shifts wrap into one octave and accumulate."))
    cases.append(("05_func_filter_ranges", "functional", [
        "CREATE id=r0 root=C scale=major",
        "CREATE id=r1 root=C scale=minor tempo=90",
        "CREATE id=r2 root=D scale=blues tempo=110",
        "CREATE id=r3 root=11 scale=chromatic tempo=70",
        "FILTER root=C",
        "FILTER scale=major min_span=11 max_span=11",
        "FILTER min_span=8 max_span=9",
        "FILTER scale=blues root=2",
        "LEADERBOARD root=C limit=5",
        "EXIT",
    ], "Predicates combine scale, root and inclusive span ranges."))
    cases.append(("06_func_leaderboard_order", "functional", [
        "CREATE id=tie_a root=C scale=major tempo=100",
        "CREATE id=tie_b root=D scale=major tempo=100",
        "CREATE id=tie_c root=E scale=major tempo=100",
        "CREATE id=top root=G scale=chromatic tempo=240",
        "CREATE id=low root=A scale=pentatonic tempo=40",
        "LEADERBOARD limit=20",
        "LEADERBOARD scale=major limit=2",
        "FILTER scale=major",
        "EXIT",
    ], "Score ordering and ascending ID tie-breaks are explicit."))
    cases.append(("07_func_remove_lookup", "functional", [
        "CREATE id=keep root=C scale=dorian tempo=120",
        "CREATE id=drop root=F scale=pentatonic tempo=60",
        "CREATE id=also root=A scale=blues tempo=200",
        "REMOVE id=drop",
        "FILTER",
        "INSPECT id=keep",
        "REMOVE id=also",
        "LEADERBOARD",
        "EXIT",
    ], "Removal updates indexes and aggregate reports."))
    cases.append(("08_func_rollback_chain", "functional", [
        "CREATE id=base root=C scale=major",
        "TRANSPOSE id=base by=2",
        "TRANSPOSE id=base by=3",
        "CREATE id=guest root=G scale=minor tempo=180",
        "REMOVE id=base",
        "FILTER",
        "ROLLBACK steps=2",
        "INSPECT id=base",
        "FILTER",
        "ROLLBACK steps=3",
        "FILTER",
        "LEADERBOARD",
        "EXIT",
    ], "Multi-step rollback replays pre-images in reverse order."))
    lines = []
    for index, scale in enumerate(SCALES):
        lines.append("CREATE id=note{} root={} scale={} tempo={}".format(
            index, index, scale, 40 + index * 40))
        lines.append("INSPECT id=note{}".format(index))
    lines.extend(["FILTER min_span=0 max_span=11", "EXIT"])
    cases.append(("09_func_inspect_notes", "functional", lines,
                  "Inspection exposes pitch classes for every scale recipe."))
    cases.append(("10_func_cross_command", "functional", [
        "CREATE id=x root=3 scale=dorian tempo=150",
        "FILTER min_span=10",
        "INSPECT id=x",
        "TRANSPOSE id=x by=-5",
        "LEADERBOARD limit=1",
        "CREATE id=y root=8 scale=chromatic tempo=90",
        "FILTER root=8",
        "REMOVE id=x",
        "ROLLBACK steps=2",
        "INSPECT id=y",
        "EXIT",
    ], "Cross-command state remains coherent through mixed operations."))
    cases.append(("11_edge_empty", "boundary", [
        "",
        "   ",
        "\t",
        "FILTER",
        "LEADERBOARD limit=1",
        "LEADERBOARD limit=20",
        "INSPECT id=missing",
        "ROLLBACK steps=0",
        "FILTER min_span=0 max_span=0",
        "EXIT",
    ], "Empty registry queries are successful; missing IDs are not."))
    cases.append(("12_edge_thresholds", "boundary", [
        "CREATE id=lo root=C scale=pentatonic tempo=40",
        "CREATE id=hi root=C scale=major tempo=240",
        "CREATE id=badlow root=C scale=minor tempo=39",
        "CREATE id=badhigh root=C scale=minor tempo=241",
        "FILTER min_span=9 max_span=9",
        "FILTER min_span=11 max_span=10",
        "FILTER min_span=10 max_span=10",
        "LEADERBOARD limit=1",
        "LEADERBOARD limit=20",
        "LEADERBOARD limit=0",
        "LEADERBOARD limit=21",
        "EXIT",
    ], "Inclusive boundaries and just-outside values are swept exactly."))
    cases.append(("13_edge_zero_neg_extremes", "boundary", [
        "CREATE id=zero root=0 scale=chromatic tempo=40",
        "CREATE id=eleven root=11 scale=major tempo=240",
        "CREATE id=wrapped root=B scale=minor tempo=100",
        "TRANSPOSE id=zero by=-24",
        "TRANSPOSE id=eleven by=24",
        "TRANSPOSE id=wrapped by=-12",
        "FILTER min_span=0 max_span=0",
        "FILTER root=0",
        "INSPECT id=zero",
        "LEADERBOARD limit=3",
        "EXIT",
    ], "Zero, negative and wrap-edge shifts exercise exact arithmetic."))
    cases.append(("14_edge_single_and_ties", "boundary", [
        "CREATE id=only root=6 scale=major tempo=123",
        "FILTER",
        "INSPECT id=only",
        "LEADERBOARD limit=20",
        "CREATE id=a_tie root=0 scale=major tempo=123",
        "CREATE id=b_tie root=1 scale=major tempo=123",
        "LEADERBOARD scale=major limit=20",
        "FILTER scale=major",
        "EXIT",
    ], "A singleton report and exact score ties use deterministic order."))
    cases.append(("15_cf_early_exits", "control_flow", [
        "CREATE id=before root=C scale=major",
        "INSPECT id=before",
        "EXIT ignored=yes",
        "CREATE id=after root=D scale=minor",
        "BOGUS",
    ], "EXIT stops immediate processing and trailing lines are ignored."))
    cases.append(("16_cf_loop_continue_break", "control_flow", [
        "",
        "   CREATE   id=spaced   root=E   scale=minor  tempo=130 ",
        "BROKEN extra",
        "FILTER",
        "CREATE id=second root=9 scale=pentatonic",
        "CREATE",
        "LEADERBOARD limit=2",
        "NOPE a=1 b=2",
        "\t",
        "INSPECT id=second",
        "REMOVE id=unknown",
        "FILTER root=9",
        "QUIT",
        "CREATE id=dead root=C scale=blues",
    ], "Blank and failing lines are skipped while the loop continues."))
    cases.append(("17_err_syntax_args", "error_handling", [
        "CREATE root=C scale=major",
        "CREATE id=e1 root=C scale=major extra=1",
        "CREATE id=e2 id=e3 root=C scale=major",
        "CREATE id=e4 root=C scale=major tempo=fast",
        "CREATE id=e5 root=C scale=major tempo=100 junk",
        "UNKNOWN id=e6",
        "FILTER min_span=x",
        "TRANSPOSE id=e6 by=1.5",
        "CREATE id=valid root=C scale=major",
        "FILTER",
        "EXIT",
    ], "Malformed syntax and argument types recover to a valid command."))
    cases.append(("18_err_domain_recovery", "error_handling", [
        "CREATE id=good root=C scale=major tempo=100",
        "CREATE id=good root=D scale=minor",
        "CREATE id=badscale root=C scale=harmonic",
        "CREATE id=badroot root=H scale=major",
        "CREATE id=badrange root=C scale=major tempo=500",
        "TRANSPOSE id=missing by=1",
        "REMOVE id=missing",
        "ROLLBACK steps=9",
        "FILTER scale=unknown",
        "LEADERBOARD limit=99",
        "INSPECT id=good",
        "TRANSPOSE id=good by=5",
        "FILTER",
        "ROLLBACK steps=1",
        "EXIT",
    ], "Domain and history failures leave prior state intact."))
    stress = []
    created = []
    for index in range(260):
        entity_id = "s{:03d}".format(index)
        stress.append("CREATE id={} root={} scale={} tempo={}".format(
            entity_id, RNG.randrange(12), random_scale(), RNG.randrange(40, 241)))
        created.append(entity_id)
    for _ in range(140):
        stress.append("TRANSPOSE id={} by={}".format(RNG.choice(created), RNG.randrange(-12, 13)))
    for _ in range(70):
        stress.append("FILTER scale={} min_span={} max_span={}".format(
            random_scale(), RNG.randrange(0, 8), RNG.randrange(4, 12)))
    for _ in range(70):
        stress.append("INSPECT id={}".format(RNG.choice(created)))
    for _ in range(60):
        stress.append("LEADERBOARD scale={} limit={}".format(random_scale(), RNG.randrange(1, 21)))
    for _ in range(50):
        stress.append("ROLLBACK steps={}".format(RNG.randrange(0, 8)))
    stress = stress[:650]
    stress.append("EXIT")
    cases.append(("19_stress_scale", "stress", stress,
                  "650 deterministic broad-scale commands exercise all services."))
    churn = []
    active = []
    for index in range(75):
        entity_id = "c{:03d}".format(index)
        active.append(entity_id)
        churn.append("CREATE id={} root={} scale={} tempo={}".format(
            entity_id, RNG.randrange(12), random_scale(), RNG.randrange(40, 241)))
        churn.append("TRANSPOSE id={} by={}".format(entity_id, RNG.randrange(-12, 13)))
        churn.append("INSPECT id={}".format(entity_id))
        churn.append("LEADERBOARD limit={}".format(RNG.randrange(1, 8)))
        churn.append("REMOVE id={}".format(entity_id))
        churn.append("ROLLBACK steps=2")
        if index % 3 == 0:
            churn.append("TRANSPOSE id={} by={}".format(RNG.choice(active), 1))
            churn.append("FILTER min_span=9 max_span=11")
    churn = churn[:620]
    churn.append("EXIT")
    cases.append(("20_stress_adversarial_churn", "stress", churn,
                  "Interleaved create, inspect, rank, remove and rollback churn."))
    return cases


def main() -> None:
    """Write every input case and the machine-readable manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, lines, description in build_cases():
        path = CASES_DIR / (case_id + ".in")
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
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
        "task_id": "p306_music_scale_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(manifest_cases)))


if __name__ == "__main__":
    main()
