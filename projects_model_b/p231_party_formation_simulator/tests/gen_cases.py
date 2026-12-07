"""Deterministic case generator for the party formation simulator."""

import json
import os
import random


ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
ROLES = ("TANK", "DPS", "HEALER", "SUPPORT")
CASE_ROWS = []


def add(case_id, tag, description, lines):
    """Write one input case and register its manifest row."""
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="ascii") as handle:
        handle.write("\n".join(lines) + "\n")
    out_path = "cases/" + case_id + ".out"
    open(os.path.join(ROOT, out_path), "w", encoding="ascii").close()
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": out_path,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(hero_id, role, power, synergy):
    return f"REGISTER id={hero_id} role={role} power={power} synergy={synergy}"


def case_smoke():
    add("01_smoke_basic", "smoke", "Register a balanced trio and evaluate it.", [
        register("h_tank", "TANK", 720, 410),
        register("h_dps", "DPS", 880, 300),
        register("h_heal", "HEALER", 600, 900),
        "FORM party=p_alpha members=h_tank,h_dps,h_heal",
        "EVAL party=p_alpha",
        "RANK top=2",
        "EXIT",
    ])
    add("02_smoke_workflow", "smoke", "Update, remove, and rollback a small roster.", [
        register("a", "TANK", 500, 500),
        register("b", "DPS", 600, 400),
        register("c", "HEALER", 700, 600),
        register("d", "SUPPORT", 800, 300),
        "FORM party=p_red members=a,b,c",
        "UPDATE id=b power=950",
        "EVAL party=p_red",
        "REMOVE id=c",
        "EVAL party=p_red",
        "ROLLBACK step=3",
        "RANK top=5",
        "EXIT",
    ])


def case_functional():
    add("03_func_register_form", "functional", "Canonical roles and a four-hero party.", [
        register("u1", "TANK", 640, 510),
        register("u2", "dps", 910, 220),
        register("u3", "Healer", 580, 870),
        register("u4", "SUPPORT", 720, 660),
        "FORM party=omega members=u1,u2,u3,u4",
        "EVAL party=omega",
        "RANK top=1",
        "EXIT",
    ])
    add("04_func_update_remove", "functional", "Optional stat updates and party dissolution.", [
        register("x1", "TANK", 300, 300),
        register("x2", "DPS", 300, 300),
        register("x3", "HEALER", 300, 300),
        register("x4", "SUPPORT", 300, 300),
        "FORM party=keep members=x1,x2,x3",
        "FORM party=fold members=x2,x3,x4",
        "UPDATE id=x2 synergy=999",
        "UPDATE id=x2 power=999 synergy=999",
        "EVAL party=keep",
        "REMOVE id=x3",
        "RANK top=9",
        "UPDATE id=x3 power=1",
        "EXIT",
    ])
    add("05_func_roles_balance", "functional", "Role coverage from one to four classes.", [
        register("t1", "TANK", 500, 500),
        register("t2", "TANK", 500, 500),
        register("t3", "TANK", 500, 500),
        register("d1", "DPS", 500, 500),
        register("h1", "HEALER", 500, 500),
        register("s1", "SUPPORT", 500, 500),
        "FORM party=mono members=t1,t2,t3",
        "FORM party=duo members=t1,t2,d1",
        "FORM party=tri members=t1,d1,h1",
        "FORM party=full members=t1,d1,h1,s1",
        "RANK top=4",
        "EVAL party=mono",
        "EVAL party=full",
        "EXIT",
    ])
    add("06_func_score_math", "functional", "Boundary stats and integer score arithmetic.", [
        register("zero", "TANK", 0, 0),
        register("low", "DPS", 1, 9),
        register("mid", "HEALER", 5000, 10000),
        register("max", "SUPPORT", 10000, 10000),
        "FORM party=p_zero members=zero,low,mid",
        "FORM party=p_max members=mid,max,zero",
        "FORM party=p_odd members=low,mid,max",
        "EVAL party=p_zero",
        "EVAL party=p_max",
        "EVAL party=p_odd",
        "RANK top=3",
        "EXIT",
    ])
    add("07_func_rank_ties", "functional", "Equal scores use formation step then id.", [
        register("r1", "TANK", 400, 400),
        register("r2", "DPS", 400, 400),
        register("r3", "HEALER", 400, 400),
        register("r4", "TANK", 400, 400),
        register("r5", "DPS", 400, 400),
        register("r6", "HEALER", 400, 400),
        "FORM party=zeta members=r1,r2,r3",
        "FORM party=beta members=r4,r5,r6",
        "FORM party=alpha members=r1,r4,r5",
        "FORM party=gamma members=r2,r3,r6",
        "RANK top=10",
        "EXIT",
    ])
    add("08_func_rollback_chain", "functional", "Nested rollback revisions and truncation.", [
        register("j1", "TANK", 100, 100),
        register("j2", "DPS", 200, 200),
        register("j3", "HEALER", 300, 300),
        "FORM party=first members=j1,j2,j3",
        "UPDATE id=j1 power=900",
        "ROLLBACK step=2",
        "RANK top=2",
        "ROLLBACK step=0",
        "RANK top=2",
        register("j4", "SUPPORT", 777, 888),
        "ROLLBACK step=1",
        "EVAL party=first",
        "EXIT",
    ])
    add("09_func_cross_command", "functional", "Updates flow through EVAL and RANK.", [
        register("c1", "TANK", 1000, 100),
        register("c2", "DPS", 900, 200),
        register("c3", "HEALER", 800, 300),
        register("c4", "SUPPORT", 700, 400),
        "FORM party=old members=c1,c2,c3",
        "EVAL party=old",
        "UPDATE id=c1 power=10000 synergy=10000",
        "EVAL party=old",
        "FORM party=new members=c2,c3,c4",
        "UPDATE id=c4 power=10000 synergy=10000",
        "RANK top=3",
        "ROLLBACK step=5",
        "EVAL party=old",
        "EXIT",
    ])
    add("10_func_eval_stats", "functional", "Even and odd medians across party sizes.", [
        register("m1", "TANK", 10, 0),
        register("m2", "DPS", 20, 0),
        register("m3", "HEALER", 30, 0),
        register("m4", "SUPPORT", 100, 0),
        register("m5", "TANK", 200, 0),
        "FORM party=three members=m1,m2,m3",
        "FORM party=four members=m1,m2,m3,m4",
        "FORM party=five members=m1,m2,m3,m4,m5",
        "EVAL party=three",
        "EVAL party=four",
        "EVAL party=five",
        "EXIT",
    ])


