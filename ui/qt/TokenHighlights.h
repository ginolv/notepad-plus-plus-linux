#pragma once

#include <cstddef>
#include <cstdint>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace npp::ui {

struct TokenHighlightRule {
	std::uint64_t id = 0;
	std::string textUtf8;
	bool matchCase = true;
	bool wholeWord = true;
	std::uint32_t colorBgra = 0;  // Scintilla colour: 0x00BBGGRR
	int indicatorIndex = 0;
};

struct TokenHighlightAddResult {
	std::uint64_t id = 0;
	bool evicted = false;
	TokenHighlightRule evictedRule;
};

// User-assignable indicator slots:
// 0-7 belong to lexers, 31 is used by the minimap viewport,
// 32-35 are reserved for IME and 36-43 for change history.
inline constexpr int kFirstTokenHighlightIndicator = 8;
inline constexpr int kLastTokenHighlightIndicator = 30;
inline constexpr std::size_t kMaxTokenHighlightRules = static_cast<std::size_t>(
	kLastTokenHighlightIndicator - kFirstTokenHighlightIndicator + 1);

// Byte ranges [start, end) of every match of needleUtf8 inside textUtf8.
std::vector<std::pair<std::size_t, std::size_t>> FindAllTokenOccurrences(
	std::string_view textUtf8,
	std::string_view needleUtf8,
	bool matchCase,
	bool wholeWord);

std::uint32_t RandomTokenHighlightColorBgra();
std::uint32_t RandomTokenHighlightColorBgra(std::mt19937 &rng);

class TokenHighlightStore {
public:
	// Slots are assigned to the first free indicator. When all slots are taken
	// the oldest rule is evicted and its slot is reused by the new rule.
	TokenHighlightAddResult AddRule(
		std::string textUtf8,
		bool matchCase,
		bool wholeWord,
		std::uint32_t colorBgra);
	bool RemoveRule(std::uint64_t id);
	bool UpdateRuleColor(std::uint64_t id, std::uint32_t colorBgra);
	void Clear();
	std::size_t Size() const;
	bool Empty() const;
	const TokenHighlightRule *FindRule(std::uint64_t id) const;
	const TokenHighlightRule *FindRuleByText(std::string_view textUtf8) const;
	std::vector<TokenHighlightRule> Rules() const;  // oldest first

private:
	std::vector<TokenHighlightRule> rules_;
	std::uint64_t nextId_ = 1;
};

}  // namespace npp::ui
