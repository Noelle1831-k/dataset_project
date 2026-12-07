"""Generate the deterministic Kingdom Chronicles case corpus (22 cases)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
CASES = []


def add(case_id, tag, description, body):
    text = body.strip("\n") + "\n"
    path = os.path.join(CASES_DIR, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_basic():
    return """
INIT Aldoria 500 300 200 100
QUERY Aldoria
BUILD Aldoria farm 2
QUERY Aldoria
RECRUIT Aldoria infantry 5
QUERY Aldoria
QUIT
"""


def smoke_workflow():
    return """
INIT Aldoria 800 400 300 200
INIT Bravia 600 500 250 150
BUILD Aldoria mine 2
BUILD Bravia barracks 1
RECRUIT Aldoria infantry 10
RECRUIT Bravia cavalry 5
TICK 3
ATTACK Aldoria Bravia 5 0 0
QUERY RANK 5
QUERY STATS
QUERY LIST
UNDO
QUERY STATS
"""


def func_init_query():
    return """
INIT Northgate 100 100 100 100
INIT Eastwatch 200 50 300 10
INIT Northgate 1 2 3 4
QUERY Northgate
QUERY Eastwatch
QUERY LIST
QUERY STATS
QUERY RANK 2
"""


def func_build_economy():
    return """
INIT Granary 1000 500 600 400
BUILD Granary farm 3
BUILD Granary mine 2
BUILD Granary lumberyard 4
BUILD Granary barracks 2
BUILD Granary wall 1
QUERY Granary
BUILD Granary farm 18
BUILD Granary farm 1
BUILD Granary tower 1
BUILD Granary mine 0
QUERY Granary
BUILD Granary wall 19
QUERY Granary
TICK 4
QUERY STATS
"""


def func_research_tech():
    return """
INIT Scholarium 900 400 200 600
RESEARCH Scholarium agriculture
RESEARCH Scholarium agriculture
RESEARCH Scholarium metallurgy
RESEARCH Scholarium logistics
RESEARCH Scholarium logistics
RESEARCH Scholarium logistics
RESEARCH Scholarium logistics
RESEARCH Scholarium logistics
RESEARCH Scholarium logistics
RESEARCH Scholarium alchemy
QUERY Scholarium
QUERY STATS
"""


def func_recruit_army():
    return """
INIT Legion 800 800 400 100
RECRUIT Legion cavalry 1
BUILD Legion barracks 2
RECRUIT Legion infantry 20
RECRUIT Legion archer 15
RECRUIT Legion cavalry 7
RECRUIT Legion infantry 20
RECRUIT Legion infantry 1
RECRUIT Legion phalanx 3
RECRUIT Legion archer 0
QUERY Legion
TICK 3
QUERY STATS
"""


def func_attack_win():
    return """
INIT Warlord 900 700 500 400
INIT Hamlet 200 200 100 100
BUILD Warlord barracks 5
RECRUIT Warlord infantry 60
TICK 5
QUERY Warlord
QUERY Hamlet
ATTACK Warlord Hamlet 30 0 0
QUERY Warlord
QUERY Hamlet
QUERY STATS
"""


def func_attack_loss():
    return """
INIT Raven 500 400 300 200
INIT Bastion 500 300 300 200
BUILD Raven barracks 2
BUILD Bastion barracks 3
RECRUIT Raven infantry 10
RECRUIT Raven archer 4
RECRUIT Bastion infantry 20
RECRUIT Bastion archer 10
TICK 5
ATTACK Raven Bastion 5 2 0
QUERY Raven
QUERY Bastion
ATTACK Raven Bastion 0 0 0
ATTACK Raven Raven 1 0 0
ATTACK Raven Bastion 99 0 0
"""


def func_tick_production():
    return """
INIT Fertile 400 300 200 100
BUILD Fertile farm 3
BUILD Fertile mine 1
BUILD Fertile lumberyard 2
TICK 2
QUERY Fertile
INIT Hungry 200 100 100 50
BUILD Hungry barracks 1
RECRUIT Hungry infantry 20
TICK 1
TICK 6
QUERY Hungry
TICK 0
TICK 51
"""


def func_undo_chain():
    return """
INIT Realm 300 300 300 300
BUILD Realm farm 2
RESEARCH Realm agriculture
RECRUIT Realm infantry 6
TICK 2
QUERY Realm
UNDO
QUERY Realm
UNDO
QUERY Realm
UNDO
UNDO
UNDO
QUERY Realm
UNDO
UNDO
QUERY STATS
"""


def func_cross_state():
    return """
INIT Cross 1200 900 800 600
INIT Rival 400 400 400 400
BUILD Cross farm 2
BUILD Cross mine 2
BUILD Cross barracks 3
BUILD Rival barracks 1
RESEARCH Cross metallurgy
RESEARCH Cross agriculture
RECRUIT Cross infantry 25
RECRUIT Cross archer 12
RECRUIT Rival infantry 10
TICK 10
QUERY Cross
ATTACK Cross Rival 20 5 0
QUERY Cross
QUERY Rival
QUERY RANK 10
QUERY STATS
TICK 5
ATTACK Rival Cross 5 0 0
QUERY STATS
"""


def edge_empty():
    return """
   
