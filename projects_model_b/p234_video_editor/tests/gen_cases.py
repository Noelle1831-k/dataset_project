"""Generate the deterministic 20-case video-editor protocol suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)


def block(commands, stop="EXIT"):
    """Render commands with a final explicit exit token."""
    return "\n".join(list(commands) + [stop, ""])


def empty_case():
    return "\n\nREPORT top=0\nFILTER kind=video\nROLLBACK version=0\n\nEXIT\n"


def threshold_case():
    return block([
        "IMPORT id=tiny kind=image dur=1",
        "IMPORT id=long kind=video dur=3600000",
        "PLACE asset=tiny at=0 in=0 out=1",
        "PLACE asset=long at=3600000 in=0 out=3600000",
        "MODIFY id=c1 effect=blur strength=1 gain=-1000",
        "MODIFY id=c2 effect=sharpen strength=100 gain=1000",
        "FILTER min=1 max=1 sort=dur order=asc",
        "FILTER effect=blur strength=1 limit=1",
        "REPORT top=1",
    ])


def extremes_case():
    return block([
        "IMPORT id=canvas kind=video dur=3600000",
        "IMPORT id=loud kind=audio dur=3600000",
        "PLACE asset=canvas at=0 in=0 out=3600000 track=v2",
        "PLACE asset=loud at=3600000 in=0 out=3600000 track=a2",
        "MODIFY id=c1 gain=-1000",
        "MODIFY id=c2 gain=1000",
        "FILTER min=0 max=0",
        "REPORT top=0",
        "ROLLBACK version=0",
        "REPORT",
    ])


def ties_case():
    return block([
        "IMPORT id=beta kind=video dur=1000",
        "IMPORT id=alpha kind=image dur=1000",
        "IMPORT id=gamma kind=video dur=1000",
        "PLACE asset=beta at=500 in=0 out=400",
        "PLACE asset=alpha at=500 in=0 out=400",
        "PLACE asset=gamma at=500 in=0 out=400",
        "FILTER sort=dur order=desc",
        "FILTER sort=asset order=desc",
        "FILTER sort=id order=desc limit=2",
        "REPORT top=3",
    ])


def functional_case(number):
    if number == 3:
        return block([
            "IMPORT id=v1 kind=video dur=100000",
            "IMPORT id=aud kind=audio dur=90000",
            "IMPORT id=pic kind=image dur=15000",
            "IMPORT id=title kind=text dur=20000",
            "PLACE asset=v1 at=0 in=0 out=10000",
            "PLACE asset=aud at=0 in=1000 out=9000 track=a2",
            "PLACE asset=pic at=12000 in=500 out=4500 track=v2",
            "PLACE asset=title at=3000 in=0 out=2000",
            "FILTER sort=kind",
            "REPORT top=4",
        ])
    if number == 4:
        return block([
            "IMPORT id=source kind=video dur=60000",
            "PLACE asset=source at=500 in=1000 out=8000 track=v2",
            "MODIFY id=c1 at=2000 in=1500 out=10500 track=v1 effect=sepia strength=70 gain=-350",
            "MODIFY id=c1 in=2500 out=9500",
            "MODIFY id=c1 effect=none",
            "MODIFY id=c1 effect=sharpen strength=100",
            "FILTER id_is_not_a_key=1",
            "FILTER",
        ])
    if number == 5:
        return block([
            "IMPORT id=a kind=video dur=20000",
            "IMPORT id=b kind=audio dur=20000",
            "PLACE asset=a at=0 in=0 out=4000",
            "PLACE asset=b at=0 in=0 out=4000",
            "PLACE asset=a at=8000 in=4000 out=10000",
            "REMOVE id=c2",
            "FILTER",
            "REMOVE id=c1",
            "REPORT top=2",
            "ROLLBACK version=3",
            "FILTER sort=id",
        ])
    if number == 6:
        return block([
            "IMPORT id=a kind=video dur=50000",
            "PLACE asset=a at=0 in=0 out=5000",
            "MODIFY id=c1 effect=blur",
            "REMOVE id=c1",
            "ROLLBACK version=2",
            "MODIFY id=c1 gain=125",
            "ROLLBACK version=1",
            "PLACE asset=a at=1000 in=500 out=2500",
            "ROLLBACK version=4",
            "REPORT top=0",
        ])
    if number == 7:
        return block([
            "IMPORT id=zulu kind=video dur=30000",
            "IMPORT id=alpha kind=audio dur=30000",
            "PLACE asset=zulu at=2000 in=0 out=5000 track=v2",
            "PLACE asset=alpha at=1000 in=0 out=2000 track=a1",
            "PLACE asset=zulu at=5000 in=2000 out=10000 track=v1",
            "PLACE asset=alpha at=1000 in=5000 out=9000 track=a2",
            "FILTER sort=start order=desc",
            "FILTER sort=asset order=asc",
            "FILTER sort=effect order=desc",
            "FILTER sort=id order=desc",
        ])
    if number == 8:
        return block([
            "IMPORT id=v kind=video dur=40000",
            "IMPORT id=a kind=audio dur=40000",
            "PLACE asset=v at=0 in=0 out=1000",
            "PLACE asset=v at=1000 in=0 out=3000",
            "PLACE asset=a at=0 in=0 out=3000 track=a2",
            "PLACE asset=v at=5000 in=0 out=6000 track=v2",
            "MODIFY id=c2 effect=blur strength=25",
            "MODIFY id=c3 gain=200",
            "FILTER kind=video min=2000 max=4000",
            "FILTER effect=none sort=dur order=desc",
            "FILTER track=a1",
            "FILTER limit=0",
            "FILTER kind=audio limit=1",
        ])
    if number == 9:
        return block([
            "IMPORT id=a kind=video dur=10000",
            "IMPORT id=b kind=audio dur=10000",
            "PLACE asset=a at=0 in=0 out=1000",
            "PLACE asset=b at=500 in=0 out=2500 track=a1",
            "PLACE asset=a at=2000 in=0 out=7000 track=v2",
            "PLACE asset=b at=4000 in=0 out=4000 track=a2",
            "MODIFY id=c2 effect=blur",
            "MODIFY id=c4 gain=-500",
            "REPORT top=2",
            "REPORT top=0",
            "FILTER sort=dur",
        ])
    if number == 10:
        return block([
            "IMPORT id=solo kind=video dur=99999",
            "PLACE asset=solo at=0 in=0 out=99999",
            "MODIFY id=c1 effect=blur strength=99 gain=999",
            "ROLLBACK version=1",
            "REPORT top=1",
            "PLACE asset=solo at=100 in=90000 out=99999 track=v2",
            "MODIFY id=c1 effect=sepia strength=5",
            "FILTER",
            "ROLLBACK version=2",
        ])
    return block(["REPORT"])


def smoke_case(number):
    if number == 1:
        return block([
            "IMPORT id=hero kind=video dur=120000",
            "IMPORT id=music kind=audio dur=180000",
            "PLACE asset=hero at=0 in=1000 out=5000",
            "PLACE asset=music at=0 in=0 out=8000 track=a1",
            "FILTER",
            "REPORT top=2",
        ])
    return block([
        "IMPORT id=intro kind=video dur=60000",
        "PLACE asset=intro at=0 in=0 out=4000",
        "MODIFY id=c1 effect=blur strength=40",
        "MODIFY id=c1 gain=250",
        "IMPORT id=bed kind=audio dur=60000",
        "PLACE asset=bed at=0 in=1000 out=9000 track=a1",
        "REMOVE id=c1",
        "ROLLBACK version=2",
        "REPORT top=1",
    ])


def control_case(number):
    if number == 15:
        return "IMPORT id=first kind=video dur=10000\n\nPLACE asset=first at=0 in=0 out=500\nFILTER\nEXIT\nIMPORT id=ignored kind=video dur=1\n"
    return block([
        "",
        "IMPORT id=a kind=video dur=20000",
        "",
        "PLACE asset=a at=0 in=0 out=300",
        "PLACE asset=a at=500 in=0 out=800",
        "FILTER min=100 max=500 sort=dur order=desc",
        "",
        "FILTER kind=video effect=none limit=1",
        "REPORT top=0",
        "PLACE asset=a at=900 in=0 out=900",
        "FILTER track=a1",
        "FILTER track=v1",
    ], stop="QUIT")


def error_syntax():
    return block([
        "BOGUS x=1",
        "IMPORT id=x kind=video",
        "IMPORT id=x kind=video dur=abc",
        "IMPORT id=x kind=clip dur=100",
        "IMPORT id=x kind=video dur=100 dur=200",
        "IMPORT x kind=video dur=100",
        "IMPORT id=x kind=video dur=-1",
        "IMPORT id=x kind=video dur=100",
        "FILTER sort=bogus",
        "FILTER min=10 max=5",
        "FILTER limit=999",
        "REPORT top=6",
        "REPORT top=oops",
        "FILTER",
    ])


def error_domain():
    return block([
        "PLACE asset=ghost at=0 in=0 out=10",
        "IMPORT id=v kind=video dur=1000",
        "PLACE asset=v at=0 in=500 out=500",
        "PLACE asset=v at=-1 in=0 out=10",
        "PLACE asset=v at=0 in=0 out=10 track=a1",
        "PLACE asset=v at=0 in=0 out=1000",
        "MODIFY id=ghost gain=10",
        "MODIFY id=c1 effect=blur strength=0",
        "MODIFY id=c1 effect=none strength=10",
        "MODIFY id=c1 effect=blur",
        "MODIFY id=c1 in=900 out=100",
        "ROLLBACK version=99",
        "MODIFY id=c1 gain=-500",
        "FILTER",
        "REPORT",
    ])


def stress_scale():
    commands = []
    assets = []
    for index in range(12):
        ident = "asset" + str(index)
        assets.append(ident)
        commands.append("IMPORT id=%s kind=video dur=%d" %
                        (ident, 50000 + index * 1000))
    next_id = 1
    for step in range(170):
        asset = assets[step % 12]
        start = (step * 700) % 1200000
        length = 500 + (step * 37) % 9000
        commands.append("PLACE asset=%s at=%d in=0 out=%d track=%s" %
                        (asset, start, length, "v1" if step % 2 == 0 else "v2"))
        commands.append("MODIFY id=c%d effect=%s strength=%d gain=%d" %
                        (next_id, ("blur", "sepia", "sharpen")[step % 3],
                         10 + step % 91, -200 + step % 401))
        if step % 4 == 0:
            commands.append("FILTER sort=dur order=desc limit=7")
        if step % 5 == 0:
            commands.append("REPORT top=3")
        if step % 7 == 0:
            commands.append("REMOVE id=c%d" % (next_id - 3))
        next_id += 1
    commands.extend(["FILTER kind=video min=500 max=4000 sort=start limit=10",
                     "REPORT top=5"])
    return block(commands)


def stress_churn():
    commands = [
        "IMPORT id=base kind=video dur=100000",
        "IMPORT id=sound kind=audio dur=100000",
    ]
    next_id = 1
    for cycle in range(50):
        commands.append("PLACE asset=base at=%d in=0 out=%d" %
                        ((cycle * 101) % 5000, 200 + cycle % 600))
        commands.append("MODIFY id=c%d effect=blur strength=%d gain=%d" %
                        (next_id, 1 + cycle % 100, -100 + cycle % 201))
        commands.append("REMOVE id=c%d" % next_id)
        commands.append("FILTER sort=id desc limit=3")
        if cycle % 10 == 9:
            commands.append("ROLLBACK version=2")
            next_id = 1
        else:
            next_id += 1
        if cycle % 6 == 0:
            commands.append("REPORT top=2")
        if cycle % 8 == 0:
            commands.append("IMPORT id=extra%d kind=audio dur=5000" % cycle)
    commands.append("REPORT top=5")
    return block(commands)


def cases():
    result = [
        ("01_smoke_basic", "smoke", smoke_case(1)),
        ("02_smoke_workflow", "smoke", smoke_case(2)),
        ("03_func_import_place", "functional", functional_case(3)),
        ("04_func_modify_fields", "functional", functional_case(4)),
        ("05_func_remove", "functional", functional_case(5)),
        ("06_func_rollback", "functional", functional_case(6)),
        ("07_func_filter_sort", "functional", functional_case(7)),
        ("08_func_filter_limits", "functional", functional_case(8)),
        ("09_func_report", "functional", functional_case(9)),
        ("10_func_cross_state", "functional", functional_case(10)),
        ("11_edge_empty", "boundary", empty_case()),
        ("12_edge_thresholds", "boundary", threshold_case()),
        ("13_edge_zero_neg_extremes", "boundary", extremes_case()),
        ("14_edge_single_and_ties", "boundary", ties_case()),
        ("15_cf_early_exits", "control_flow", control_case(15)),
        ("16_cf_loop_continue_break", "control_flow", control_case(16)),
        ("17_err_syntax_args", "error_handling", error_syntax()),
        ("18_err_domain_recovery", "error_handling", error_domain()),
        ("19_stress_scale", "stress", stress_scale()),
        ("20_stress_adversarial_churn", "stress", stress_churn()),
    ]
    return result


def main():
    os.makedirs(CASES, exist_ok=True)
    generated = []
    for case_id, tag, content in cases():
        path = os.path.join(CASES, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(content)
        generated.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": "Deterministic %s scenario for the timeline protocol." % tag,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p234_video_editor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": generated,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(generated), "cases")


if __name__ == "__main__":
    main()
