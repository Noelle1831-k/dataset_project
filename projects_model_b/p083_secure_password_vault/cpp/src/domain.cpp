#include "common.hpp"
using namespace std;
using namespace engine;

string engine::gradeFor(i64 score) {
    if (score >= 7500) return "STRONG";
    if (score >= 5500) return "GOOD";
    if (score >= 3500) return "FAIR";
    if (score >= 1500) return "WEAK";
    return "CRITICAL";
}

bool engine::gradeValid(const string& value) {
    return value == "STRONG" || value == "GOOD" || value == "FAIR"
        || value == "WEAK" || value == "CRITICAL";
}

Analysis engine::analyzeSecret(const string& secret) {
    const unordered_set<string> commonSecrets = {
        "password", "123456", "qwerty", "admin", "letmein", "welcome", "secret", "abc123"
    };
    Analysis result;
    result.length = static_cast<i64>(secret.size());
    i64 lower = 0, upper = 0, digit = 0;
    set<char> uniqueChars;
    for (char ch : secret) {
        uniqueChars.insert(ch);
        if (ch >= 'a' && ch <= 'z') ++lower;
        else if (ch >= 'A' && ch <= 'Z') ++upper;
        else if (ch >= '0' && ch <= '9') ++digit;
    }
    i64 symbol = result.length - lower - upper - digit;
    result.classes = (lower > 0) + (upper > 0) + (digit > 0) + (symbol > 0);
    result.unique = static_cast<i64>(uniqueChars.size());
    result.repeats = result.length - result.unique;
    string folded = secret;
    for (char& ch : folded) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    result.common = commonSecrets.count(folded) ? 1 : 0;
    i64 repeatPenalty = min<i64>(result.repeats * 35, 1200);
    i64 shortPenalty = result.length < 8 ? (8 - result.length) * 150 : 0;
    i64 bonus = result.classes == 4 && result.length >= 12 ? 500 : 0;
    result.strength = min<i64>(result.length, 32) * 120 + result.classes * 420
        + min<i64>(result.unique, 24) * 80 + bonus
        - repeatPenalty - shortPenalty - result.common * 2000;
    result.strength = max<i64>(0, min<i64>(10000, result.strength));
    result.grade = gradeFor(result.strength);
    return result;
}

Entry engine::makeEntry(const string& ident, const string& vault,
                        const string& service, const string& secret, i64 version) {
    Analysis facts = analyzeSecret(secret);
    Entry entry;
    entry.ident = ident; entry.vault = vault; entry.service = service;
    entry.secret = secret; entry.strength = facts.strength;
    entry.grade = facts.grade; entry.version = version;
    return entry;
}
