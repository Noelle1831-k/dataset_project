import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"


def add(case_id, tag, text, description):
    return {
        "id": case_id,
        "tag": tag,
        "text": text.strip("\n") + "\n",
        "description": description,
    }


def manual_cases():
    data = []
    data.append(add("01_smoke_basic", "smoke", """
REGISTER id=sub01 lang=EN segments=12 chars=240
UPDATE id=sub01 progress=4 quality=4200
FILTER lang=EN
REPORT
REGISTER id=sub02 lang=FR segments=8 chars=90
EXIT
REGISTER id=late lang=DE segments=3 chars=10
""", "Register, update, filter and report basic state."))
    data.append(add("02_smoke_workflow", "smoke", """
REGISTER id=docA lang=EN segments=20 chars=500
UPDATE id=docA progress=20 quality=9200
FINALIZE id=docA
REGISTER id=docB lang=ES segments=10 chars=160
UPDATE id=docB progress=6 quality=7100
REMOVE id=docB
ROLLBACK id=docB steps=1
FILTER sort=score order=desc
REPORT
QUIT
""", "Full register-update-finalize-remove-rollback workflow."))
    data.append(add("03_func_register_update_finalize", "functional", """
REGISTER id=r1 lang=DE segments=40 chars=800
UPDATE id=r1 progress=10 quality=4800
UPDATE id=r1 progress=40 quality=5000
UPDATE id=r1 quality=8100
FINALIZE id=r1
FILTER status=FINALIZED
REPORT
""", "Lifecycle transition from ACTIVE to REVIEW to READY to FINALIZED."))
    data.append(add("04_func_quality_gates", "functional", """
REGISTER id=q1 lang=EN segments=50 chars=500
UPDATE id=q1 progress=50 quality=2499
UPDATE id=q1 quality=2500
UPDATE id=q1 quality=7999
UPDATE id=q1 quality=8000
FINALIZE id=q1
""", "Quality floor and ready gate around exact thresholds."))
    data.append(add("05_func_filters", "functional", """
REGISTER id=a1 lang=EN segments=30 chars=210
REGISTER id=a2 lang=EN segments=20 chars=90
REGISTER id=a3 lang=FR segments=15 chars=180
REGISTER id=a4 lang=DE segments=10 chars=50
UPDATE id=a1 progress=30 quality=8600
UPDATE id=a2 progress=8 quality=5100
UPDATE id=a3 progress=15 quality=7600
UPDATE id=a4 progress=1 quality=2400
FILTER lang=EN
FILTER status=READY
FILTER min=5000 max=7600
""", "Language, status and inclusive quality range filtering."))
    data.append(add("06_func_sort_ties", "functional", """
REGISTER id=t1 lang=EN segments=10 chars=100
REGISTER id=t2 lang=EN segments=30 chars=300
REGISTER id=t3 lang=EN segments=20 chars=200
REGISTER id=t4 lang=FR segments=40 chars=400
UPDATE id=t1 progress=4 quality=7000
UPDATE id=t2 progress=6 quality=7000
UPDATE id=t3 progress=2 quality=7000
UPDATE id=t4 progress=8 quality=9000
FILTER sort=quality order=desc limit=3
FILTER sort=chars order=asc limit=4
""", "Multi-key deterministic tie-breaking and top-K filtering."))
    data.append(add("07_func_rollback_chain", "functional", """
REGISTER id=z1 lang=EN segments=25 chars=125
UPDATE id=z1 progress=5 quality=3000
UPDATE id=z1 progress=10 quality=6000
UPDATE id=z1 progress=20 quality=9000
ROLLBACK id=z1 steps=1
FILTER
ROLLBACK id=z1 steps=2
FILTER
REPORT
""", "Chained rollback restores older journal snapshots."))
    data.append(add("08_func_rollback_resurrection", "functional", """
REGISTER id=x1 lang=FR segments=16 chars=64
UPDATE id=x1 progress=8 quality=8200
REMOVE id=x1
ROLLBACK id=x1 steps=1
FILTER status=ACTIVE
ROLLBACK id=x1 steps=1
FILTER status=PENDING
""", "Removal rollback resurrects an entity, then reverts its update."))
    data.append(add("09_func_metrics", "functional", """
REGISTER id=m1 lang=EN segments=20 chars=200
REGISTER id=m2 lang=EN segments=40 chars=400
REGISTER id=m3 lang=FR segments=30 chars=150
REGISTER id=m4 lang=DE segments=10 chars=80
UPDATE id=m1 progress=10 quality=7000
UPDATE id=m2 progress=40 quality=3000
UPDATE id=m3 progress=30 quality=10000
FINALIZE id=m3
UPDATE id=m4 quality=8800
REPORT
FILTER sort=score order=desc limit=2
REPORT
""", "Aggregate mean, median, percentile and leaderboard reporting."))
    data.append(add("10_func_cross_command", "functional", """
REGISTER id=c1 lang=ES segments=60 chars=900
REGISTER id=c2 lang=ES segments=12 chars=30
UPDATE id=c1 progress=60 quality=9500
FINALIZE id=c1
UPDATE id=c1 quality=9900
FILTER status=FINALIZED
REMOVE id=c2
ROLLBACK id=c2 steps=1
UPDATE id=c2 progress=12 quality=8400
FINALIZE id=c2
FILTER lang=ES sort=score order=asc
REPORT
""", "State persists across immutable finalization and resurrection."))
    data.append(add("11_edge_empty", "boundary", """


EXIT
""", "Empty and whitespace-only input is ignored."))
    data.append(add("12_edge_thresholds", "boundary", """
REGISTER id=e1 lang=EN segments=10 chars=10
REGISTER id=e2 lang=EN segments=10 chars=10
REGISTER id=e3 lang=EN segments=10 chars=10
REGISTER id=e4 lang=EN segments=10 chars=10
UPDATE id=e1 progress=10 quality=2499
UPDATE id=e2 progress=10 quality=2500
UPDATE id=e3 progress=10 quality=7999
UPDATE id=e4 progress=10 quality=8000
FILTER min=2500 max=2500
FILTER status=READY
FILTER limit=0
REPORT
""", "Exact boundary sweeps for gates, ranges and limits."))
    data.append(add("13_edge_zero_neg_extremes", "boundary", """
REGISTER id=n1 lang=EN segments=0 chars=0
REGISTER id=n2 lang=en segments=5 chars=10
REGISTER id=n3 lang=EN segments=5 chars=-5
REGISTER id=n4 lang=E1 segments=5 chars=5
REGISTER id=n5 lang=EN segments=100001 chars=0
REGISTER id=zero lang=EN segments=10 chars=0
UPDATE id=zero progress=0 quality=10000
UPDATE id=zero progress=10 quality=0
UPDATE id=zero progress=0 quality=0
FILTER min=10001
FILTER limit=-1
FILTER status=ready
REPORT
""", "Zero values, negative values, oversized values and case errors."))
    data.append(add("14_edge_single_ties", "boundary", """
REGISTER id=one lang=EN segments=1 chars=0
UPDATE id=one progress=1 quality=8000
FINALIZE id=one
FILTER
FILTER sort=id order=desc
FILTER sort=score order=desc limit=1
""", "Single entity and exact tie ordering."))
    data.append(add("15_cf_early_exits", "control_flow", """
REGISTER id=stop1 lang=EN segments=5 chars=25
UPDATE id=stop1 progress=2 quality=6000
EXIT
REMOVE id=stop1
REPORT
""", "EXIT terminates the stream and ignores trailing commands."))
    data.append(add("16_cf_loop_continue_break", "control_flow", """

REGISTER id=loop1 lang=EN segments=8 chars=40
BROKEN
UPDATE id=loop1 progress=3 quality=5500
FILTER sort=quality order=desc limit=1
FILTER unknown=7
UPDATE id=loop1 progress=8 quality=8300
REPORT
EXIT junk
QUIT
""", "Blank, malformed and invalid lines continue; clean QUIT stops."))
    data.append(add("17_err_syntax_args", "error_handling", """
REGISTER
REGISTER id
REGISTER id=s1 lang=EN segments=3 chars=0 extra=1
REGISTER id=s1 id=s2 lang=EN segments=3 chars=0
REGISTER id=s1 lang=EN segments=3 chars=0
register id=s2 lang=EN segments=3 chars=0
FILTER sort=quality order=sideways
FILTER min=abc
UPDATE id=s1 progress=2 quality=3 extra=1
UPDATE id=s1 progress=2 quality=3
REPORT extra=1
""", "Malformed syntax and bad arguments followed by recovery."))
    data.append(add("18_err_domain_recovery", "error_handling", """
UPDATE id=ghost progress=1
REGISTER id=rec lang=EN segments=10 chars=10
REGISTER id=rec lang=EN segments=10 chars=10
UPDATE id=rec progress=20 quality=9000
UPDATE id=rec quality=9000
UPDATE id=rec progress=10
ROLLBACK id=rec steps=5
FINALIZE id=rec
UPDATE id=rec quality=9000
REMOVE id=rec
REMOVE id=rec
ROLLBACK id=rec steps=1
FILTER status=FINALIZED
REPORT
""", "Domain errors recover, then finalize/remove/rollback succeed."))
    return data


