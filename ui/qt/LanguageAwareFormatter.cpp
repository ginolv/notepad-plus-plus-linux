#include "LanguageAwareFormatter.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>
#include <vector>

namespace npp::ui {

namespace {

std::string_view TrimLeftAsciiWhitespace(std::string_view text) {
    size_t index = 0;
    while (index < text.size() && (text[index] == ' ' || text[index] == '\t')) {
        ++index;
    }
    return text.substr(index);
}

std::string_view TrimRightAsciiWhitespace(std::string_view text) {
    size_t end = text.size();
    while (end > 0 && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(0, end);
}

bool StartsWithKeywordToken(std::string_view text, std::string_view keyword) {
    if (text.size() < keyword.size()) {
        return false;
    }
    if (text.substr(0, keyword.size()) != keyword) {
        return false;
    }
    if (text.size() == keyword.size()) {
        return true;
    }
    const char next = text[keyword.size()];
    return next == ':' || std::isspace(static_cast<unsigned char>(next)) != 0;
}

bool IsPythonDedentKeyword(std::string_view trimmedLine) {
    return StartsWithKeywordToken(trimmedLine, "elif")
        || StartsWithKeywordToken(trimmedLine, "else")
        || StartsWithKeywordToken(trimmedLine, "except")
        || StartsWithKeywordToken(trimmedLine, "finally");
}

bool RemoveTrailingWhitespace(std::string* line) {
    if (line == nullptr) {
        return false;
    }
    const size_t originalSize = line->size();
    while (!line->empty() && std::isspace(static_cast<unsigned char>(line->back())) != 0) {
        line->pop_back();
    }
    return line->size() != originalSize;
}

int LeadingIndentColumns(std::string_view line, int tabWidth) {
    int columns = 0;
    for (char ch : line) {
        if (ch == ' ') {
            ++columns;
            continue;
        }
        if (ch == '\t') {
            const int tabAdvance = tabWidth - (columns % tabWidth);
            columns += tabAdvance;
            continue;
        }
        break;
    }
    return columns;
}

struct SplitLinesResult {
    std::vector<std::string> lines;
    bool hasTrailingNewline = false;
};

SplitLinesResult SplitLines(std::string_view text) {
    SplitLinesResult result;
    size_t lineStart = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] != '\n' && text[i] != '\r') {
            continue;
        }
        result.lines.emplace_back(text.substr(lineStart, i - lineStart));
        if (text[i] == '\r' && i + 1 < text.size() && text[i + 1] == '\n') {
            ++i;
        }
        lineStart = i + 1;
    }
    if (lineStart < text.size()) {
        result.lines.emplace_back(text.substr(lineStart));
    } else {
        result.hasTrailingNewline = !text.empty();
        if (result.lines.empty()) {
            result.lines.emplace_back();
        }
    }
    return result;
}

std::string JoinLines(const std::vector<std::string>& lines, bool trailingNewline) {
    std::string output;
    for (size_t i = 0; i < lines.size(); ++i) {
        output += lines[i];
        if (i + 1 < lines.size()) {
            output.push_back('\n');
        }
    }
    if (trailingNewline) {
        output.push_back('\n');
    }
    return output;
}

struct PythonLineAnalysis {
    int parenDepthAfter = 0;
    bool opensBlock = false;
    bool explicitContinuation = false;
};