\t
QUIT
"""


def edge_thresholds():
    return """
INIT Limit 999999 999999 999999 999999
BUILD Limit farm 20
BUILD Limit farm 1
RECRUIT Limit infantry 20
RECRUIT Limit infantry 1
RESEARCH Limit agriculture
RESEARCH Limit agriculture
RESEARCH Limit agriculture
RESEARCH Limit agriculture
RESEARCH Limit agriculture
RESEARCH Limit agriculture
QUERY Limit
INIT Cap 500 500 500 500
BUILD Cap barracks 1
RECRUIT Cap infantry 30
RECRUIT Cap infantry 1
QUERY Cap
TICK 50
QUERY Limit
TICK 51
"""


def edge_zero_neg_extremes():
    return """
INIT Zero 0 0 0 0
QUERY Zero
BUILD Zero farm 1
RESEARCH Zero metallurgy
TICK 5
QUERY Zero
INIT Neg 10 10 10 10
BUILD Neg farm -1
RECRUIT Neg infantry -2
TICK -3
ATTACK Neg Zero -1 0 0
INIT Huge 1000000000 0 0 0
INIT Huge 1234567890 0 0 0
QUERY STATS
"""


def edge_single_ties():
    return """
INIT Alpha 100 100 100 100
INIT Beta 100 100 100 100
INIT Gamma 100 100 100 100
TICK 5
QUERY RANK 3
QUERY STATS
QUERY Alpha
QUERY LIST
UNDO
QUERY RANK 3
"""


def cf_early_exits():
    return """
INIT G1 100 100 100 100
INIT G1 100 100 100 100
BUILD G1 farm 1 extra
BUILD Nope farm 1
BUILD G1 farm 1
RESEARCH G1
RESEARCH G1 metallurgy
ATTACK G1 G1 1 0 0
ATTACK G1 G2 1 0 0
TICK 1 extra
TICK 2
UNDO extra
UNDO
QUERY
QUERY rank
QUERY rank 0
BOGUS
"""


def cf_loop_branches():
    return """
INIT Loop1 200 100 100 50
INIT Loop2 200 30 100 50
INIT Loop3 300 200 200 100
BUILD Loop1 barracks 1
BUILD Loop2 barracks 1
BUILD Loop3 barracks 1
RECRUIT Loop1 infantry 12
RECRUIT Loop2 infantry 10
RECRUIT Loop3 infantry 3
TICK 8
QUERY STATS
QUERY RANK 2
QUERY RANK 99
QUERY LIST
"""


def cf_alternating():
    return """
init Lower 600 400 300 200
query lower
build Lower FARM 2
BUILD lower farm 1
recruit Lower INFANTRY 10
build Lower BARRACKS 1
recruit Lower CAVALRY 2
query Lower
query rank 3
Query Stats
tick 2
undo
QuIt
"""


def err_syntax_args():
    return """
INIT
INIT Bad! 1 2 3 4
INIT Bad 1 2 3
INIT Bad 1 2 3 4
INIT Bad 999999 0 0 0
INIT Bad 1000000 0 0 0
INIT Bad -1 0 0 0
INIT Bad abc 0 0 0
INIT Bad 1 2 3 +4
BUILD
BUILD Bad farm
BUILD Bad farm 0
BUILD Bad farm 21
BUILD Bad farm x
RESEARCH
RESEARCH Bad
RECRUIT
RECRUIT Bad infantry 0
RECRUIT Bad infantry 101
ATTACK
ATTACK Bad Bad2 1 0
ATTACK Bad Bad2 a 0 0
TICK
TICK 0
TICK 51
UNDO 1
QUERY
QUERY RANK
QUERY RANK 0
QUERY RANK 1001
QUERY RANK x
WARP
"""


def err_domain_recovery():
    return """
