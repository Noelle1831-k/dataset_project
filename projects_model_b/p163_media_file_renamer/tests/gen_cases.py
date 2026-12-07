"""Generate the deterministic 20-case Model-B acceptance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
rng = random.Random(7777)


def line_join(lines):
    """Return a newline-terminated protocol body."""
    return "\n".join(lines) + "\n"


def scale_case():
    """Build 500-800 mixed catalog commands."""
    lines = []
    ids = []
    for index in range(200):
        fid = "f%03d" % index
        ids.append(fid)
        lines.append("REGISTER id=%s name=media_%03d.%s kind=%s size=%d folder=grp%02d" %
                     (fid, index, ("jpg", "mp4", "wav")[index % 3],
                      ("image", "video", "audio")[index % 3],
                      rng.randint(0, 1000000), index % 12))
    for index in range(120):
        fid = rng.choice(ids)
        field = ("size", "folder", "kind")[index % 3]
        if field == "size":
            value = str(rng.randint(0, 1000000))
        elif field == "folder":
            value = "move%02d" % (index % 18)
        else:
            value = ("image", "video", "audio")[index % 3]
        lines.append("UPDATE id=%s field=%s value=%s" % (fid, field, value))
    for index in range(100):
        lines.append("FILTER kind=%s min=%d max=%d sort=%s order=%s limit=%d" %
                     (("all", "image", "video", "audio")[index % 4],
                      rng.randint(0, 200000), rng.randint(200001, 1000000),
                      ("id", "name", "size", "kind")[index % 4],
                      ("asc", "desc")[index % 2], index % 9))
    for index in range(30):
        lines.append("REMOVE id=%s" % rng.choice(ids))
    for cycle in range(40):
        kind = ("image", "video", "audio")[cycle % 3]
        dry = cycle % 4 == 0
        lines.append("RENAME mode=template value={kind}_{idx}_%02d kind=%s dest=b%02d dry=%d" %
                     (cycle, kind, cycle % 10, 1 if dry else 0))
    for index in range(25):
        lines.append("REPORT by=%s" % ("kind", "folder")[index % 2])
    for index in range(40):
        lines.append("ROLLBACK steps=%d" % (1 + index % 4))
    for index in range(60):
        lines.append("FILTER folder=grp%02d sort=size order=desc limit=%d" %
                     (index % 12, index % 6))
    return lines


def churn_case():
    """Build interleaved create/update/remove/rename/rollback cycles."""
    lines = []
    live = []
    serial = 0
    for index in range(40):
        fid = "c%04d" % serial
        serial += 1
        live.append(fid)
        lines.append("REGISTER id=%s name=churn_%04d.jpg kind=%s size=%d folder=base" %
                     (fid, index, ("image", "video", "audio")[index % 3],
                      rng.randint(0, 500000)))
    for cycle in range(70):
        for _ in range(2):
            fid = "c%04d" % serial
            serial += 1
            live.append(fid)
            lines.append("REGISTER id=%s name=churn_%04d.png kind=image size=%d folder=cycle" %
                         (fid, serial, rng.randint(0, 500000)))
        for _ in range(2):
            fid = rng.choice(live)
            if rng.getrandbits(1):
                lines.append("UPDATE id=%s field=size value=%d" % (fid, rng.randint(0, 700000)))
            else:
                lines.append("UPDATE id=%s field=folder value=part%02d" % (fid, cycle % 9))
        if len(live) > 12:
            fid = live.pop(rng.randrange(len(live)))
            lines.append("REMOVE id=%s" % fid)
        lines.append("RENAME mode=template value={kind}_{idx}_%02d kind=image dest=ren%02d dry=%d" %
                     (cycle, cycle % 7, 1 if cycle % 3 == 0 else 0))
        lines.append("FILTER kind=image sort=size order=desc limit=%d" % (cycle % 5))
        if cycle % 5 == 0:
            lines.append("REPORT by=folder")
        if cycle % 4 == 0:
            lines.append("ROLLBACK steps=%d" % (1 + cycle % 3))
    lines.append("FILTER sort=id limit=12")
    return lines


BASIC = case_1 = [
    "REGISTER id=m1 name=beach.jpg kind=image size=450 folder=trips",
    "REGISTER id=m2 name=concert.mp4 kind=video size=9900 folder=trips",
    "",
    "FILTER folder=trips sort=size order=desc",
    "REPORT by=kind",
    "EXIT",
    "REGISTER id=m9 name=ignored.jpg kind=image size=1 folder=trips",
]

WORKFLOW = [
    "REGISTER id=p1 name=frame_01.jpg kind=image size=100 folder=raw",
    "REGISTER id=p2 name=frame_02.jpg kind=image size=200 folder=raw",
    "REGISTER id=a1 name=voice.mp3 kind=audio size=300 folder=raw",
    "UPDATE id=a1 field=size value=333",
    "RENAME mode=suffix value=_final kind=image",
    "FILTER kind=image sort=name",
    "ROLLBACK",
    "REPORT by=folder",
]

CASES = [
    ("01_smoke_basic", "smoke", "Two registrations, one ordered filter and a report.", BASIC),
    ("02_smoke_workflow", "smoke", "Register, update, rename, query and rollback together.", WORKFLOW),
    ("03_func_register_update", "functional", "Every mutable field plus duplicate and missing-id recovery.", [
        "REGISTER id=a1 name=photo_a.jpg kind=image size=10 folder=inbox",
        "REGISTER id=a2 name=song_a.mp3 kind=audio size=20 folder=music",
        "UPDATE id=a1 field=size value=99",
        "UPDATE id=a1 field=folder value=edited",
        "UPDATE id=a2 field=kind value=video",
        "UPDATE id=a2 field=name value=song_b.mp3",
        "REGISTER id=a1 name=other.jpg kind=image size=1 folder=x",
        "UPDATE id=a9 field=size value=4",
        "FILTER kind=video",
        "FILTER folder=edited",
    ]),
    ("04_func_rename_prefix", "functional", "Prefix rename with selector, dry-run and destination folder.", [
        "REGISTER id=b1 name=shot.jpg kind=image size=100 folder=raw",
        "REGISTER id=b2 name=clip.mp4 kind=video size=200 folder=raw",
        "REGISTER id=b3 name=track.mp3 kind=audio size=300 folder=raw",
        "RENAME mode=prefix value=arc_ kind=image dest=archive dry=1",
        "FILTER sort=id",
        "RENAME mode=prefix value=arc_ kind=image dest=archive",
        "FILTER folder=archive",
    ]),
    ("05_func_rename_suffix", "functional", "Suffix and template transforms over folder subsets.", [
        "REGISTER id=s1 name=one.jpg kind=image size=10 folder=set",
        "REGISTER id=s2 name=two.jpg kind=image size=20 folder=set",
        "REGISTER id=s3 name=three.jpg kind=image size=30 folder=other",
        "RENAME mode=suffix value=_v2 folder=set",
        "RENAME mode=template value={kind}_{idx} folder=set",
        "FILTER folder=set sort=name",
    ]),
    ("06_func_rename_collision", "functional", "Collision serials and independent template expansion.", [
        "REGISTER id=c1 name=one.jpg kind=image size=1 folder=move",
        "REGISTER id=c2 name=xone.jpg kind=image size=2 folder=keep",
        "REGISTER id=c3 name=base.jpg kind=image size=3 folder=move",
        "REGISTER id=c4 name=xone_2.jpg kind=image size=4 folder=keep",
        "RENAME mode=prefix value=x folder=move",
        "FILTER sort=name",
        "RENAME mode=template value={kind}_{idx} folder=keep",
        "FILTER folder=keep sort=id",
    ]),
    ("07_func_remove_filter", "functional", "Removal, absent ids and predicate intersection.", [
        "REGISTER id=r1 name=red.jpg kind=image size=10 folder=a",
        "REGISTER id=r2 name=wave.wav kind=audio size=20 folder=a",
        "REGISTER id=r3 name=blue.jpg kind=image size=30 folder=b",
        "REMOVE id=r2",
        "REMOVE id=r2",
        "FILTER min=11 max=30 sort=size order=desc",
        "FILTER folder=b limit=0",
    ]),
    ("08_func_report", "functional", "Odd and even group statistics with p90 and totals.", [
        "REGISTER id=g1 name=one.jpg kind=image size=1 folder=a",
        "REGISTER id=g2 name=two.jpg kind=image size=2 folder=a",
        "REGISTER id=g3 name=three.jpg kind=image size=3 folder=b",
        "REGISTER id=g4 name=ten.wav kind=audio size=10 folder=b",
        "REGISTER id=g5 name=twenty.wav kind=audio size=20 folder=a",
        "REGISTER id=g6 name=seven.mp4 kind=video size=7 folder=c",
        "REPORT by=kind",
        "REPORT by=folder",
    ]),
    ("09_func_rollback_chain", "functional", "Reverse replay of register, update, rename and removal.", [
        "ROLLBACK",
        "REGISTER id=z1 name=first.jpg kind=image size=5 folder=x",
        "UPDATE id=z1 field=size value=50",
        "RENAME mode=prefix value=old_",
        "REMOVE id=z1",
        "FILTER",
        "ROLLBACK steps=1",
        "FILTER",
        "ROLLBACK steps=2",
        "FILTER",
        "ROLLBACK steps=99",
        "REPORT by=kind",
    ]),
    ("10_func_cross_state", "functional", "Selectors, destination moves and cross-command state.", [
        "REGISTER id=x1 name=a.jpg kind=image size=100 folder=in",
        "REGISTER id=x2 name=b.png kind=image size=200 folder=in",
        "REGISTER id=x3 name=c.wav kind=audio size=300 folder=in",
        "REGISTER id=x4 name=d.jpg kind=image size=400 folder=out",
        "RENAME mode=template value={id} kind=image folder=in dest=album",
        "UPDATE id=x3 field=folder value=album",
        "FILTER folder=album sort=name",
        "REPORT by=folder",
        "ROLLBACK steps=2",
        "FILTER folder=in sort=id",
        "REPORT by=kind",
    ]),
    ("11_edge_empty", "boundary", "Empty catalog queries and empty-history rollback.", [
        "",
        "   ",
        "FILTER",
        "FILTER kind=image min=0 max=0",
        "REPORT by=kind",
        "ROLLBACK",
        "EXIT",
    ]),
    ("12_edge_thresholds", "boundary", "Inclusive size bounds and limit zero/one sweeps.", [
        "REGISTER id=t0 name=n0.jpg kind=image size=0 folder=zero",
        "REGISTER id=t1 name=n9.jpg kind=image size=9 folder=zero",
        "REGISTER id=t2 name=n10.jpg kind=image size=10 folder=zero",
        "REGISTER id=t3 name=n11.jpg kind=image size=11 folder=zero",
        "REGISTER id=t4 name=n100.jpg kind=image size=100 folder=big",
        "FILTER min=10 max=11 sort=size",
        "FILTER min=9 max=9",
        "FILTER max=0",
        "FILTER min=0 max=100 limit=0",
        "FILTER sort=size order=desc limit=1",
        "FILTER min=101",
        "FILTER min=100 max=10",
    ]),
    ("13_edge_zero_neg_extremes", "boundary", "Zero, maximum size and invalid extremes.", [
        "REGISTER id=ok0 name=a.jpg kind=image size=0 folder=z",
        "REGISTER id=ok1 name=big.png kind=audio size=1000000000 folder=z",
        "REGISTER id=bad! name=b.jpg kind=image size=2 folder=z",
        "REGISTER id=ok2 name=noext kind=image size=2 folder=z",
        "REGISTER id=ok3 name=c.jpg kind=image size=2 folder=all",
        "UPDATE id=ok0 field=size value=-1",
        "FILTER min=-1",
        "FILTER limit=1001",
        "ROLLBACK steps=0",
        "FILTER min=1000000000 max=1000000000",
    ]),
    ("14_edge_single_and_ties", "boundary", "Single record and equal-key tie breaking in both orders.", [
        "REGISTER id=u1 name=solo.jpg kind=image size=7 folder=only",
        "FILTER",
        "FILTER kind=audio",
        "REGISTER id=u3 name=tie_b.jpg kind=image size=7 folder=only",
        "REGISTER id=u2 name=tie_a.jpg kind=image size=7 folder=only",
        "FILTER sort=size order=desc",
        "FILTER sort=size order=asc",
        "FILTER sort=kind order=desc limit=2",
        "FILTER sort=name",
    ]),
    ("15_cf_early_exits", "control_flow", "EXIT stops immediately and later commands are not read.", [
        "REGISTER id=e1 name=stop.jpg kind=image size=4 folder=x",
        "FILTER limit=1",
        "EXIT extra=value",
        "REGISTER id=e2 name=ignored.jpg kind=image size=5 folder=x",
        "FILTER",
    ]),
    ("16_cf_loop_continue_break", "control_flow", "Zero limits, filtered scans, clamped rollback and EOF.", [
        "",
        "REGISTER id=v1 name=aa.jpg kind=image size=3 folder=f",
        "REGISTER id=v2 name=bb.mp4 kind=video size=4 folder=g",
        "FILTER limit=0",
        "FILTER kind=image limit=1 sort=name",
        "FILTER min=4 limit=5",
        "ROLLBACK steps=99",
        "filter",
        "QUIT",
    ]),
    ("17_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys, bad enums and recovery.", [
        "REGISTER id",
        "BOGUS hello=1",
        "REGISTER id=r1 id=r2 name=a.jpg kind=image size=1 folder=in",
        "REGISTER id=r1 name=a.jpg kind=image size=1",
        "FILTER min=",
        "FILTER limt=2",
        "UPDATE id=r1 field=name value=bad",
        "UPDATE id=r1 field=bad value=x",
        "FILTER min=x",
        "FILTER sort=bad",
        "FILTER limit=-1",
        "FILTER kind=pdf",
        "REGISTER id=r1 name=a.jpg kind=image size=1 folder=in",
        "FILTER",
    ]),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by successful state repair.", [
        "ROLLBACK",
        "REMOVE id=ghost",
        "UPDATE id=ghost field=size value=2",
        "RENAME mode=shout value=x",
        "RENAME mode=prefix value=has space",
        "REGISTER id=d1 name=ok.jpg kind=image size=8 folder=in",
        "REGISTER id=d1 name=dupe.jpg kind=image size=9 folder=in",
        "UPDATE id=d1 field=name value=renamed.jpg",
        "FILTER",
        "REPORT by=folder",
        "ROLLBACK",
        "FILTER",
    ]),
    ("19_stress_scale", "stress", "615 deterministic mixed commands over a broad catalog.", []),
    ("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rename/query cycles.", []),
]


def main():
    """Write .in files and the exact manifest, with no expected outputs."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    scale = scale_case()
    churn = churn_case()
    by_id = {"19_stress_scale": scale, "20_stress_adversarial_churn": churn}
    manifest = {
        "schema_version": "2.0",
        "task_id": "p163_media_file_renamer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, body in CASES:
        lines = by_id.get(case_id, body)
        (CASE_DIR / (case_id + ".in")).write_text(line_join(lines), encoding="utf-8")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=False) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
