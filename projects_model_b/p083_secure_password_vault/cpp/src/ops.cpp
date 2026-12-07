#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::ensureKeys(const map<string, string>& args,
                        const vector<string>& required,
                        const vector<string>& optional, string& err) {
    for (const auto& pair : args) {
        bool known = false;
        for (const string& key : required) known = known || key == pair.first;
        for (const string& key : optional) known = known || key == pair.first;
        if (!known) { err = "ARG"; return false; }
    }
    for (const string& key : required) {
        if (!args.count(key)) { err = "ARG"; return false; }
    }
    return true;
}

static bool onlyKeys(const map<string, string>& args,
                     const vector<string>& required,
                     const vector<string>& optional, string& err) {
    return ensureKeys(args, required, optional, err);
}

bool engine::opRegister(Registry& registry, Journal& journal,
                        const map<string, string>& args,
                        vector<string>& lines, string& err) {
    if (!onlyKeys(args, {"id", "vault", "service", "secret"}, {}, err)) return false;
    string ident = args.at("id"), vault = args.at("vault");
    string service = args.at("service"), secret = args.at("secret");
    if (!validId(ident) || !validVault(vault)) { err = "ARG"; return false; }
    if (!validService(service) || !validSecret(secret)) { err = "ARG"; return false; }
    if (registry.contains(ident)) { err = "EXISTS"; return false; }
    Entry entry = makeEntry(ident, vault, service, secret, 1);
    registry.add(entry);
    journal.noteRegister(entry);
    registry.bump();
    ostringstream out;
    out << "OK REGISTERED id=" << ident << " strength=" << entry.strength
        << " grade=" << entry.grade << " version=1";
    lines.push_back(out.str());
    return true;
}

bool engine::opUpdate(Registry& registry, Journal& journal,
                      const map<string, string>& args,
                      vector<string>& lines, string& err) {
    if (!onlyKeys(args, {"id", "secret"}, {"service"}, err)) return false;
    string ident = args.at("id"), secret = args.at("secret");
    if (!validId(ident) || !validSecret(secret)) { err = "ARG"; return false; }
    Entry* before = registry.get(ident);
    if (!before) { err = "NOT_FOUND"; return false; }
    string service = args.count("service") ? args.at("service") : before->service;
    if (!validService(service)) { err = "ARG"; return false; }
    Entry fresh = makeEntry(ident, before->vault, service, secret, before->version + 1);
    journal.noteUpdate(*before);
    registry.replace(fresh);
    registry.bump();
    ostringstream out;
    out << "OK UPDATED id=" << ident << " strength=" << fresh.strength
        << " grade=" << fresh.grade << " version=" << fresh.version;
    lines.push_back(out.str());
    return true;
}

bool engine::opRemove(Registry& registry, Journal& journal,
                      const map<string, string>& args,
                      vector<string>& lines, string& err) {
    if (!onlyKeys(args, {"id"}, {}, err)) return false;
    string ident = args.at("id");
    if (!validId(ident)) { err = "ARG"; return false; }
    Entry* before = registry.get(ident);
    if (!before) { err = "NOT_FOUND"; return false; }
    journal.noteRemove(*before);
    registry.drop(ident);
    registry.bump();
    lines.push_back("OK REMOVED id=" + ident);
    return true;
}

bool engine::opAnalyze(Registry& registry, const map<string, string>& args,
                       vector<string>& lines, string& err) {
    if (!onlyKeys(args, {"id"}, {}, err)) return false;
    string ident = args.at("id");
    if (!validId(ident)) { err = "ARG"; return false; }
    Entry* entry = registry.get(ident);
    if (!entry) { err = "NOT_FOUND"; return false; }
    Analysis facts = analyzeSecret(entry->secret);
    ostringstream out;
    out << "OK ANALYZE id=" << ident << " length=" << facts.length
        << " classes=" << facts.classes << " unique=" << facts.unique
        << " repeats=" << facts.repeats << " common=" << facts.common
        << " strength=" << facts.strength << " grade=" << facts.grade
        << " version=" << entry->version;
    lines.push_back(out.str());
    return true;
}

bool engine::opRollback(Registry& registry, Journal& journal,
                        const map<string, string>& args,
                        vector<string>& lines, string& err) {
    if (!onlyKeys(args, {"steps"}, {}, err)) return false;
    i64 steps = 0;
    if (!parseBounded(args.at("steps"), 1, 1000, steps)) { err = "ARG"; return false; }
    if (journal.empty()) { err = "EMPTY"; return false; }
    int applied = journal.rollback(registry, steps);
    registry.bump();
    ostringstream out;
    out << "OK ROLLBACK reverted=" << applied << " revision=" << registry.revision;
    lines.push_back(out.str());
    return true;
}
