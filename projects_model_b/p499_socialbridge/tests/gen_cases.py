import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def emit(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip("\n") + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")


def profile_lines():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "REGISTER id=s2 name=Bo role=student field=Data city=NY",
        "REGISTER id=s3 name=Cy role=student field=AI city=SF",
        "REGISTER id=m1 name=Grace role=pro field=AI city=SF yoe=12 capacity=2",
        "REGISTER id=m2 name=Alan role=pro field=AI city=SF yoe=12 capacity=1",
        "REGISTER id=m3 name=Lin role=pro field=Data city=NY yoe=5 capacity=3",
    ]


def case_smoke_basic():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "REGISTER id=m1 name=Grace role=pro field=AI city=SF yoe=8 capacity=2",
        "SEARCH role=pro field=AI top=2",
        "REPORT",
        "EXIT",
    ]


def case_smoke_workflow():
    return profile_lines() + [
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=accept req=R1",
        "SEARCH role=pro field=AI top=3",
        "REPORT",
        "UPDATE id=m1 yoe=13 city=Boston",
        "MENTOR action=decline req=R1",
        "REPORT",
        "EXIT",
    ]


def case_profile_lifecycle():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "UPDATE id=s1 field=Systems city=LA",
        "UPDATE id=s1 city=LA",
        "REMOVE id=s1",
        "REPORT",
        "REGISTER id=s1 name=Ada2 role=student field=Data city=NY",
        "SEARCH role=student top=5",
        "EXIT",
    ]


def case_search_ranking():
    return profile_lines() + [
        "REGISTER id=m4 name=Edsger role=pro field=AI city=SF yoe=4 capacity=4",
        "REGISTER id=m5 name=Barbara role=pro field=AI city=SF yoe=12 capacity=2",
        "REGISTER id=m6 name=Donald role=pro field=AI city=Boston yoe=12 capacity=2",
        "SEARCH role=pro field=AI top=4",
        "SEARCH role=pro field=AI city=SF minyoe=5 top=20",
        "SEARCH role=pro top=2",
        "SEARCH role=student field=AI top=10",
        "EXIT",
    ]


def case_mentor_accept():
    return profile_lines() + [
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=request mentor=m1 mentee=s2",
        "MENTOR action=accept req=R1",
        "MENTOR action=request mentor=m2 mentee=s3",
        "MENTOR action=accept req=R2",
        "MENTOR action=request mentor=m1 mentee=s1",
        "SEARCH role=pro field=AI top=3",
        "REPORT",
        "EXIT",
    ]


def case_decline_capacity():
    return profile_lines() + [
        "MENTOR action=request mentor=m2 mentee=s1",
        "MENTOR action=accept req=R1",
        "MENTOR action=request mentor=m2 mentee=s2",
        "MENTOR action=request mentor=m3 mentee=s1",
        "MENTOR action=decline req=R2",
        "MENTOR action=decline req=R1",
        "MENTOR action=accept req=R3",
        "REPORT",
        "SEARCH role=pro field=Data top=3",
        "EXIT",
    ]


def case_remove_cascade():
    return profile_lines() + [
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=request mentor=m1 mentee=s3",
        "MENTOR action=accept req=R1",
        "REMOVE id=m1",
        "REPORT",
        "SEARCH role=pro field=AI top=3",
        "REMOVE id=s2",
        "REGISTER id=s2 name=Bo2 role=student field=Data city=NY",
        "MENTOR action=request mentor=m3 mentee=s2",
        "EXIT",
    ]


def case_rollback_chain():
    return profile_lines() + [
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=accept req=R1",
        "UPDATE id=m1 yoe=20",
        "REMOVE id=s2",
        "REPORT",
        "ROLLBACK steps=2",
        "REPORT",
        "ROLLBACK steps=3",
        "SEARCH role=pro top=3",
        "ROLLBACK steps=99",
        "ROLLBACK steps=0",
        "ROLLBACK steps=1",
        "EXIT",
    ]


