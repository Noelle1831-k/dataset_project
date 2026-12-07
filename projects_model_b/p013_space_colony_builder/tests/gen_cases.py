#!/usr/bin/env python3
"""Generate the deterministic 20-case Model-B conformance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
PLANETS = ("luna", "mars", "europa")
KINDS = ("habitat", "farm", "extractor", "lab", "solar")
CASES.mkdir(parents=True, exist_ok=True)

manifest_cases = []


def emit(case_id, tag, lines, description):
    path = f"{case_id}.in"
    (CASES / path).write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest_cases.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{path}",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", [
    "FOUND alpha mars", "STATUS alpha", "RANK", "EXIT",
], "Create one colony, inspect it, and list the leaderboard.")

emit("02_smoke_workflow", "smoke", [
    "FOUND beta luna", "BUILD beta habitat", "BUILD beta farm",
    "ADVANCE beta 3", "STATUS beta", "RANK", "QUIT",
], "Exercise the core build-advance-report workflow.")

emit("03_func_upgrades", "functional", [
    "FOUND up mars", "BUILD up habitat", "BUILD up habitat", "BUILD up habitat",
    "STATUS up", "RANK",
], "Repeated construction upgrades one structure and raises capacity.")

emit("04_func_production", "functional", [
    "FOUND prod luna", "BUILD prod farm", "BUILD prod extractor",
    "BUILD prod lab", "BUILD prod solar", "ADVANCE prod 5", "STATUS prod",
], "All production structure types contribute distinct resources.")

emit("05_func_demolish", "functional", [
    "FOUND demo europa", "BUILD demo habitat", "BUILD demo habitat",
    "DEMOLISH demo habitat", "STATUS demo", "DEMOLISH demo habitat",
    "DEMOLISH demo habitat", "STATUS demo",
], "Demolish levels, refund inventory, and then report the empty structure slot.")

emit("06_func_undo", "functional", [
    "FOUND undo1 europa", "BUILD undo1 lab", "BUILD undo1 lab",
    "ADVANCE undo1 4", "UNDO undo1", "STATUS undo1",
    "UNDO undo1", "STATUS undo1",
], "Undo an advance and then an upgrade, checking exact restored state.")

emit("07_func_rank_sort", "functional", [
    "FOUND zeta luna", "FOUND beta mars", "FOUND alpha europa",
    "BUILD beta solar", "BUILD alpha farm", "RANK",
], "Leaderboard ordering with differing scores.")

emit("08_func_rollback_chain", "functional", [
    "FOUND chain mars", "BUILD chain solar", "BUILD chain extractor",
    "ADVANCE chain 6", "UNDO chain", "UNDO chain", "STATUS chain",
    "UNDO chain", "STATUS chain",
], "Three-deep snapshot rollback chain.")

emit("09_func_multicolony", "functional", [
    "FOUND a luna", "FOUND b mars", "BUILD a farm", "ADVANCE a 4",
    "BUILD b habitat", "ADVANCE b 2", "STATUS a", "STATUS b", "RANK",
], "Interleaved state across two independent colonies.")

emit("10_func_full_cycle", "functional", [
    "FOUND full europa", "BUILD full habitat", "BUILD full farm",
    "ADVANCE full 5", "DEMOLISH full farm", "RANK", "UNDO full",
    "STATUS full", "UNDO full", "STATUS full", "EXIT",
], "Use every stateful command in one coherent cycle.")

emit("11_edge_empty", "boundary", [
    "", "   ", "RANK", "STATUS ghost", "", "UNDO ghost", "RANK",
], "Empty input lines, an empty registry, and missing identifiers.")

emit("12_edge_thresholds", "boundary", [
    "FOUND cap luna", "ADVANCE cap 0", "ADVANCE cap 1",
    "ADVANCE cap 100", "ADVANCE cap 101", "STATUS cap",
    "FOUND max mars", "BUILD max solar", "ADVANCE max 30",
    "BUILD max solar", "BUILD max solar", "BUILD max solar",
    "BUILD max solar", "BUILD max solar", "STATUS max",
], "Tick bounds and the exact level-five MAX_LEVEL threshold.")

emit("13_edge_zero_neg_extremes", "boundary", [
    "FOUND zero luna", "ADVANCE zero 100", "STATUS zero",
    "ADVANCE zero -1", "ADVANCE zero +1", "STATUS zero",
    "BUILD zero habitat", "BUILD zero habitat", "STATUS zero",
], "Long resource exhaustion and signed/zero integer edges.")

emit("14_edge_single_and_ties", "boundary", [
    "FOUND solo mars", "RANK", "FOUND tie_a mars", "FOUND tie_b mars",
    "STATUS tie_a", "RANK", "BUILD tie_b solar", "RANK",
], "Single-colony summaries and identifier tie-breaking.")

emit("15_cf_early_exits", "control_flow", [
    "FOUND early luna", "STATUS early", "BUILD early farm",
    "EXIT", "STATUS should_not_run", "RANK",
], "EXIT short-circuits all following input.")

emit("16_cf_loop_continue_break", "control_flow", [
    "FOUND loop mars", "BUILD loop nope", "BUILD loop habitat",
    "ADVANCE loop zero", "ADVANCE loop 2", "WAT loop",
    "STATUS loop", "BUILD loop farm", "RANK",
    "UNDO loop", "STATUS loop", "QUIT trailing",
], "Invalid branches continue processing until an explicit QUIT guard.")

emit("17_err_syntax_args", "error_handling", [
    "FOUND", "FOUND onlyid", "FOUND 9bad luna", "BUILD", "BUILD alpha",
    "ADVANCE alpha xyz", "ADVANCE alpha 0", "STATUS", "UNDO",
    "RANK extra", "WHAT alpha", "FOUND recover mars", "STATUS recover",
], "Syntax, arity, identifier, and integer decoding errors followed by recovery.")

emit("18_err_domain_recovery", "error_handling", [
    "FOUND a pluto", "UNDO ghost", "FOUND a luna", "FOUND a mars",
    "BUILD a dome", "BUILD ghost farm", "BUILD a habitat",
    "BUILD a habitat", "BUILD a habitat", "DEMOLISH a lab",
    "UNDO a", "STATUS a", "BUILD a solar", "STATUS a",
], "Planet, duplicate, structure, resource, and rollback errors with recovery.")

rng = random.Random(7777)
stress = [f"FOUND c{i} {PLANETS[i % 3]}" for i in range(8)]
while len(stress) < 560:
    roll = rng.randrange(100)
    colony = f"c{rng.randrange(8)}"
    kind = KINDS[rng.randrange(5)]
    if roll < 36:
        stress.append(f"BUILD {colony} {kind}")
    elif roll < 58:
        stress.append(f"ADVANCE {colony} {rng.randint(1, 8)}")
    elif roll < 72:
        stress.append(f"DEMOLISH {colony} {kind}")
    elif roll < 84:
        stress.append(f"STATUS {colony}")
    elif roll < 92:
        stress.append("RANK")
    elif roll < 97:
        stress.append(f"UNDO {colony}")
    else:
        stress.append(f"BUILD {colony} reactor")
stress.append("EXIT")
emit("19_stress_scale", "stress", stress, "560+ deterministic mixed commands over eight colonies.")

churn = ["FOUND base mars", "FOUND alt luna"]
created = 2
while len(churn) < 430:
    roll = rng.randrange(100)
    colony = "base" if rng.randrange(2) == 0 else "alt"
    kind = KINDS[rng.randrange(5)]
    if roll < 13:
        name = f"new{created}"
        churn.append(f"FOUND {name} {PLANETS[created % 3]}")
        created += 1
    elif roll < 36:
        churn.append(f"BUILD {colony} {kind}")
    elif roll < 52:
        churn.append(f"ADVANCE {colony} {rng.randint(1, 10)}")
    elif roll < 66:
        churn.append(f"DEMOLISH {colony} {kind}")
    elif roll < 80:
        churn.append(f"UNDO {colony}")
    elif roll < 90:
        churn.append(f"STATUS {colony}")
    elif roll < 95:
        churn.append("RANK")
    else:
        churn.append(f"ADVANCE {colony} {rng.choice(('0', '101', 'x'))}")
churn.extend(["STATUS base", "RANK", "EXIT"])
emit("20_stress_adversarial_churn", "stress", churn, "Create/update/remove/undo/query churn with invalid traffic.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p013_space_colony_builder",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(manifest_cases)} cases")
