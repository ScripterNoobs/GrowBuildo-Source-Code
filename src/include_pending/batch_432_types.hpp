// Batch 432 (gt-0433) pending types.
//
// gt::lua::Value (std::variant<monostate, bool, int64, double, std::string,
// std::vector<Value>, std::map<std::string, Value, std::less<>>>): 0x30 bytes
// of storage, index byte at +0x30 (0xff = valueless), stride 0x38.
// sub_140633600 destroys the active alternative, sub_140633200 move-constructs.
#pragma once
#include <cstddef>
#include <cstdint>

namespace gt::b432 {

// std::__cxx11::basic_string<char>
struct Str432 {
    char* p;                      // +0x00
    std::uint64_t len;            // +0x08
    union {
        char buf[16];             // +0x10 (local storage)
        std::uint64_t cap;        // +0x10
    };
};
static_assert(offsetof(Str432, len) == 0x08);
static_assert(offsetof(Str432, buf) == 0x10);
static_assert(sizeof(Str432) == 0x20);

// std::_Rb_tree_node_base
struct RbNode432 {
    std::int32_t color;           // +0x00
    std::uint8_t unknown_04[4];
    RbNode432* parent;            // +0x08
    RbNode432* left;              // +0x10
    RbNode432* right;             // +0x18
};
static_assert(offsetof(RbNode432, parent) == 0x08);
static_assert(offsetof(RbNode432, right) == 0x18);

// std::map<std::string, Value, std::less<>> (empty compare, header, count)
struct ValueMap432 {
    std::uint8_t compare[8];      // +0x00
    RbNode432 header;             // +0x08
    std::uint64_t count;          // +0x28
};
static_assert(offsetof(ValueMap432, header) == 0x08);
static_assert(offsetof(ValueMap432, count) == 0x28);
static_assert(sizeof(ValueMap432) == 0x30);

struct Value432 {
    union {
        std::uint8_t storage[0x30];   // +0x00
        std::int64_t i64;             // index 2
        Str432 str;                   // index 4
        ValueMap432 map;              // index 6
    };
    std::uint8_t index;               // +0x30
    std::uint8_t unknown_31[7];
};
static_assert(offsetof(Value432, index) == 0x30);
static_assert(sizeof(Value432) == 0x38);

// std::pair<const std::string, Value>
struct StrValuePair432 {
    Str432 key;                   // +0x00
    Value432 value;               // +0x20
};
static_assert(offsetof(StrValuePair432, value) == 0x20);
static_assert(sizeof(StrValuePair432) == 0x58);   // destructor loops step 0x58

// std::initializer_list<pair<const std::string, Value>>
struct StrValuePairList432 {
    StrValuePair432* data;        // +0x00
    std::uint64_t count;          // +0x08
};

// Queued replica message: name, payload Value and 0x28 trailing bytes
// (deque element, 4 per 0x200-byte node).
struct ReplicaMsg432 {
    Str432 name;                  // +0x00
    Value432 value;               // +0x20
    std::uint64_t tail_58[2];     // +0x58
    std::uint64_t tail_68[2];     // +0x68
    std::uint64_t tail_78;        // +0x78
};
static_assert(offsetof(ReplicaMsg432, value) == 0x20);
static_assert(offsetof(ReplicaMsg432, tail_58) == 0x58);
static_assert(offsetof(ReplicaMsg432, tail_68) == 0x68);
static_assert(offsetof(ReplicaMsg432, tail_78) == 0x78);
static_assert(sizeof(ReplicaMsg432) == 0x80);

// std::optional<ReplicaMsg432>
struct OptReplicaMsg432 {
    ReplicaMsg432 msg;            // +0x00
    std::uint8_t engaged;         // +0x80
    std::uint8_t unknown_81[7];
};
static_assert(offsetof(OptReplicaMsg432, engaged) == 0x80);
static_assert(sizeof(OptReplicaMsg432) == 0x88);

// std::deque<ReplicaMsg432> (map, map_size, start iterator, finish iterator)
struct DequeIter432 {
    ReplicaMsg432* cur;           // +0x00
    ReplicaMsg432* first;         // +0x08
    ReplicaMsg432* last;          // +0x10
    ReplicaMsg432** node;         // +0x18
};
struct ReplicaDeque432 {
    ReplicaMsg432** map;          // +0x00
    std::uint64_t map_size;       // +0x08
    DequeIter432 start;           // +0x10
    DequeIter432 finish;          // +0x30
};
static_assert(offsetof(ReplicaDeque432, start) == 0x10);
static_assert(offsetof(ReplicaDeque432, finish) == 0x30);
static_assert(sizeof(ReplicaDeque432) == 0x50);

// Event passed to the "gt.replica.watch" callback (destroyed by sub_140b811e0).
struct ReplicaEvent432 {
    std::uint64_t value_00;       // +0x00
    std::uint64_t value_08;       // +0x08
    Str432 name;                  // +0x10
    Value432 payload;             // +0x30
};
static_assert(offsetof(ReplicaEvent432, name) == 0x10);
static_assert(offsetof(ReplicaEvent432, payload) == 0x30);
static_assert(sizeof(ReplicaEvent432) == 0x68);

// GCC std::function: functor storage, manager, invoker.
struct StdFunction432 {
    std::uint8_t storage[0x10];   // +0x00
    void* manager;                // +0x10
    void* invoker;                // +0x18
};
static_assert(offsetof(StdFunction432, manager) == 0x10);
static_assert(offsetof(StdFunction432, invoker) == 0x18);

// Owner of the replica message sources (first argument of 0x140706fa0 /
// 0x140707be0). Only touched fields are named.
struct ReplicaHost432 {
    std::uint8_t unknown_00[0x30];
    std::uint64_t value_30;           // +0x30
    std::uint8_t unknown_38[0x110 - 0x38];
    StdFunction432 pull;              // +0x110
    StdFunction432 watch;             // +0x130
};
static_assert(offsetof(ReplicaHost432, value_30) == 0x30);
static_assert(offsetof(ReplicaHost432, pull) == 0x110);
static_assert(offsetof(ReplicaHost432, watch) == 0x130);

// Replica session object (second argument of 0x140707be0; destroyed by
// 0x140708280).
struct ReplicaSession432 {
    std::uint64_t value_00;           // +0x00
    std::uint64_t value_08;           // +0x08
    std::uint8_t unknown_10[0xe8 - 0x10];
    void** client_e8;                 // +0xe8 (heap box holding the 0x868-byte object)
    std::uint8_t unknown_f0[4];
    std::uint8_t toggle_f4;           // +0xf4
    std::uint8_t toggle_f5;           // +0xf5
    std::uint8_t unknown_f6[0x108 - 0xf6];
    Str432 opt_str_108;               // +0x108
    std::uint8_t opt_str_108_set;     // +0x128
    std::uint8_t unknown_129[15];
    Str432 opt_str_138;               // +0x138
    std::uint8_t opt_str_138_set;     // +0x158
    std::uint8_t unknown_159[7];
    ReplicaDeque432 queue;            // +0x160
    std::uint64_t poll_count_1b0;     // +0x1b0
    std::uint8_t unknown_1b8[0x1c8 - 0x1b8];
    void* shared_ctrl_1c8;            // +0x1c8 (_Sp_counted_base*)
};
static_assert(offsetof(ReplicaSession432, client_e8) == 0xe8);
static_assert(offsetof(ReplicaSession432, toggle_f4) == 0xf4);
static_assert(offsetof(ReplicaSession432, toggle_f5) == 0xf5);
static_assert(offsetof(ReplicaSession432, opt_str_108) == 0x108);
static_assert(offsetof(ReplicaSession432, opt_str_108_set) == 0x128);
static_assert(offsetof(ReplicaSession432, opt_str_138) == 0x138);
static_assert(offsetof(ReplicaSession432, opt_str_138_set) == 0x158);
static_assert(offsetof(ReplicaSession432, queue) == 0x160);
static_assert(offsetof(ReplicaSession432, poll_count_1b0) == 0x1b0);
static_assert(offsetof(ReplicaSession432, shared_ctrl_1c8) == 0x1c8);

// Input of 0x140707710: { generation, name }.
struct ReplicaKey432 {
    std::int64_t generation;      // +0x00
    Str432 name;                  // +0x08
};
static_assert(offsetof(ReplicaKey432, name) == 0x08);

}  // namespace gt::b432
