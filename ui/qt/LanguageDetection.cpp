#include "LanguageDetection.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace {

std::string AsciiLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}

std::string TrimLeft(std::string_view text) {
    size_t index = 0;
    while (index < text.size() && std::isspace(static_cast<unsigned char>(text[index])) != 0) {
        ++index;
    }
    return std::string(text.substr(index));
}

std::string FirstLine(std::string_view text) {
    const size_t newlinePos = text.find('\n');
    if (newlinePos == std::string_view::npos) {
        return std::string(text);
    }
    return std::string(text.substr(0, newlinePos));
}

std::string ExtensionLexer(std::string_view pathUtf8) {
    if (pathUtf8.empty()) {
        return {};
    }

    const std::filesystem::path path{std::string(pathUtf8)};
    const std::string fileName = AsciiLower(path.filename().string());
    static const std::map<std::string, std::string> kFileNameLexers = {
        {"cmakelists.txt", "cmake"},
        {"makefile", "makefile"},
        {"gnumakefile", "makefile"},
        {"bsdmakefile", "makefile"},
    };
    if (const auto it = kFileNameLexers.find(fileName); it != kFileNameLexers.end()) {
        return it->second;
    }

    const std::string extension = AsciiLower(path.extension().string());
    if (extension.empty()) {
        return {};
    }

    // Lexer names must match Lexilla lexer module names (lexilla/lexers/Lex*.cxx).
    static const std::map<std::string, std::string> kExtensionLexers = {
        {".c", "cpp"}, {".cc", "cpp"}, {".cpp", "cpp"}, {".cxx", "cpp"},
        {".h", "cpp"}, {".hpp", "cpp"}, {".hh", "cpp"}, {".hxx", "cpp"},
        {".ino", "cpp"}, {".java", "cpp"}, {".cs", "cpp"}, {".go", "cpp"},
        {".js", "cpp"}, {".jsx", "cpp"}, {".ts", "cpp"}, {".tsx", "cpp"}, {".mjs", "cpp"},
        {".py", "python"}, {".pyw", "python"},
        {".json", "json"}, {".jsonc", "json"},
        {".xml", "xml"}, {".xsd", "xml"}, {".xsl", "xml"},
        {".html", "xml"}, {".htm", "xml"}, {".xhtml", "xml"}, {".svg", "xml"},
        {".md", "markdown"}, {".markdown", "markdown"},
        {".sh", "bash"}, {".bash", "bash"}, {".zsh", "bash"}, {".ksh", "bash"},
        {".yaml", "yaml"}, {".yml", "yaml"},
        {".sql", "sql"},
        {".ini", "props"}, {".cfg", "props"}, {".conf", "props"},
        {".properties", "props"}, {".inf", "props"},
        {".make", "makefile"}, {".mk", "makefile"},
        {".toml", "toml"},
        {".css", "css"}, {".scss", "css"}, {".less", "css"},
        {".rb", "ruby"}, {".rbw", "ruby"}, {".rake", "ruby"}, {".gemspec", "ruby"}, {".ru", "ruby"},
        {".rs", "rust"},
        {".lua", "lua"},
        {".pl", "perl"}, {".pm", "perl"},
        {".php", "phpscript"}, {".php3", "phpscript"}, {".php4", "phpscript"},
        {".php5", "phpscript"}, {".phtml", "phpscript"},
        {".bat", "batch"}, {".cmd", "batch"},
        {".ps1", "powershell"}, {".psm1", "powershell"}, {".psd1", "powershell"},
        {".diff", "diff"}, {".patch", "diff"},
        {".asm", "asm"}, {".nasm", "asm"},
        {".pas", "pascal"}, {".dpr", "pascal"},
        {".hs", "haskell"}, {".lhs", "haskell"},
        {".tcl", "tcl"},
        {".v", "verilog"}, {".sv", "verilog"},
        {".vhd", "vhdl"}, {".vhdl", "vhdl"},
        {".nim", "nim"},
        {".zig", "zig"},
        {".jl", "julia"},
        {".dart", "dart"},
        {".d", "d"},
        {".f", "f77"}, {".for", "f77"}, {".f77", "f77"},
        {".f90", "fortran"}, {".f95", "fortran"}, {".f03", "fortran"}, {".f08", "fortran"},
        {".tex", "latex"}, {".ltx", "latex"}, {".sty", "latex"}, {".cls", "latex"},
        {".dtx", "latex"}, {".ins", "latex"},
        {".r", "r"},
        {".nsi", "nsis"}, {".nsh", "nsis"},
        {".au3", "au3"},
        {".adb", "ada"}, {".ads", "ada"}, {".ada", "ada"},
        {".lisp", "lisp"}, {".lsp", "lisp"}, {".cl", "lisp"}, {".el", "lisp"},
        {".coffee", "coffeescript"},
        {".adoc", "asciidoc"}, {".asciidoc", "asciidoc"}, {".asc", "asciidoc"},
        {".mm", "objc"},
        {".m", "matlab"},
        {".hex", "ihex"},
        {".erl", "erlang"}, {".hrl", "erlang"},
        {".reg", "registry"},
        {".gd", "gdscript"},
    };
    if (const auto it = kExtensionLexers.find(extension); it != kExtensionLexers.end()) {
        return it->second;
    }
    return {};
}