def case_report_metrics():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "REGISTER id=s2 name=Bo role=student field=AI city=NY",
        "REGISTER id=s3 name=Cy role=student field=Data city=SF",
        "REGISTER id=m1 name=Grace role=pro field=AI city=SF yoe=1 capacity=3",
        "REGISTER id=m2 name=Alan role=pro field=AI city=NY yoe=2 capacity=2",
        "REGISTER id=m3 name=Lin role=pro field=Data city=SF yoe=8 capacity=1",
        "REGISTER id=m4 name=Edsger role=pro field=AI city=SF yoe=9 capacity=3",
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=request mentor=m1 mentee=s2",
        "MENTOR action=accept req=R1",
        "MENTOR action=decline req=R2",
        "MENTOR action=request mentor=m3 mentee=s3",
        "MENTOR action=accept req=R3",
        "REPORT",
        "EXIT",
    ]


def case_field_ties():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "REGISTER id=m1 name=A role=pro field=Zeta city=SF yoe=1 capacity=1",
        "REGISTER id=m2 name=B role=pro field=Alpha city=SF yoe=1 capacity=1",
        "REGISTER id=m3 name=C role=pro field=Alpha city=SF yoe=1 capacity=1",
        "REGISTER id=m4 name=D role=pro field=Beta city=SF yoe=1 capacity=1",
        "REPORT",
        "REPORT",
        "EXIT",
    ]


def case_edge_empty():
    return ["", "   ", "\t", "EXIT"]


def case_edge_thresholds():
    return [
        "REGISTER id=m0 name=Zero role=pro field=AI city=SF yoe=0 capacity=0",
        "REGISTER id=m60 name=Max role=pro field=AI city=SF yoe=60 capacity=10",
        "REGISTER id=s1 name=Ada role=student field=AI city=SF yoe=0 capacity=0",
        "SEARCH role=pro minyoe=0 top=1",
        "SEARCH role=pro minyoe=60 top=20",
        "MENTOR action=request mentor=m0 mentee=s1",
        "MENTOR action=accept req=R1",
        "ROLLBACK steps=5",
        "REPORT",
        "SEARCH role=pro minyoe=61 top=20",
        "SEARCH role=pro top=21",
        "MENTOR action=request mentor=m60 mentee=s1",
        "MENTOR action=accept req=R1",
        "EXIT",
    ]


def case_zero_neg_extremes():
    return [
        "REGISTER id=s1 name=A_B role=student field=F1 city=C1",
        "REGISTER id=m1 name=X-Y role=pro field=F1 city=C1 yoe=0 capacity=0",
        "REGISTER id=m2 name=Z role=pro field=F1 city=C1 yoe=0 capacity=0",
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=accept req=R1",
        "SEARCH role=pro field=F1 top=5",
        "UPDATE id=m1 yoe=-1",
        "UPDATE id=m2 capacity=-2",
        "REGISTER id=bad! role=pro field=F1 city=C1",
        "REPORT",
        "EXIT",
    ]


def case_single_ties():
    return [
        "REGISTER id=p1 name=Solo role=pro field=AI city=SF yoe=7 capacity=3",
        "SEARCH role=pro top=5",
        "REPORT",
        "REGISTER id=p2 name=Tie role=pro field=AI city=SF yoe=7 capacity=3",
        "REGISTER id=p3 name=Tie2 role=pro field=AI city=SF yoe=7 capacity=3",
        "SEARCH role=pro top=2",
        "SEARCH role=pro top=20",
        "EXIT",
    ]


def case_early_exits():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "EXIT extra=1",
        "UPDATE id=s1 city=LA",
        "REPORT",
        "QUIT",
        "REGISTER id=s2 name=Never role=student field=AI city=SF",
    ]


def case_loop_continue_break():
    return [
        "",
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "   ",
        "UPDATE id=s1 city=LA",
        "BADCOMMAND",
        "UPDATE id=s1 city=NY",
        "MENTOR action=request mentor=missing mentee=s1",
        "UPDATE id=s1 field=Data",
        "\t",
        "REPORT",
        "SEARCH role=student top=1",
        "EXIT",
    ]


