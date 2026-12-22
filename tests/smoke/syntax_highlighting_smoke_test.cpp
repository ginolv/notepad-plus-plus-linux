#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include "ScintillaTypes.h"
#include "ILoader.h"
#include "ILexer.h"

#include "Debugging.h"

#include "CharacterCategoryMap.h"
#include "Position.h"
#include "SplitVector.h"
#include "Partitioning.h"
#include "RunStyles.h"
#include "CellBuffer.h"
#include "CharClassify.h"
#include "Decoration.h"
#include "CaseFolder.h"
#include "Document.h"

#include "Lexilla.h"

namespace {

struct LexerReleaser {
    void operator()(Scintilla::ILexer5 *lexer) const noexcept {
        if (lexer != nullptr) {
            lexer->Release();
        }
    }
};

bool Expect(bool condition, const char *context, const char *language) {
    if (!condition) {
        std::cerr << "syntax smoke failed for " << language << ": " << context << "\n";
        return false;
    }
    return true;
}

bool RunLexerCase(const char *language, std::string_view sampleText) {
    using Scintilla::CpUtf8;
    using Scintilla::DocumentOption;
    using Scintilla::Internal::CaseFolderUnicode;
    using Scintilla::Internal::Document;

    std::unique_ptr<Scintilla::ILexer5, LexerReleaser> lexer(CreateLexer(language));
    if (!Expect(lexer != nullptr, "lexer creation", language)) {
        return false;
    }

    Document doc(DocumentOption::Default);
    doc.SetDBCSCodePage(CpUtf8);
    doc.SetCaseFolder(std::make_unique<CaseFolderUnicode>());

    if (!Expect(doc.InsertString(0, sampleText) >= 0, "document insert", language)) {
        return false;
    }

    const Sci::Position length = doc.LengthNoExcept();
    lexer->Lex(0, length, 0, &doc);
    lexer->Fold(0, length, 0, &doc);

    std::vector<unsigned char> styles(static_cast<size_t>(length), 0);
    doc.GetStyleRange(styles.data(), 0, length);

    const bool hasNonDefaultStyle =
        std::any_of(styles.begin(), styles.end(), [](unsigned char style) { return style != 0; });
    return Expect(hasNonDefaultStyle, "expected at least one non-default style", language);
}

}  // namespace