PythonLineAnalysis AnalyzePythonLine(std::string_view trimmedLine, int parenDepthBefore) {
    PythonLineAnalysis analysis;
    analysis.parenDepthAfter = parenDepthBefore;

    bool inSingleQuote = false;
    bool inDoubleQuote = false;
    bool escaping = false;
    char lastSignificant = '\0';

    for (size_t i = 0; i < trimmedLine.size(); ++i) {
        const char ch = trimmedLine[i];
        if (escaping) {
            escaping = false;
            continue;
        }

        if (inSingleQuote) {
            if (ch == '\\') {
                escaping = true;
            } else if (ch == '\'') {
                inSingleQuote = false;
            }
            continue;
        }
        if (inDoubleQuote) {
            if (ch == '\\') {
                escaping = true;
            } else if (ch == '"') {
                inDoubleQuote = false;
            }
            continue;
        }

        if (ch == '#') {
            break;
        }
        if (ch == '\'') {
            inSingleQuote = true;
            continue;
        }
        if (ch == '"') {
            inDoubleQuote = true;
            continue;
        }

        if (ch == '(' || ch == '[' || ch == '{') {
            ++analysis.parenDepthAfter;
        } else if (ch == ')' || ch == ']' || ch == '}') {
            analysis.parenDepthAfter = std::max(0, analysis.parenDepthAfter - 1);
        }

        if (std::isspace(static_cast<unsigned char>(ch)) == 0) {
            lastSignificant = ch;
        }
    }

    analysis.explicitContinuation =
        parenDepthBefore == 0 && analysis.parenDepthAfter == 0 && lastSignificant == '\\';
    analysis.opensBlock =
        parenDepthBefore == 0 && analysis.parenDepthAfter == 0 && lastSignificant == ':';
    return analysis;
}

std::string FormatPython(std::string_view inputUtf8, int tabWidth) {
    SplitLinesResult split = SplitLines(inputUtf8);
    std::vector<std::string> output;
    output.reserve(split.lines.size());

    int indentLevel = 0;
    int parenDepth = 0;
    bool explicitContinuation = false;

    for (const std::string& rawLine : split.lines) {
        const std::string_view line = rawLine;
        const std::string_view trimmedLine = TrimLeftAsciiWhitespace(line);
        if (trimmedLine.empty()) {
            output.emplace_back();
            continue;
        }

        const bool continuationContext = (parenDepth > 0) || explicitContinuation;
        int leadingColumns = LeadingIndentColumns(line, tabWidth);

        if (!continuationContext) {
            if (IsPythonDedentKeyword(trimmedLine) && indentLevel > 0) {
                --indentLevel;
            }
            leadingColumns = indentLevel * tabWidth;
        }

        std::string normalizedLine(static_cast<size_t>(std::max(0, leadingColumns)), ' ');
        normalizedLine += std::string(trimmedLine);
        output.push_back(std::move(normalizedLine));

        const PythonLineAnalysis analysis = AnalyzePythonLine(trimmedLine, parenDepth);
        parenDepth = analysis.parenDepthAfter;
        explicitContinuation = analysis.explicitContinuation;
        if (!continuationContext && analysis.opensBlock) {
            ++indentLevel;
        }
    }

    return JoinLines(output, split.hasTrailingNewline);
}

std::string NormalizeLeadingTabs(std::string_view inputUtf8, int tabWidth) {
    SplitLinesResult split = SplitLines(inputUtf8);
    std::vector<std::string> output;
    output.reserve(split.lines.size());

    for (const std::string& rawLine : split.lines) {
        const std::string_view line = rawLine;
        const std::string_view trimmedLine = TrimLeftAsciiWhitespace(line);
        const int leadingColumns = LeadingIndentColumns(line, tabWidth);
        std::string normalizedLine(static_cast<size_t>(std::max(0, leadingColumns)), ' ');
        normalizedLine += std::string(trimmedLine);
        output.push_back(std::move(normalizedLine));
    }

    return JoinLines(output, split.hasTrailingNewline);
}

std::string NormalizeWhitespaceAndIndent(
    std::string_view inputUtf8,
    int tabWidth,
    bool trimTrailingWhitespace,
    bool ensureTrailingNewline) {
    SplitLinesResult split = SplitLines(inputUtf8);
    std::vector<std::string> output;
    output.reserve(split.lines.size());

    for (const std::string& rawLine : split.lines) {
        const std::string_view line = rawLine;
        const std::string_view trimmedLeft = TrimLeftAsciiWhitespace(line);
        const int leadingColumns = LeadingIndentColumns(line, tabWidth);
        std::string normalizedLine(static_cast<size_t>(std::max(0, leadingColumns)), ' ');
        normalizedLine += std::string(trimmedLeft);
        if (trimTrailingWhitespace) {
            RemoveTrailingWhitespace(&normalizedLine);
        }
        output.push_back(std::move(normalizedLine));
    }

    return JoinLines(output, split.hasTrailingNewline || ensureTrailingNewline);
}

struct JsonWriter {
    std::string out;
    int indentWidth = 4;
    int level = 0;

