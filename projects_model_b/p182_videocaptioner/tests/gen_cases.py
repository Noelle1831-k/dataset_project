"""Deterministic case generator for the VideoCaptioner model-B cohort."""

import json
import random
from pathlib import Path

SEED = 7777
HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(exist_ok=True)
RNG = random.Random(SEED)


def reg(track, lang="EN", duration=20000):
    return f"REGISTER id={track} lang={lang} duration_ms={duration}"


def cap(track, start, end, text, size=24, color="WHITE", conf=8000):
    return (
        f"CAPTION track={track} start={start} end={end} text={text} "
        f"size={size} color={color} confidence={conf}"
    )


def upd(track, start, **fields):
    body = " ".join(f"{key}={value}" for key, value in fields.items())
    return f"UPDATE track={track} start={start} {body}"


def rem(track, start):
    return f"REMOVE track={track} start={start}"


def fil(**fields):
    body = " ".join(f"{key}={value}" for key, value in fields.items())
    return "FILTER" + ((" " + body) if body else "")


def rep(*parts, **fields):
    body = " ".join(list(parts) + [f"{key}={value}" for key, value in fields.items()])
    return "REPORT" + ((" " + body) if body else "")


def rb(steps):
    return f"ROLLBACK steps={steps}"


def case_basic():
    return [
        reg("news", "EN", 12000),
        cap("news", 0, 1500, "headline", 28, "WHITE", 9200),
        cap("news", 1500, 3200, "details", 22, "YELLOW", 8600),
        fil(sort="start", order="asc"),
        rep(),
        "EXIT",
    ]


def case_workflow():
    return [
        reg("demo", "EN", 8000),
        reg("notes", "FR", 6000),
        cap("demo", 0, 900, "intro", 30, "CYAN", 7500),
        cap("demo", 900, 2400, "body", 24, "WHITE", 8100),
        cap("notes", 0, 1200, "bonjour", 20, "GREEN", 6700),
        upd("demo", 0, confidence=9000, color="MAGENTA"),
        rem("notes", 0),
        rep("track=demo"),
        rb(2),
        rep("top=3"),
        "QUIT",
    ]


def case_register_caption():
    return [
        reg("alpha", "EN", 5000),
        reg("beta", "DE", 7000),
        cap("alpha", 0, 1000, "one", 12, "WHITE", 1000),
        cap("alpha", 1000, 4000, "two", 48, "YELLOW", 9999),
        cap("beta", 250, 3000, "drei", 72, "CYAN", 5000),
        fil(track="alpha", sort="conf", order="asc"),
        rep("track=beta"),
        "EXIT",
    ]


def case_update_remove():
    return [
        reg("edit", "EN", 9000),
        cap("edit", 0, 800, "a", 18, "WHITE", 4000),
        cap("edit", 800, 2000, "b", 20, "YELLOW", 6000),
        cap("edit", 2000, 4500, "c", 26, "CYAN", 7000),
        upd("edit", 800, text="b2", size=44, color="MAGENTA", confidence=6500, end=2600),
        rem("edit", 0),
        fil(track="edit", sort="start", order="asc"),
        rb(2),
        fil(track="edit", sort="conf", order="desc"),
        "EXIT",
    ]


def case_filter_sort():
    return [
        reg("aa", "EN", 10000),
        reg("bb", "EN", 10000),
        reg("cc", "FR", 10000),
        cap("aa", 0, 500, "aa0", 10, "WHITE", 3000),
        cap("aa", 500, 900, "aa1", 11, "YELLOW", 3000),
        cap("bb", 0, 1200, "bb0", 12, "CYAN", 7000),
        cap("bb", 1200, 1500, "bb1", 13, "GREEN", 5000),
        cap("cc", 0, 1800, "cc0", 14, "MAGENTA", 9000),
        cap("cc", 1800, 4000, "cc1", 15, "WHITE", 1000),
        fil(lang="EN", sort="track"),
        fil(sort="end", order="desc", limit=4),
        fil(sort="conf", order="asc", min_conf=2001, max_conf=8999),
        fil(color="WHITE", min_duration=500),
        "EXIT",
    ]