INIT Dom 100 100 100 60
BUILD Dom tower 1
BUILD Dom wall 3
RESEARCH Dom alchemy
RESEARCH Dom metallurgy
RECRUIT Dom phalanx 5
RECRUIT Dom cavalry 5
BUILD Dom farm 5
INIT Dom 1 1 1 1
ATTACK Dom Ghost 1 0 0
ATTACK Dom Dom 1 0 0
UNDO
UNDO
UNDO
QUERY Dom
QUERY STATS
"""


def stress_scale():
    lines = []
    names = ["Alpha", "Bravo", "Charlie", "Delta", "Echo",
             "Foxtrot", "Golf", "Hotel", "India", "Juliet"]
    buildings = ["farm", "mine", "lumberyard", "barracks", "wall"]
    units = ["infantry", "archer", "cavalry"]
    techs = ["agriculture", "metallurgy", "logistics"]
    for index, name in enumerate(names):
        lines.append("INIT %s %d %d %d %d" % (name, 300 + index * 40,
                                             200 + index * 30,
                                             150 + index * 20,
                                             100 + index * 10))
    for step in range(60):
        for index, name in enumerate(names):
            pick = RNG.randrange(100)
            if pick < 28:
                lines.append("BUILD %s %s %d" % (name, buildings[RNG.randrange(5)],
                                                 RNG.randrange(1, 3)))
            elif pick < 52:
                lines.append("RESEARCH %s %s" % (name, techs[RNG.randrange(3)]))
            elif pick < 78:
                lines.append("RECRUIT %s %s %d" % (name, units[RNG.randrange(3)],
                                                  RNG.randrange(1, 9)))
            else:
                lines.append("QUERY %s" % name)
        if step % 3 == 0:
            lines.append("TICK %d" % RNG.randrange(1, 4))
        if step % 7 == 0:
            attacker = names[step % 10]
            defender = names[(step + 3) % 10]
            lines.append("ATTACK %s %s %d %d %d" % (attacker, defender,
                                                   RNG.randrange(0, 6),
                                                   RNG.randrange(0, 3),
                                                   RNG.randrange(0, 2)))
        if step % 11 == 0:
            lines.append("UNDO")
        if step % 5 == 0:
            lines.append("QUERY RANK %d" % RNG.randrange(1, 12))
        if step % 9 == 0:
            lines.append("QUERY LIST")
        if step % 13 == 0:
            lines.append("QUERY STATS")
    lines.append("QUERY STATS")
    return "\n".join(lines)


def stress_churn():
    lines = []
    names = ["ChurnA", "ChurnB", "ChurnC", "ChurnD"]
    units = ["infantry", "archer", "cavalry"]
    for name in names:
        lines.append("INIT %s 500 400 400 300" % name)
    for step in range(240):
        attacker = names[step % 4]
        defender = names[(step + 1 + (step % 3)) % 4]
        pick = step % 6
        if pick == 0:
            lines.append("BUILD %s barracks 1" % attacker)
        elif pick == 1:
            lines.append("RECRUIT %s %s %d" % (attacker, units[step % 3],
                                               (step % 9) + 1))
        elif pick == 2:
            lines.append("ATTACK %s %s %d %d %d" % (attacker, defender,
                                                   step % 4, step % 2, step % 2))
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append("TICK %d" % ((step % 3) + 1))
        else:
            lines.append("QUERY %s" % defender)
        if step % 5 == 0:
            lines.append("QUERY RANK 4")
        if step % 7 == 0:
            lines.append("QUERY STATS")
    return "\n".join(lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    add("01_smoke_basic", "smoke", "Found one realm, build a farm and raise troops", smoke_basic())
    add("02_smoke_workflow", "smoke", "Two realms tick, clash and roll back", smoke_workflow())
    add("03_func_init_query", "functional", "Founding, duplicate guard and detail reports", func_init_query())
    add("04_func_build_economy", "functional", "All five building kinds and their costs", func_build_economy())
    add("05_func_research_tech", "functional", "Research ladder up to the level cap", func_research_tech())
    add("06_func_recruit_army", "functional", "Unit costs, army capacity and barracks gate", func_recruit_army())
    add("07_func_attack_win", "functional", "Winning battle captures land and loot", func_attack_win())
    add("08_func_attack_loss", "functional", "Losing battle consumes committed troops", func_attack_loss())
    add("09_func_tick_production", "functional", "Per-turn income, upkeep and famine losses", func_tick_production())
    add("10_func_undo_chain", "functional", "Chained undo replays every prior snapshot", func_undo_chain())
    add("11_edge_empty", "boundary", "Whitespace-only stream exits cleanly", edge_empty())
    add("12_edge_thresholds", "boundary", "Exact inclusive/exclusive protocol limits", edge_thresholds())
    add("13_edge_zero_neg_extremes", "boundary", "Zero stores, negatives and overflow digits", edge_zero_neg_extremes())
    add("14_edge_single_ties", "boundary", "Identical realms exercise tie-breaking", edge_single_ties())
    add("15_cf_early_exits", "control_flow", "Guard clauses reject before mutation", cf_early_exits())
    add("16_cf_loop_continue_break", "control_flow", "Tick loop with famines and ranking bounds", cf_loop_branches())
    add("17_err_syntax_args", "error_handling", "Every syntax and argument error path", err_syntax_args())
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery", err_domain_recovery())
    add("19_stress_scale", "stress", "Ten realms over sixty deterministic turns", stress_scale())
    add("20_stress_adversarial_churn", "stress", "Interleaved build, war, undo and query churn", stress_churn())
    add("21_func_cross_state", "functional", "Cross command state carried through war", func_cross_state())
    add("22_cf_alternating_branches", "control_flow", "Mixed case verbs and alternating branches", cf_alternating())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p051_kingdom_chronicles",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases:", len(CASES))


if __name__ == "__main__":
    main()