def case_boundary():
    add("11_edge_empty", "boundary", "Blank lines, an empty leaderboard, and step zero.", [
        "",
        "   ",
        "RANK top=1",
        "",
        "ROLLBACK step=0",
        "RANK top=1000",
        "",
        "EXIT",
    ])
    add("12_edge_thresholds", "boundary", "Exact inclusive and exclusive limits.", [
        register("lo", "TANK", 0, 0),
        register("hi", "DPS", 10000, 10000),
        register("ex", "HEALER", 0, 10000),
        "FORM party=small members=lo,hi,ex",
        register("t4", "SUPPORT", 9999, 1),
        register("t5", "TANK", 1, 9999),
        "FORM party=large members=lo,hi,ex,t4,t5",
        "RANK top=1",
        "RANK top=1000",
        "RANK top=1001",
        "RANK top=0",
        "ROLLBACK step=1",
        "ROLLBACK step=9",
        "EXIT",
    ])
    add("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and oversized numbers.", [
        register("z0", "TANK", 0, 0),
        register("z1", "DPS", -1, 0),
        register("z2", "HEALER", 10001, 0),
        register("z3", "SUPPORT", 999999999999, 0),
        register("z4", "TANK", "0007", "0009"),
        register("z5", "DPS", 0, 0),
        register("z6", "HEALER", 0, 0),
        "FORM party=zeros members=z0,z5,z6",
        "EVAL party=zeros",
        "UPDATE id=z0 power=-5",
        "UPDATE id=z0 power=10000 synergy=10000",
        "EVAL party=zeros",
        "EXIT",
    ])
    add("14_edge_single_and_ties", "boundary", "Minimum party size and repeated scores.", [
        register("solo", "TANK", 0, 0),
        "FORM party=one members=solo,solo,solo",
        "FORM party=short members=solo,solo",
        register("b", "DPS", 0, 0),
        register("c", "HEALER", 0, 0),
        "FORM party=tie_b members=solo,b,c",
        "FORM party=tie_a members=solo,b,c",
        "RANK top=5",
        "EVAL party=tie_a",
        "EXIT",
    ])


def case_control():
    add("15_cf_early_exits", "control_flow", "Explicit EXIT stops processing immediately.", [
        register("e1", "TANK", 100, 100),
        register("e2", "DPS", 200, 200),
        register("e3", "HEALER", 300, 300),
        "EXIT",
        "REMOVE id=e1",
        "RANK top=1",
    ])
    add("16_cf_loop_continue_break", "control_flow", "Blank and invalid lines continue, QUIT breaks.", [
        "",
        "BOGUS id=x",
        "",
        register("q1", "TANK", 500, 500),
        "REGISTER id=q2 role=DPS power=500 synergy=500",
        "REGISTER id=q3 role=HEALER power=500 synergy=500",
        "FORM party=qq members=q1,q2,q3",
        "",
        "EVAL party=qq",
        "UPDATE id=q1",
        "UPDATE id=q1 synergy=900",
        "RANK top=2",
        "",
        "QUIT",
        "RANK top=2",
    ])


