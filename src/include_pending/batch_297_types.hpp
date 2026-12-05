// batch_297_types.hpp - layouts observed by batch gt-0298 (index 297).
// No new owned structs: the batch only touches the self-test harness event
// log and opaque App fields, accessed with GB_G / GB_FIELD.
//
//   0x140ded8c0  std::vector<std::string> harness event log
//                (+0 begin, +8 end at 0x140ded8c8, +0x10 cap at 0x140ded8d0)
//   0x140ded8d8  u64 index of the first event of the current check
//   App +0xe058  std::function<bool()>  (manager +0xe068, invoker +0xe070)
//   App +0xe1b0  std::function<bool()>  (manager +0xe1c0, invoker +0xe1c8)
//   App +0xdc28 / +0xdc2c  u32 counters, App +0xebf0 int gem count word,
//   App +0xedc0 u32, App +0xa84 u32, App +0x858 u8, App +0x10ea6 u8,
//   App +0xd5a8 save object, App +0x88 / +0xa0 signals
#pragma once
#include <cstdint>
