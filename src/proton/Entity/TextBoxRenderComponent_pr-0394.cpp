// Batch pr-0394 (index 393): Proton TextRenderComponent / TextBoxRenderComponent
// destructors (shared/Entity/TextRenderComponent.cpp, TextBoxRenderComponent.cpp).
//   0x14061fd30 TextRenderComponent::~TextRenderComponent (deleting, 0x118 bytes)
//   0x14061fd60 TextBoxRenderComponent::~TextBoxRenderComponent (complete; inlined
//               std::deque<std::string> destructor, then EntityComponent dtor)
// RTTI: vtable-slots.tsv (TextRenderComponent 0x140c8f120 slot 1,
// TextBoxRenderComponent 0x140c920b0 slot 0).
#include <cstddef>
#include <cstdint>

#include <gb/hook.hpp>
#include <gb/orig.hpp>

#include "../../include_pending/batch_393_types.hpp"

using namespace proton::b393;

extern "C" {
void sub_1405ed160(void* self);  // EntityComponent::~EntityComponent
}

namespace proton {

// 0x14061fd30: TextRenderComponent deleting destructor.
void TextRenderComponent_DeletingDtor(void* self) {
    GB_FIELD(char*, self, 0) = GB_G(char*, 0x140d07ed0) + 0x10;
    sub_1405ed160(self);
    sub_140af1ff0(self, 0x118);
}

// 0x14061fd60: TextBoxRenderComponent::~TextBoxRenderComponent.
void TextBoxRenderComponent_Dtor(TextBoxRenderComponent* self) {
    RawStr** finish_node = self->finish_node;
    RawStr* finish_cur = self->finish_cur;
    RawStr* finish_first = self->finish_first;
    RawStr* cur = self->start_cur;
    GB_FIELD(char*, self, 0) = GB_GP(char, 0x140c920b0);
    RawStr* start_last = self->start_last;
    RawStr** node = self->start_node + 1;
    if (node < finish_node) {
        do {
            RawStr* e = *node;
            RawStr* end = e + 16;
            do {
                DisposeStr(e);
                ++e;
            } while (end != e);
            ++node;
        } while (node < finish_node);
    } else if (finish_node == self->start_node) {
        for (; finish_cur != cur; ++cur) DisposeStr(cur);
        goto free_map;
    }
    for (; cur != start_last; ++cur) DisposeStr(cur);
    for (; finish_cur != finish_first; ++finish_first) DisposeStr(finish_first);
free_map:
    if (self->map != nullptr) {
        RawStr** n = self->start_node;
        RawStr** stop = self->finish_node + 1;
        while (n < stop) {
            sub_140af1ff0(*n, 0x200);
            ++n;
        }
        sub_140af1ff0(self->map, self->map_size * 8);
    }
    sub_1405ed160(self);
}

}  // namespace proton

GB_HOOK(0x14061fd30, proton::TextRenderComponent_DeletingDtor)
GB_HOOK(0x14061fd60, proton::TextBoxRenderComponent_Dtor)