    void Indent() {
        out.append(static_cast<size_t>(std::max(0, indentWidth * level)), ' ');
    }
    void Newline() {
        out.push_back('\n');
        Indent();
    }
};

void SkipJsonWhitespace(std::string_view text, size_t &pos) {
    while (pos < text.size()) {
        const char ch = text[pos];
        if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r') {
            break;
        }
        ++pos;
    }
}

bool ParseJsonString(std::string_view text, size_t &pos, std::string &out) {
    if (pos >= text.size() || text[pos] != '"') {
        return false;
    }
    out.push_back('"');
    ++pos;
    while (pos < text.size()) {
        const char ch = text[pos];
        out.push_back(ch);
        ++pos;
        if (ch == '\\') {
            if (pos >= text.size()) {
                return false;
            }
            out.push_back(text[pos]);
            ++pos;
            continue;
        }
        if (ch == '"') {
            return true;
        }
    }
    return false;
}

bool IsValidJsonNumberToken(std::string_view token) {
    size_t index = 0;
    if (index < token.size() && token[index] == '-') {
        ++index;
    }
    size_t integerDigits = 0;
    while (index < token.size() && std::isdigit(static_cast<unsigned char>(token[index])) != 0) {
        ++index;
        ++integerDigits;
    }
    if (integerDigits == 0) {
        return false;
    }
    if (index < token.size() && token[index] == '.') {
        ++index;
        size_t fractionDigits = 0;
        while (index < token.size() && std::isdigit(static_cast<unsigned char>(token[index])) != 0) {
            ++index;
            ++fractionDigits;
        }
        if (fractionDigits == 0) {
            return false;
        }
    }
    if (index < token.size() && (token[index] == 'e' || token[index] == 'E')) {
        ++index;
        if (index < token.size() && (token[index] == '+' || token[index] == '-')) {
            ++index;
        }
        size_t exponentDigits = 0;
        while (index < token.size() && std::isdigit(static_cast<unsigned char>(token[index])) != 0) {
            ++index;
            ++exponentDigits;
        }
        if (exponentDigits == 0) {
            return false;
        }
    }
    return index == token.size();
}

bool ParseJsonValue(std::string_view text, size_t &pos, JsonWriter &writer, int depth);

bool ParseJsonObject(std::string_view text, size_t &pos, JsonWriter &writer, int depth) {
    ++writer.level;
    writer.out.push_back('{');
    ++pos;
    SkipJsonWhitespace(text, pos);
    if (pos >= text.size()) {
        return false;
    }
    if (text[pos] == '}') {
        ++pos;
        --writer.level;
        writer.out.push_back('}');
        return true;
    }
    while (true) {
        writer.Newline();
        SkipJsonWhitespace(text, pos);
        std::string key;
        if (!ParseJsonString(text, pos, key)) {
            return false;
        }
        writer.out += key;
        SkipJsonWhitespace(text, pos);
        if (pos >= text.size() || text[pos] != ':') {
            return false;
        }
        ++pos;
        writer.out += ": ";
        if (!ParseJsonValue(text, pos, writer, depth + 1)) {
            return false;
        }
        SkipJsonWhitespace(text, pos);
        if (pos >= text.size()) {
            return false;
        }
        if (text[pos] == ',') {
            writer.out.push_back(',');
            ++pos;
            continue;
        }
        if (text[pos] == '}') {
            ++pos;
            --writer.level;
            writer.Newline();
            writer.out.push_back('}');
            return true;
        }
        return false;
    }
}

bool ParseJsonArray(std::string_view text, size_t &pos, JsonWriter &writer, int depth) {
    ++writer.level;
    writer.out.push_back('[');
    ++pos;
    SkipJsonWhitespace(text, pos);
    if (pos >= text.size()) {
        return false;
    }
    if (text[pos] == ']') {
        ++pos;
        --writer.level;
        writer.out.push_back(']');
        return true;
    }
    while (true) {
        writer.Newline();
        if (!ParseJsonValue(text, pos, writer, depth + 1)) {
            return false;
        }
        SkipJsonWhitespace(text, pos);
        if (pos >= text.size()) {
            return false;
        }
        if (text[pos] == ',') {
            writer.out.push_back(',');
            ++pos;
            continue;
        }
        if (text[pos] == ']') {
            ++pos;
            --writer.level;
            writer.Newline();
            writer.out.push_back(']');
            return true;
        }
        return false;
    }
}

