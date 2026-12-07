#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

static vector<string> ops_fail(Status status) {
    return vector<string>{string(lex_status_text(status))};
}

vector<string> ops_register(OperationEngine& engine,
                            const map<string, string>& args) {
    Status status = lex_require_keys(args, {"id", "size", "files"}, {"parent"});
    if (status != Status::Ok) {
        return ops_fail(status);
    }
    const string fid = args.at("id");
    i64 size = 0;
    i64 files = 0;
    const bool size_ok = lex_decode_int(args.at("size"), kMaxSize, size);
    const bool files_ok = lex_decode_int(args.at("files"), kMaxFiles, files);
    string parent = kRoot;
    if (args.count("parent") != 0) {
        parent = args.at("parent");
    }
    if (!lex_valid_id(fid)) {
        return ops_fail(Status::BadArg);
    }
    if (!size_ok || !files_ok) {
        return ops_fail(Status::BadArg);
    }
    if (parent != kRoot && !lex_valid_id(parent)) {
        return ops_fail(Status::BadArg);
    }
    if (reg_lookup(*engine.registry, fid) != nullptr) {
        return ops_fail(Status::Exists);
    }
    status = dom_check_linkage(*engine.registry, fid, parent);
    if (status != Status::Ok) {
        return ops_fail(status);
    }
    if (static_cast<int>(reg_count(*engine.registry)) >= kCapacity) {
        return ops_fail(Status::Capacity);
    }
    Folder folder;
    folder.fid = fid;
    folder.parent = parent;
    folder.size = size;
    folder.files = files;
    reg_add(*engine.registry, folder);
    jrn_record_add(*engine.journal, folder);
    ostringstream out;
    out << "OK REGISTER id=" << fid << " size=" << size << " files=" << files
        << " total=" << reg_count(*engine.registry);
    return vector<string>{out.str()};
}

vector<string> ops_update(OperationEngine& engine,
                          const map<string, string>& args) {
    Status status = lex_require_keys(args, {"id", "size", "files"});
    if (status != Status::Ok) {
        return ops_fail(status);
    }
    const string fid = args.at("id");
    i64 size = 0;
    i64 files = 0;
    const bool size_ok = lex_decode_int(args.at("size"), kMaxSize, size);
    const bool files_ok = lex_decode_int(args.at("files"), kMaxFiles, files);
    if (!lex_valid_id(fid) || !size_ok || !files_ok) {
        return ops_fail(Status::BadArg);
    }
    Folder* folder = reg_lookup(*engine.registry, fid);
    if (folder == nullptr) {
        return ops_fail(Status::NotFound);
    }
    const i64 old_size = folder->size;
    const i64 old_files = folder->files;
    reg_update(*engine.registry, fid, size, files);
    jrn_record_update(*engine.journal, *folder, old_size, old_files);
    ostringstream out;
    out << "OK UPDATE id=" << fid << " size=" << size << " files=" << files
        << " total=" << reg_count(*engine.registry);
    return vector<string>{out.str()};
}

vector<string> ops_remove(OperationEngine& engine,
                          const map<string, string>& args) {
    Status status = lex_require_keys(args, {"id"});
    if (status != Status::Ok) {
        return ops_fail(status);
    }
    const string fid = args.at("id");
    if (!lex_valid_id(fid)) {
        return ops_fail(Status::BadArg);
    }
    const Folder* folder = reg_lookup(*engine.registry, fid);
    if (folder == nullptr) {
        return ops_fail(Status::NotFound);
    }
    const Folder saved = *folder;
    reg_remove(*engine.registry, fid);
    jrn_record_remove(*engine.journal, saved);
    ostringstream out;
    out << "OK REMOVE id=" << fid << " remaining=" << reg_count(*engine.registry);
    return vector<string>{out.str()};
}

vector<string> ops_rollback(OperationEngine& engine,
                            const map<string, string>& args) {
    Status status = lex_require_keys(args, {"n"});
    if (status != Status::Ok) {
        return ops_fail(status);
    }
    i64 steps = 0;
    if (!lex_decode_int(args.at("n"), static_cast<i64>(kJournalCap), steps)) {
        return ops_fail(Status::BadArg);
    }
    status = jrn_rollback(*engine.journal, steps, *engine.registry);
    if (status != Status::Ok) {
        return ops_fail(status);
    }
    ostringstream out;
    out << "OK ROLLBACK reverted=" << steps << " journal="
        << jrn_length(*engine.journal);
    return vector<string>{out.str()};
}

}  // namespace engine