def case_errors():
    add("17_err_syntax_args", "error_handling", "Malformed tokens and invalid argument shapes.", [
        "REGISTER",
        "REGISTER id=bad role=TANK power=10",
        "REGISTER id=a role=TANK power=10 synergy=10 extra=1",
        "REGISTER id=a role=TANK power=10 power=20 synergy=30",
        "REGISTER id=a role=TANK power=10 synergy=10",
        "FORM party=p members=a,b",
        "FORM party=p members=a,a,b,c",
        "FORM party=p",
        "RANK",
        "RANK top=x",
        "ROLLBACK",
        "EVAL",
        "WHAT id=x",
        "EXIT",
    ])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery.", [
        "REGISTER id=h role=ROGUE power=100 synergy=100",
        "REGISTER id=h role=TANK power=100 synergy=100",
        "REGISTER id=h role=TANK power=100 synergy=100",
        "REGISTER id=k role=DPS power=100 synergy=100",
        "FORM party=p members=h,k",
        "FORM party=p members=h,k,missing",
        "FORM party=p members=h,k,missing2,extra",
        "UPDATE id=none power=500",
        "EVAL party=none",
        "ROLLBACK step=99",
        "REGISTER id=m role=HEALER power=500 synergy=500",
        "FORM party=p members=h,k,m",
        "EVAL party=p",
        "REMOVE id=k",
        "EVAL party=p",
        "ROLLBACK step=3",
        "RANK top=2",
        "EXIT",
    ])


def build_scale_case():
    lines = []
    for index in range(140):
        lines.append(register(f"h{index:03d}", ROLES[index % 4],
                              RNG.randint(0, 10000), RNG.randint(0, 10000)))
    for index in range(40):
        picks = [f"h{RNG.randrange(140):03d}" for _ in range(RNG.randint(3, 5))]
        lines.append("FORM party=p%02d members=%s" % (index, ",".join(picks)))
    for _ in range(180):
        lines.append(f"UPDATE id=h{RNG.randrange(140):03d} "
                     f"power={RNG.randint(0, 10000)}")
    for _ in range(120):
        lines.append(f"EVAL party=p{RNG.randrange(40):02d}")
    for _ in range(70):
        lines.append(f"RANK top={RNG.randint(1, 50)}")
    for index in range(20):
        lines.append(f"REMOVE id=h{index * 5 + 2:03d}")
    for _ in range(10):
        lines.append(f"ROLLBACK step={RNG.randint(0, 10)}")
    lines.append("EXIT")
    return lines


def build_churn_case():
    lines = []
    for index in range(110):
        lines.append(register(f"c{index:03d}", ROLES[index % 4],
                              RNG.randint(0, 1000), RNG.randint(0, 1000)))
    for index in range(80):
        members = [f"c{RNG.randrange(110):03d}" for _ in range(3)]
        lines.append("FORM party=z%02d members=%s" % (index, ",".join(members)))
    for _ in range(100):
        hero = f"c{RNG.randrange(110):03d}"
        lines.append(f"UPDATE id={hero} power={RNG.randint(0, 10000)}")
    for _ in range(50):
        lines.append(f"EVAL party=z{RNG.randrange(80):02d}")
    for _ in range(40):
        lines.append(f"RANK top={RNG.randint(1, 12)}")
    for _ in range(20):
        lines.append(f"REMOVE id=c{RNG.randrange(110):03d}")
    for _ in range(15):
        lines.append(f"ROLLBACK step={RNG.randint(0, 8)}")
    for _ in range(65):
        lines.append(f"RANK top={RNG.randint(1, 7)}")
    lines.append("EXIT")
    return lines


def case_stress():
    add("19_stress_scale", "stress", "Large roster with hundreds of mixed operations.",
        build_scale_case())
    add("20_stress_adversarial_churn", "stress",
        "Interleaved create, update, remove, form, and rollback cycles.",
        build_churn_case())


def main():
    os.makedirs(CASES, exist_ok=True)
    case_smoke()
    case_functional()
    case_boundary()
    case_control()
    case_errors()
    case_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p231_party_formation_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_ROWS,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="ascii") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASE_ROWS), "cases")


if __name__ == "__main__":
    main()
