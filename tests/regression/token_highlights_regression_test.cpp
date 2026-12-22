#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "TokenHighlights.h"

namespace {

using npp::ui::FindAllTokenOccurrences;
using npp::ui::kMaxTokenHighlightRules;
using npp::ui::TokenHighlightStore;

int CheckRanges(
    const char *context,
    const std::string &text,
    const std::string &needle,
    bool matchCase,
    bool wholeWord,
    const std::vector<std::pair<std::size_t, std::size_t>> &expected) {
    const auto actual = FindAllTokenOccurrences(text, needle, matchCase, wholeWord);
    if (actual != expected) {
        std::cerr << "occurrence mismatch for " << context << ": got " << actual.size()
                  << " ranges expected " << expected.size() << "\n";
        return 1;
    }
    for (size_t i = 0; i < expected.size(); ++i) {
        if (actual[i].first != expected[i].first || actual[i].second != expected[i].second) {
            std::cerr << "range mismatch for " << context << " at index " << i << "\n";
            return 2;
        }
    }
    return 0;
}

bool IsReadableHighlight(std::uint32_t colorBgra) {
    const int red = static_cast<int>(colorBgra & 0xFFu);
    const int green = static_cast<int>((colorBgra >> 8) & 0xFFu);
    const int blue = static_cast<int>((colorBgra >> 16) & 0xFFu);
    const int maxChannel = red > green ? (red > blue ? red : blue) : (green > blue ? green : blue);
    const int minChannel = red < green ? (red < blue ? red : blue) : (green < blue ? green : blue);
    return maxChannel >= 150 && (maxChannel - minChannel) >= 10;
}

}  // namespace

int main() {
    {
        const int failure =
            CheckRanges("plain text", "int count = count + count;\n", "count", true, true, {
                {4, 9},
                {12, 17},
                {20, 25},
            });
        if (failure != 0) {
            return failure;
        }
    }

    {
        const int failure =
            CheckRanges("whole word boundary", "counter count_count count", "count", true, true, {
                {20, 25},
            });
        if (failure != 0) {
            return failure;
        }
    }

    {
        const int failure =
            CheckRanges("case-insensitive", "Foo foo FOO", "foo", false, true, {
                {0, 3},
                {4, 7},
                {8, 11},
            });
        if (failure != 0) {
            return failure;
        }
    }

    {
        const int failure =
            CheckRanges("case-sensitive", "Foo foo FOO", "foo", true, true, {
                {4, 7},
            });
        if (failure != 0) {
            return failure;
        }
    }

    {
        const int failure =
            CheckRanges("utf-8 needle", "const auto π = π + 1;", "π", true, true, {
                {11, 13},
                {16, 18},
            });
        if (failure != 0) {
            return failure;
        }
    }

    {
        const int failure =
            CheckRanges("empty needle", "abc", "", true, true, {});
        if (failure != 0) {
            return failure;
        }
    }

    {
        std::mt19937 rng{0x5EED1234u};
        std::uint64_t firstId = 0;
        TokenHighlightStore store;

        const auto first = store.AddRule("alpha", true, true, 0x00FF8040);
        if (first.id == 0 || first.evicted) {
            std::cerr << "first rule should be added without eviction\n";
            return 10;
        }
        firstId = first.id;

        const npp::ui::TokenHighlightAddResult emptyText = store.AddRule("", true, true, 0);
        if (emptyText.id != 0) {
            std::cerr << "empty rule text must be rejected\n";
            return 11;
        }

        for (std::size_t i = store.Size(); i < kMaxTokenHighlightRules; ++i) {
            const auto added = store.AddRule("token" + std::to_string(i), true, true, 0x00102030);
            if (added.id == 0 || added.evicted) {
                std::cerr << "filling the store should not evict rules\n";
                return 12;
            }
        }
        if (store.Size() != kMaxTokenHighlightRules) {
            std::cerr << "store size should reach the slot limit\n";
            return 13;
        }

        const auto overflow = store.AddRule("overflow", true, true, 0x00AABBCC);
        if (!overflow.evicted || overflow.evictedRule.id != firstId || overflow.id == 0) {
            std::cerr << "overflow should evict the oldest rule\n";
            return 14;
        }
        if (store.Size() != kMaxTokenHighlightRules) {
            std::cerr << "eviction must keep the store bounded\n";
            return 15;
        }
        if (store.FindRule(firstId) != nullptr) {
            std::cerr << "evicted rule must no longer be found\n";
            return 16;
        }

        if (!store.UpdateRuleColor(overflow.id, 0x00FFFFFF)) {
            std::cerr << "updating an existing rule color should succeed\n";
            return 17;
        }
        const npp::ui::TokenHighlightRule *updated = store.FindRule(overflow.id);
        if (updated == nullptr || updated->colorBgra != 0x00FFFFFF ||
            updated->indicatorIndex != overflow.evictedRule.indicatorIndex) {
            std::cerr << "updated rule should keep the reused slot with the new color\n";
            return 18;
        }

        if (!store.RemoveRule(overflow.id)) {
            std::cerr << "removing an existing rule should succeed\n";
            return 19;
        }
        if (store.RemoveRule(overflow.id)) {
            std::cerr << "removing the same rule twice should fail\n";
            return 20;
        }

        const auto freed = store.AddRule("reuse", true, true, 0x00123456);
        if (freed.evicted || freed.id == 0) {
            std::cerr << "a freed slot must be reused without eviction\n";
            return 21;
        }

        store.Clear();
        if (!store.Empty()) {
            std::cerr << "clearing the store should remove all rules\n";
            return 23;
        }
    }

    {
        std::mt19937 rng{0x12345678u};
        for (int i = 0; i < 256; ++i) {
            const std::uint32_t color = npp::ui::RandomTokenHighlightColorBgra(rng);
            if (!IsReadableHighlight(color)) {
                std::cerr << "generated highlight color is not readable: 0x" << std::hex << color
                          << std::dec << "\n";
                return 30;
            }
        }
        const std::uint32_t first = npp::ui::RandomTokenHighlightColorBgra();
        const std::uint32_t second = npp::ui::RandomTokenHighlightColorBgra();
        if (first == 0 || second == 0) {
            std::cerr << "random highlight colors must be non-zero\n";
            return 31;
        }
    }

    return 0;
}
