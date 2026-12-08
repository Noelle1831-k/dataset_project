"""Generate the deterministic 20-case Model-B semantic suite."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
STYLES = ["wave", "bar", "radial", "particle"]
COLORS = ["amber", "cyan", "magenta", "lime", "ice"]
MANIFEST = []


def add(case_id, tag, lines, description):
    """Write one .in file and append its manifest record."""
    body = "\n".join(lines).rstrip() + "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(track_id, bpm, duration, style, color, zoom=100):
    """Return a canonical register command with an optional zoom."""
    return ("REGISTER %s bpm=%d duration=%d style=%s color=%s zoom=%d"
            % (track_id, bpm, duration, style, color, zoom))


add("01_smoke_basic", "smoke", [
    reg("pulse", 96, 48000, "bar", "amber"),
    "REPORT id=pulse",
    "EXIT",
], "Single registration and detailed report.")

add("02_smoke_workflow", "smoke", [
    reg("alpha", 110, 120000, "wave", "cyan"),
    reg("beta", 128, 96000, "radial", "magenta", 125),
    "UPDATE alpha zoom=140",
    "FILTER bpm>=110 sort=score order=desc limit=2",
    "REMOVE beta",
    "REPORT",
    "ROLLBACK 1",
    "REPORT",
    "EXIT",
], "Register, update, filter, remove, and rollback.")

add("03_func_register_matrix", "functional", [
    reg("w1", 80, 64000, "wave", "amber"),
    reg("b1", 112, 180000, "bar", "cyan"),
    reg("r1", 140, 240000, "radial", "lime", 75),
    reg("p1", 180, 360000, "particle", "ice", 175),
    reg("w1", 90, 64000, "wave", "amber"),
    "REGISTER cracked! bpm=90 duration=1000 style=wave color=cyan",
    "REGISTER miss bpm=90 style=wave color=cyan",
    "FILTER score>=0 sort=id order=asc",
    "REPORT",
    "EXIT",
], "Registration matrix, duplicate detection, and invalid input.")

add("04_func_update_fields", "functional", [
    reg("mix", 72, 90000, "wave", "amber"),
    "REPORT id=mix",
    "UPDATE mix bpm=160 duration=300000 style=particle color=ice zoom=50",
    "REPORT id=mix",
    "UPDATE mix bpm=999",
    "REPORT id=mix",
    "UPDATE mix style=radial color=magenta",
    "REPORT id=mix",
    "FILTER style=radial sort=score order=desc",
    "EXIT",
], "Atomic field updates with recovery after a rejected value.")

add("05_func_remove_rollback", "functional", [
    reg("a", 90, 45000, "wave", "cyan"),
    reg("b", 120, 90000, "bar", "amber"),
    reg("c", 150, 150000, "radial", "lime"),
    "UPDATE b zoom=200",
    "REMOVE a",
    "FILTER style=wave",
    "ROLLBACK 1",
    "FILTER style=wave",
    "ROLLBACK 2",
    "REPORT",
    "REMOVE c",
    "ROLLBACK 1",
    "REPORT",
    "EXIT",
], "Chained deletion rollback and multi-step replay.")

add("06_func_filter_scan", "functional", [
    reg("f1", 45, 2000, "wave", "amber"),
    reg("f2", 90, 50000, "bar", "cyan"),
    reg("f3", 120, 100000, "radial", "lime"),
    reg("f4", 160, 220000, "particle", "magenta", 80),
    reg("f5", 238, 590000, "wave", "ice", 190),
    "FILTER bpm>=120",
    "FILTER bpm!=120 sort=bpm",
    "FILTER style=wave sort=score order=desc",
    "FILTER score<5000 limit=3 sort=score order=asc",
    "FILTER complexity>30 sort=complexity order=desc limit=2",
    "EXIT",
], "Predicate operators, range scans, and bounded result sets.")

add("07_func_sort_ties", "functional", [
    reg("aa", 128, 120000, "wave", "cyan"),
    reg("ab", 128, 120000, "wave", "cyan"),
    reg("ac", 128, 120000, "wave", "cyan"),
    reg("ad", 96, 120000, "bar", "amber"),
    reg("ae", 128, 120000, "radial", "lime"),
    "FILTER bpm>=128 sort=bpm order=desc limit=3",
    "FILTER bpm>=128 sort=style order=asc limit=4",
    "FILTER bpm>=128 sort=score order=desc limit=2",
    "FILTER bpm>=128 sort=id order=desc limit=3",
    "EXIT",
], "Stable multi-key tie-breaking with ascending ID fallback.")

add("08_func_report_aggregate", "functional", [
    reg("agg1", 60, 30000, "bar", "amber"),
    reg("agg2", 100, 70000, "wave", "cyan"),
    reg("agg3", 145, 160000, "particle", "magenta", 150),
    reg("agg4", 210, 420000, "radial", "ice"),
    "REPORT",
    "REMOVE agg2",
    "REPORT",
    "ROLLBACK 1",
    "REPORT",
    "EXIT",
], "Aggregate means, median, percentile, and style/color counts.")

add("09_func_inspect_details", "functional", [
    reg("i1", 40, 1000, "particle", "amber", 50),
    reg("i2", 240, 600000, "wave", "ice", 200),
    "REPORT id=i1",
    "REPORT id=i2",
    "REPORT id=nope",
    "FILTER score>=0 sort=id",
    "EXIT",
], "Detailed low/mid/high visual metrics for extreme tracks.")

add("10_func_cross_state", "functional", [
    reg("s1", 88, 88000, "wave", "cyan"),
    reg("s2", 132, 132000, "bar", "magenta"),
    "UPDATE s1 duration=176000 color=lime",
    "FILTER color=lime",
    "REMOVE s2",
    "ROLLBACK 1",
    "FILTER bpm>=100 sort=score order=desc",
    "UPDATE s2 bpm=200 style=radial",
    "REPORT",
    "ROLLBACK 2",
    "FILTER score>=0 limit=2",
    "EXIT",
], "Cross-command state, rollback, and query consistency.")

add("11_edge_empty", "boundary", [
    "",
    "FILTER bpm>=0",
    "REPORT",
    "ROLLBACK 1",
    "REPORT id=missing",
    "FILTER score<0 limit=0",
    "EXIT",
], "Empty registry behavior and recoverable missing-state errors.")

add("12_edge_thresholds", "boundary", [
    reg("lo", 40, 1000, "bar", "amber", 50),
    reg("hi", 240, 600000, "particle", "ice", 200),
    "REGISTER below bpm=39 duration=1000 style=wave color=cyan",
    "REGISTER above bpm=241 duration=600000 style=wave color=cyan",
    "FILTER bpm==40",
    "FILTER bpm<=40 sort=id",
    "FILTER bpm>=240 sort=id",
    "FILTER duration<1000",
    "FILTER duration>=600000",
    "FILTER zoom>200",
    "FILTER zoom==200 sort=score order=desc",
    "FILTER score>=0 limit=1 sort=score order=desc",
    "EXIT",
], "Exact inclusive boundary sweeps for numeric fields and limits.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER zero bpm=0 duration=1000 style=wave color=cyan",
    "REGISTER neg bpm=-1 duration=1000 style=wave color=cyan",
    reg("ok", 120, 120000, "bar", "lime"),
    "FILTER bpm>-1 limit=100",
    "ROLLBACK -1",
    "FILTER score>=0 limit=101",
    "REGISTER abcdefghijklmnopq bpm=100 duration=1000 style=wave color=cyan",
    "REGISTER huge bpm=999999999999999999999 duration=1000 style=wave color=cyan",
    "REPORT id=ok",
    "EXIT",
], "Zero, negative, oversized, and long-identifier extremes.")

add("14_edge_single_and_ties", "boundary", [
    reg("aa", 128, 120000, "wave", "cyan"),
    reg("ab", 128, 120000, "wave", "cyan"),
    reg("ac", 128, 120000, "wave", "cyan"),
    "FILTER bpm>=128 sort=bpm order=desc limit=2",
    "FILTER bpm>=128 sort=style order=desc limit=3",
    "FILTER score>=0 sort=score order=desc limit=1",
    "ROLLBACK 1",
    "FILTER bpm>=128 sort=id",
    "REPORT",
    "EXIT",
], "Single-limit and equal-primary-key ordering.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER live bpm=100 duration=50000 style=wave color=cyan",
    "FILTER score>=0",
    "EXIT",
    "REGISTER late bpm=120 duration=60000 style=bar color=amber",
    "REPORT",
], "EXIT must short-circuit all trailing input.")

add("16_cf_loop_continue_break", "control_flow", [
    "   ",
    "REGISTER loop1 bpm=80 duration=10000 style=wave color=amber",
    "BOGUS",
    "REGISTER loop1 bpm=80 duration=10000 style=wave color=amber",
    "",
    "UPDATE loop1 bpm=100",
    "FILTER bpm>=100",
    "ROLLBACK 2",
    "FILTER bpm>=80",
    "REPORT id=loop1",
    "QUIT",
    "REPORT id=loop1",
], "Blank-line skipping, error continuation, and QUIT break behavior.")

add("17_err_syntax_args", "error_handling", [
    "FROB",
    "REGISTER",
    "REGISTER lonely",
    "REGISTER bad bpm=abc duration=1000 style=wave color=cyan",
    "REGISTER bad bpm=120 duration=1000 style=wave",
    "REGISTER bad bpm=120 duration=1000 style=wave color=cyan extra=1",
    "UPDATE ghost bpm=120",
    "UPDATE ghost",
    "REMOVE",
    "ROLLBACK",
    "ROLLBACK 0",
    "FILTER",
    "FILTER nosuch>=1",
    "FILTER bpm>=abc",
    "FILTER style<wave",
    "FILTER bpm>=1 weird=2",
    "REPORT foo=bar",
    "EXIT",
], "Malformed commands, missing arguments, and invalid fields.")

add("18_err_domain_recovery", "error_handling", [
    "UPDATE absent bpm=500",
    reg("recover", 100, 80000, "bar", "amber"),
    "UPDATE recover zoom=49",
    "UPDATE recover zoom=51",
    "REPORT id=recover",
    "REMOVE absent",
    "REMOVE recover",
    "REMOVE recover",
    "ROLLBACK 1",
    "REPORT id=recover",
    "ROLLBACK 9",
    "REGISTER recover bpm=130 duration=90000 style=radial color=ice",
    "REPORT id=recover",
    "EXIT",
], "Domain errors followed by valid recovery and replay.")

lines = []
ids = []
for index in range(140):
    track_id = "trk%03d" % index
    ids.append(track_id)
    lines.append(reg(track_id, 40 + (index * 7) % 201,
                     1000 + (index * 4271) % 599001,
                     STYLES[index % 4], COLORS[index % 5],
                     50 + (index * 11) % 151))
aux = 0
for step in range(480):
    branch = step % 8
    target = ids[RNG.randrange(len(ids))]
    if branch == 0:
        lines.append("UPDATE %s bpm=%d zoom=%d" %
                     (target, 40 + RNG.randrange(201),
                      50 + RNG.randrange(151)))
    elif branch == 1:
        lines.append("FILTER bpm>=%d sort=score order=desc limit=%d" %
                     (40 + RNG.randrange(201), 1 + RNG.randrange(5)))
    elif branch == 2:
        lines.append("REPORT")
    elif branch == 3:
        track_id = "aux%03d" % aux
        aux += 1
        ids.append(track_id)
        lines.append(reg(track_id, 40 + RNG.randrange(201),
                         1000 + RNG.randrange(599001),
                         STYLES[RNG.randrange(4)], COLORS[RNG.randrange(5)]))
    elif branch == 4:
        lines.append("REMOVE " + target)
    elif branch == 5:
        lines.append("ROLLBACK 1")
    elif branch == 6:
        lines.append("FILTER style=%s sort=id limit=5" %
                     STYLES[RNG.randrange(4)])
    else:
        lines.append("REPORT id=" + target)
lines.extend(["FILTER score>=0 sort=score order=desc limit=10", "REPORT",
              "EXIT"])
add("19_stress_scale", "stress", lines,
    "More than 600 deterministic registrations, mutations, queries, and replays.")

lines = []
ids = []
for index in range(60):
    track_id = "churn%02d" % index
    ids.append(track_id)
    lines.append(reg(track_id, 40 + index * 3, 1000 + index * 5000,
                     STYLES[index % 4], COLORS[index % 5]))
for step in range(240):
    target = ids[RNG.randrange(len(ids))]
    branch = step % 6
    if branch == 0:
        lines.append("UPDATE %s bpm=%d color=%s" %
                     (target, 40 + RNG.randrange(201),
                      COLORS[RNG.randrange(5)]))
    elif branch == 1:
        lines.append("REMOVE " + target)
    elif branch == 2:
        lines.append("ROLLBACK %d" % (1 + RNG.randrange(3)))
    elif branch == 3:
        lines.append("FILTER bpm>=%d sort=score order=desc limit=3" %
                     (40 + RNG.randrange(201)))
    elif branch == 4:
        lines.append("REPORT id=" + target)
    else:
        track_id = "churnx%02d" % (step // 6)
        ids.append(track_id)
        lines.append(reg(track_id, 40 + RNG.randrange(201),
                         1000 + RNG.randrange(599001),
                         STYLES[RNG.randrange(4)], COLORS[RNG.randrange(5)]))
lines.extend(["REPORT", "FILTER score>=0 sort=id limit=8", "EXIT"])
add("20_stress_adversarial_churn", "stress", lines,
    "Interleaved creation, update, removal, rollback, and query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p296_music_soundwave_visualizer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                      encoding="utf-8")
print("generated %d cases" % len(MANIFEST))