npp::ui::LanguageDetectionResult DetectShebang(std::string_view contentUtf8) {
    const std::string first = AsciiLower(FirstLine(contentUtf8));
    if (first.rfind("#!", 0) != 0) {
        return {};
    }
    if (first.find("python") != std::string::npos) {
        return {"python", 0.92, "shebang"};
    }
    if (first.find("bash") != std::string::npos ||
        first.find("/sh") != std::string::npos ||
        first.find("zsh") != std::string::npos) {
        return {"bash", 0.92, "shebang"};
    }
    return {"cpp", 0.70, "shebang-generic-script"};
}

npp::ui::LanguageDetectionResult DetectModeline(std::string_view contentUtf8) {
    const std::string sample = AsciiLower(std::string(contentUtf8.substr(0, std::min<size_t>(contentUtf8.size(), 4096))));
    const std::vector<std::pair<std::string, std::string>> modelines = {
        {"ft=python", "python"},
        {"filetype=python", "python"},
        {"mode: python", "python"},
        {"ft=sh", "bash"},
        {"filetype=sh", "bash"},
        {"mode: shell", "bash"},
        {"ft=markdown", "markdown"},
        {"filetype=markdown", "markdown"},
        {"ft=html", "xml"},
        {"filetype=html", "xml"},
        {"ft=cpp", "cpp"},
        {"filetype=cpp", "cpp"},
    };
    for (const auto &[needle, lexer] : modelines) {
        if (sample.find(needle) != std::string::npos) {
            return {lexer, 0.88, "modeline"};
        }
    }
    return {};
}

size_t CountNeedle(std::string_view haystack, std::string_view needle) {
    if (needle.empty()) {
        return 0;
    }
    size_t count = 0;
    size_t pos = haystack.find(needle);
    while (pos != std::string_view::npos) {
        ++count;
        pos = haystack.find(needle, pos + needle.size());
    }
    return count;
}

npp::ui::LanguageDetectionResult DetectFromContent(std::string_view contentUtf8) {
    if (contentUtf8.empty()) {
        return {};
    }

    const std::string lower = AsciiLower(std::string(contentUtf8.substr(0, std::min<size_t>(contentUtf8.size(), 8192))));
    const std::string trimmed = AsciiLower(TrimLeft(lower));

    if (trimmed.rfind("<!doctype html", 0) == 0 ||
        CountNeedle(lower, "<html") > 0 ||
        (CountNeedle(lower, "<head") > 0 && CountNeedle(lower, "<body") > 0)) {
        return {"xml", 0.86, "html-content"};
    }

    if ((trimmed.rfind("{", 0) == 0 || trimmed.rfind("[", 0) == 0) &&
        CountNeedle(lower, "\":") > 0) {
        return {"json", 0.83, "json-shape"};
    }

    size_t markdownSignals = 0;
    markdownSignals += CountNeedle(lower, "\n# ");
    markdownSignals += CountNeedle(lower, "\n## ");
    markdownSignals += CountNeedle(lower, "\n- ");
    markdownSignals += CountNeedle(lower, "\n* ");
    markdownSignals += CountNeedle(lower, "\n```");
    markdownSignals += CountNeedle(lower, "](");
    if (markdownSignals >= 3) {
        return {"markdown", 0.78, "markdown-signals"};
    }

    if (CountNeedle(lower, "def ") > 0 &&
        (CountNeedle(lower, "import ") > 0 || CountNeedle(lower, "__name__") > 0)) {
        return {"python", 0.74, "python-signals"};
    }

    if (CountNeedle(lower, "#include") > 0 ||
        (CountNeedle(lower, "int main(") > 0 && CountNeedle(lower, "{") > 0)) {
        return {"cpp", 0.72, "cpp-signals"};
    }

    if (CountNeedle(lower, "select ") > 0 && CountNeedle(lower, " from ") > 0) {
        return {"sql", 0.70, "sql-signals"};
    }

    return {};
}

}  // namespace

namespace npp::ui {

LanguageDetectionResult DetectLanguage(std::string_view pathUtf8, std::string_view contentUtf8) {
    const std::string fromExtension = ExtensionLexer(pathUtf8);
    if (!fromExtension.empty()) {
        return {fromExtension, 0.98, "extension"};
    }

    const LanguageDetectionResult fromShebang = DetectShebang(contentUtf8);
    if (fromShebang.confidence > 0.0) {
        return fromShebang;
    }

    const LanguageDetectionResult fromModeline = DetectModeline(contentUtf8);
    if (fromModeline.confidence > 0.0) {
        return fromModeline;
    }

    const LanguageDetectionResult fromContent = DetectFromContent(contentUtf8);
    if (fromContent.confidence > 0.0) {
        return fromContent;
    }

    return {"null", 0.0, "fallback"};
}

}  // namespace npp::ui
