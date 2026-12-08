"""Deterministic case generator for p201_security_monitor (seed 7777)."""

import json
import os
import random

SEED = 7777
ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = []
TAGS = ("smoke", "functional", "boundary", "control_flow", "error_handling", "stress")


def add(case_id, tag, description, lines):
    """Write one .in file and register its manifest entry."""
    path = os.path.join(ROOT, "cases", case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines).rstrip("\n") + "\n")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(flow_id, src, dst, proto, nbytes, port):
    return ("REGISTER id=%s src=%s dst=%s proto=%s bytes=%d port=%d"
            % (flow_id, src, dst, proto, nbytes, port))


def ip(prefix, index):
    return "%d.%d.%d.%d" % (prefix, (index // 256) % 256, index % 256, (index * 7) % 256)


add("01_smoke_basic", "smoke", "Register two flows then filter, rank and report.", [
    reg("f001", "10.0.0.5", "10.0.0.9", "tcp", 4096, 22),
    reg("f002", "192.168.1.7", "10.0.0.9", "udp", 65536, 50000),
    "FILTER",
    "LEADERBOARD k=2",
    "REPORT",
    "EXIT",
])

add("02_smoke_workflow", "smoke", "Register, rescore, rank, report, rollback and quit.", [
    reg("sess-a", "172.16.0.4", "10.1.2.3", "tcp", 2097152, 443),
    "UPDATE id=sess-a bytes=10485760",
    "FILTER proto=tcp",
    "LEADERBOARD k=1",
    "REPORT",
    "ROLLBACK",
    "REPORT",
    "QUIT",
])

add("03_func_register", "functional", "Registration across protocols, ports and volume bands.", [
    reg("r01", "10.0.0.1", "10.0.0.2", "tcp", 0, 80),
    reg("r02", "10.0.0.3", "10.0.0.4", "udp", 1024, 1023),
    reg("r03", "10.0.0.5", "10.0.0.6", "icmp", 2048, 49151),
    reg("r04", "10.0.0.7", "10.0.0.8", "tcp", 4096, 49152),
    reg("r05", "10.0.0.9", "10.0.0.10", "udp", 1048576, 3389),
    reg("r06", "10.0.0.11", "10.0.0.12", "icmp", 524288, 65535),
    reg("r07", "10.0.0.13", "10.0.0.14", "tcp", 999999999, 445),
    reg("r08", "10.0.1.1", "10.0.1.2", "udp", 8192, 50000),
    "FILTER sort=id order=asc",
    "REPORT",
    "LEADERBOARD k=3",
    "EXIT",
])

add("04_func_update_rescore", "functional", "Update sweeps volume through every severity band and cap.", [
    reg("u01", "10.2.0.1", "10.2.0.2", "tcp", 0, 2000),
    "UPDATE id=u01 bytes=204800",
    "UPDATE id=u01 bytes=504832",
    "UPDATE id=u01 bytes=1000000000",
    "UPDATE id=u01 bytes=0",
    reg("u02", "10.2.0.3", "10.2.0.4", "icmp", 0, 23),
    "UPDATE id=u02 bytes=1048576",
    "FILTER sort=score order=desc",
    "REPORT",
    "EXIT",
])

add("05_func_remove", "functional", "Removals preserve ordering and recount aggregates.", [
    reg("d01", "10.3.0.1", "10.3.0.2", "tcp", 100, 1),
    reg("d02", "10.3.0.3", "10.3.0.4", "udp", 200, 2),
    reg("d03", "10.3.0.5", "10.3.0.6", "icmp", 300, 3),
    reg("d04", "10.3.0.7", "10.3.0.8", "tcp", 400, 4),
    reg("d05", "10.3.0.9", "10.3.0.10", "udp", 500, 5),
    "REMOVE id=d02",
    "REMOVE id=d05",
    "FILTER sort=id order=asc",
    "REPORT",
    "LEADERBOARD k=2",
    "EXIT",
])

add("06_func_filter_predicates", "functional", "Predicate combinations, ranges and empty result sets.", [
    reg("p01", "10.4.0.1", "10.4.0.2", "tcp", 2097152, 22),
    reg("p02", "10.4.0.3", "10.4.0.4", "udp", 4096, 53),
    reg("p03", "10.4.0.5", "10.4.0.6", "icmp", 0, 7),
    reg("p04", "10.4.0.7", "10.4.0.8", "tcp", 65536, 8080),
    reg("p05", "10.4.0.9", "10.4.0.10", "udp", 128, 3389),
    "FILTER proto=udp",
    "FILTER min_score=1500",
    "FILTER max_score=700",
    "FILTER proto=tcp min_score=600 max_score=4000 sort=bytes order=desc",
    "FILTER proto=icmp min_score=9999",
    "FILTER limit=2 sort=id order=asc",
    "EXIT",
])

add("07_func_filter_sorting", "functional", "Sort keys, directions and id tie-breaks with equal values.", [
    reg("s01", "10.5.0.1", "10.5.0.2", "tcp", 3072, 49152),
    reg("s02", "10.5.0.3", "10.5.0.4", "tcp", 3072, 49152),
    reg("s03", "10.5.0.5", "10.5.0.6", "udp", 3072, 50000),
    reg("s04", "10.5.0.7", "10.5.0.8", "icmp", 1024, 1),
    reg("s05", "10.5.0.9", "10.5.0.10", "tcp", 8192, 22),
    "FILTER sort=score order=asc",
    "FILTER sort=score order=desc",
    "FILTER sort=bytes order=desc limit=3",
    "FILTER sort=id order=desc",
    "FILTER proto=tcp sort=bytes order=asc",
    "EXIT",
])

add("08_func_leaderboard", "functional", "Top-K ties resolved by score, bytes then id.", [
    reg("l01", "10.6.0.1", "10.6.0.2", "tcp", 2048, 49152),
    reg("l02", "10.6.0.3", "10.6.0.4", "tcp", 2048, 49152),
    reg("l03", "10.6.0.5", "10.6.0.6", "tcp", 4096, 49152),
    reg("l04", "10.6.0.7", "10.6.0.8", "icmp", 1048576, 22),
    reg("l05", "10.6.0.9", "10.6.0.10", "udp", 1024, 3389),
    "LEADERBOARD k=1",
    "LEADERBOARD k=3",
    "LEADERBOARD k=10",
    "REMOVE id=l03",
    "LEADERBOARD k=2",
    "EXIT",
])

add("09_func_report_stats", "functional", "Median, percentile and histogram rollups over odd and even sizes.", [
    reg("m01", "10.7.0.1", "10.7.0.2", "tcp", 0, 22),
    reg("m02", "10.7.0.3", "10.7.0.4", "udp", 1024, 53),
    reg("m03", "10.7.0.5", "10.7.0.6", "icmp", 2048, 7),
    reg("m04", "10.7.0.7", "10.7.0.8", "tcp", 4096, 80),
    reg("m05", "10.7.0.9", "10.7.0.10", "udp", 8192, 50000),
    reg("m06", "10.7.0.11", "10.7.0.12", "tcp", 8192, 50000),
    reg("m07", "10.7.0.13", "10.7.0.14", "icmp", 999999, 50000),
    "REPORT",
    "REMOVE id=m04",
    "REPORT",
    "REMOVE id=m03",
    "REPORT",
    "EXIT",
])

add("10_func_rollback_chain", "functional", "Nested snapshots unwind across register, update and remove.", [
    reg("c01", "10.8.0.1", "10.8.0.2", "tcp", 1024, 22),
    reg("c02", "10.8.0.3", "10.8.0.4", "udp", 2048, 53),
    "UPDATE id=c01 bytes=6291456",
    reg("c03", "10.8.0.5", "10.8.0.6", "icmp", 4096, 7),
    "REMOVE id=c02",
    "REPORT",
    "ROLLBACK",
    "REPORT",
    "ROLLBACK",
    "ROLLBACK",
    "ROLLBACK",
    "REPORT",
    "ROLLBACK",
    reg("c04", "10.8.0.7", "10.8.0.8", "tcp", 1024, 22),
    "FILTER",
    "EXIT",
])

add("11_edge_empty", "boundary", "Empty state and blank lines across every read-only command.", [
    "",
    "   ",
    "REPORT",
    "FILTER",
    "LEADERBOARD k=5",
    "",
    "REPORT",
    "EXIT",
])

add("12_edge_thresholds", "boundary", "Exact 599/600/1499/1500/2999/3000 severity and alert sweeps.", [
    reg("t599", "10.9.0.1", "10.9.0.2", "icmp", 201728, 2000),
    reg("t600", "10.9.0.3", "10.9.0.4", "tcp", 194560, 50000),
    reg("t1499", "10.9.0.5", "10.9.0.6", "tcp", 504832, 2000),
    reg("t1500", "10.9.0.7", "10.9.0.8", "tcp", 501760, 50000),
    reg("t2999", "10.9.0.9", "10.9.0.10", "icmp", 1021024, 2000),
    reg("t3000", "10.9.0.11", "10.9.0.12", "tcp", 1013760, 50000),
    "FILTER max_score=599",
    "FILTER min_score=600 max_score=600",
    "FILTER min_score=1499 max_score=1499",
    "FILTER min_score=1500 max_score=1500",
    "FILTER min_score=2999 max_score=2999",
    "FILTER min_score=3000",
    "LEADERBOARD k=3",
    "REPORT",
    "EXIT",
])

add("13_edge_zero_neg_extremes", "boundary", "Zero, maximum, signed and out-of-range numeric arguments.", [
    reg("zero", "0.0.0.0", "255.255.255.255", "udp", 0, 65535),
    reg("max", "10.10.0.1", "10.10.0.2", "icmp", 1000000000, 1),
    reg("cap", "10.10.0.3", "10.10.0.4", "tcp", 999999999, 22),
    "REGISTER id=neg src=10.10.0.5 dst=10.10.0.6 proto=tcp bytes=-5 port=22",
    "REGISTER id=plus src=10.10.0.7 dst=10.10.0.8 proto=tcp bytes=+12 port=22",
    "REGISTER id=port0 src=10.10.0.9 dst=10.10.0.10 proto=tcp bytes=1 port=0",
    "REGISTER id=portbig src=10.10.0.11 dst=10.10.0.12 proto=tcp bytes=1 port=65536",
    "FILTER sort=bytes asc limit=2",
    "REPORT",
    "EXIT",
])

add("14_edge_single_and_ties", "boundary", "Single-row state, equal scores and port point boundaries.", [
    reg("tie-a", "10.11.0.1", "10.11.0.2", "tcp", 2048, 49152),
    "REPORT",
    "FILTER",
    reg("tie-b", "10.11.0.3", "10.11.0.4", "tcp", 2048, 49152),
    reg("tie-c", "10.11.0.5", "10.11.0.6", "tcp", 2048, 49152),
    reg("pb0", "10.11.0.7", "10.11.0.8", "tcp", 0, 49151),
    reg("pb1", "10.11.0.9", "10.11.0.10", "tcp", 0, 49152),
    reg("pb2", "10.11.0.11", "10.11.0.12", "tcp", 0, 1023),
    reg("pb3", "10.11.0.13", "10.11.0.14", "tcp", 0, 1024),
    "FILTER sort=score order=asc",
    "FILTER sort=id order=desc limit=3",
    "LEADERBOARD k=2",
    "EXIT",
])

add("15_cf_early_exits", "control_flow", "EXIT short-circuits trailing junk after a valid session.", [
    reg("x01", "10.12.0.1", "10.12.0.2", "tcp", 1024, 22),
    "LEADERBOARD k=1",
    "EXIT",
    reg("x02", "10.12.0.3", "10.12.0.4", "udp", 1024, 53),
    "REMOVE id=x01",
    "THIS SHOULD NEVER RUN",
])

add("16_cf_loop_continue_break", "control_flow", "Errors inside the loop, case folding and guard clauses.", [
    "register id=g01 src=10.13.0.1 dst=10.13.0.2 proto=TCP bytes=8192 port=443",
    "report",
    "UPDATE",
    "FILTER proto=sctp",
    "LEADERBOARD k=0",
    "register id=g02 src=10.13.0.3 dst=10.13.0.4 proto=UDP bytes=0 port=53",
    "FILTER min_score=0 sort=id order=asc",
    "UPDATE id=g02 bytes=1048576",
    "FILTER proto=udp",
    "REPORT",
    "QUIT",
    "AFTER QUIT",
])

add("17_err_syntax_args", "error_handling", "Malformed tokens, missing keys and out-of-range arguments.", [
    "REGISTER",
    "REGISTER id=x src=1.2.3.4 dst=5.6.7.8 proto=tcp bytes=1",
    "REGISTER id=x id=x src=1.2.3.4 dst=5.6.7.8 proto=tcp bytes=1 port=22",
    "REGISTER id=x src=1.2.3.4 dst=5.6.7.8 proto=tcp bytes=1 port=22 extra=1",
    "REGISTER id=x src=1.2.3.4 dst=5.6.7.8 proto=sctp bytes=1 port=22",
    "REGISTER id= src=1.2.3.4 dst=5.6.7.8 proto=tcp bytes=1 port=22",
    "REGISTER id=x src=1.2.3.4.5 dst=5.6.7.8 proto=tcp bytes=1 port=22",
    "REGISTER id=x src=1.2.3.300 dst=5.6.7.8 proto=tcp bytes=1 port=22",
    "REGISTER id=bad!id src=1.2.3.4 dst=5.6.7.8 proto=tcp bytes=1 port=22",
    "REGISTER id=x src=1.2.3.4 dst=5.6.7.8 proto=tcp bytes=abc port=22",
    "REGISTER id=x src=1.2.3.4 dst=5.6.7.8 proto=tcp bytes=1 port=22",
    "FILTER sort=size",
    "FILTER min_score=-1",
    "FILTER bogus=1",
    "LEADERBOARD",
    "LEADERBOARD k=101",
    "REPORT extra=1",
    "NOPE",
    "EXIT",
])

add("18_err_domain_recovery", "error_handling", "Duplicate and missing ids followed by clean recovery paths.", [
    reg("dup", "10.14.0.1", "10.14.0.2", "tcp", 4096, 22),
    reg("dup", "10.14.0.3", "10.14.0.4", "udp", 4096, 53),
    "UPDATE id=ghost bytes=1",
    "REMOVE id=ghost",
    "ROLLBACK",
    reg("ok1", "10.14.0.5", "10.14.0.6", "icmp", 8192, 7),
    "UPDATE id=ok1 bytes=3145728",
    "ROLLBACK",
    "ROLLBACK",
    "REPORT",
    reg("ok2", "10.14.0.7", "10.14.0.8", "tcp", 1024, 3389),
    "FILTER sort=score order=desc",
    "EXIT",
])

rng = random.Random(SEED)
stress_lines = []
for index in range(600):
    proto = ("tcp", "udp", "icmp")[index % 3]
    nbytes = rng.randrange(0, 10000001)
    port = (22, 443, 3389, 8080, 50000, 1024)[index % 6] if index % 7 == 0 \
        else rng.randrange(1, 65536)
    stress_lines.append(reg("f%03d" % index, ip(10, index), ip(11, index), proto, nbytes, port))
    if index % 15 == 14:
        stress_lines.append("FILTER proto=%s sort=score order=desc limit=5" % proto)
        stress_lines.append("REPORT")
for index in range(10, 560, 50):
    stress_lines.append("UPDATE id=f%03d bytes=%d" % (index, rng.randrange(0, 10000001)))
for index in range(5, 45, 10):
    stress_lines.append("REMOVE id=f%03d" % index)
for _ in range(5):
    stress_lines.append("ROLLBACK")
stress_lines.append("LEADERBOARD k=10")
stress_lines.append("EXIT")
add("19_stress_scale", "stress", "600 registrations plus interleaved filter/report/update/rollback.", stress_lines)

churn = []
for index in range(20):
    churn.append(reg("h%02d" % index, ip(12, index), ip(13, index),
                     ("tcp", "udp", "icmp")[index % 3], rng.randrange(0, 5000000),
                     rng.randrange(1, 65536)))
for cycle in range(60):
    churn.append("UPDATE id=h%02d bytes=%d" % (cycle % 20, rng.randrange(0, 5000000)))
    churn.append("REMOVE id=h%02d" % ((cycle + 5) % 20))
    churn.append("ROLLBACK")
    churn.append("ROLLBACK")
    churn.append("FILTER proto=%s limit=4" % ("tcp", "udp", "icmp")[cycle % 3])
    churn.append("LEADERBOARD k=5")
churn.append("REPORT")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback/query churn.", churn)

add("21_func_register_protocols", "functional", "Protocol base weights and sensitive-service port bonuses.", [
    reg("q01", "10.15.0.1", "10.15.0.2", "tcp", 1048576, 50000),
    reg("q02", "10.15.0.3", "10.15.0.4", "udp", 1048576, 50000),
    reg("q03", "10.15.0.5", "10.15.0.6", "icmp", 1048576, 50000),
    reg("q04", "10.15.0.7", "10.15.0.8", "tcp", 1048576, 23),
    reg("q05", "10.15.0.9", "10.15.0.10", "udp", 1048576, 445),
    reg("q06", "10.15.0.11", "10.15.0.12", "icmp", 1048576, 3389),
    "FILTER sort=score order=desc",
    "LEADERBOARD k=3",
    "REPORT",
    "EXIT",
])

add("22_edge_filter_limits", "boundary", "Zero limits, impossible ranges and k above the table size.", [
    reg("z1", "10.16.0.1", "10.16.0.2", "tcp", 0, 1024),
    reg("z2", "10.16.0.3", "10.16.0.4", "udp", 1024, 1024),
    reg("z3", "10.16.0.5", "10.16.0.6", "icmp", 2048, 1024),
    "FILTER limit=0",
    "FILTER limit=1 sort=id order=asc",
    "FILTER min_score=10000",
    "FILTER max_score=0",
    "LEADERBOARD k=100",
    "REPORT",
    "EXIT",
])

manifest = {
    "schema_version": "2.0",
    "task_id": "p201_security_monitor",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")

print("wrote %d cases covering tags: %s" % (len(CASES), ", ".join(TAGS)))