def case_report_summary():
    return [
        reg("solo", "EN", 20000),
        reg("pair", "ES", 20000),
        reg("zero", "JA", 20000),
        cap("solo", 0, 1000, "s", 20, "WHITE", 10000),
        cap("pair", 0, 1000, "p0", 20, "YELLOW", 0),
        cap("pair", 1000, 3000, "p1", 20, "CYAN", 10001 - 1),
        fil(min_conf=9999),
        rep("top=2"),
        rep("top=1"),
        rep(),
        "EXIT",
    ]


def case_report_detail():
    return [
        reg("empty", "EN", 1000),
        reg("many", "EN", 5000),
        cap("many", 0, 100, "x", 4, "WHITE", 0),
        cap("many", 100, 200, "y", 144, "MAGENTA", 10000),
        cap("many", 200, 5000, "z", 30, "GREEN", 5000),
        rep("track=empty"),
        rep("track=many"),
        "EXIT",
    ]


def case_rollback_chain():
    return [
        reg("chain", "EN", 8000),
        cap("chain", 0, 500, "a", 10, "WHITE", 1000),
        cap("chain", 500, 1200, "b", 20, "YELLOW", 2000),
        upd("chain", 0, confidence=9000),
        rem("chain", 500),
        cap("chain", 1200, 2000, "c", 30, "CYAN", 3000),
        rb(3),
        fil(track="chain", sort="start"),
        rb(2),
        rep("track=chain"),
        rb(1),
        "EXIT",
    ]


def case_cross_state():
    return [
        reg("one", "EN", 4000),
        reg("two", "EN", 4000),
        cap("one", 0, 500, "o", 16, "WHITE", 1000),
        cap("two", 0, 500, "t", 16, "CYAN", 2000),
        upd("one", 0, text="o2", confidence=5000),
        upd("two", 0, text="t2", confidence=6000),
        rem("one", 0),
        fil(order="asc", sort="track"),
        rb(4),
        fil(order="asc", sort="track"),
        rep("track=one"),
        "EXIT",
    ]


def case_leaderboard_ties():
    return [
        reg("a", "EN", 3000),
        reg("b", "EN", 3000),
        reg("c", "EN", 3000),
        reg("d", "EN", 3000),
        cap("a", 0, 100, "a", 10, "WHITE", 8000),
        cap("b", 0, 100, "b", 10, "WHITE", 8000),
        cap("c", 0, 100, "c0", 10, "WHITE", 8000),
        cap("c", 100, 200, "c1", 10, "WHITE", 8000),
        cap("d", 0, 100, "d", 10, "WHITE", 9000),
        rep("top=4"),
        "EXIT",
    ]


def case_empty():
    return [
        "",
        fil(),
        rep(),
        rb(1),
        fil(limit=1),
        "EXIT",
    ]


def case_thresholds():
    return [
        reg("edge", "EN", 1000),
        cap("edge", 0, 1, "min", 4, "WHITE", 0),
        cap("edge", 1, 1000, "max", 144, "MAGENTA", 10000),
        cap("edge", 1, 1001, "bad", 144, "MAGENTA", 10000),
        cap("edge", 1, 2, "dup", 10, "WHITE", 5000),
        upd("edge", 0, end=0),
        fil(min_conf=10000, max_conf=10000),
        fil(min_duration=999),
        fil(sort="start", limit=1),
        rep("track=edge"),
        "EXIT",
    ]


def case_extremes():
    return [
        reg("badzero", "EN", 0),
        reg("badneg", "EN", -1),
        reg("badbig", "EN", 100000001),
        reg("ok", "EN", 10),
        cap("ok", -1, 3, "neg", 10, "WHITE", 5000),
        cap("ok", 0, 0, "zero", 10, "WHITE", 5000),
        cap("ok", 0, 11, "long", 10, "WHITE", 5000),
        cap("ok", 0, 1, "fine", 10, "WHITE", 10001),
        upd("ok", 0),
        rb(0),
        rb(99999999999),
        fil(limit=0),
        "EXIT",
    ]