def case_syntax_args():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "REGISTER id=s2 name=Bo role=student field=AI city=SF",
        "REGISTER id=s3 name=Cy role=student field=AI city=SF",
        "REGISTER id=s2 name=Duplicate role=student field=AI city=SF",
        "REGISTER id=s4 name=Bad role=intern field=AI city=SF",
        "REGISTER id=s5 name=Bad role=student field=AI city=SF yoe=2",
        "REGISTER id=s6 name=Extra role=student field=AI city=SF color=red",
        "REGISTER id=s7 name=Missing",
        "SEARCH role=pro extra=1",
        "REPORT extra=1",
        "MENTOR action=request mentor=s1 mentee=s2",
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=fly req=R1",
        "UPDATE id=s1",
        "EXIT broken=",
        "ROLLBACK",
        "EXIT",
    ]


def case_domain_recovery():
    return [
        "REGISTER id=s1 name=Ada role=student field=AI city=SF",
        "REGISTER id=s2 name=Bo role=student field=AI city=SF",
        "REGISTER id=m1 name=Grace role=pro field=AI city=SF yoe=5 capacity=1",
        "MENTOR action=request mentor=s1 mentee=s2",
        "MENTOR action=request mentor=m1 mentee=m1",
        "MENTOR action=request mentor=m1 mentee=s1",
        "MENTOR action=accept req=R1",
        "MENTOR action=request mentor=m1 mentee=s2",
        "MENTOR action=accept req=R1",
        "MENTOR action=accept req=R2",
        "MENTOR action=accept req=R9",
        "REMOVE id=s2",
        "MENTOR action=request mentor=m1 mentee=s2",
        "UPDATE id=s1 yoe=3",
        "REGISTER id=s3 name=Cy role=student field=AI city=SF",
        "MENTOR action=request mentor=m1 mentee=s3",
        "MENTOR action=accept req=R2",
        "REPORT",
        "EXIT",
    ]


def case_stress_scale():
    lines = []
    for i in range(1, 81):
        lines.append(
            "REGISTER id=m{0:03d} name=M{0:03d} role=pro field=f{1} city=c{2} "
            "yoe={3} capacity={4}".format(
                i, i % 5, i % 3, i % 61, i % 11
            )
        )
    for i in range(1, 121):
        lines.append(
            "REGISTER id=s{0:03d} name=S{0:03d} role=student field=f{1} city=c{2}"
            .format(i, i % 5, i % 3)
        )
    for _ in range(150):
        lines.append(
            "MENTOR action=request mentor=m{0:03d} mentee=s{1:03d}".format(
                RNG.randint(1, 80), RNG.randint(1, 120)
            )
        )
    for i in range(1, 81):
        lines.append(
            "MENTOR action={0} req=R{1}".format(
                "accept" if i % 3 else "decline", i
            )
        )
    for _ in range(60):
        lines.append(
            "SEARCH role=pro field=f{0} top={1}".format(
                RNG.randint(0, 4), RNG.randint(1, 5)
            )
        )
    for i in range(20):
        lines.append("REPORT")
    for i in range(1, 11):
        lines.append("UPDATE id=m{0:03d} yoe={1}".format(i * 7, i * 5))
    lines.append("ROLLBACK steps=12")
    lines.append("ROLLBACK steps=4")
    lines.append("SEARCH role=pro top=5")
    lines.append("REPORT")
    return lines


