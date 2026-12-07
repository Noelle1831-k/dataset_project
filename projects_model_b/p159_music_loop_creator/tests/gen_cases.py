"""Deterministic test corpus generator for the Music Loop Creator protocol."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
ENTRIES = []


def add(name, tag, description, lines):
    """Materialize one newline-terminated input and manifest entry."""
    text = "\n".join(lines).strip() + "\n"
    path = CASES / f"{name}.in"
    path.write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": name,
        "tag": tag,
        "in_file": f"cases/{name}.in",
        "out_file": f"cases/{name}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Define, place two cells, inspect, and exit.", [
    "DEFINE id=intro instrument=drum tempo=120 steps=8",
    "PLACE id=intro step=0 note=36 vel=110",
    "PLACE id=intro step=4 note=38 vel=90",
    "REPORT id=intro",
    "FILTER instrument=drum sort=id top=10",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Two loops, resize, clear, filter, and one-step undo.", [
    "DEFINE id=beat instrument=drum tempo=100 steps=8",
    "DEFINE id=low instrument=bass tempo=90 steps=4",
    "PLACE id=beat step=1 note=36 vel=100",
    "PLACE id=low step=0 note=40 vel=120",
    "UPDATE id=beat steps=16",
    "CLEAR id=low step=0",
    "FILTER sort=density top=5",
    "REPORT",
    "ROLLBACK n=1",
    "REPORT",
])
add("03_func_define_place", "functional", "Metadata and cell placement across all instruments.", [
    "DEFINE id=d1 instrument=drum tempo=88 steps=4",
    "DEFINE id=b1 instrument=bass tempo=101 steps=8",
    "DEFINE id=s1 instrument=synth tempo=144 steps=16",
    "DEFINE id=p1 instrument=pad tempo=60 steps=32",
    "PLACE id=d1 step=0 note=0 vel=1",
    "PLACE id=b1 step=7 note=127 vel=127",
    "PLACE id=s1 step=5 note=72 vel=64",
    "PLACE id=p1 step=31 note=48 vel=33",
    "FILTER sort=id top=9",
    "REPORT",
])
add("04_func_clear_overwrite", "functional", "Overwrite cells and idempotent clearing.", [
    "DEFINE id=x instrument=synth tempo=130 steps=8",
    "PLACE id=x step=2 note=60 vel=50",
    "PLACE id=x step=2 note=67 vel=70",
    "PLACE id=x step=3 note=69 vel=90",
    "REPORT id=x",
    "CLEAR id=x step=3",
    "CLEAR id=x step=3",
    "REPORT id=x",
    "FILTER sort=energy top=2",
])
add("05_func_update_resize", "functional", "Resize preserves cells, truncates tails, and extends grids.", [
    "DEFINE id=u instrument=pad tempo=75 steps=12",
    "PLACE id=u step=2 note=52 vel=80",
    "PLACE id=u step=10 note=55 vel=60",
    "UPDATE id=u steps=8",
    "REPORT id=u",
    "UPDATE id=u tempo=140 steps=16",
    "PLACE id=u step=15 note=64 vel=120",
    "FILTER sort=tempo top=3",
])
add("06_func_filter_sort", "functional", "All sort modes and top-K cuts over a mixed catalog.", [
    "DEFINE id=z instrument=drum tempo=120 steps=4",
    "DEFINE id=a instrument=drum tempo=80 steps=8",
    "DEFINE id=m instrument=bass tempo=120 steps=8",
    "PLACE id=z step=0 note=36 vel=100",
    "PLACE id=a step=0 note=40 vel=100",
    "PLACE id=a step=1 note=40 vel=100",
    "PLACE id=m step=2 note=48 vel=50",
    "FILTER sort=id top=10",
    "FILTER sort=tempo top=10",
    "FILTER sort=density top=2",
    "FILTER sort=energy top=2",
    "FILTER sort=hits top=1",
    "FILTER top=0",
])
add("07_func_rollback_chain", "functional", "Sequential snapshots and multi-step rollback.", [
    "DEFINE id=r instrument=drum tempo=110 steps=8",
    "PLACE id=r step=0 note=36 vel=70",
    "PLACE id=r step=2 note=38 vel=80",
    "PLACE id=r step=4 note=40 vel=90",
    "FILTER sort=energy top=5",
    "ROLLBACK n=2",
    "REPORT id=r",
    "ROLLBACK n=1",
    "REPORT id=r",
    "ROLLBACK n=1",
    "REPORT",
])
add("08_func_report_metrics", "functional", "Weighted note statistics and aggregate median.", [
    "DEFINE id=r1 instrument=bass tempo=90 steps=4",
    "DEFINE id=r2 instrument=synth tempo=150 steps=8",
    "DEFINE id=r3 instrument=pad tempo=210 steps=4",
    "PLACE id=r1 step=0 note=40 vel=100",
    "PLACE id=r1 step=1 note=52 vel=60",
    "PLACE id=r2 step=3 note=60 vel=1",
    "REPORT id=r1",
    "REPORT id=r2",
    "REPORT",
    "FILTER tempo_min=90 tempo_max=210 sort=tempo top=4",
])
add("09_func_rank_ties", "functional", "Leaderboard ties resolve by id and secondary density.", [
    "DEFINE id=b instrument=drum tempo=120 steps=8",
    "DEFINE id=a instrument=drum tempo=120 steps=8",
    "DEFINE id=c instrument=drum tempo=120 steps=8",
    "PLACE id=b step=0 note=36 vel=100",
    "PLACE id=a step=0 note=36 vel=100",
    "PLACE id=c step=0 note=36 vel=120",
    "FILTER sort=energy top=10",
    "FILTER sort=density top=3",
    "FILTER sort=hits top=2",
    "REPORT",
])
add("10_func_cross_state", "functional", "Long cross-command state transition ending in undo.", [
    "DEFINE id=live instrument=synth tempo=128 steps=16",
    "PLACE id=live step=1 note=60 vel=90",
    "UPDATE id=live tempo=132",
    "PLACE id=live step=9 note=72 vel=110",
    "FILTER instrument=synth sort=id top=5",
    "CLEAR id=live step=1",
    "UPDATE id=live steps=4",
    "REPORT id=live",
    "ROLLBACK n=3",
    "FILTER sort=density top=1",
    "REPORT",
])
add("11_edge_empty", "boundary", "Empty catalog reports and zero-result filters.", [
    "REPORT",
    "FILTER",
    "FILTER sort=density top=0",
    "FILTER tempo_min=240 tempo_max=40",
    "REPORT",
    "EXIT",
])
add("12_edge_thresholds", "boundary", "Inclusive tempo, step, note, velocity, and filter bounds.", [
    "DEFINE id=lo instrument=drum tempo=40 steps=4",
    "DEFINE id=hi instrument=pad tempo=240 steps=64",
    "PLACE id=lo step=0 note=0 vel=1",
    "PLACE id=hi step=63 note=127 vel=127",
    "FILTER tempo_min=40 tempo_max=40 top=1",
    "FILTER tempo_min=240 tempo_max=240 top=1",
    "FILTER tempo_min=41 tempo_max=239",
    "UPDATE id=lo tempo=240 steps=64",
    "REPORT",
])
add("13_edge_zero_neg_extremes", "boundary", "Reject zero/negative edges, then recover with legal minima.", [
    "DEFINE id=e instrument=drum tempo=0 steps=8",
    "DEFINE id=e instrument=drum tempo=241 steps=8",
    "DEFINE id=e instrument=drum tempo=120 steps=0",
    "DEFINE id=e instrument=drum tempo=120 steps=65",
    "PLACE id=e step=-1 note=60 vel=50",
    "PLACE id=e step=0 note=-1 vel=50",
    "DEFINE id=ok instrument=bass tempo=40 steps=4",
    "PLACE id=ok step=0 note=0 vel=1",
    "REPORT id=ok",
])
add("14_edge_single_and_ties", "boundary", "Single-note span, empty loop density, even median, ties.", [
    "DEFINE id=aa instrument=pad tempo=80 steps=4",
    "DEFINE id=bb instrument=bass tempo=100 steps=8",
    "DEFINE id=cc instrument=drum tempo=120 steps=4",
    "PLACE id=aa step=3 note=64 vel=50",
    "PLACE id=cc step=0 note=36 vel=100",
    "REPORT id=aa",
    "REPORT id=bb",
    "REPORT",
    "FILTER sort=density top=10",
    "FILTER instrument=pad top=10",
])
add("15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit later commands.", [
    "DEFINE id=stop instrument=drum tempo=120 steps=4",
    "PLACE id=stop step=0 note=36 vel=100",
    "REPORT id=stop",
    "EXIT",
    "DEFINE id=ignored instrument=bass tempo=100 steps=4",
    "BAD",
])
add("15_cf_quit_exit", "control_flow", "QUIT terminates successfully at an arbitrary point.", [
    "DEFINE id=q instrument=synth tempo=99 steps=4",
    "QUIT",
    "PLACE id=q step=0 note=60 vel=60",
])
add("16_cf_loop_continue_break", "control_flow", "Blank lines, recoverable errors, and alternating guards.", [
    "",
    "NOPE",
    "FILTER",
    "",
    "DEFINE id=flow instrument=drum tempo=120 steps=8",
    "PLACE id=flow step=8 note=60 vel=50",
    "PLACE id=flow step=7 note=60 vel=50",
    "",
    "REPORT id=flow",
    "CLEAR id=flow step=7",
    "REPORT id=flow",
    "ROLLBACK n=1",
    "REPORT id=flow",
])
add("17_err_syntax_args", "error_handling", "Malformed fields, duplicates, missing/unknown args, bad ints.", [
    "DEFINE id=a instrument=drum tempo=120 steps=8 extra=1",
    "DEFINE id=b instrument=drum tempo=fast steps=8",
    "DEFINE id=c instrument=drum tempo=120",
    "DEFINE id=d instrument=drum tempo=120 steps=8 tempo=90",
    "DEFINE id=e instrument=drum tempo=+120 steps=8",
    "DEFINE id=f instrument=drum tempo=12x steps=8",
    "PLACE id=a step=0 note=60 vel=50 trailing",
    "REPORT id=a",
    "FILTER sort=magic",
    "ROLLBACK n=x",
    "DEFINE id=good instrument=synth tempo=128 steps=4",
    "REPORT id=good",
])
add("18_err_domain_recovery", "error_handling", "Duplicate, missing, stale grid, bad instrument, history recovery.", [
    "DEFINE id=a instrument=drum tempo=120 steps=8",
    "DEFINE id=a instrument=bass tempo=90 steps=4",
    "PLACE id=missing step=0 note=60 vel=50",
    "PLACE id=a step=8 note=60 vel=50",
    "PLACE id=a step=0 note=128 vel=50",
    "PLACE id=a step=0 note=60 vel=0",
    "UPDATE id=a",
    "UPDATE id=a steps=6",
    "DEFINE id=bad instrument=flute tempo=120 steps=4",
    "ROLLBACK n=9",
    "FILTER sort=id top=5",
    "REPORT id=a",
])
rng = random.Random(7777)
stress_lines = []
tempos = {}
lengths = {}
for index in range(24):
    ident = f"L{index:02d}"
    instrument = ("drum", "bass", "synth", "pad")[index % 4]
    tempo = 40 + (index * 13) % 201
    steps = (4 + (index * 3) % 16) * 4
    tempos[ident] = tempo
    lengths[ident] = steps
    stress_lines.append(f"DEFINE id={ident} instrument={instrument} tempo={tempo} steps={steps}")
for index in range(280):
    ident = f"L{rng.randrange(24):02d}"
    step = rng.randrange(lengths[ident])
    note = rng.randrange(128)
    vel = 1 + rng.randrange(127)
    stress_lines.append(f"PLACE id={ident} step={step} note={note} vel={vel}")
for index in range(150):
    ident = f"L{rng.randrange(24):02d}"
    stress_lines.append(f"CLEAR id={ident} step={rng.randrange(lengths[ident])}")
for index in range(80):
    ident = f"L{rng.randrange(24):02d}"
    tempo = 40 + rng.randrange(201)
    steps = 4 * (1 + rng.randrange(16))
    tempos[ident] = tempo
    lengths[ident] = steps
    stress_lines.append(f"UPDATE id={ident} tempo={tempo} steps={steps}")
while len(stress_lines) < 690:
    ident = f"L{rng.randrange(24):02d}"
    mode = rng.randrange(4)
    if mode == 0:
        stress_lines.append(f"PLACE id={ident} step={rng.randrange(lengths[ident])} note={rng.randrange(128)} vel={1 + rng.randrange(127)}")
    elif mode == 1:
        stress_lines.append(f"CLEAR id={ident} step={rng.randrange(lengths[ident])}")
    elif mode == 2:
        stress_lines.append(f"FILTER sort={('id', 'tempo', 'density', 'energy', 'hits')[rng.randrange(5)]} top={rng.randrange(1, 9)}")
    else:
        stress_lines.append(f"REPORT id={ident}")
stress_lines.extend(["FILTER sort=density top=10", "REPORT", "EXIT"])
add("19_stress_scale", "stress", "Roughly 700 deterministic edits, clears, filters, and reports.",
    stress_lines)

churn = [
    "DEFINE id=base instrument=drum tempo=120 steps=16",
    "PLACE id=base step=0 note=36 vel=100",
]
for cycle in range(52):
    ident = f"c{cycle:03d}"
    churn.append(f"DEFINE id={ident} instrument={('bass', 'synth', 'pad')[cycle % 3]} tempo={72 + cycle} steps={(4 + cycle % 8) * 4}")
    churn.append(f"PLACE id={ident} step=0 note={36 + cycle % 40} vel={1 + cycle % 127}")
    churn.append(f"PLACE id=base step={cycle % 16} note={40 + cycle % 30} vel={20 + cycle % 100}")
    churn.append(f"UPDATE id=base tempo={70 + cycle * 2} steps={(8 + cycle % 4) * 4}")
    churn.append(f"FILTER instrument={('bass', 'synth', 'pad')[cycle % 3]} top=3")
    churn.append(f"CLEAR id=base step={cycle % 8}")
    churn.append(f"ROLLBACK n={1 + cycle % 2}")
    churn.append(f"REPORT id={ident}")
churn.extend(["FILTER sort=energy top=5", "REPORT", "QUIT"])
add("20_stress_adversarial_churn", "stress", "Interleaved create, update, clear, undo, and query cycles.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p159_music_loop_creator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(ENTRIES)} cases")
