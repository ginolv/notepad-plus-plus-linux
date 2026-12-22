#include <iostream>
#include <string>

#include "LanguageAwareFormatter.h"

int main() {
    using npp::ui::FormatDocumentLanguageAware;

    {
        const std::string input =
            "def outer():\n"
            "print('a')\n"
            "if True:\n"
            "print('b')\n"
            "else:\n"
            "print('c')\n";
        const std::string expected =
            "def outer():\n"
            "    print('a')\n"
            "    if True:\n"
            "        print('b')\n"
            "    else:\n"
            "        print('c')\n";

        const auto result = FormatDocumentLanguageAware(input, "python", 4);
        if (!result.supported) {
            std::cerr << "python formatter should be supported\n";
            return 1;
        }
        if (!result.changed) {
            std::cerr << "python formatter should report changes\n";
            return 2;
        }
        if (result.formattedTextUtf8 != expected) {
            std::cerr << "python formatter output mismatch\n";
            return 3;
        }
    }

    {
        const std::string input =
            "\troot:\n"
            "\t\tchild: true\n";
        const std::string expected =
            "    root:\n"
            "        child: true\n";

        const auto result = FormatDocumentLanguageAware(input, "yaml", 4);
        if (!result.supported || !result.changed) {
            std::cerr << "yaml normalizer should be supported and change tab-indented input\n";
            return 4;
        }
        if (result.formattedTextUtf8 != expected) {
            std::cerr << "yaml normalizer output mismatch\n";
            return 5;
        }
    }

    {
        const std::string input =
            "\tint main() {   \n"
            "\t\treturn 0;\t\n"
            "\t}\n";
        const std::string expected =
            "    int main() {\n"
            "        return 0;\n"
            "    }\n";

        const auto result = FormatDocumentLanguageAware(input, "cpp", 4);
        if (!result.supported || !result.changed) {
            std::cerr << "cpp formatter should be supported and normalize whitespace\n";
            return 6;
        }
        if (result.formattedTextUtf8 != expected) {
            std::cerr << "cpp formatter output mismatch\n";
            return 7;
        }
    }

    {
        const std::string input = "{\n\t\"name\": \"demo\"   \n}\n";
        const std::string expected = "{\n    \"name\": \"demo\"\n}\n";

        const auto result = FormatDocumentLanguageAware(input, "json", 4);
        if (!result.supported || !result.changed) {
            std::cerr << "json formatter should be supported and normalize whitespace\n";
            return 8;
        }
        if (result.formattedTextUtf8 != expected) {
            std::cerr << "json formatter output mismatch\n";
            return 9;
        }
    }

    {
        const std::string input = "# Title   \n\n- item\t\n";
        const std::string expected = "# Title\n\n- item\n";

        const auto result = FormatDocumentLanguageAware(input, "markdown", 4);
        if (!result.supported || !result.changed) {
            std::cerr << "markdown formatter should be supported and normalize whitespace\n";
            return 10;
        }
        if (result.formattedTextUtf8 != expected) {
            std::cerr << "markdown formatter output mismatch\n";
            return 11;
        }
    }

    {
        const std::string input = "no-op text\n";
        const auto result = FormatDocumentLanguageAware(input, "sql", 4);
        if (result.supported) {
            std::cerr << "sql should not be supported by built-in formatter\n";
            return 12;
        }
        if (result.changed) {
            std::cerr << "unsupported formatter should not report changes\n";
            return 13;
        }
        if (result.formattedTextUtf8 != input) {
            std::cerr << "unsupported formatter must preserve text\n";
            return 14;
        }
    }

    {
        const std::string input = "{\"a\":[1,2,{\"b\":true,\"c\":null}],\"d\":\"x\"}";
        const std::string expected =
            "{\n"
            "    \"a\": [\n"
            "        1,\n"
            "        2,\n"
            "        {\n"
            "            \"b\": true,\n"
            "            \"c\": null\n"
            "        }\n"
            "    ],\n"
            "    \"d\": \"x\"\n"
            "}\n";

        const auto result = FormatDocumentLanguageAware(input, "json", 4);
        if (!result.supported || !result.changed) {
            std::cerr << "json formatter should pretty-print compact documents\n";
            return 15;
        }
        if (result.formatterName != "Built-in JSON formatter") {
            std::cerr << "json formatter name mismatch: " << result.formatterName << "\n";
            return 16;
        }
        if (result.formattedTextUtf8 != expected) {
            std::cerr << "json pretty-print output mismatch\n";
            return 17;
        }
    }

    {
        const std::string input =
            "{\n"
            "    \"e\": {},\n"
            "    \"f\": []\n"
            "}\n";
        const auto result = FormatDocumentLanguageAware(input, "json", 4);
        if (!result.supported) {
            std::cerr << "json formatter should support already-formatted documents\n";
            return 18;
        }
        if (result.changed) {
            std::cerr << "json formatter should be a no-op on formatted documents\n";
            return 19;
        }
    }

    {
        const std::string input = "{ \"s\": \"a\\\"b{c}[d]\" }\n";
        const std::string expected =
            "{\n"
            "    \"s\": \"a\\\"b{c}[d]\"\n"
            "}\n";
        const auto result = FormatDocumentLanguageAware(input, "json", 4);
        if (!result.supported || !result.changed) {
            std::cerr << "json formatter should run on strings containing brackets\n";
            return 20;
        }
        if (result.formattedTextUtf8 != expected) {
            std::cerr << "json string contents must be preserved verbatim\n";
            return 21;
        }
    }

    {
        const std::string input = "{ \"a\": , }\n";
        const auto result = FormatDocumentLanguageAware(input, "json", 4);
        if (!result.supported) {
            std::cerr << "invalid json should still fall back to whitespace normalizer\n";
            return 22;
        }
        if (result.formatterName != "Built-in JSON whitespace normalizer") {
            std::cerr << "invalid json should report the whitespace normalizer\n";
            return 23;
        }
    }

    {
        const std::string input = "{\"n\": -12.5e+3, \"t\": true}";
        const std::string expected =
            "{\n"
            "    \"n\": -12.5e+3,\n"
            "    \"t\": true\n"
            "}\n";
        const auto result = FormatDocumentLanguageAware(input, "json", 4);
        if (!result.supported || result.formattedTextUtf8 != expected) {
            std::cerr << "json numbers must be preserved verbatim\n";
            return 24;
        }
    }

    return 0;
}