def case_stress_churn():
    lines = []
    for i in range(1, 51):
        role = "pro" if i <= 25 else "student"
        extra = " yoe={0} capacity={1}".format(i % 20, 1 + i % 5) if role == "pro" else ""
        lines.append(
            "REGISTER id=u{0:03d} name=U{0:03d} role={1} field=f{2} city=c{3}{4}"
            .format(i, role, i % 4, i % 3, extra)
        )
    for step in range(470):
        kind = step % 10
        key = 1 + (step * 7) % 50
        if kind == 0:
            lines.append("UPDATE id=u{0:03d} city=c{1}".format(key, step % 3))
        elif kind == 1:
            lines.append(
                "MENTOR action=request mentor=u{0:03d} mentee=u{1:03d}".format(
                    1 + step % 25, 26 + step % 25
                )
            )
        elif kind == 2:
            lines.append(
                "MENTOR action={0} req=R{1}".format(
                    "accept" if step % 4 else "decline", 1 + step % 30
                )
            )
        elif kind == 3:
            lines.append(
                "SEARCH role=pro field=f{0} top={1}".format(step % 4, 1 + step % 5)
            )
        elif kind == 4:
            lines.append("ROLLBACK steps={0}".format(1 + step % 3))
        elif kind == 5:
            lines.append("REMOVE id=u{0:03d}".format(key))
        elif kind == 6:
            lines.append("REPORT")
        elif kind == 7:
            lines.append(
                "REGISTER id=x{0:03d} name=X{0:03d} role=student field=f{1} city=c{2}"
                .format(step, step % 4, step % 3)
            )
        elif kind == 8:
            lines.append("SEARCH role=student minyoe=0 top=3")
        else:
            lines.append("UPDATE id=u{0:03d} yoe={1}".format(1 + step % 25, step % 61))
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


SPECS = [
    ("01_smoke_basic", "smoke", case_smoke_basic(), "Basic registration, search, and report."),
    ("02_smoke_workflow", "smoke", case_smoke_workflow(), "End-to-end mentorship workflow."),
    ("03_func_profile_lifecycle", "functional", case_profile_lifecycle(), "Register, update, remove, and recreate a profile."),
    ("04_func_search_ranking", "functional", case_search_ranking(), "Filtering, scoring, and multi-key top-K order."),
    ("05_func_mentor_accept", "functional", case_mentor_accept(), "Accept requests and detect duplicate pairs."),
    ("06_func_decline_capacity", "functional", case_decline_capacity(), "Decline flow and capacity refusal."),
    ("07_func_remove_cascade", "functional", case_remove_cascade(), "Removing a mentor cascades through requests."),
    ("08_func_rollback_chain", "functional", case_rollback_chain(), "Nested rollback restores prior snapshots."),
    ("09_func_report_metrics", "functional", case_report_metrics(), "Yoe rollups and acceptance basis points."),
    ("10_func_report_fields", "functional", case_field_ties(), "Field histogram with lexical tie-break."),
    ("11_edge_empty", "boundary", case_edge_empty(), "Blank and whitespace-only lines are ignored."),
    ("12_edge_thresholds", "boundary", case_edge_thresholds(), "Exact yoe, capacity, top, and rollback limits."),
    ("13_edge_zero_neg_extremes", "boundary", case_zero_neg_extremes(), "Zero scores and negative argument rejection."),
    ("14_edge_single_and_ties", "boundary", case_single_ties(), "Single-row and equal-score ranking ties."),
    ("15_cf_early_exits", "control_flow", case_early_exits(), "Guarded EXIT/QUIT termination paths."),
    ("16_cf_loop_continue_break", "control_flow", case_loop_continue_break(), "Blank lines and bad commands do not stop iteration."),
    ("17_err_syntax_args", "error_handling", case_syntax_args(), "Malformed tokens, keys, and missing arguments."),
    ("18_err_domain_recovery", "error_handling", case_domain_recovery(), "Domain errors followed by valid recovery commands."),
    ("19_stress_scale", "stress", case_stress_scale(), "520-command mixed-scale deterministic workload."),
    ("20_stress_adversarial_churn", "stress", case_stress_churn(), "Interleaved create, update, remove, resolve, and rewind churn."),
]

manifest = {
    "schema_version": "2.0",
    "task_id": "p499_socialbridge",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}
for case_id, tag, lines, description in SPECS:
    emit(case_id, tag, lines, description)
    manifest["cases"].append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated {0} deterministic cases".format(len(manifest["cases"])))