bool ParseJsonValue(std::string_view text, size_t &pos, JsonWriter &writer, int depth) {
    if (depth > 512) {
        return false;
    }
    SkipJsonWhitespace(text, pos);
    if (pos >= text.size()) {
        return false;
    }
    const char ch = text[pos];
    if (ch == '{') {
        return ParseJsonObject(text, pos, writer, depth);
    }
    if (ch == '[') {
        return ParseJsonArray(text, pos, writer, depth);
    }
    if (ch == '"') {
        std::string token;
        if (!ParseJsonString(text, pos, token)) {
            return false;
        }
        writer.out += token;
        return true;
    }

    const size_t start = pos;
    while (pos < text.size()) {
        const unsigned char tokenChar = static_cast<unsigned char>(text[pos]);
        if (std::isalnum(tokenChar) != 0 || text[pos] == '-' || text[pos] == '+' || text[pos] == '.') {
            ++pos;
            continue;
        }
        break;
    }
    if (pos == start) {
        return false;
    }
    const std::string_view token = text.substr(start, pos - start);
    if (token == "true" || token == "false" || token == "null" || IsValidJsonNumberToken(token)) {
        writer.out.append(token);
        return true;
    }
    return false;
}

bool PrettyPrintJson(std::string_view inputUtf8, int indentWidth, std::string &output) {
    JsonWriter writer;
    writer.indentWidth = indentWidth;
    size_t pos = 0;
    if (!ParseJsonValue(inputUtf8, pos, writer, 0)) {
        return false;
    }
    SkipJsonWhitespace(inputUtf8, pos);
    if (pos != inputUtf8.size()) {
        return false;
    }
    output = std::move(writer.out);
    output.push_back('\n');
    return true;
}

}  // namespace

LanguageAwareFormatResult FormatDocumentLanguageAware(
    std::string_view inputUtf8,
    std::string_view lexerName,
    int tabWidth) {
    const int normalizedTabWidth = std::clamp(tabWidth, 1, 12);
    LanguageAwareFormatResult result;
    result.formattedTextUtf8 = std::string(inputUtf8);

    if (lexerName == "python") {
        result.supported = true;
        result.formatterName = "Built-in Python formatter";
        result.formattedTextUtf8 = FormatPython(inputUtf8, normalizedTabWidth);
    } else if (lexerName == "yaml" || lexerName == "bash") {
        result.supported = true;
        result.formatterName = "Built-in indentation normalizer";
        result.formattedTextUtf8 = NormalizeLeadingTabs(inputUtf8, normalizedTabWidth);
    } else if (lexerName == "cpp") {
        result.supported = true;
        result.formatterName = "Built-in C/C++/JS/TS whitespace normalizer";
        result.formattedTextUtf8 = NormalizeWhitespaceAndIndent(inputUtf8, normalizedTabWidth, true, true);
    } else if (lexerName == "json") {
        result.supported = true;
        std::string jsonOutput;
        if (PrettyPrintJson(inputUtf8, normalizedTabWidth, jsonOutput)) {
            result.formatterName = "Built-in JSON formatter";
            result.formattedTextUtf8 = std::move(jsonOutput);
        } else {
            result.formatterName = "Built-in JSON whitespace normalizer";
            result.formattedTextUtf8 = NormalizeWhitespaceAndIndent(inputUtf8, normalizedTabWidth, true, true);
        }
    } else if (lexerName == "markdown") {
        result.supported = true;
        result.formatterName = "Built-in Markdown whitespace normalizer";
        result.formattedTextUtf8 = NormalizeWhitespaceAndIndent(inputUtf8, normalizedTabWidth, true, true);
    } else {
        result.supported = false;
        result.formatterName = "No built-in formatter";
        result.formattedTextUtf8 = std::string(inputUtf8);
    }

    result.changed = result.formattedTextUtf8 != std::string(inputUtf8);
    return result;
}

}  // namespace npp::ui