def case_single_ties():
    return [
        reg("tie1", "EN", 2000),
        reg("tie2", "EN", 2000),
        cap("tie1", 0, 400, "same", 10, "WHITE", 6000),
        cap("tie2", 0, 400, "same", 10, "WHITE", 6000),
        cap("tie1", 400, 800, "tail", 10, "WHITE", 5000),
        fil(sort="conf", order="asc"),
        fil(sort="conf", order="desc", limit=2),
        fil(sort="track", order="desc"),
        rep("track=tie1"),
        "EXIT",
    ]


def case_early_exits():
    return [
        reg("go", "EN", 3000),
        cap("go", 0, 1000, "before", 20, "WHITE", 8000),
        "EXIT extra=1",
        fil(),
        rep(),
        "EXIT",
        "WIBBLE",
    ]


def case_loop_flow():
    return [
        "",
        cap("missing", 0, 1, "no", 10, "WHITE", 5000),
        reg("loop", "EN", 3000),
        "",
        cap("loop", 0, 1, "a", 10, "WHITE", 1000),
        upd("loop", 0),
        cap("loop", 1, 2, "b", 11, "YELLOW", 2000),
        fil(track="loop", order="asc", sort="start"),
        rep("track=loop"),
        "QUIT ignored=1",
        reg("never", "EN", 1000),
    ]


def case_err_syntax():
    return [
        "REGISTER",
        "REGISTER bad",
        "caption id=x",
        "REGISTER id=x id=y lang=EN duration_ms=100",
        "REGISTER ID=x lang=EN duration_ms=100",
        "WIBBLE",
        "REGISTER id=x lang=en duration_ms=100",
        "REGISTER id=x lang=EN duration_ms=101",
        "EXIT",
    ]


def case_err_domain():
    return [
        "REGISTER id=dup lang=EN duration_ms=2000",
        "REGISTER id=dup lang=EN duration_ms=2000",
        "CAPTION track=dup start=0 end=2001 text=x size=10 color=WHITE confidence=5000",
        "CAPTION track=missing start=0 end=10 text=x size=10 color=WHITE confidence=5000",
        "UPDATE track=dup start=0 confidence=1",
        "REMOVE track=dup start=0",
        "ROLLBACK steps=1",
        "REGISTER id=dup lang=EN duration_ms=2000",
        "CAPTION track=dup start=0 end=500 text=ok size=10 color=WHITE confidence=5000",
        "UPDATE track=dup start=0 confidence=9000",
        "ROLLBACK steps=99",
        "ROLLBACK steps=1",
        "REPORT track=dup",
        "EXIT",
    ]


def case_stress_scale():
    lines = []
    langs = ["EN", "FR", "DE", "ES"]
    colors = ["WHITE", "YELLOW", "CYAN", "GREEN", "MAGENTA"]
    for i in range(24):
        lines.append(reg(f"trk{i:02d}", langs[i % 4], 180000))
    for i in range(20):
        track = f"trk{i:02d}"
        for j in range(20):
            start = j * 7000
            lines.append(
                cap(
                    track, start, start + 3500, f"w{i}_{j}", 12 + (j % 30),
                    colors[(i + j) % 5], RNG.randrange(0, 10001),
                )
            )
    for k in range(50):
        track = f"trk{k % 20:02d}"
        start = (k * 3 % 20) * 7000
        lines.append(upd(track, start, confidence=RNG.randrange(0, 10001), size=8 + (k % 40)))
    for k in range(20):
        track = f"trk{k % 20:02d}"
        start = ((k * 7) % 20) * 7000
        lines.append(rem(track, start))
    for k in range(80):
        sort_key = ["conf", "start", "end", "track"][k % 4]
        order = "desc" if k % 3 else "asc"
        lines.append(
            fil(sort=sort_key, order=order, limit=1 + (k % 17),
                min_conf=(k * 137) % 7000, color=colors[k % 5])
        )
    for k in range(20):
        lines.append(rep("top=1"))
    lines.append("EXIT")
    return lines


