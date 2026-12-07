#!/usr/bin/env python3
"""Generate the deterministic 20-case Model-B conformance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def emit(case_id, tag, description, lines):
    """Write one input file and return its manifest entry."""
    CASES.joinpath(f"{case_id}.in").write_text("\n".join(lines).strip() + "\n", encoding="utf-8")
    return {"id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
            "timeout_ms": 2000, "description": description}


def build_stress_scale():
    """Deterministic 650-command registration/advance/query workload."""
    lines = ["INIT name=grand_frontier"]
    terrains = ["plain", "forest", "hill", "fort"]
    factions = ["North", "South", "Coast", "Steppe"]
    ids = [f"t{i:03d}" for i in range(1, 41)]
    for index, tid in enumerate(ids):
        lines.append(f"REGISTER id={tid} faction={factions[index % 4]} "
                     f"terrain={terrains[(index * 3) % 4]} troops={20 + (index * 37) % 900} "
                     f"supply={50 + (index * 41) % 700} intel={(index * 13) % 250}")
    for step in range(520):
        tid = ids[RNG.randrange(len(ids))]
        if step % 7 == 0:
            lines.append(f"UPDATE id={tid} troops={RNG.randrange(0, 10000)} "
                         f"supply={RNG.randrange(0, 10000)} intel={RNG.randrange(0, 1000)}")
        elif step % 7 in (1, 2, 3):
            lines.append(f"ADVANCE id={tid} op={['assault','recon','fortify'][step % 3]} "
                         f"amount={RNG.randrange(10, 501)}")
        elif step % 7 == 4:
            lines.append(f"REPORT scope=filter faction={factions[step % 4]} "
                         f"sort={['id','score','troops'][step % 3]} limit=17")
        elif step % 7 == 5:
            lines.append(f"REPORT scope=rank limit={1 + step % 7}")
        else:
            lines.append("REPORT scope=stats")
    lines.extend(["REPORT scope=state", "QUIT"])
    return lines[:650]


def build_churn():
    """Deterministic 700-command create/update/remove/rollback churn cycles."""
    lines = ["INIT name=churn_basin"]
    live = []
    serial = 0
    ops = ["assault", "recon", "fortify"]
    for step in range(696):
        branch = step % 11
        if branch in (0, 1, 2) and len(live) < 30:
            serial += 1
            tid = f"z{serial:03d}"
            live.append(tid)
            lines.append(f"REGISTER id={tid} faction=F{serial % 3} terrain="
                         f"{['plain','forest','hill','fort'][serial % 4]} "
                         f"troops={(serial * 29) % 1000} supply={(serial * 31) % 800} intel=0")
        elif branch in (3, 4) and live:
            tid = live[(step * 7) % len(live)]
            lines.append(f"UPDATE id={tid} troops={(step * 19) % 10000} supply={(step * 23) % 10000}")
        elif branch == 5 and live:
            lines.append(f"ADVANCE id={live[(step * 3) % len(live)]} "
                         f"op={ops[step % 3]} amount={10 + (step * 11) % 491}")
        elif branch == 6 and live:
            tid = live.pop((step * 5) % len(live))
            lines.append(f"REMOVE id={tid}")
        elif branch == 7:
            lines.append(f"ROLLBACK steps={1 + step % 12}")
        elif branch == 8:
            lines.append(f"REPORT scope=filter terrain={['plain','forest','hill','fort'][step % 4]} "
                         f"sort=score limit=9")
        elif branch == 9:
            lines.append(f"REPORT scope=rank limit={1 + step % 5}")
        elif branch == 10:
            lines.append("REPORT scope=stats")
        else:
            lines.append("REPORT scope=state")
    lines.extend(["REPORT scope=state", "EXIT"])
    return lines[:700]

def main():
    """Build all cases and the v2.0 manifest in one deterministic pass."""
    cases = []
    cases.append(emit("01_smoke_basic", "smoke", "Single territory inspect and state",
        ["INIT", "REGISTER id=alpha faction=North terrain=plain troops=800 supply=500",
         "REPORT scope=inspect id=alpha", "REPORT scope=state", "EXIT"]))
    cases.append(emit("02_smoke_workflow", "smoke", "Register, update, advance, rollback",
        ["INIT name=frontier", "REGISTER id=a faction=Red terrain=hill troops=900 supply=600 intel=30",
         "UPDATE id=a supply=700", "ADVANCE id=a op=fortify amount=100",
         "REPORT scope=state", "ROLLBACK steps=1", "REPORT scope=inspect id=a", "QUIT"]))
    cases.append(emit("03_func_init_reset", "functional", "Repeated INIT clears live state and history",
        ["REGISTER id=old faction=Old terrain=fort troops=42 supply=42",
         "INIT name=second", "REPORT scope=state", "REGISTER id=new faction=New terrain=hill troops=300 supply=200",
         "REPORT scope=filter sort=id", "INIT name=third"]))
    cases.append(emit("04_func_register_validate", "functional", "All terrains and optional intel",
        ["INIT name=roster", "REGISTER id=p1 faction=A terrain=plain troops=10 supply=10 intel=5",
         "REGISTER id=f1 faction=A terrain=forest troops=20 supply=20",
         "REGISTER id=h1 faction=B terrain=hill troops=30 supply=30 intel=7",
         "REGISTER id=o1 faction=B terrain=fort troops=40 supply=40 intel=9",
         "REPORT scope=filter sort=id", "REPORT scope=stats"]))
    cases.append(emit("05_func_update_partial", "functional", "Each UPDATE field independently",
        ["INIT", "REGISTER id=u faction=Union terrain=plain troops=100 supply=100 intel=0",
         "UPDATE id=u troops=450", "REPORT scope=inspect id=u", "UPDATE id=u supply=333",
         "UPDATE id=u intel=90", "UPDATE id=u terrain=fort", "REPORT scope=inspect id=u",
         "UPDATE id=u terrain=hill troops=0 supply=0 intel=0", "REPORT scope=inspect id=u"]))
    cases.append(emit("06_func_advance_ops", "functional", "Assault, recon, fortify and clamping",
        ["INIT", "REGISTER id=b faction=Blue terrain=plain troops=1000 supply=1000 intel=0",
         "ADVANCE id=b op=assault amount=200", "REPORT scope=inspect id=b",
         "ADVANCE id=b op=recon amount=300", "REPORT scope=inspect id=b",
         "UPDATE id=b supply=9000", "ADVANCE id=b op=fortify amount=500",
         "UPDATE id=b troops=9000", "ADVANCE id=b op=assault amount=500",
         "ADVANCE id=b op=recon amount=500", "REPORT scope=inspect id=b"]))
    cases.append(emit("07_func_remove_lookup", "functional", "Remove preserves order and indexes",
        ["INIT", "REGISTER id=a faction=X terrain=plain troops=1 supply=1",
         "REGISTER id=b faction=Y terrain=hill troops=2 supply=2",
         "REGISTER id=c faction=Z terrain=fort troops=3 supply=3", "REMOVE id=b",
         "REPORT scope=state", "REPORT scope=inspect id=a", "REPORT scope=inspect id=c",
         "REMOVE id=a", "REPORT scope=filter sort=id", "REMOVE id=c", "REPORT scope=stats"]))
    cases.append(emit("08_func_rollback_chain", "functional", "Multi-step rollback and truncation",
        ["INIT name=replay", "REGISTER id=a faction=A terrain=plain troops=100 supply=100",
         "UPDATE id=a troops=200", "ADVANCE id=a op=fortify amount=50",
         "REGISTER id=b faction=B terrain=hill troops=300 supply=300",
         "ROLLBACK steps=2", "REPORT scope=state", "REPORT scope=filter sort=id",
         "ROLLBACK steps=1", "ROLLBACK steps=1", "REPORT scope=inspect id=a"]))
    cases.append(emit("09_func_filter_sort", "functional", "Inclusive filters and all sort modes",
        ["INIT", "REGISTER id=z1 faction=Red terrain=hill troops=100 supply=900 intel=20",
         "REGISTER id=a2 faction=Blue terrain=hill troops=100 supply=200 intel=40",
         "REGISTER id=m3 faction=Red terrain=plain troops=50 supply=400 intel=0",
         "REPORT scope=filter sort=score limit=2", "REPORT scope=filter sort=troops",
         "REPORT scope=filter faction=Red terrain=hill min_troops=100 max_supply=900",
         "REPORT scope=filter min_score=500", "REPORT scope=filter sort=id limit=1"]))
    cases.append(emit("10_func_rank_stats", "functional", "Leaderboard tie-breaks and statistics",
        ["INIT", "REGISTER id=r1 faction=Red terrain=plain troops=400 supply=400 intel=0",
         "REGISTER id=r2 faction=Red terrain=plain troops=400 supply=400 intel=0",
         "REGISTER id=b1 faction=Blue terrain=hill troops=200 supply=100 intel=0",
         "REGISTER id=b2 faction=Blue terrain=fort troops=300 supply=100 intel=0",
         "REPORT scope=rank limit=4", "REPORT scope=stats", "UPDATE id=r1 troops=500",
         "REPORT scope=rank limit=2", "REPORT scope=stats"]))
    cases.append(emit("11_edge_empty", "boundary", "Empty registry projections and empty rollback",
        ["INIT", "REPORT scope=state", "REPORT scope=filter", "REPORT scope=rank",
         "REPORT scope=stats", "ROLLBACK steps=1", "REPORT scope=inspect id=missing"]))
    cases.append(emit("12_edge_thresholds", "boundary", "Supply/status and amount boundaries",
        ["INIT", "REGISTER id=s1 faction=S terrain=plain troops=1 supply=199",
         "REGISTER id=s2 faction=S terrain=plain troops=1 supply=200",
         "REGISTER id=s3 faction=S terrain=plain troops=1 supply=201",
         "REPORT scope=filter sort=id", "ADVANCE id=s1 op=assault amount=10",
         "ADVANCE id=s1 op=fortify amount=10", "ADVANCE id=s2 op=recon amount=10",
         "REPORT scope=filter min_troops=1 max_supply=199", "REPORT scope=rank limit=3"]))
    cases.append(emit("13_edge_zero_neg_extremes", "boundary", "Zero and max values reject negatives",
        ["INIT", "REGISTER id=zero faction=Z terrain=fort troops=0 supply=0 intel=0",
         "REGISTER id=max faction=Z terrain=fort troops=9999 supply=9999 intel=999",
         "UPDATE id=zero troops=-1", "UPDATE id=zero supply=10000",
         "UPDATE id=max intel=1000", "UPDATE id=max troops=0 supply=0 intel=0",
         "REPORT scope=inspect id=max", "REPORT scope=stats"]))
    cases.append(emit("14_edge_single_and_ties", "boundary", "One-row median and deterministic ties",
        ["INIT", "REGISTER id=solo faction=One terrain=hill troops=50 supply=50 intel=50",
         "REPORT scope=stats", "REPORT scope=rank", "REGISTER id=t1 faction=T terrain=plain troops=100 supply=100",
         "REGISTER id=t2 faction=T terrain=plain troops=100 supply=100",
         "REPORT scope=rank limit=3", "UPDATE id=t1 intel=100", "REPORT scope=rank limit=3"]))
    cases.append(emit("15_cf_early_exits", "control_flow", "EXIT/QUIT short-circuit trailing lines",
        ["REGISTER id=before faction=A terrain=plain troops=5 supply=5",
         "REPORT scope=state", "EXIT", "REMOVE id=before", "REGISTER id=ignored faction=B terrain=plain troops=1 supply=1"]))
    cases.append(emit("16_cf_loop_continue_break", "control_flow", "Recoverable alternation and guards",
        ["INIT name=loop", "UPDATE id=absent", "REGISTER id=ok faction=A terrain=hill troops=20 supply=300",
         "ADVANCE id=ok op=bogus", "ADVANCE id=ok op=assault amount=10", "REMOVE id=absent",
         "REPORT scope=inspect id=ok", "UPDATE id=ok troops=0", "ADVANCE id=ok op=assault amount=500",
         "REPORT scope=stats", "QUIT"]))
    cases.append(emit("17_err_syntax_args", "error_handling", "Malformed tokens and unknown keys recover",
        ["INIT", "FROBNICATE", "REGISTER id=x faction=A terrain=plain troops=2 supply=3 extra=4",
         "REGISTER id=x faction=A terrain=plain troops", "REGISTER id=x faction=A terrain=plain troops=-2 supply=3",
         "REGISTER id=Bad! faction=A terrain=plain troops=2 supply=3", "UPDATE id=missing",
         "REPORT scope=filter sort=nope", "REPORT scope=state", "EXIT extra=1", "EXIT"]))
    cases.append(emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery",
        ["INIT", "REGISTER id=dup faction=A terrain=plain troops=1 supply=100",
         "REGISTER id=dup faction=B terrain=hill troops=2 supply=200", "REMOVE id=no",
         "ADVANCE id=dup op=fortify amount=500", "UPDATE id=dup terrain=swamp",
         "ROLLBACK steps=999", "REPORT scope=inspect id=no",
         "UPDATE id=dup troops=500 supply=900", "ADVANCE id=dup op=fortify amount=400",
         "REPORT scope=rank", "EXIT"]))
    cases.append(emit("19_stress_scale", "stress", "650 deterministic campaign commands",
        build_stress_scale()))
    cases.append(emit("20_stress_adversarial_churn", "stress", "700 churn/rollback/query commands",
        build_churn()))
    manifest = {"schema_version": "2.0", "task_id": "p033_strategic_domination",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    ROOT.joinpath("manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
