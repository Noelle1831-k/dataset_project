"""Generate deterministic semantic-preservation cases (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
CASES_RECORDS = []


def emit(case_id, tag, lines, description):
    """Write one input case and register its manifest entry."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES_RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def main():
    """Build all twenty cases across the six required tags."""
    emit("01_smoke_basic", "smoke", [
        "CREATE base 640 480 128",
        "PATTERN base dots 4 70 3366CC",
        "INSPECT base",
        "REPORT",
        "EXIT",
    ], "create, pattern, inspect and report")

    emit("02_smoke_workflow", "smoke", [
        "CREATE photoa 800 600 90",
        "PATTERN photoa stripes 8 60 FFAA00",
        "SHAPE photoa circle 12 15 8",
        "SHAPE photoa star 100 200 16",
        "FILTER 0 255",
        "ROLLBACK 1",
        "REPORT",
        "QUIT",
    ], "workflow with shape, filter and undo")

    emit("03_func_create_pattern", "functional", [
        "CREATE c1 300 200 40",
        "PATTERN c1 grid 3 55 112233",
        "INSPECT c1",
        "CREATE c2 10 10 200",
        "PATTERN c2 waves 16 100 FFFFFF",
        "REPORT",
        "EXIT",
    ], "pattern attachment and style scoring")

    emit("04_func_shapes", "functional", [
        "CREATE frame 1280 720 210",
        "PATTERN frame chevron 6 35 00FF88",
        "SHAPE frame circle 0 0 1",
        "SHAPE frame square 1279 719 64",
        "SHAPE frame triangle 20 40 12",
        "SHAPE frame star 600 300 32",
        "INSPECT frame",
        "REPORT",
        "EXIT",
    ], "all shape kinds and coordinate boundaries")

    emit("05_func_filter_order", "functional", [
        "CREATE low 100 100 10",
        "PATTERN low dots 2 20 111111",
        "CREATE mid 100 100 100",
        "PATTERN mid waves 10 90 AABBCC",
        "CREATE high 100 100 240",
        "PATTERN high stripes 4 50 DDEEFF",
        "CREATE blank 100 100 120",
        "FILTER 100 240",
        "FILTER 10 10",
        "EXIT",
    ], "score-descending filter order and unpatterned rows")

    emit("06_func_inspect", "functional", [
        "CREATE detail 2048 1024 77",
        "PATTERN detail chevron 12 64 0A0B0C",
        "SHAPE detail triangle 2047 1023 2",
        "INSPECT detail",
        "ROLLBACK 1",
        "INSPECT detail",
        "EXIT",
    ], "inspect before and after a shape rollback")

    emit("07_func_rollback_chain", "functional", [
        "CREATE a 64 64 12",
        "PATTERN a dots 1 10 000000",
        "SHAPE a circle 1 1 1",
        "CREATE b 64 64 13",
        "PATTERN b grid 2 20 FFFFFF",
        "ROLLBACK 2",
        "REPORT",
        "ROLLBACK 99",
        "REPORT",
        "EXIT",
    ], "multi-step rollback and bounded replay")

    emit("08_func_rollback_boundary", "functional", [
        "ROLLBACK 1",
        "CREATE seed 32 32 0",
        "ROLLBACK 0",
        "ROLLBACK -1",
        "ROLLBACK 2",
        "INSPECT seed",
        "EXIT",
    ], "empty history, zero and negative undo requests")

    emit("09_func_report_ties", "functional", [
        "CREATE zed 50 50 30",
        "CREATE alpha 50 50 30",
        "CREATE mike 50 50 30",
        "CREATE beta 50 50 30",
        "PATTERN zed grid 4 40 123456",
        "PATTERN alpha grid 4 40 123456",
        "PATTERN mike grid 4 40 123456",
        "PATTERN beta grid 4 40 123456",
        "REPORT",
        "FILTER 30 30",
        "EXIT",
    ], "score ties resolved by ascending id")

    emit("10_func_pattern_replace", "functional", [
        "CREATE swap 90 60 150",
        "PATTERN swap dots 2 30 000000",
        "INSPECT swap",
        "PATTERN swap waves 8 80 FFFFFF",
        "INSPECT swap",
        "SHAPE swap square 10 10 5",
        "ROLLBACK 1",
        "INSPECT swap",
        "EXIT",
    ], "pattern replacement and selective undo")

    emit("11_edge_empty", "boundary", [
        "",
        "   ",
        "REPORT",
        "FILTER 0 255",
        "FILTER 255 0",
        "INSPECT nobody",
        "EXIT",
    ], "empty registry, blank lines and inverted filter")

    emit("12_edge_thresholds", "boundary", [
        "CREATE t0 1 1 0",
        "CREATE t1 1 1 1",
        "CREATE t254 1 1 254",
        "CREATE t255 1 1 255",
        "PATTERN t0 dots 1 0 000000",
        "PATTERN t1 waves 1 100 FFFFFF",
        "PATTERN t254 grids 1 50 111111",
        "PATTERN t255 chevron 16 100 ABCDEF",
        "FILTER 1 254",
        "FILTER 0 0",
        "FILTER 255 255",
        "FILTER 0 256",
        "EXIT",
    ], "exact inclusive tone thresholds and bad branches")

    emit("13_edge_zero_neg_extremes", "boundary", [
        "CREATE zero 0 10 50",
        "CREATE giant 4096 4096 255",
        "CREATE neg -1 10 20",
        "CREATE tone_hi 1 1 256",
        "CREATE tone_lo 1 1 0",
        "PATTERN giant grid 16 100 000000",
        "PATTERN tone_lo dots 1 0 FFFFFF",
        "PATTERN tone_hi circle 1 1 000000",
        "PATTERN giant grid 0 50 123456",
        "PATTERN giant grid 17 101 123456",
        "FILTER 0 0",
        "REPORT",
        "EXIT",
    ], "zero, negative and maximum bounds")

    emit("14_edge_single_and_ties", "boundary", [
        "CREATE solo 7 9 255",
        "PATTERN solo stripes 16 100 FFFFFF",
        "SHAPE solo star 6 8 64",
        "INSPECT solo",
        "FILTER 255 255",
        "REPORT",
        "ROLLBACK 3",
        "REPORT",
        "EXIT",
    ], "single entity, tied top slots and complete undo")

    emit("15_cf_early_exits", "control_flow", [
        "INSPECT ghost",
        "FILTER 10 5",
        "CREATE c1 10 10 5",
        "EXIT extra",
        "PATTERN c1 nope 2 30 123456",
        "PATTERN c1 dots 2 30 123456",
        "REPORT",
        "EXIT",
    ], "guard clauses, bad exit arity and recovery")

    emit("16_cf_loop_continue_break", "control_flow", [
        "CREATE loop 20 20 0",
        "SHAPE loop circle 0 0 1",
        "SHAPE loop circle 1 1 1",
        "SHAPE loop circle 2 2 1",
        "SHAPE loop circle 3 3 1",
        "SHAPE loop circle 4 4 1",
        "SHAPE loop circle 5 5 1",
        "SHAPE loop circle 6 6 1",
        "INSPECT loop",
        "ROLLBACK 3",
        "INSPECT loop",
        "FILTER 0 255",
        "QUIT",
        "REPORT",
    ], "looping shape accumulation and early QUIT")

    emit("17_err_syntax_args", "error_handling", [
        "CREATE",
        "create c1 10 10 1",
        "UNKNOWN command",
        "PATTERN c1",
        "FILTER 0",
        "FILTER 1 2 3",
        "INSPECT",
        "REPORT trailing",
        "SHAPE c1 circle 0 0",
        "EXIT now",
        "WHATEVER",
        "EXIT",
    ], "wrong arity, lowercase names and unknown commands")

    emit("18_err_domain_recovery", "error_handling", [
        "CREATE ok 100 100 10",
        "CREATE ok 100 100 20",
        "PATTERN missing dots 1 10 123456",
        "PATTERN ok diagonal 1 10 123456",
        "SHAPE ok hexagon 1 1 1",
        "PATTERN ok dots 1 10 12GG45",
        "PATTERN ok dots 1 10 12345G",
        "SHAPE ok square 100 0 4",
        "CREATE bad-id 10 10 1",
        "CREATE Bad 10 10 1",
        "CREATE big 5000 10 1",
        "PATTERN ok waves 8 80 A1B2C3",
        "SHAPE ok star 99 99 8",
        "INSPECT ok",
        "EXIT",
    ], "domain failures followed by valid recovery")

    rng = random.Random(7777)
    styles = ["dots", "stripes", "grid", "waves", "chevron"]
    kinds = ["circle", "square", "triangle", "star"]
    colors = ["112233", "AABBCC", "FF00AA", "00FF88", "FFFFFF", "010203"]
    lines = []
    for idx in range(10):
        lines.append("CREATE c" + str(idx) + " " + str(40 + idx * 9) + " " + str(30 + idx * 7) + " " + str(idx * 25))
    for _ in range(550):
        pick = rng.randrange(10)
        action = rng.randrange(10)
        if action < 3:
            lines.append("PATTERN c" + str(pick) + " " + rng.choice(styles) + " " + str(rng.randint(1, 16)) + " " + str(rng.randint(0, 100)) + " " + rng.choice(colors))
        elif action < 6:
            lines.append("SHAPE c" + str(pick) + " " + rng.choice(kinds) + " " + str(rng.randint(0, 100)) + " " + str(rng.randint(0, 80)) + " " + str(rng.randint(1, 20)))
        elif action == 6:
            low = rng.randint(0, 200)
            lines.append("FILTER " + str(low) + " " + str(low + rng.randint(0, 55)))
        elif action == 7:
            lines.append("INSPECT c" + str(pick))
        elif action == 8:
            lines.append("ROLLBACK " + str(rng.randint(1, 4)))
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    emit("19_stress_scale", "stress", lines, "large deterministic mixed workload")

    lines = []
    for idx in range(6):
        lines.append("CREATE m" + str(idx) + " 64 48 " + str(20 + idx * 30))
    for step in range(235):
        slot = step % 6
        action = rng.randrange(8)
        if action == 0:
            lines.append("CREATE n" + str(step) + " 12 12 " + str(step % 256))
        elif action == 1:
            lines.append("PATTERN m" + str(slot) + " " + rng.choice(styles) + " " + str(rng.randint(1, 16)) + " " + str(rng.randint(0, 100)) + " " + rng.choice(colors))
        elif action == 2:
            lines.append("SHAPE m" + str(slot) + " " + rng.choice(kinds) + " " + str(rng.randint(0, 63)) + " " + str(rng.randint(0, 47)) + " " + str(rng.randint(1, 10)))
        elif action == 3:
            lines.append("ROLLBACK " + str(rng.randint(1, 3)))
        elif action == 4:
            lines.append("INSPECT m" + str(slot))
        elif action == 5:
            low = rng.randint(0, 100)
            high = rng.randint(100, 255)
            lines.append("FILTER " + str(low) + " " + str(high))
        elif action == 6:
            lines.append("CREATE m0 1 1 1")
        else:
            lines.append("REPORT")
    lines.append("ROLLBACK 12")
    lines.append("REPORT")
    lines.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", lines, "interleaved create, update, remove-by-undo and query cycles")

    manifest = {
        "schema_version": "2.0",
        "task_id": "p386_photo_background_pattern_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_RECORDS,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
