#include <library/cpp/testing/unittest/registar.h>

#include "sql_format.h"

#include <yql/essentials/sql/v1/lexer/antlr4/lexer.h>
#include <yql/essentials/sql/v1/lexer/antlr4_ansi/lexer.h>
#include <yql/essentials/sql/v1/proto_parser/antlr4/proto_parser.h>
#include <yql/essentials/sql/v1/proto_parser/antlr4_ansi/proto_parser.h>
#include <yql/essentials/utils/string/trim_indent.h>

#include <library/cpp/iterator/enumerate.h>
#include <library/cpp/resource/resource.h>

#include <google/protobuf/arena.h>
#include <util/string/subst.h>
#include <util/string/join.h>

using NYql::TrimIndent;

namespace {

using TCases = TVector<std::pair<TString, TString>>;

struct TSetup {
    explicit TSetup(bool ansiLexer = false, bool isAmbiguityError = false) {
        NSQLTranslationV1::TLexers lexers;
        lexers.Antlr4 = NSQLTranslationV1::MakeAntlr4LexerFactory();
        lexers.Antlr4Ansi = NSQLTranslationV1::MakeAntlr4AnsiLexerFactory();
        NSQLTranslationV1::TParsers parsers;
        parsers.Antlr4 = NSQLTranslationV1::MakeAntlr4ParserFactory(isAmbiguityError);
        parsers.Antlr4Ansi = NSQLTranslationV1::MakeAntlr4AnsiParserFactory(isAmbiguityError);

        NSQLTranslation::TTranslationSettings settings;
        settings.Arena = &Arena_;
        settings.AnsiLexer = ansiLexer;
        Formatter_ = NSQLFormat::MakeSqlFormatter(lexers, parsers, settings);
    }

    void Run(const TCases& cases, NSQLFormat::EFormatMode mode = NSQLFormat::EFormatMode::Pretty) {
        NSQLTranslationV1::TLexers lexers;
        lexers.Antlr4 = NSQLTranslationV1::MakeAntlr4LexerFactory();
        lexers.Antlr4Ansi = NSQLTranslationV1::MakeAntlr4AnsiLexerFactory();

        for (const auto& [i, c] : Enumerate(cases)) {
            NYql::TIssues issues;
            TString formatted;
            auto res = Formatter_->Format(c.first, formatted, issues, mode);
            UNIT_ASSERT_C(res, issues.ToString());
            auto expected = c.second;
            SubstGlobal(expected, "\t", TString(NSQLFormat::OneIndent, ' '));
            UNIT_ASSERT_NO_DIFF(Numbered(i, formatted), Numbered(i, expected));

            TString formatted2;
            auto res2 = Formatter_->Format(formatted, formatted2, issues);
            UNIT_ASSERT_C(res2, issues.ToString());
            UNIT_ASSERT_NO_DIFF(Numbered(i, formatted), Numbered(i, formatted2));

            if (mode == NSQLFormat::EFormatMode::Pretty) {
                NSQLTranslation::TTranslationSettings settings;
                auto mutatedQuery = NSQLFormat::MutateQuery(lexers, c.first, settings);
                auto res3 = Formatter_->Format(mutatedQuery, formatted, issues);
                UNIT_ASSERT_C(res3, issues.ToString());
            }
        }
    }

private:
    static TString Numbered(size_t index, TString text) {
        text.reserve(2 + 2 + 2);
        text.prepend(" */ ");
        text.prepend(ToString(index));
        text.prepend("/* ");
        return text;
    }

    google::protobuf::Arena Arena_;
    NSQLFormat::ISqlFormatter::TPtr Formatter_;
};

void CheckMatchFixture(TStringBuf inputKey, TStringBuf expectedKey) {
    const TCases cases{{NResource::Find(inputKey), NResource::Find(expectedKey)}};
    for (const bool ansiLexer : {false, true}) {
        TSetup setup(ansiLexer, /*isAmbiguityError=*/true);
        setup.Run(cases);
    }
}

} // namespace

Y_UNIT_TEST_SUITE(CheckSqlFormatter) {
#include "sql_format_ut.h"
} // Y_UNIT_TEST_SUITE(CheckSqlFormatter)

Y_UNIT_TEST_SUITE(CheckSqlFormatterMatch) {

Y_UNIT_TEST(Optional) {
    CheckMatchFixture("match/optional.yql", "match/optional.fmt.yql");
}

Y_UNIT_TEST(CastWithElse) {
    CheckMatchFixture("match/cast_with_else.yql", "match/cast_with_else.fmt.yql");
}

Y_UNIT_TEST(Nested) {
    CheckMatchFixture("match/nested.yql", "match/nested.fmt.yql");
}

} // Y_UNIT_TEST_SUITE(CheckSqlFormatterMatch)
