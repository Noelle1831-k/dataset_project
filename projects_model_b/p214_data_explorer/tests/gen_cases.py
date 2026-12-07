"""Generate 20 deterministic Data Explorer cases from seed 7777."""

import json
import random
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "py" / "src"))
from main import process_lines  # noqa: E402

RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Append one case definition and retain its command lines."""
    text = "\n".join(lines)
    if text:
        text += "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "desc": description,
        "text": text,
    })


def stress_scale():
    """A broad append/query workload with deterministic random values."""
    lines = []
    datasets = ["d%d" % i for i in range(8)]
    for index, dataset_id in enumerate(datasets):
        lines.append("REGISTER %s Set%d" % (dataset_id, index))
    apps = 0
    for i in range(465):
        dataset_id = datasets[i % 8]
        key = "k%03d" % (i // 8)
        value = RNG.randint(-1_000_000_000, 1_000_000_000)
        tag = ("lo", "mid", "hi", "odd")[RNG.randrange(4)]
        lines.append("APPEND %s %s %d %s" % (dataset_id, key, value, tag))
        apps += 1
        if i % 15 == 0:
            if i % 2 == 0:
                lines.append("REPORT %s" % dataset_id)
            else:
                op = ("LT", "LE", "EQ", "GE", "GT")[RNG.randrange(5)]
                lines.append("FILTER %s %s %d" % (dataset_id, op, RNG.randint(-500_000_000, 500_000_000)))
    for i in range(30):
        dataset_id = datasets[i % 8]
        key = "k%03d" % (RNG.randrange(0, 58))
        value = RNG.randint(-1_000_000_000, 1_000_000_000)
        lines.append("UPDATE %s %s %d changed" % (dataset_id, key, value))
    for i in range(25):
        dataset_id = datasets[i % 8]
        key = "k%03d" % (RNG.randrange(0, 58))
        lines.append("REMOVE %s %s" % (dataset_id, key))
    for i in range(20):
        dataset_id = datasets[i % 8]
        if i % 2 == 0:
            lines.append("REPORT %s" % dataset_id)
        else:
            lines.append("FILTER %s LE %d" % (dataset_id, RNG.randint(-200_000_000, 200_000_000)))
    lines.append("ROLLBACK 40")
    lines.append("REPORT d0")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleaved creates, updates, removals, filters, and rollbacks."""
    lines = []
    datasets = ["c%d" % i for i in range(6)]
    for index, dataset_id in enumerate(datasets):
        lines.append("REGISTER %s Churn%d" % (dataset_id, index))
    for i in range(640):
        dataset_id = datasets[i % 6]
        op = RNG.randrange(8)
        key = "k%03d" % RNG.randrange(0, max(1, i // 3 + 1))
        value = RNG.randint(-1_000_000_000, 1_000_000_000)
        if op in (0, 1, 7):
            lines.append("APPEND %s %s %d %s" % (dataset_id, key, value, ("a", "b", "c")[RNG.randrange(3)]))
        elif op == 2:
            lines.append("UPDATE %s %s %d %s" % (dataset_id, key, value, ("a", "b", "c")[RNG.randrange(3)]))
        elif op == 3:
            lines.append("REMOVE %s %s" % (dataset_id, key))
        elif op == 4:
            op_name = ("LT", "LE", "EQ", "NE", "GE", "GT")[RNG.randrange(6)]
            lines.append("FILTER %s %s %d" % (dataset_id, op_name, RNG.randint(-300_000_000, 300_000_000)))
        elif op == 5:
            lines.append("REPORT %s" % dataset_id)
        elif i > 60:
            lines.append("ROLLBACK %d" % RNG.randint(1, 3))
        else:
            lines.append("FILTER %s GE %d" % (dataset_id, value))
    lines.append("ROLLBACK 7")
    lines.append("REPORT c0")
    lines.append("EXIT")
    return lines


add("01_smoke_basic", "smoke", "Register, append, filter, and report one dataset.", [
    "REGISTER alpha Alpha",
    'APPEND alpha a1 10 x',
    'APPEND alpha a2 -4 y',
    'FILTER alpha GE 0',
    'REPORT alpha',
    'EXIT',
])
add("02_smoke_workflow", "smoke", "Complete update/remove/rollback workflow.", [
    'REGISTER sales Sales',
    'APPEND sales jan 100 north',
    'APPEND sales feb 150 south',
    'UPDATE sales jan 120 west',
    'REMOVE sales feb',
    'FILTER sales GT 0',
    'ROLLBACK 2',
    'REPORT sales',
    'QUIT',
])
add("03_func_register_update_report", "functional", "Updates across two datasets and partial rollback.", [
    'REGISTER ds1 First',
    'REGISTER ds2 Second',
    'APPEND ds1 a 5 x',
    'APPEND ds2 b 7 y',
    'UPDATE ds1 a 15 z',
    'REPORT ds1',
    'REPORT ds2',
    'ROLLBACK 2',
    'REPORT ds2',
    'REPORT ds1',
    'EXIT',
])
add("04_func_append_filter_tags", "functional", "Every comparison operator with optional tag scoping.", [
    'REGISTER tags Tagged',
    'APPEND tags t1 1 red',
    'APPEND tags t2 2 blue',
    'APPEND tags t3 3 red',
    'APPEND tags t4 4 red',
    'FILTER tags GE 2 red',
    'FILTER tags EQ 2 blue',
    'FILTER tags NE 2',
    'FILTER tags LT 2 red',
    'FILTER tags LE 3 red',
    'FILTER tags GT 1',
    'EXIT',
])
add("05_func_sorting_ties", "functional", "Multi-key value/key ordering and tie stability.", [
    'REGISTER ties Ties',
    'APPEND ties z 5 x',
    'APPEND ties a 5 y',
    'APPEND ties m 5 z',
    'APPEND ties q -2 x',
    'APPEND ties b -2 y',
    'FILTER ties EQ 5',
    'FILTER ties LE -2',
    'REPORT ties',
    'EXIT',
])
add("06_func_rollback_chain", "functional", "Reverse replay through update, remove, and append.", [
    'REGISTER chain Chain',
    'APPEND chain k 10 a',
    'UPDATE chain k 20 b',
    'REMOVE chain k',
    'FILTER chain GT 0',
    'ROLLBACK 3',
    'REPORT chain',
    'ROLLBACK 1',
    'REPORT chain',
    'REGISTER chain Again',
    'APPEND chain k 1 c',
    'REPORT chain',
    'EXIT',
])
add("07_func_multi_dataset", "functional", "Dataset isolation and independent filters.", [
    'REGISTER north North',
    'REGISTER south South',
    'APPEND north n1 12 cool',
    'APPEND north n2 18 warm',
    'APPEND south s1 4 cool',
    'APPEND south s2 25 hot',
    'FILTER north GT 12',
    'FILTER south GT 12',
    'REPORT south',
    'UPDATE south s1 9 warm',
    'REPORT south',
    'ROLLBACK 1',
    'REPORT south',
    'EXIT',
])
add("08_func_quartiles_outliers", "functional", "Quartiles and median-absolute-deviation outlier count.", [
    'REGISTER spread Spread',
    'APPEND spread a -100 v1',
    'APPEND spread b -10 v2',
    'APPEND spread c -10 v3',
    'APPEND spread d 0 v4',
    'APPEND spread e 10 v5',
    'APPEND spread f 10 v6',
    'APPEND spread g 1000 v7',
    'REPORT spread',
    'FILTER spread GE 0',
    'EXIT',
])
add("09_func_threshold_alert", "functional", "Magnitude alerts at both signs and large-sum report.", [
    'REGISTER big Big',
    'APPEND big a 500000000 x',
    'APPEND big b 499999999 y',
    'APPEND big c -500000000 z',
    'APPEND big d 1000000000 x',
    'APPEND big e -1000000000 y',
    'APPEND big f 0 z',
    'FILTER big GE 499999999',
    'REPORT big',
    'ROLLBACK 1',
    'REPORT big',
    'EXIT',
])
add("10_func_update_thresholds", "functional", "Updates crossing alert and filter boundaries.", [
    'REGISTER limits Limits',
    'APPEND limits a 1 x',
    'APPEND limits b -1 y',
    'UPDATE limits a 500000001 hot',
    'UPDATE limits b -500000001 cold',
    'FILTER limits GT 0',
    'FILTER limits LT 0',
    'REPORT limits',
    'UPDATE limits a 500000000 warm',
    'REPORT limits',
    'EXIT',
])
add("11_edge_empty", "boundary", "Empty dataset reports, filters, and registration rollback.", [
    'REGISTER empty Void',
    'REPORT empty',
    'FILTER empty GE 0',
    'REMOVE empty missing',
    'ROLLBACK 2',
    'REPORT empty',
    'REGISTER empty Refill',
    'REPORT empty',
    'EXIT',
])
add("12_edge_thresholds", "boundary", "Exact comparison boundaries around one half-billion.", [
    'REGISTER edge Edge',
    'APPEND edge a 500000000 x',
    'APPEND edge b 499999999 x',
    'APPEND edge c -500000000 x',
    'APPEND edge d -500000001 x',
    'APPEND edge e 1000000000 x',
    'APPEND edge f -1000000000 x',
    'FILTER edge LE 500000000',
    'FILTER edge GT 499999999',
    'FILTER edge EQ -500000000',
    'FILTER edge GE -500000000',
    'REPORT edge',
    'EXIT',
])
add("13_edge_zero_neg_extremes", "boundary", "Zero, signed extremes, and truncation toward zero.", [
    'REGISTER extreme Extreme',
    'APPEND extreme z 0 zero',
    'APPEND extreme n1 -1 neg',
    'APPEND extreme n2 -2 neg',
    'APPEND extreme lo -1000000000 min',
    'APPEND extreme hi 1000000000 max',
    'REPORT extreme',
    'FILTER extreme LT 0',
    'REGISTER negative Negative',
    'APPEND negative a -1 x',
    'APPEND negative b -2 x',
    'APPEND negative c -4 y',
    'REPORT negative',
    'FILTER negative LE -2',
    'ROLLBACK 3',
    'REPORT negative',
    'EXIT',
])
add("14_edge_single_and_ties", "boundary", "Single-row statistics and equal-value tie ordering.", [
    'REGISTER single Single',
    'APPEND single only -7 one',
    'REPORT single',
    'FILTER single EQ -7',
    'REGISTER tie Tie',
    'APPEND tie c 4 z',
    'APPEND tie a 4 y',
    'APPEND tie b 4 x',
    'FILTER tie EQ 4',
    'REPORT tie',
    'EXIT',
])
add("15_cf_early_exits", "control_flow", "EXIT with arguments recovers, QUIT stops immediately.", [
    'REPORT ghost',
    'EXIT trailing',
    'REGISTER live Live',
    'APPEND live k 1 ok',
    'QUIT',
    'REPORT live',
    'APPEND live ignored 9 no',
    'EXIT',
])
add("16_cf_loop_continue_break", "control_flow", "Blank lines, recovery, long rollback, and stream break.", [
    '',
    '   ',
    'REGISTER flow Flow',
    'APPEND flow a 1 x',
    'APPEND flow b 2 y',
    'FILTER flow LT 3',
    'BADCMD',
    'UPDATE flow missing 4 z',
    'FILTER flow GE 2',
    'REMOVE flow a',
    'ROLLBACK 9',
    'REPORT flow',
    'ROLLBACK 1',
    'EXIT',
    'REPORT flow',
])
add("17_err_syntax_args", "error_handling", "Bad arity, identifiers, numbers, tags, and operators.", [
    'BOGUS',
    'REGISTER',
    'REGISTER only',
    'REGISTER bad!id Name',
    'REGISTER ds bad!name',
    'REGISTER ds Good',
    'REGISTER ds Again',
    'APPEND ds key 5 tag',
    'APPEND ds key 6 tag',
    'APPEND ds k2 +5 tag',
    'APPEND ds k3 1.5 tag',
    'APPEND ds k4 1000000001 tag',
    'APPEND ds k5 -1000000001 tag',
    'APPEND ds k6 5 bad!tag',
    'APPEND ds bad!key 5 tag',
    'APPEND missing k 5 tag',
    'FILTER',
    'FILTER ds',
    'FILTER ds XX 5',
    'FILTER ds GT abc',
    'FILTER ds GT 5 bad!tag',
    'FILTER missing GT 5',
    'EXIT',
])
add("18_err_domain_recovery", "error_handling", "Duplicate/missing entities followed by valid recovery.", [
    'REGISTER main Main',
    'APPEND main a 1 x',
    'APPEND main b 2 y',
    'APPEND main a 3 x',
    'REMOVE main missing',
    'UPDATE main missing 4 x',
    'FILTER main GE 2',
    'ROLLBACK 1',
    'FILTER main GE 0',
    'UPDATE main a 10 z',
    'REPORT main',
    'REMOVE main a',
    'ROLLBACK 2',
    'REPORT main',
    'REMOVE main a',
    'ROLLBACK 1',
    'REGISTER main Again',
    'ROLLBACK 2',
    'REPORT main',
    'EXIT',
])
add("19_stress_scale", "stress", "Five-hundred-plus appends, updates, filters, and reports.", stress_scale())
add("20_stress_adversarial_churn", "stress", "Six-hundred-plus churn cycles with interleaved rollback.", stress_churn())

CASE_DIR = ROOT / "tests" / "cases"
CASE_DIR.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for item in CASES:
    in_path = "cases/%s.in" % item["id"]
    out_path = "cases/%s.out" % item["id"]
    (ROOT / "tests" / in_path).write_text(item["text"], encoding="utf-8")
    expected = process_lines(item["text"].splitlines())
    output = "\n".join(expected)
    if output:
        output += "\n"
    (ROOT / "tests" / out_path).write_text(output, encoding="utf-8")
    manifest_cases.append({
        "id": item["id"],
        "tag": item["tag"],
        "in_file": in_path,
        "out_file": out_path,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": item["desc"],
    })

manifest = {
    "schema_version": "2.0",
    "task_id": "p214_data_explorer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "tests" / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated %d cases" % len(manifest_cases))
