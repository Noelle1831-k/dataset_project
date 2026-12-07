"""Generate the deterministic 20-case vault conformance suite (seed 7777)."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
SEED = 7777
CASES = []


def emit(case_id, tag, description, lines):
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    path = CASES_DIR / (case_id + ".in")
    path.write_text("\n".join(lines).rstrip("\n") + "\n", encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def random_secret(rng, low=8, high=26):
    chars = "abcdefghijkmnopqrstuvwxyzABCDEFGHJKLMNPQRSTUVWXYZ23456789!@#$%^&*+-_"
    return "".join(rng.choice(chars) for _ in range(rng.randint(low, high)))


emit("01_smoke_basic", "smoke", "Register, filter, analyze and report in one session.", [
    "REGISTER id=alpha vault=personal service=mail secret=Str0ng!Pass2024",
    "REGISTER id=beta vault=work service=vpn secret=weakpass",
    "REGISTER id=gamma vault=work service=git secret=Tr0ub4dor&3",
    "FILTER sort=strength limit=5",
    "ANALYZE id=alpha",
    "REPORT top=3",
    "EXIT",
])

emit("02_smoke_workflow", "smoke", "Update, remove, filter and rollback a live credential.", [
    "REGISTER id=root vault=ops service=console secret=Adm1n!Vault#9",
    "UPDATE id=root secret=Adm1n!Vault#9x service=bastion",
    "ANALYZE id=root",
    "FILTER vault=ops sort=service",
    "REMOVE id=root",
    "FILTER vault=ops",
    "ROLLBACK steps=1",
    "FILTER vault=ops",
    "EXIT",
])

emit("03_func_register", "functional", "Registration across vaults with duplicate and bad-vault recovery.", [
    "REGISTER id=u1 vault=home service=router secret=Router!2024",
    "REGISTER id=u2 vault=home service=nas secret=Backup#Key9",
    "REGISTER id=u3 vault=work service=mail secret=Office!Mail7",
    "REGISTER id=u1 vault=work service=vpn secret=Duplicate#9",
    "REGISTER id=u4 vault=bad!vault service=ssh secret=Valid#Secret1",
    "FILTER sort=id",
    "REPORT top=2",
    "EXIT",
])

emit("04_func_update_remove", "functional", "Per-entry versioning, service edits and removal errors.", [
    "REGISTER id=a vault=work service=wiki secret=Wiki#Pass12",
    "REGISTER id=b vault=work service=repo secret=Repo#Token77",
    "REGISTER id=c vault=home service=router secret=Router#Admin8",
    "UPDATE id=b secret=Repo#Token77! service=registry",
    "UPDATE id=b secret=Repo#Token77!",
    "UPDATE id=missing secret=Nope#Value1",
    "REMOVE id=c",
    "REMOVE id=c",
    "FILTER sort=id",
    "EXIT",
])

emit("05_func_analyze", "functional", "Strength feature branches: short, common, repeated, mixed, symbol-rich.", [
    "REGISTER id=s1 vault=v service=one secret=x",
    "REGISTER id=s2 vault=v service=two secret=password",
    "REGISTER id=s3 vault=v service=three secret=aaaaaaaaaaaaaaaa",
    "REGISTER id=s4 vault=v service=four secret=ABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "REGISTER id=s5 vault=v service=five secret=P@ssw0rd!2024Secure",
    "ANALYZE id=s1",
    "ANALYZE id=s2",
    "ANALYZE id=s3",
    "ANALYZE id=s4",
    "ANALYZE id=s5",
    "EXIT",
])

emit("06_func_filter_sort", "functional", "Filtering by vault/score/grade plus all three sort modes.", [
    "REGISTER id=f1 vault=alpha service=api secret=Api#Key12345",
    "REGISTER id=f2 vault=alpha service=web secret=Web#Login99",
    "REGISTER id=f3 vault=beta service=db secret=Db#Admin2024",
    "REGISTER id=f4 vault=beta service=cache secret=cache",
    "REGISTER id=f5 vault=gamma service=cli secret=Cl1!Tool_42",
    "FILTER vault=alpha sort=service limit=2",
    "FILTER min_strength=3500 sort=strength",
    "FILTER grade=CRITICAL sort=id",
    "FILTER sort=id limit=3",
    "EXIT",
])

emit("07_func_rollback", "functional", "Chained undo across register, update and remove history.", [
    "REGISTER id=a vault=main service=mail secret=First#Secret1",
    "REGISTER id=b vault=main service=chat secret=Second#Secret2",
    "UPDATE id=a secret=Updated#Secret3",
    "REMOVE id=b",
    "ROLLBACK steps=1",
    "FILTER vault=main sort=id",
    "ROLLBACK steps=2",
    "FILTER vault=main sort=id",
    "ROLLBACK steps=1",
    "FILTER vault=main sort=id",
    "EXIT",
])

emit("08_func_report_metrics", "functional", "Aggregate mean, median, p90, grade counts and top-K.", [
    "REGISTER id=m1 vault=one service=a secret=Aaa#1111",
    "REGISTER id=m2 vault=one service=b secret=Bbb#2222",
    "REGISTER id=m3 vault=two service=c secret=Ccc#3333",
    "REGISTER id=m4 vault=two service=d secret=Ddd#4444",
    "REGISTER id=m5 vault=three service=e secret=Eee#5555",
    "REGISTER id=m6 vault=three service=f secret=Fff#6666",
    "UPDATE id=m3 secret=Ccc#3333Longer",
    "REMOVE id=m2",
    "REPORT top=0",
    "REPORT top=4",
    "FILTER sort=strength limit=2",
    "EXIT",
])

emit("09_func_filter_ties", "functional", "Equal scores exercise id tie-breaks, service ordering and limits.", [
    "REGISTER id=z vault=t service=svc1 secret=Tie#Pass123",
    "REGISTER id=a vault=t service=svc3 secret=Tie#Pass123",
    "REGISTER id=m vault=t service=svc2 secret=Tie#Pass123",
    "REGISTER id=q vault=u service=svc0 secret=Tie#Pass123",
    "FILTER sort=strength limit=3",
    "FILTER sort=service limit=4",
    "FILTER sort=id limit=1",
    "REPORT top=2",
    "EXIT",
])

emit("10_func_cross_state", "functional", "Long command interleave preserves registry and journal state.", [
    "REGISTER id=x vault=v1 service=mail secret=Cross#State1",
    "REGISTER id=y vault=v2 service=vpn secret=Cross#State2",
    "UPDATE id=x service=mailer secret=Cross#State1!",
    "FILTER sort=service",
    "REMOVE id=y",
    "ROLLBACK steps=1",
    "ANALYZE id=y",
    "UPDATE id=y secret=Cross#State2New",
    "ROLLBACK steps=2",
    "FILTER sort=id",
    "REPORT top=10",
    "EXIT",
])

emit("11_edge_empty", "boundary", "Empty vault, blank lines and zero-count queries.", [
    "",
    "   ",
    "FILTER",
    "REPORT",
    "FILTER limit=1",
    "FILTER min_strength=10000",
    "REPORT top=0",
    "EXIT",
])

emit("12_edge_thresholds", "boundary", "Exact min-score, grade, limit and top boundary sweeps.", [
    "REGISTER id=alice vault=v service=mail secret=CorrectHorse9!",
    "REGISTER id=short vault=v service=cli secret=short",
    "REGISTER id=common vault=v service=web secret=password",
    "FILTER min_strength=4520 sort=id",
    "FILTER min_strength=4521 sort=id",
    "FILTER min_strength=970 sort=id",
    "FILTER min_strength=969 sort=id",
    "FILTER min_strength=10000 sort=id",
    "FILTER min_strength=0 limit=100",
    "REPORT top=0",
    "REPORT top=20",
    "ROLLBACK steps=1",
    "FILTER sort=id",
    "EXIT",
])

emit("13_edge_zero_neg_extremes", "boundary", "Maximum lengths, one-char secrets and out-of-range scalars.", [
    "REGISTER id=x vault=v service=s secret=a",
    "ANALYZE id=x",
    "REGISTER id=" + "i" * 33 + " vault=v service=s secret=Long#Valid1",
    "REGISTER id=ok vault=" + "v" * 25 + " service=s secret=Long#Valid1",
    "REGISTER id=ok vault=v service=" + "s" * 49 + " secret=Long#Valid1",
    "REGISTER id=ok vault=v service=s secret=" + "A" * 65,
    "REGISTER id=huge vault=v service=s secret=" + ("A1!" * 21) + "x",
    "ANALYZE id=huge",
    "FILTER min_strength=-1",
    "FILTER min_strength=10001",
    "FILTER limit=0",
    "FILTER limit=101",
    "REPORT top=21",
    "REPORT top=-1",
    "ROLLBACK steps=0",
    "ROLLBACK steps=1001",
    "ROLLBACK steps=1",
    "FILTER sort=id",
    "EXIT",
])

emit("14_edge_single_and_ties", "boundary", "Singleton registry, equal-score ties and zero/one top-K.", [
    "REGISTER id=only vault=v service=s secret=Only#Pass99",
    "ANALYZE id=only",
    "FILTER sort=strength limit=1",
    "FILTER min_strength=10000",
    "REPORT top=0",
    "REPORT top=1",
    "ROLLBACK steps=1",
    "FILTER",
    "REPORT",
    "REGISTER id=z vault=t service=s1 secret=same#Value1",
    "REGISTER id=a vault=t service=s2 secret=same#Value1",
    "REGISTER id=m vault=t service=s3 secret=same#Value1",
    "FILTER sort=strength",
    "FILTER sort=service",
    "REPORT top=2",
    "EXIT",
])

emit("15_cf_early_exits", "control_flow", "EXIT short-circuits the stdin loop immediately.", [
    "REGISTER id=early vault=v service=s secret=Early#Exit1",
    "EXIT",
    "REGISTER id=late vault=v service=s secret=Late#Exit2",
    "FILTER",
])

emit("16_cf_loop_continue_break", "control_flow", "Blank-line continue, errors recovered, QUIT break.", [
    "",
    "REGISTER id=loop vault=v service=s secret=Loop#Pass7",
    "",
    "FILTER vault=absent",
    "BOGUS x=1",
    "FILTER limit=1",
    "   ",
    "QUIT",
    "REGISTER id=after vault=v service=s secret=After#Quit8",
])

rng = random.Random(SEED)
secret_pool = "abcdefghijkmnopqrstuvwxyzABCDEFGHJKLMNPQRSTUVWXYZ23456789!@#$%^&*+-_"


def stressed_secret():
    return "".join(rng.choice(secret_pool) for _ in range(rng.randint(8, 28)))


emit("17_err_syntax_args", "error_handling", "Malformed tokens, duplicate keys and bad option values recover.", [
    "BOGUS x=1",
    "REGISTER id=a vault=v service=s",
    "REGISTER id=a id=b vault=v service=s secret=Bad#Dup1",
    "REGISTER id=a vault=v service=s secret=",
    "not-a-command-without-equals",
    "REGISTER id=a vault=v service=s secret=Bad#Extra1 extra=y",
    "FILTER sort=bogus",
    "FILTER grade=NOPE",
    "REPORT top=oops",
    "REGISTER id=recover vault=v service=s secret=Recover#Good1",
    "FILTER sort=id",
    "EXIT",
])

emit("18_err_domain_recovery", "error_handling", "Duplicate/missing/domain errors followed by valid recovery and undo.", [
    "REGISTER id=good vault=v service=s secret=Good#Start1",
    "REGISTER id=good vault=v service=s secret=Good#Dup2",
    "UPDATE id=missing secret=No#Entry3",
    "REMOVE id=missing",
    "ANALYZE id=missing",
    "REGISTER id=bad! vault=v service=s secret=Bad#Id4",
    "ROLLBACK steps=-1",
    "ROLLBACK steps=0",
    "UPDATE id=good secret=Good#Better5",
    "REMOVE id=good",
    "ROLLBACK steps=1",
    "FILTER sort=id",
    "ROLLBACK steps=2",
    "ROLLBACK steps=10",
    "FILTER",
    "EXIT",
])

emit("19_stress_scale", "stress", "591 deterministic commands at scale: 150 creates, updates, queries and undos.", [
    *["REGISTER id=s%03d vault=v%d service=svc%d secret=%s"
      % (i, i % 10, i % 7, stressed_secret()) for i in range(150)],
    *["UPDATE id=s%03d secret=%s%s"
      % (i, stressed_secret(), (" service=mut%d" % (i % 9)) if i % 3 else "")
      for i in range(130)],
    *["FILTER %s sort=%s limit=%d"
      % (("vault=v%d" % (i % 10)) if i % 2 else ("grade=" + ("STRONG", "GOOD", "FAIR", "WEAK", "CRITICAL")[i % 5]),
         ("id", "strength", "service")[i % 3], 5 + (i % 8))
      for i in range(80)],
    *["REPORT top=%d" % (i % 4) for i in range(60)],
    *["ANALYZE id=s%03d" % (i % 150) for i in range(60)],
    *["ROLLBACK steps=%d" % (1 + (i % 3)) for i in range(60)],
    *["REMOVE id=s%03d" % (i % 150) for i in range(50)],
    "EXIT",
])

churn = []
for i in range(600):
    mode = i % 8
    ident = "c%02d" % rng.randrange(20)
    if mode == 0:
        churn.append("REGISTER id=%s vault=v%d service=svc%d secret=%s"
                     % (ident, i % 4, i % 6, stressed_secret()))
    elif mode == 1:
        churn.append("UPDATE id=%s secret=%s" % (ident, stressed_secret()))
    elif mode == 2:
        churn.append("REMOVE id=%s" % ident)
    elif mode == 3:
        churn.append("ROLLBACK steps=%d" % (1 + (i % 4)))
    elif mode == 4:
        churn.append("FILTER sort=%s limit=%d"
                     % (("id", "strength", "service")[i % 3], 1 + (i % 7)))
    elif mode == 5:
        churn.append("REPORT top=%d" % (i % 4))
    elif mode == 6:
        churn.append("ANALYZE id=%s" % ident)
    else:
        churn.append("UPDATE id=%s service=svc%d secret=%s"
                     % (ident, i % 6, stressed_secret()))
churn.append("EXIT")

emit("20_stress_adversarial_churn", "stress", "601 interleaved valid/invalid create, edit, remove, undo and query cycles.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p083_secure_password_vault",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases with seed %d" % (len(CASES), SEED))
