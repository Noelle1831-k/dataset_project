#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <algorithm>

struct Frame {
    int fid;
    int pid;
    std::string name;
    long long self_ms;
    long long cpu_ms;
    long long mem_kb;
    long long io_ops;
};

struct Action {
    std::string kind;
    int fid;
    long long cpu;
    long long mem;
    long long io_ops;
    int root;
    std::vector<Frame> frames;
};

struct Session {
    std::string sid;
    std::string name;
    std::map<int, Frame> frames;
    std::vector<Action> undo;
};

struct HotSpot {
    int fid;
    long long value;
    int depth;
};

std::vector<std::string> tokenize(const std::string &line);
bool is_blank(const std::string &line);
bool parse_int(const std::string &token, long long lo, long long hi, long long &value);
bool parse_ident(const std::string &token, std::string &value);
bool bounded_pair(const std::string &lo_token, const std::string &hi_token,
                  long long lo, long long hi, long long &first, long long &second);

Frame make_frame(int fid, int pid, const std::string &name, long long self_ms);
Session new_session(const std::string &sid, const std::string &name);
std::size_t frame_count(const Session &session);
std::vector<int> frame_ids(const Session &session);
std::vector<int> children_of(const Session &session, int pid);
std::vector<int> subtree_ids(const Session &session, int fid);
int depth_of(const Session &session, int fid);
long long inclusive_ms(const Session &session, int fid);
bool metric_value(const Session &session, const Frame &frame,
                  const std::string &metric, long long &value);

std::vector<std::string> cmd_open(std::map<std::string, Session> &sessions,
                                  const std::vector<std::string> &tokens);
std::vector<std::string> cmd_frame(std::map<std::string, Session> &sessions,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> cmd_rec(std::map<std::string, Session> &sessions,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmd_del(std::map<std::string, Session> &sessions,
                                 const std::vector<std::string> &tokens);

void record_frame(Session &session, int fid);
void record_rec(Session &session, int fid, long long cpu, long long mem,
                long long io_ops);
void record_del(Session &session, const std::vector<Frame> &copies, int root);
std::string undo_last(Session &session);
std::vector<std::string> cmd_undo(std::map<std::string, Session> &sessions,
                                  const std::vector<std::string> &tokens);

std::vector<Frame> select_by_self(const Session &session, long long lo, long long hi);
std::string format_frame(const Frame &frame);
std::vector<std::string> cmd_list(std::map<std::string, Session> &sessions,
                                  const std::vector<std::string> &tokens);

bool rank_rows(const Session &session, const std::string &metric, long long limit,
               std::vector<std::pair<long long, int> > &rows);
std::vector<std::string> cmd_rank(std::map<std::string, Session> &sessions,
                                  const std::vector<std::string> &tokens);

std::vector<long long> sorted_self_values(const Session &session);
long long median_lower(const std::vector<long long> &values);
HotSpot find_hot(const Session &session);
std::vector<std::string> cmd_stats(std::map<std::string, Session> &sessions,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> cmd_hot(std::map<std::string, Session> &sessions,
                                 const std::vector<std::string> &tokens);

std::vector<std::string> dispatch(std::map<std::string, Session> &sessions,
                                  const std::vector<std::string> &tokens);

#endif