def stress_cases():
    rng = random.Random(7777)
    langs = ["EN", "FR", "DE", "ES", "JA"]
    lines = []
    totals = {}
    for i in range(50):
        job_id = f"s{i:02d}"
        total = rng.randint(40, 220)
        totals[job_id] = total
        lang = langs[i % len(langs)]
        lines.append(f"REGISTER id={job_id} lang={lang} segments={total} chars={total * rng.randint(2, 8)}")
    for _round in range(8):
        for i in range(50):
            job_id = f"s{i:02d}"
            progress = rng.randint(0, totals[job_id])
            quality = rng.randint(0, 10000)
            lines.append(f"UPDATE id={job_id} progress={progress} quality={quality}")
    for i in range(60):
        job_id = f"s{rng.randrange(50):02d}"
        action = i % 6
        if action == 0:
            lines.append(f"FILTER lang={langs[rng.randrange(len(langs))]} sort=quality order=desc limit=5")
        elif action == 1:
            lines.append("REPORT")
        elif action == 2:
            lines.append(f"ROLLBACK id={job_id} steps={rng.randint(1, 2)}")
        elif action == 3:
            lines.append(f"REMOVE id={job_id}")
        elif action == 4:
            lines.append(f"FINALIZE id={job_id}")
        else:
            lines.append(f"FILTER status=READY min={rng.randint(0, 8000)} max=10000 limit=6")
    lines.append("REPORT")
    lines.append("EXIT")
    scale = add("19_stress_scale", "stress", "\n".join(lines), "Five hundred plus deterministic register/update/query commands.")

    churn = []
    totals = {}
    for i in range(24):
        job_id = f"ch{i:02d}"
        total = rng.randint(10, 90)
        totals[job_id] = total
        churn.append(f"REGISTER id={job_id} lang={langs[i % len(langs)]} segments={total} chars={total * 4}")
    pool = [f"ch{i:02d}" for i in range(24)]
    for cycle in range(420):
        action = cycle % 7
        job_id = pool[rng.randrange(len(pool))]
        if action == 0:
            churn.append(f"UPDATE id={job_id} progress={rng.randint(0, totals[job_id])} quality={rng.randint(0, 10000)}")
        elif action == 1:
            churn.append(f"ROLLBACK id={job_id} steps={rng.randint(1, 2)}")
        elif action == 2:
            churn.append(f"REMOVE id={job_id}")
        elif action == 3:
            churn.append(f"FILTER sort=score order=desc limit={rng.randint(0, 4)}")
        elif action == 4:
            churn.append("REPORT")
        elif action == 5:
            churn.append(f"UPDATE id={job_id} quality={rng.randint(2500, 10000)}")
        else:
            churn.append(f"FILTER status=ACTIVE lang={langs[rng.randrange(len(langs))]}")
    churn.append("FILTER sort=id order=asc limit=10")
    churn.append("REPORT")
    churn.append("QUIT")
    adversarial = add("20_stress_adversarial_churn", "stress", "\n".join(churn), "Interleaved create, update, remove, rollback and query churn.")
    return [scale, adversarial]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = manual_cases() + stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p425_video_subtitle_translator_pro",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        name = case["id"] + ".in"
        (CASES / name).write_text(case["text"], encoding="utf-8")
        manifest["cases"].append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