int main() {
    if (!RunLexerCase("cpp", "int main() { return 42; }\n")) {
        return 1;
    }
    if (!RunLexerCase("python", "def add(x, y):\n    return x + y\n")) {
        return 2;
    }
    if (!RunLexerCase("json", "{ \"name\": \"npp\", \"enabled\": true }\n")) {
        return 3;
    }
    if (!RunLexerCase("bash", "#!/bin/bash\necho hello\n")) {
        return 4;
    }
    if (!RunLexerCase("xml", "<root><item id=\"1\">value</item></root>\n")) {
        return 5;
    }
    if (!RunLexerCase("markdown", "# title\n\n- item\n\n`code`\n")) {
        return 6;
    }
    if (!RunLexerCase("yaml", "name: npp\nenabled: true\ncount: 3\n")) {
        return 7;
    }
    if (!RunLexerCase("sql", "SELECT id, name FROM users WHERE active = 1;\n")) {
        return 8;
    }
    if (!RunLexerCase("css", "a.link { color: red; /* fallback */ }\n")) {
        return 9;
    }
    if (!RunLexerCase("ruby", "# greet\ndef greet(name)\n  puts \"hi #{name}\"\nend\n")) {
        return 10;
    }
    if (!RunLexerCase("rust", "// entry point\nfn main() {\n    let x = 42;\n}\n")) {
        return 11;
    }
    if (!RunLexerCase("lua", "-- config\nlocal port = 8080\n")) {
        return 12;
    }
    if (!RunLexerCase("perl", "#!/usr/bin/perl\nuse strict;\nmy $name = 'npp';\n")) {
        return 13;
    }
    if (!RunLexerCase("phpscript", "<?php\n// demo\n$name = 'npp';\n?>\n")) {
        return 14;
    }
    if (!RunLexerCase("batch", "rem deploy script\nset DIR=bin\n")) {
        return 15;
    }
    if (!RunLexerCase("powershell", "# greet\nWrite-Output \"hello\"\n")) {
        return 16;
    }
    if (!RunLexerCase("cmake", "# project setup\nproject(demo)\nset(SRC main.cpp)\n")) {
        return 17;
    }
    if (!RunLexerCase("diff", "--- a/file.txt\n+++ b/file.txt\n+added line\n")) {
        return 18;
    }
    if (!RunLexerCase("asm", "; entry\nstart:\n    mov eax, 1\n")) {
        return 19;
    }
    if (!RunLexerCase("pascal", "{ program header }\nprogram Demo;\nbegin\nend.\n")) {
        return 20;
    }
    if (!RunLexerCase("haskell", "-- module header\nmodule Main where\nmain = return ()\n")) {
        return 21;
    }
    if (!RunLexerCase("tcl", "# config\nset port 8080\n")) {
        return 22;
    }
    if (!RunLexerCase("verilog", "// counter\nmodule counter(input clk);\nendmodule\n")) {
        return 23;
    }
    if (!RunLexerCase("vhdl", "-- entity\nentity top is\nend top;\n")) {
        return 24;
    }
    if (!RunLexerCase("nim", "# app entry\necho \"hello\"\n")) {
        return 25;
    }
    if (!RunLexerCase("zig", "// entry point\npub fn main() void {}\n")) {
        return 26;
    }
    if (!RunLexerCase("julia", "# stats\nfunction add(x, y)\n    return x + y\nend\n")) {
        return 27;
    }
    if (!RunLexerCase("dart", "// app entry\nvoid main() {\n  print('hi');\n}\n")) {
        return 28;
    }
    if (!RunLexerCase("d", "// module demo\nmodule demo;\nvoid main() {}\n")) {
        return 29;
    }
    if (!RunLexerCase("fortran", "! free form demo\nprogram demo\nend program\n")) {
        return 30;
    }
    if (!RunLexerCase("f77", "C fixed form demo\n      END\n")) {
        return 31;
    }
    if (!RunLexerCase("latex", "% preamble\n\\documentclass{article}\n")) {
        return 32;
    }
    if (!RunLexerCase("r", "# analysis\nx <- c(1, 2, 3)\n")) {
        return 33;
    }
    if (!RunLexerCase("nsis", "# installer\nSection \"app\"\nSectionEnd\n")) {
        return 34;
    }
    if (!RunLexerCase("au3", "; automation\nLocal $x = 1\n")) {
        return 35;
    }
    if (!RunLexerCase("ada", "-- main proc\nprocedure Main is\nbegin\nend Main;\n")) {
        return 36;
    }
    if (!RunLexerCase("lisp", ";; helper\n(defun add (x y) (+ x y))\n")) {
        return 37;
    }
    if (!RunLexerCase("coffeescript", "# app\nsquare = (x) -> x * x\n")) {
        return 38;
    }
    if (!RunLexerCase("asciidoc", "= Document Title\n\nSome *strong* text.\n")) {
        return 39;
    }
    if (!RunLexerCase("objc", "/* class decl */\n@interface Foo : NSObject\n@end\n")) {
        return 40;
    }
    if (!RunLexerCase("matlab", "% plot data\nx = 1:10;\n")) {
        return 41;
    }
    if (!RunLexerCase("ihex", ":0300300002000000FA\n:00000001FF\n")) {
        return 42;
    }
    if (!RunLexerCase("erlang", "% module demo\n-module(demo).\n")) {
        return 43;
    }
    if (!RunLexerCase("registry", "Windows Registry Editor Version 5.00\n\n[HKEY_CURRENT_USER\\Demo]\n\"Flag\"=dword:00000001\n")) {
        return 44;
    }
    if (!RunLexerCase("gdscript", "# player script\nextends Node\nvar speed = 10\n")) {
        return 45;
    }
    if (!RunLexerCase("toml", "# app config\n[server]\nport = 8080\n")) {
        return 46;
    }
    return 0;
}
