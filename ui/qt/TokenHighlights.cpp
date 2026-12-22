#include "TokenHighlights.h"

#include <algorithm>

namespace npp::ui {

namespace {

bool IsTokenChar(unsigned char c) {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

char AsciiToLower(char c) {
	return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

std::string AsciiLowerCopy(std::string_view value) {
	std::string lowered(value);
	std::transform(lowered.begin(), lowered.end(), lowered.begin(), AsciiToLower);
	return lowered;
}

}  // namespace

std::vector<std::pair<std::size_t, std::size_t>> FindAllTokenOccurrences(
	std::string_view textUtf8,
	std::string_view needleUtf8,
	bool matchCase,
	bool wholeWord) {
	std::vector<std::pair<std::size_t, std::size_t>> ranges;
	if (needleUtf8.empty() || needleUtf8.size() > textUtf8.size()) {
		return ranges;
	}

	const std::string haystack = matchCase ? std::string(textUtf8) : AsciiLowerCopy(textUtf8);
	const std::string needle = matchCase ? std::string(needleUtf8) : AsciiLowerCopy(needleUtf8);

	std::size_t searchFrom = 0;
	while (searchFrom + needle.size() <= haystack.size()) {
		const std::size_t hit = haystack.find(needle, searchFrom);
		if (hit == std::string::npos) {
			break;
		}
		const std::size_t end = hit + needle.size();
		bool boundary = true;
		if (wholeWord) {
			const bool leftOk =
				hit == 0 || !IsTokenChar(static_cast<unsigned char>(haystack[hit - 1]));
			const bool rightOk =
				end >= haystack.size() || !IsTokenChar(static_cast<unsigned char>(haystack[end]));
			boundary = leftOk && rightOk;
		}
		if (boundary) {
			ranges.emplace_back(hit, end);
		}
		searchFrom = hit + 1;
	}
	return ranges;
}

std::uint32_t RandomTokenHighlightColorBgra(std::mt19937 &rng) {
	std::uniform_real_distribution<double> hueDist(0.0, 360.0);
	std::uniform_real_distribution<double> saturationDist(0.45, 0.90);
	std::uniform_real_distribution<double> lightnessDist(0.62, 0.82);

	const double hue = hueDist(rng) / 360.0;
	const double saturation = saturationDist(rng);
	const double lightness = lightnessDist(rng);

	double red = lightness;
	double green = lightness;
	double blue = lightness;
	if (saturation > 1e-9) {
		const double q = lightness < 0.5 ? lightness * (1.0 + saturation)
										 : lightness + saturation - lightness * saturation;
		const double p = 2.0 * lightness - q;
		const auto channel = [p, q](double t) {
			if (t < 0.0) {
				t += 1.0;
			}
			if (t > 1.0) {
				t -= 1.0;
			}
			if (t < 1.0 / 6.0) {
				return p + (q - p) * 6.0 * t;
			}
			if (t < 1.0 / 2.0) {
				return q;
			}
			if (t < 2.0 / 3.0) {
				return p + (q - p) * (2.0 / 3.0 - t) * 6.0;
			}
			return p;
		};
		red = channel(hue + 1.0 / 3.0);
		green = channel(hue);
		blue = channel(hue - 1.0 / 3.0);
	}

	const auto toByte = [](double value) {
		int scaled = static_cast<int>(value * 255.0 + 0.5);
		scaled = scaled < 0 ? 0 : (scaled > 255 ? 255 : scaled);
		return scaled;
	};
	const int red8 = toByte(red);
	const int green8 = toByte(green);
	const int blue8 = toByte(blue);
	return static_cast<std::uint32_t>((blue8 << 16) | (green8 << 8) | red8);
}

std::uint32_t RandomTokenHighlightColorBgra() {
	static thread_local std::mt19937 rng{std::random_device{}()};
	return RandomTokenHighlightColorBgra(rng);
}

TokenHighlightAddResult TokenHighlightStore::AddRule(
	std::string textUtf8,
	bool matchCase,
	bool wholeWord,
	std::uint32_t colorBgra) {
	TokenHighlightAddResult result;
	if (textUtf8.empty()) {
		return result;
	}

	int slot = kFirstTokenHighlightIndicator;
	bool slotFree = false;
	for (; slot <= kLastTokenHighlightIndicator; ++slot) {
		slotFree = true;
		for (const TokenHighlightRule &rule : rules_) {
			if (rule.indicatorIndex == slot) {
				slotFree = false;
				break;
			}
		}
		if (slotFree) {
			break;
		}
	}
	if (!slotFree) {
		result.evicted = true;
		result.evictedRule = rules_.front();
		slot = rules_.front().indicatorIndex;
		rules_.erase(rules_.begin());
	}

	TokenHighlightRule rule;
	rule.id = nextId_++;
	rule.textUtf8 = std::move(textUtf8);
	rule.matchCase = matchCase;
	rule.wholeWord = wholeWord;
	rule.colorBgra = colorBgra;
	rule.indicatorIndex = slot;
	result.id = rule.id;
	rules_.push_back(std::move(rule));
	return result;
}

bool TokenHighlightStore::RemoveRule(std::uint64_t id) {
	for (auto it = rules_.begin(); it != rules_.end(); ++it) {
		if (it->id == id) {
			rules_.erase(it);
			return true;
		}
	}
	return false;
}

bool TokenHighlightStore::UpdateRuleColor(std::uint64_t id, std::uint32_t colorBgra) {
	for (TokenHighlightRule &rule : rules_) {
		if (rule.id == id) {
			rule.colorBgra = colorBgra;
			return true;
		}
	}
	return false;
}

void TokenHighlightStore::Clear() {
	rules_.clear();
}

std::size_t TokenHighlightStore::Size() const {
	return rules_.size();
}

bool TokenHighlightStore::Empty() const {
	return rules_.empty();
}

const TokenHighlightRule *TokenHighlightStore::FindRule(std::uint64_t id) const {
	for (const TokenHighlightRule &rule : rules_) {
		if (rule.id == id) {
			return &rule;
		}
	}
	return nullptr;
}

const TokenHighlightRule *TokenHighlightStore::FindRuleByText(std::string_view textUtf8) const {
	for (const TokenHighlightRule &rule : rules_) {
		if (rule.textUtf8 == textUtf8) {
			return &rule;
		}
	}
	return nullptr;
}

std::vector<TokenHighlightRule> TokenHighlightStore::Rules() const {
	return rules_;
}

}  // namespace npp::ui