def case_churn():
    lines = []
    colors = ["WHITE", "YELLOW", "CYAN", "GREEN", "MAGENTA"]
    for cycle in range(55):
        base = cycle * 2
        lines.append(reg(f"c{base:03d}", "EN", 12000))
        lines.append(reg(f"c{base + 1:03d}", "FR", 12000))
        for j in range(4):
            lines.append(
                cap(f"c{base + (j % 2):03d}", j * 1000, j * 1000 + 900,
                    f"t{cycle}_{j}", 12 + j, colors[(cycle + j) % 5],
                    RNG.randrange(0, 10001))
            )
        lines.append(upd(f"c{base:03d}", 0, confidence=RNG.randrange(0, 10001)))
        lines.append(rem(f"c{base + 1:03d}", 1000))
        lines.append(fil(track=f"c{base:03d}", sort="start"))
        lines.append(rb(1 + (cycle % 3)))
        if cycle % 4 == 0:
            lines.append(rep("top=3"))
        else:
            lines.append(fil(limit=3, sort="conf"))
    lines.append("EXIT")
    return lines


CASES_DATA = [
    ("01_smoke_basic", "smoke", case_basic(), "Single track register, captions, filter, report, exit."),
    ("02_smoke_workflow", "smoke", case_workflow(), "Two tracks with update/remove/rollback and reports."),
    ("03_func_register_caption", "functional", case_register_caption(), "Registration and cue insertion across languages."),
    ("04_func_update_remove", "functional", case_update_remove(), "Field updates, removal, filtering and inverse replay."),
    ("05_func_filter_sort", "functional", case_filter_sort(), "Predicate combinations and all primary sort modes."),
    ("06_func_report_summary", "functional", case_report_summary(), "Global averages, percentiles, outliers and top-K."),
    ("07_func_report_detail", "functional", case_report_detail(), "Empty and populated track detail formatting."),
    ("08_func_rollback_chain", "functional", case_rollback_chain(), "Chained LIFO rollback across create/update/remove."),
    ("09_func_cross_state", "functional", case_cross_state(), "Interleaved mutation on multiple tracks then rollback."),
    ("10_func_leaderboard_ties", "functional", case_leaderboard_ties(), "Stable leaderboard tie-breaking by count then id."),
    ("11_edge_empty", "boundary", case_empty(), "Blank lines and empty repository reads/rollback."),
    ("12_edge_thresholds", "boundary", case_thresholds(), "Exact min/max confidence, size, duration and ordering fences."),
    ("13_edge_zero_neg_extremes", "boundary", case_extremes(), "Zero, negative, overflow and invalid range probes."),
    ("14_edge_single_and_ties", "boundary", case_single_ties(), "Equal-confidence ordering and limit boundaries."),
    ("15_cf_early_exits", "control_flow", case_early_exits(), "Early exit/quit, invalid exit arguments and ignored tail."),
    ("16_cf_loop_continue_break", "control_flow", case_loop_flow(), "Blank lines, failed guards, recovery, and quit."),
    ("17_err_syntax_args", "error_handling", case_err_syntax(), "Malformed keys, duplicate keys, unknown command and recovery."),
    ("18_err_domain_recovery", "error_handling", case_err_domain(), "Domain failures followed by successful repairs and rollback."),
    ("19_stress_scale", "stress", case_stress_scale(), "Twenty-four tracks, four hundred cues, and 170 query mutations."),
    ("20_stress_adversarial_churn", "stress", case_churn(), "Repeated create/edit/remove/rollback/filter churn cycles."),
]


def main():
    records = []
    for case_id, tag, lines, description in CASES_DATA:
        path = CASES / f"{case_id}.in"
        text = "\n".join(lines)
        if not text.endswith("\n"):
            text += "\n"
        path.write_text(text, encoding="utf-8")
        records.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p182_videocaptioner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2, ensure_ascii=True) + "\n", encoding="utf-8"
    )
    print(f"generated {len(records)} cases")


if __name__ == "__main__":
    main()
