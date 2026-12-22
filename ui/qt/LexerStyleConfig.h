#pragma once

#include <string>
#include <vector>

#include "SciLexer.h"

namespace npp::ui {

enum class LexerStyleColorRole {
    kForeground = 0,
    kComment,
    kNumber,
    kKeyword,
    kString,
    kOperator,
};

struct LexerStyleRule {
    int styleId = 0;
    LexerStyleColorRole colorRole = LexerStyleColorRole::kForeground;
    bool bold = false;
};

inline const std::vector<LexerStyleRule>& LexerStyleRulesFor(const std::string& lexerName) {
    static const std::vector<LexerStyleRule> kNone = {};
    static const std::vector<LexerStyleRule> kCppLike = {
        {SCE_C_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_C_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_C_COMMENTDOC, LexerStyleColorRole::kComment, false},
        {SCE_C_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_C_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_C_STRING, LexerStyleColorRole::kString, false},
        {SCE_C_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_C_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_C_PREPROCESSOR, LexerStyleColorRole::kKeyword, false},
    };
    static const std::vector<LexerStyleRule> kXml = {
        {SCE_H_TAG, LexerStyleColorRole::kKeyword, false},
        {SCE_H_TAGUNKNOWN, LexerStyleColorRole::kKeyword, false},
        {SCE_H_ATTRIBUTE, LexerStyleColorRole::kForeground, false},
        {SCE_H_ATTRIBUTEUNKNOWN, LexerStyleColorRole::kForeground, false},
        {SCE_H_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_H_DOUBLESTRING, LexerStyleColorRole::kString, false},
        {SCE_H_SINGLESTRING, LexerStyleColorRole::kString, false},
        {SCE_H_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_H_ENTITY, LexerStyleColorRole::kNumber, false},
        {SCE_H_CDATA, LexerStyleColorRole::kString, false},
    };
    static const std::vector<LexerStyleRule> kMarkdown = {
        {SCE_MARKDOWN_HEADER1, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_HEADER2, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_HEADER3, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_HEADER4, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_HEADER5, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_HEADER6, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_STRONG1, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_STRONG2, LexerStyleColorRole::kKeyword, true},
        {SCE_MARKDOWN_EM1, LexerStyleColorRole::kOperator, false},
        {SCE_MARKDOWN_EM2, LexerStyleColorRole::kOperator, false},
        {SCE_MARKDOWN_LINK, LexerStyleColorRole::kKeyword, false},
        {SCE_MARKDOWN_CODE, LexerStyleColorRole::kString, false},
        {SCE_MARKDOWN_CODE2, LexerStyleColorRole::kString, false},
        {SCE_MARKDOWN_CODEBK, LexerStyleColorRole::kString, false},
        {SCE_MARKDOWN_BLOCKQUOTE, LexerStyleColorRole::kComment, false},
        {SCE_MARKDOWN_HRULE, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kPython = {
        {SCE_P_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_P_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_P_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_P_STRING, LexerStyleColorRole::kString, false},
        {SCE_P_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_P_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_P_DEFNAME, LexerStyleColorRole::kKeyword, false},
        {SCE_P_CLASSNAME, LexerStyleColorRole::kKeyword, false},
    };
    static const std::vector<LexerStyleRule> kBash = {
        {SCE_SH_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_SH_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_SH_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_SH_STRING, LexerStyleColorRole::kString, false},
        {SCE_SH_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kYaml = {
        {SCE_YAML_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_YAML_IDENTIFIER, LexerStyleColorRole::kForeground, false},
        {SCE_YAML_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_YAML_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_YAML_REFERENCE, LexerStyleColorRole::kOperator, false},
        {SCE_YAML_DOCUMENT, LexerStyleColorRole::kKeyword, false},
        {SCE_YAML_TEXT, LexerStyleColorRole::kForeground, false},
        {SCE_YAML_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kSql = {
        {SCE_SQL_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_SQL_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_SQL_COMMENTDOC, LexerStyleColorRole::kComment, false},
        {SCE_SQL_COMMENTLINEDOC, LexerStyleColorRole::kComment, false},
        {SCE_SQL_COMMENTDOCKEYWORD, LexerStyleColorRole::kComment, false},
        {SCE_SQL_COMMENTDOCKEYWORDERROR, LexerStyleColorRole::kComment, false},
        {SCE_SQL_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_SQL_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_SQL_WORD2, LexerStyleColorRole::kKeyword, true},
        {SCE_SQL_STRING, LexerStyleColorRole::kString, false},
        {SCE_SQL_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_SQL_QUOTEDIDENTIFIER, LexerStyleColorRole::kString, false},
        {SCE_SQL_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_SQL_QOPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_SQL_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kCss = {
        {SCE_CSS_TAG, LexerStyleColorRole::kKeyword, true},
        {SCE_CSS_CLASS, LexerStyleColorRole::kKeyword, false},
        {SCE_CSS_PSEUDOCLASS, LexerStyleColorRole::kOperator, false},
        {SCE_CSS_IDENTIFIER, LexerStyleColorRole::kKeyword, false},
        {SCE_CSS_IDENTIFIER2, LexerStyleColorRole::kKeyword, false},
        {SCE_CSS_IDENTIFIER3, LexerStyleColorRole::kKeyword, false},
        {SCE_CSS_VALUE, LexerStyleColorRole::kForeground, false},
        {SCE_CSS_ATTRIBUTE, LexerStyleColorRole::kForeground, false},
        {SCE_CSS_IMPORTANT, LexerStyleColorRole::kKeyword, true},
        {SCE_CSS_DIRECTIVE, LexerStyleColorRole::kKeyword, false},
        {SCE_CSS_DOUBLESTRING, LexerStyleColorRole::kString, false},
        {SCE_CSS_SINGLESTRING, LexerStyleColorRole::kString, false},
        {SCE_CSS_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_CSS_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kRuby = {
        {SCE_RB_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_RB_POD, LexerStyleColorRole::kComment, false},
        {SCE_RB_DATASECTION, LexerStyleColorRole::kComment, false},
        {SCE_RB_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_RB_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_RB_WORD_DEMOTED, LexerStyleColorRole::kKeyword, true},
        {SCE_RB_CLASSNAME, LexerStyleColorRole::kKeyword, false},
        {SCE_RB_DEFNAME, LexerStyleColorRole::kKeyword, false},
        {SCE_RB_MODULE_NAME, LexerStyleColorRole::kKeyword, false},
        {SCE_RB_GLOBAL, LexerStyleColorRole::kNumber, false},
        {SCE_RB_SYMBOL, LexerStyleColorRole::kNumber, false},
        {SCE_RB_INSTANCE_VAR, LexerStyleColorRole::kNumber, false},
        {SCE_RB_CLASS_VAR, LexerStyleColorRole::kNumber, false},
        {SCE_RB_STRING, LexerStyleColorRole::kString, false},
        {SCE_RB_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_RB_BACKTICKS, LexerStyleColorRole::kString, false},
        {SCE_RB_REGEX, LexerStyleColorRole::kString, false},
        {SCE_RB_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kRust = {
        {SCE_RUST_COMMENTBLOCK, LexerStyleColorRole::kComment, false},
        {SCE_RUST_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_RUST_COMMENTBLOCKDOC, LexerStyleColorRole::kComment, false},
        {SCE_RUST_COMMENTLINEDOC, LexerStyleColorRole::kComment, false},
        {SCE_RUST_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_RUST_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_RUST_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_RUST_WORD3, LexerStyleColorRole::kKeyword, false},
        {SCE_RUST_WORD4, LexerStyleColorRole::kKeyword, false},
        {SCE_RUST_WORD5, LexerStyleColorRole::kKeyword, false},
        {SCE_RUST_STRING, LexerStyleColorRole::kString, false},
        {SCE_RUST_STRINGR, LexerStyleColorRole::kString, false},
        {SCE_RUST_CSTRING, LexerStyleColorRole::kString, false},
        {SCE_RUST_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_RUST_BYTESTRING, LexerStyleColorRole::kString, false},
        {SCE_RUST_BYTECHARACTER, LexerStyleColorRole::kString, false},
        {SCE_RUST_LIFETIME, LexerStyleColorRole::kNumber, false},
        {SCE_RUST_MACRO, LexerStyleColorRole::kKeyword, false},
        {SCE_RUST_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kLua = {
        {SCE_LUA_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_LUA_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_LUA_COMMENTDOC, LexerStyleColorRole::kComment, false},
        {SCE_LUA_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_LUA_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_LUA_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_LUA_WORD3, LexerStyleColorRole::kKeyword, false},
        {SCE_LUA_WORD4, LexerStyleColorRole::kKeyword, false},
        {SCE_LUA_WORD5, LexerStyleColorRole::kKeyword, false},
        {SCE_LUA_STRING, LexerStyleColorRole::kString, false},
        {SCE_LUA_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_LUA_LITERALSTRING, LexerStyleColorRole::kString, false},
        {SCE_LUA_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kPerl = {
        {SCE_PL_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_PL_POD, LexerStyleColorRole::kComment, false},
        {SCE_PL_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_PL_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_PL_STRING, LexerStyleColorRole::kString, false},
        {SCE_PL_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_PL_STRING_Q, LexerStyleColorRole::kString, false},
        {SCE_PL_STRING_QQ, LexerStyleColorRole::kString, false},
        {SCE_PL_STRING_QX, LexerStyleColorRole::kString, false},
        {SCE_PL_STRING_QR, LexerStyleColorRole::kString, false},
        {SCE_PL_STRING_QW, LexerStyleColorRole::kString, false},
        {SCE_PL_REGEX, LexerStyleColorRole::kString, false},
        {SCE_PL_PREPROCESSOR, LexerStyleColorRole::kKeyword, false},
        {SCE_PL_SCALAR, LexerStyleColorRole::kNumber, false},
        {SCE_PL_ARRAY, LexerStyleColorRole::kNumber, false},
        {SCE_PL_HASH, LexerStyleColorRole::kNumber, false},
        {SCE_PL_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_PL_PUNCTUATION, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kPhp = {
        {SCE_HPHP_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_HPHP_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_HPHP_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_HPHP_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_HPHP_SIMPLESTRING, LexerStyleColorRole::kString, false},
        {SCE_HPHP_HSTRING, LexerStyleColorRole::kString, false},
        {SCE_HPHP_VARIABLE, LexerStyleColorRole::kNumber, false},
        {SCE_HPHP_HSTRING_VARIABLE, LexerStyleColorRole::kNumber, false},
        {SCE_HPHP_COMPLEX_VARIABLE, LexerStyleColorRole::kNumber, false},
        {SCE_HPHP_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kBatch = {
        {SCE_BAT_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_BAT_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_BAT_LABEL, LexerStyleColorRole::kKeyword, false},
        {SCE_BAT_COMMAND, LexerStyleColorRole::kKeyword, false},
        {SCE_BAT_IDENTIFIER, LexerStyleColorRole::kForeground, false},
        {SCE_BAT_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kPowerShell = {
        {SCE_POWERSHELL_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_POWERSHELL_COMMENTSTREAM, LexerStyleColorRole::kComment, false},
        {SCE_POWERSHELL_COMMENTDOCKEYWORD, LexerStyleColorRole::kComment, true},
        {SCE_POWERSHELL_STRING, LexerStyleColorRole::kString, false},
        {SCE_POWERSHELL_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_POWERSHELL_VARIABLE, LexerStyleColorRole::kNumber, false},
        {SCE_POWERSHELL_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_POWERSHELL_CMDLET, LexerStyleColorRole::kKeyword, false},
        {SCE_POWERSHELL_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kCmake = {
        {SCE_CMAKE_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_CMAKE_STRINGDQ, LexerStyleColorRole::kString, false},
        {SCE_CMAKE_STRINGLQ, LexerStyleColorRole::kString, false},
        {SCE_CMAKE_STRINGRQ, LexerStyleColorRole::kString, false},
        {SCE_CMAKE_STRINGVAR, LexerStyleColorRole::kString, false},
        {SCE_CMAKE_COMMANDS, LexerStyleColorRole::kKeyword, true},
        {SCE_CMAKE_VARIABLE, LexerStyleColorRole::kNumber, false},
        {SCE_CMAKE_WHILEDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_CMAKE_FOREACHDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_CMAKE_IFDEFINEDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_CMAKE_MACRODEF, LexerStyleColorRole::kKeyword, false},
        {SCE_CMAKE_USERDEFINED, LexerStyleColorRole::kForeground, false},
        {SCE_CMAKE_NUMBER, LexerStyleColorRole::kNumber, false},
    };
    static const std::vector<LexerStyleRule> kDiff = {
        {SCE_DIFF_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_DIFF_HEADER, LexerStyleColorRole::kKeyword, true},
        {SCE_DIFF_POSITION, LexerStyleColorRole::kNumber, false},
        {SCE_DIFF_ADDED, LexerStyleColorRole::kString, false},
        {SCE_DIFF_REMOVED_PATCH_ADD, LexerStyleColorRole::kString, false},
        {SCE_DIFF_REMOVED_PATCH_DELETE, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kAsm = {
        {SCE_ASM_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_ASM_COMMENTBLOCK, LexerStyleColorRole::kComment, false},
        {SCE_ASM_COMMENTDIRECTIVE, LexerStyleColorRole::kComment, false},
        {SCE_ASM_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_ASM_STRING, LexerStyleColorRole::kString, false},
        {SCE_ASM_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_ASM_CPUINSTRUCTION, LexerStyleColorRole::kKeyword, true},
        {SCE_ASM_EXTINSTRUCTION, LexerStyleColorRole::kKeyword, false},
        {SCE_ASM_MATHINSTRUCTION, LexerStyleColorRole::kKeyword, false},
        {SCE_ASM_REGISTER, LexerStyleColorRole::kNumber, false},
        {SCE_ASM_DIRECTIVE, LexerStyleColorRole::kKeyword, false},
        {SCE_ASM_DIRECTIVEOPERAND, LexerStyleColorRole::kNumber, false},
        {SCE_ASM_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_ASM_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kPascal = {
        {SCE_PAS_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_PAS_COMMENT2, LexerStyleColorRole::kComment, false},
        {SCE_PAS_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_PAS_PREPROCESSOR, LexerStyleColorRole::kKeyword, false},
        {SCE_PAS_PREPROCESSOR2, LexerStyleColorRole::kKeyword, false},
        {SCE_PAS_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_PAS_HEXNUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_PAS_STRING, LexerStyleColorRole::kString, false},
        {SCE_PAS_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_PAS_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kHaskell = {
        {SCE_HA_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_HA_COMMENTBLOCK, LexerStyleColorRole::kComment, false},
        {SCE_HA_COMMENTBLOCK2, LexerStyleColorRole::kComment, false},
        {SCE_HA_COMMENTBLOCK3, LexerStyleColorRole::kComment, false},
        {SCE_HA_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_HA_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_HA_CLASS, LexerStyleColorRole::kKeyword, false},
        {SCE_HA_MODULE, LexerStyleColorRole::kKeyword, false},
        {SCE_HA_IMPORT, LexerStyleColorRole::kKeyword, false},
        {SCE_HA_STRING, LexerStyleColorRole::kString, false},
        {SCE_HA_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_HA_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kTcl = {
        {SCE_TCL_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_TCL_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_TCL_COMMENT_BOX, LexerStyleColorRole::kComment, false},
        {SCE_TCL_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_TCL_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_TCL_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_WORD3, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_WORD4, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_WORD5, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_WORD6, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_WORD7, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_WORD8, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_WORD_IN_QUOTE, LexerStyleColorRole::kString, false},
        {SCE_TCL_SUBSTITUTION, LexerStyleColorRole::kNumber, false},
        {SCE_TCL_MODIFIER, LexerStyleColorRole::kKeyword, false},
        {SCE_TCL_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kVerilog = {
        {SCE_V_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_V_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_V_COMMENTLINEBANG, LexerStyleColorRole::kComment, false},
        {SCE_V_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_V_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_V_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_V_WORD3, LexerStyleColorRole::kKeyword, false},
        {SCE_V_STRING, LexerStyleColorRole::kString, false},
        {SCE_V_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_V_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kVhdl = {
        {SCE_VHDL_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_VHDL_COMMENTLINEBANG, LexerStyleColorRole::kComment, false},
        {SCE_VHDL_BLOCK_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_VHDL_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_VHDL_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_VHDL_STDOPERATOR, LexerStyleColorRole::kKeyword, false},
        {SCE_VHDL_STDFUNCTION, LexerStyleColorRole::kKeyword, false},
        {SCE_VHDL_STDPACKAGE, LexerStyleColorRole::kKeyword, false},
        {SCE_VHDL_STDTYPE, LexerStyleColorRole::kKeyword, false},
        {SCE_VHDL_ATTRIBUTE, LexerStyleColorRole::kNumber, false},
        {SCE_VHDL_STRING, LexerStyleColorRole::kString, false},
        {SCE_VHDL_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_VHDL_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kNim = {
        {SCE_NIM_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_NIM_COMMENTDOC, LexerStyleColorRole::kComment, false},
        {SCE_NIM_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_NIM_COMMENTLINEDOC, LexerStyleColorRole::kComment, false},
        {SCE_NIM_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_NIM_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_NIM_FUNCNAME, LexerStyleColorRole::kKeyword, false},
        {SCE_NIM_STRING, LexerStyleColorRole::kString, false},
        {SCE_NIM_TRIPLE, LexerStyleColorRole::kString, false},
        {SCE_NIM_TRIPLEDOUBLE, LexerStyleColorRole::kString, false},
        {SCE_NIM_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_NIM_BACKTICKS, LexerStyleColorRole::kString, false},
        {SCE_NIM_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_NIM_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kZig = {
        {SCE_ZIG_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_ZIG_COMMENTLINEDOC, LexerStyleColorRole::kComment, false},
        {SCE_ZIG_COMMENTLINETOP, LexerStyleColorRole::kComment, false},
        {SCE_ZIG_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_ZIG_KW_PRIMARY, LexerStyleColorRole::kKeyword, true},
        {SCE_ZIG_KW_SECONDARY, LexerStyleColorRole::kKeyword, false},
        {SCE_ZIG_KW_TERTIARY, LexerStyleColorRole::kKeyword, false},
        {SCE_ZIG_KW_TYPE, LexerStyleColorRole::kKeyword, false},
        {SCE_ZIG_FUNCTION, LexerStyleColorRole::kKeyword, false},
        {SCE_ZIG_BUILTIN_FUNCTION, LexerStyleColorRole::kKeyword, false},
        {SCE_ZIG_STRING, LexerStyleColorRole::kString, false},
        {SCE_ZIG_MULTISTRING, LexerStyleColorRole::kString, false},
        {SCE_ZIG_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_ZIG_ESCAPECHAR, LexerStyleColorRole::kNumber, false},
        {SCE_ZIG_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_ZIG_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kJulia = {
        {SCE_JULIA_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_JULIA_DOCSTRING, LexerStyleColorRole::kComment, false},
        {SCE_JULIA_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_JULIA_KEYWORD1, LexerStyleColorRole::kKeyword, true},
        {SCE_JULIA_KEYWORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_JULIA_KEYWORD3, LexerStyleColorRole::kKeyword, false},
        {SCE_JULIA_KEYWORD4, LexerStyleColorRole::kKeyword, false},
        {SCE_JULIA_SYMBOL, LexerStyleColorRole::kNumber, false},
        {SCE_JULIA_MACRO, LexerStyleColorRole::kNumber, false},
        {SCE_JULIA_STRING, LexerStyleColorRole::kString, false},
        {SCE_JULIA_STRINGINTERP, LexerStyleColorRole::kString, false},
        {SCE_JULIA_STRINGLITERAL, LexerStyleColorRole::kString, false},
        {SCE_JULIA_CHAR, LexerStyleColorRole::kString, false},
        {SCE_JULIA_COMMAND, LexerStyleColorRole::kString, false},
        {SCE_JULIA_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_JULIA_BRACKET, LexerStyleColorRole::kOperator, false},
        {SCE_JULIA_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kDart = {
        {SCE_DART_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_DART_COMMENTLINEDOC, LexerStyleColorRole::kComment, false},
        {SCE_DART_COMMENTBLOCK, LexerStyleColorRole::kComment, false},
        {SCE_DART_COMMENTBLOCKDOC, LexerStyleColorRole::kComment, false},
        {SCE_DART_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_DART_KW_PRIMARY, LexerStyleColorRole::kKeyword, true},
        {SCE_DART_KW_SECONDARY, LexerStyleColorRole::kKeyword, false},
        {SCE_DART_KW_TERTIARY, LexerStyleColorRole::kKeyword, false},
        {SCE_DART_KW_TYPE, LexerStyleColorRole::kKeyword, false},
        {SCE_DART_METADATA, LexerStyleColorRole::kKeyword, false},
        {SCE_DART_STRING_SQ, LexerStyleColorRole::kString, false},
        {SCE_DART_STRING_DQ, LexerStyleColorRole::kString, false},
        {SCE_DART_TRIPLE_STRING_SQ, LexerStyleColorRole::kString, false},
        {SCE_DART_TRIPLE_STRING_DQ, LexerStyleColorRole::kString, false},
        {SCE_DART_RAWSTRING_SQ, LexerStyleColorRole::kString, false},
        {SCE_DART_RAWSTRING_DQ, LexerStyleColorRole::kString, false},
        {SCE_DART_ESCAPECHAR, LexerStyleColorRole::kNumber, false},
        {SCE_DART_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_DART_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kD = {
        {SCE_D_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_D_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_D_COMMENTDOC, LexerStyleColorRole::kComment, false},
        {SCE_D_COMMENTNESTED, LexerStyleColorRole::kComment, false},
        {SCE_D_COMMENTLINEDOC, LexerStyleColorRole::kComment, false},
        {SCE_D_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_D_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_D_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_D_WORD3, LexerStyleColorRole::kKeyword, false},
        {SCE_D_TYPEDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_D_STRING, LexerStyleColorRole::kString, false},
        {SCE_D_STRINGB, LexerStyleColorRole::kString, false},
        {SCE_D_STRINGR, LexerStyleColorRole::kString, false},
        {SCE_D_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_D_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_D_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kFortran = {
        {SCE_F_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_F_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_F_STRING1, LexerStyleColorRole::kString, false},
        {SCE_F_STRING2, LexerStyleColorRole::kString, false},
        {SCE_F_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_F_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_F_WORD3, LexerStyleColorRole::kKeyword, false},
        {SCE_F_PREPROCESSOR, LexerStyleColorRole::kKeyword, false},
        {SCE_F_LABEL, LexerStyleColorRole::kNumber, false},
        {SCE_F_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_F_OPERATOR2, LexerStyleColorRole::kOperator, false},
        {SCE_F_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kLatex = {
        {SCE_L_COMMAND, LexerStyleColorRole::kKeyword, true},
        {SCE_L_SHORTCMD, LexerStyleColorRole::kKeyword, false},
        {SCE_L_TAG, LexerStyleColorRole::kKeyword, false},
        {SCE_L_TAG2, LexerStyleColorRole::kKeyword, false},
        {SCE_L_CMDOPT, LexerStyleColorRole::kNumber, false},
        {SCE_L_SPECIAL, LexerStyleColorRole::kNumber, false},
        {SCE_L_MATH, LexerStyleColorRole::kNumber, false},
        {SCE_L_MATH2, LexerStyleColorRole::kNumber, false},
        {SCE_L_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_L_COMMENT2, LexerStyleColorRole::kComment, false},
        {SCE_L_VERBATIM, LexerStyleColorRole::kString, false},
        {SCE_L_ERROR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kR = {
        {SCE_R_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_R_KWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_R_BASEKWORD, LexerStyleColorRole::kKeyword, false},
        {SCE_R_OTHERKWORD, LexerStyleColorRole::kKeyword, false},
        {SCE_R_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_R_STRING, LexerStyleColorRole::kString, false},
        {SCE_R_STRING2, LexerStyleColorRole::kString, false},
        {SCE_R_RAWSTRING, LexerStyleColorRole::kString, false},
        {SCE_R_RAWSTRING2, LexerStyleColorRole::kString, false},
        {SCE_R_INFIX, LexerStyleColorRole::kOperator, false},
        {SCE_R_INFIXEOL, LexerStyleColorRole::kOperator, false},
        {SCE_R_BACKTICKS, LexerStyleColorRole::kString, false},
        {SCE_R_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_R_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kNsis = {
        {SCE_NSIS_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_NSIS_COMMENTBOX, LexerStyleColorRole::kComment, false},
        {SCE_NSIS_STRINGDQ, LexerStyleColorRole::kString, false},
        {SCE_NSIS_STRINGLQ, LexerStyleColorRole::kString, false},
        {SCE_NSIS_STRINGRQ, LexerStyleColorRole::kString, false},
        {SCE_NSIS_STRINGVAR, LexerStyleColorRole::kString, false},
        {SCE_NSIS_FUNCTION, LexerStyleColorRole::kKeyword, true},
        {SCE_NSIS_FUNCTIONDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_NSIS_VARIABLE, LexerStyleColorRole::kNumber, false},
        {SCE_NSIS_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_NSIS_LABEL, LexerStyleColorRole::kKeyword, false},
        {SCE_NSIS_SECTIONDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_NSIS_SUBSECTIONDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_NSIS_SECTIONGROUP, LexerStyleColorRole::kKeyword, false},
        {SCE_NSIS_PAGEEX, LexerStyleColorRole::kKeyword, false},
        {SCE_NSIS_IFDEFINEDEF, LexerStyleColorRole::kKeyword, false},
        {SCE_NSIS_MACRODEF, LexerStyleColorRole::kKeyword, false},
    };
    static const std::vector<LexerStyleRule> kAu3 = {
        {SCE_AU3_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_AU3_COMMENTBLOCK, LexerStyleColorRole::kComment, false},
        {SCE_AU3_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_AU3_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_AU3_FUNCTION, LexerStyleColorRole::kKeyword, false},
        {SCE_AU3_UDF, LexerStyleColorRole::kKeyword, false},
        {SCE_AU3_MACRO, LexerStyleColorRole::kKeyword, false},
        {SCE_AU3_PREPROCESSOR, LexerStyleColorRole::kKeyword, false},
        {SCE_AU3_STRING, LexerStyleColorRole::kString, false},
        {SCE_AU3_VARIABLE, LexerStyleColorRole::kNumber, false},
        {SCE_AU3_SPECIAL, LexerStyleColorRole::kNumber, false},
        {SCE_AU3_EXPAND, LexerStyleColorRole::kNumber, false},
        {SCE_AU3_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kAda = {
        {SCE_ADA_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_ADA_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_ADA_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_ADA_LABEL, LexerStyleColorRole::kKeyword, false},
        {SCE_ADA_STRING, LexerStyleColorRole::kString, false},
        {SCE_ADA_STRINGEOL, LexerStyleColorRole::kString, false},
        {SCE_ADA_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_ADA_CHARACTEREOL, LexerStyleColorRole::kString, false},
        {SCE_ADA_DELIMITER, LexerStyleColorRole::kOperator, false},
        {SCE_ADA_ILLEGAL, LexerStyleColorRole::kOperator, false},
        {SCE_ADA_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kLisp = {
        {SCE_LISP_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_LISP_MULTI_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_LISP_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_LISP_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_LISP_KEYWORD_KW, LexerStyleColorRole::kKeyword, false},
        {SCE_LISP_SPECIAL, LexerStyleColorRole::kNumber, false},
        {SCE_LISP_STRING, LexerStyleColorRole::kString, false},
        {SCE_LISP_STRINGEOL, LexerStyleColorRole::kString, false},
        {SCE_LISP_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_LISP_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kCoffeescript = {
        {SCE_COFFEESCRIPT_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_COFFEESCRIPT_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_COFFEESCRIPT_COMMENTBLOCK, LexerStyleColorRole::kComment, false},
        {SCE_COFFEESCRIPT_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_COFFEESCRIPT_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_COFFEESCRIPT_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_COFFEESCRIPT_GLOBALCLASS, LexerStyleColorRole::kKeyword, false},
        {SCE_COFFEESCRIPT_STRING, LexerStyleColorRole::kString, false},
        {SCE_COFFEESCRIPT_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_COFFEESCRIPT_STRINGRAW, LexerStyleColorRole::kString, false},
        {SCE_COFFEESCRIPT_REGEX, LexerStyleColorRole::kString, false},
        {SCE_COFFEESCRIPT_VERBATIM, LexerStyleColorRole::kString, false},
        {SCE_COFFEESCRIPT_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_COFFEESCRIPT_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kAsciidoc = {
        {SCE_ASCIIDOC_STRONG1, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_STRONG2, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_EM1, LexerStyleColorRole::kOperator, false},
        {SCE_ASCIIDOC_EM2, LexerStyleColorRole::kOperator, false},
        {SCE_ASCIIDOC_HEADER1, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_HEADER2, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_HEADER3, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_HEADER4, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_HEADER5, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_HEADER6, LexerStyleColorRole::kKeyword, true},
        {SCE_ASCIIDOC_ULIST_ITEM, LexerStyleColorRole::kNumber, false},
        {SCE_ASCIIDOC_OLIST_ITEM, LexerStyleColorRole::kNumber, false},
        {SCE_ASCIIDOC_BLOCKQUOTE, LexerStyleColorRole::kComment, false},
        {SCE_ASCIIDOC_LINK, LexerStyleColorRole::kString, false},
        {SCE_ASCIIDOC_LITERAL, LexerStyleColorRole::kString, false},
        {SCE_ASCIIDOC_LITERALBK, LexerStyleColorRole::kString, false},
        {SCE_ASCIIDOC_CODEBK, LexerStyleColorRole::kString, false},
        {SCE_ASCIIDOC_PASSBK, LexerStyleColorRole::kString, false},
        {SCE_ASCIIDOC_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_ASCIIDOC_COMMENTBK, LexerStyleColorRole::kComment, false},
    };
    static const std::vector<LexerStyleRule> kObjc = {
        {SCE_C_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_C_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_C_COMMENTDOC, LexerStyleColorRole::kComment, false},
        {SCE_C_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_C_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_C_STRING, LexerStyleColorRole::kString, false},
        {SCE_C_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_C_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_C_PREPROCESSOR, LexerStyleColorRole::kKeyword, false},
        {SCE_OBJC_DIRECTIVE, LexerStyleColorRole::kKeyword, true},
        {SCE_OBJC_QUALIFIER, LexerStyleColorRole::kKeyword, false},
    };
    static const std::vector<LexerStyleRule> kMatlab = {
        {SCE_MATLAB_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_MATLAB_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_MATLAB_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_MATLAB_COMMAND, LexerStyleColorRole::kKeyword, false},
        {SCE_MATLAB_STRING, LexerStyleColorRole::kString, false},
        {SCE_MATLAB_DOUBLEQUOTESTRING, LexerStyleColorRole::kString, false},
        {SCE_MATLAB_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_MATLAB_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kIhex = {
        {SCE_HEX_RECSTART, LexerStyleColorRole::kOperator, false},
        {SCE_HEX_RECTYPE, LexerStyleColorRole::kKeyword, true},
        {SCE_HEX_RECTYPE_UNKNOWN, LexerStyleColorRole::kOperator, false},
        {SCE_HEX_BYTECOUNT, LexerStyleColorRole::kNumber, false},
        {SCE_HEX_BYTECOUNT_WRONG, LexerStyleColorRole::kOperator, false},
        {SCE_HEX_DATA_ODD, LexerStyleColorRole::kNumber, false},
        {SCE_HEX_DATA_EVEN, LexerStyleColorRole::kNumber, false},
        {SCE_HEX_DATA_UNKNOWN, LexerStyleColorRole::kOperator, false},
        {SCE_HEX_CHECKSUM, LexerStyleColorRole::kKeyword, false},
        {SCE_HEX_CHECKSUM_WRONG, LexerStyleColorRole::kOperator, false},
        {SCE_HEX_GARBAGE, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kErlang = {
        {SCE_ERLANG_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_ERLANG_COMMENT_FUNCTION, LexerStyleColorRole::kComment, false},
        {SCE_ERLANG_COMMENT_MODULE, LexerStyleColorRole::kComment, false},
        {SCE_ERLANG_COMMENT_DOC, LexerStyleColorRole::kComment, false},
        {SCE_ERLANG_COMMENT_DOC_MACRO, LexerStyleColorRole::kComment, false},
        {SCE_ERLANG_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_ERLANG_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_ERLANG_BIFS, LexerStyleColorRole::kKeyword, false},
        {SCE_ERLANG_FUNCTION_NAME, LexerStyleColorRole::kKeyword, false},
        {SCE_ERLANG_MACRO, LexerStyleColorRole::kNumber, false},
        {SCE_ERLANG_MACRO_QUOTED, LexerStyleColorRole::kNumber, false},
        {SCE_ERLANG_RECORD, LexerStyleColorRole::kNumber, false},
        {SCE_ERLANG_RECORD_QUOTED, LexerStyleColorRole::kNumber, false},
        {SCE_ERLANG_NODE_NAME, LexerStyleColorRole::kKeyword, false},
        {SCE_ERLANG_ATOM, LexerStyleColorRole::kNumber, false},
        {SCE_ERLANG_STRING, LexerStyleColorRole::kString, false},
        {SCE_ERLANG_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_ERLANG_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kRegistry = {
        {SCE_REG_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_REG_VALUENAME, LexerStyleColorRole::kKeyword, false},
        {SCE_REG_VALUETYPE, LexerStyleColorRole::kKeyword, true},
        {SCE_REG_STRING, LexerStyleColorRole::kString, false},
        {SCE_REG_STRING_GUID, LexerStyleColorRole::kString, false},
        {SCE_REG_HEXDIGIT, LexerStyleColorRole::kNumber, false},
        {SCE_REG_ADDEDKEY, LexerStyleColorRole::kKeyword, false},
        {SCE_REG_DELETEDKEY, LexerStyleColorRole::kOperator, false},
        {SCE_REG_ESCAPED, LexerStyleColorRole::kNumber, false},
        {SCE_REG_PARAMETER, LexerStyleColorRole::kNumber, false},
        {SCE_REG_OPERATOR, LexerStyleColorRole::kOperator, false},
    };
    static const std::vector<LexerStyleRule> kGdscript = {
        {SCE_GD_COMMENTLINE, LexerStyleColorRole::kComment, false},
        {SCE_GD_COMMENTBLOCK, LexerStyleColorRole::kComment, false},
        {SCE_GD_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_GD_WORD, LexerStyleColorRole::kKeyword, true},
        {SCE_GD_WORD2, LexerStyleColorRole::kKeyword, false},
        {SCE_GD_CLASSNAME, LexerStyleColorRole::kKeyword, false},
        {SCE_GD_FUNCNAME, LexerStyleColorRole::kKeyword, false},
        {SCE_GD_ANNOTATION, LexerStyleColorRole::kKeyword, false},
        {SCE_GD_NODEPATH, LexerStyleColorRole::kString, false},
        {SCE_GD_STRING, LexerStyleColorRole::kString, false},
        {SCE_GD_TRIPLE, LexerStyleColorRole::kString, false},
        {SCE_GD_TRIPLEDOUBLE, LexerStyleColorRole::kString, false},
        {SCE_GD_CHARACTER, LexerStyleColorRole::kString, false},
        {SCE_GD_OPERATOR, LexerStyleColorRole::kOperator, false},
        {SCE_GD_IDENTIFIER, LexerStyleColorRole::kForeground, false},
    };
    static const std::vector<LexerStyleRule> kToml = {
        {SCE_TOML_COMMENT, LexerStyleColorRole::kComment, false},
        {SCE_TOML_KEYWORD, LexerStyleColorRole::kKeyword, true},
        {SCE_TOML_TABLE, LexerStyleColorRole::kKeyword, false},
        {SCE_TOML_KEY, LexerStyleColorRole::kForeground, false},
        {SCE_TOML_NUMBER, LexerStyleColorRole::kNumber, false},
        {SCE_TOML_DATETIME, LexerStyleColorRole::kNumber, false},
        {SCE_TOML_ESCAPECHAR, LexerStyleColorRole::kNumber, false},
        {SCE_TOML_STRING_SQ, LexerStyleColorRole::kString, false},
        {SCE_TOML_STRING_DQ, LexerStyleColorRole::kString, false},
        {SCE_TOML_TRIPLE_STRING_SQ, LexerStyleColorRole::kString, false},
        {SCE_TOML_TRIPLE_STRING_DQ, LexerStyleColorRole::kString, false},
        {SCE_TOML_ERROR, LexerStyleColorRole::kOperator, false},
        {SCE_TOML_OPERATOR, LexerStyleColorRole::kOperator, false},
    };

    if (lexerName == "cpp" || lexerName == "json") {
        return kCppLike;
    }
    if (lexerName == "objc") {
        return kObjc;
    }
    if (lexerName == "xml") {
        return kXml;
    }
    if (lexerName == "markdown") {
        return kMarkdown;
    }
    if (lexerName == "python") {
        return kPython;
    }
    if (lexerName == "bash") {
        return kBash;
    }
    if (lexerName == "yaml") {
        return kYaml;
    }
    if (lexerName == "sql") {
        return kSql;
    }
    if (lexerName == "css") {
        return kCss;
    }
    if (lexerName == "ruby") {
        return kRuby;
    }
    if (lexerName == "rust") {
        return kRust;
    }
    if (lexerName == "lua") {
        return kLua;
    }
    if (lexerName == "perl") {
        return kPerl;
    }
    if (lexerName == "phpscript") {
        return kPhp;
    }
    if (lexerName == "batch") {
        return kBatch;
    }
    if (lexerName == "powershell") {
        return kPowerShell;
    }
    if (lexerName == "cmake") {
        return kCmake;
    }
    if (lexerName == "diff") {
        return kDiff;
    }
    if (lexerName == "asm") {
        return kAsm;
    }
    if (lexerName == "pascal") {
        return kPascal;
    }
    if (lexerName == "haskell") {
        return kHaskell;
    }
    if (lexerName == "tcl") {
        return kTcl;
    }
    if (lexerName == "verilog") {
        return kVerilog;
    }
    if (lexerName == "vhdl") {
        return kVhdl;
    }
    if (lexerName == "nim") {
        return kNim;
    }
    if (lexerName == "zig") {
        return kZig;
    }
    if (lexerName == "julia") {
        return kJulia;
    }
    if (lexerName == "dart") {
        return kDart;
    }
    if (lexerName == "d") {
        return kD;
    }
    if (lexerName == "fortran" || lexerName == "f77") {
        return kFortran;
    }
    if (lexerName == "latex") {
        return kLatex;
    }
    if (lexerName == "r") {
        return kR;
    }
    if (lexerName == "nsis") {
        return kNsis;
    }
    if (lexerName == "au3") {
        return kAu3;
    }
    if (lexerName == "ada") {
        return kAda;
    }
    if (lexerName == "lisp") {
        return kLisp;
    }
    if (lexerName == "coffeescript") {
        return kCoffeescript;
    }
    if (lexerName == "asciidoc") {
        return kAsciidoc;
    }
    if (lexerName == "matlab") {
        return kMatlab;
    }
    if (lexerName == "ihex") {
        return kIhex;
    }
    if (lexerName == "erlang") {
        return kErlang;
    }
    if (lexerName == "registry") {
        return kRegistry;
    }
    if (lexerName == "gdscript") {
        return kGdscript;
    }
    if (lexerName == "toml") {
        return kToml;
    }
    return kNone;
}

inline bool HasLexerStyleRules(const std::string& lexerName) {
    return !LexerStyleRulesFor(lexerName).empty();
}

}  // namespace npp::ui
