#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok,
    Cmd,
    Syntax,
    Arg,
    Num,
    Value,
    Exists,
    NotFound,
    Empty
};

std::string statusText(Status status);

struct MediaFile {
    std::string fid;
    std::string name;
    std::string kind;
    i64 size = 0;
    std::string folder;
};

struct Fields {
    std::map<std::string, std::string> data;

    bool has(const std::string &key) const;
    std::string get(const std::string &key) const;
};

struct FieldParse {
    Fields fields;
    Status error = Status::Ok;
};

std::vector<std::string> tokenize(const std::string &line);
FieldParse parseFields(const std::vector<std::string> &tokens);
Status parseNumber(const std::string &raw, i64 low, i64 high, i64 &out);
Status parseEnum(const std::string &raw, const std::vector<std::string> &allowed,
                 std::string &out);
bool charsOk(const std::string &raw, const std::string &allowed);
Status parseId(const std::string &raw, std::string &out);
Status parseFolder(const std::string &raw, std::string &out);
Status parseSize(const std::string &raw, i64 &out);

struct NameParts {
    std::string stem;
    std::string ext;
    bool ok = false;
};

struct BuildResult {
    MediaFile record;
    Status error = Status::Ok;
};

struct FieldValue {
    std::string text;
    i64 number = 0;
    Status error = Status::Ok;
};

MediaFile cloneFile(const MediaFile &source);
NameParts splitName(const std::string &name);
bool validName(const std::string &name);
BuildResult buildRecord(const std::string &fid, const std::string &name,
                        const std::string &kind, i64 size,
                        const std::string &folder);
FieldValue decodeField(const std::string &field, const std::string &raw);
void assignField(MediaFile &record, const std::string &field,
                 const FieldValue &value);

class Registry {
public:
    bool add(const MediaFile &record);
    MediaFile *get(const std::string &fid);
    bool remove(const std::string &fid, MediaFile &out);
    void restore(const MediaFile &record);
    void erase(const std::string &fid);
    size_t count() const;
    bool nameUsed(const std::string &name, const std::string &exclude = "") const;
    std::vector<MediaFile> records() const;
    std::vector<MediaFile> allRecords() const;

private:
    std::unordered_map<std::string, MediaFile> items_;
};

struct Snapshot {
    std::string fid;
    bool existed = false;
    MediaFile before;
};

class JournalLog {
public:
    void record(const std::vector<Snapshot> &snapshots);
    size_t count() const;
    size_t rollback(size_t steps, Registry &registry);

private:
    std::vector<std::vector<Snapshot>> transactions_;
};

struct Reply {
    std::vector<std::string> lines;
    Status error = Status::Ok;
};

Status shape(const Fields &fields, const std::vector<std::string> &required,
             const std::vector<std::string> &optional);
bool validComponent(const std::string &text, size_t limit);
bool validTemplate(const std::string &text);
std::string renderTemplate(const std::string &text, const MediaFile &record,
                           int index);

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    Reply addFile(const Fields &fields);
    Reply update(const Fields &fields);
    Reply rename(const Fields &fields);
    Reply remove(const Fields &fields);
    Reply rollback(const Fields &fields);

private:
    Registry &registry_;
    JournalLog &journal_;
};

struct ScanResult {
    std::vector<MediaFile> rows;
    size_t total = 0;
};

int compareRecords(const MediaFile &left, const MediaFile &right,
                   const std::string &sortKey, const std::string &order);
ScanResult scan(const std::vector<MediaFile> &records, const std::string &kind,
                i64 minSize, i64 maxSize, const std::string &folder,
                const std::string &sortKey, const std::string &order, size_t limit);
std::vector<std::string> renderResult(const std::vector<MediaFile> &rows,
                                      size_t total);

struct Stats {
    size_t count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 min = 0;
    i64 max = 0;
    i64 p90 = 0;
};

struct Group {
    std::string key;
    std::vector<i64> values;
};

Stats summarize(const std::vector<i64> &values);
std::vector<Group> groupValues(const std::vector<MediaFile> &records,
                               const std::string &by);
std::string formatGroup(const std::string &key, const std::vector<i64> &values);

}  // namespace engine
