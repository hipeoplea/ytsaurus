UNITTEST_FOR(yql/essentials/sql/v1/format)

SRCS(
    sql_format_ut_antlr4.cpp
)

PEERDIR(
    library/cpp/resource
    yql/essentials/sql/v1/lexer/antlr4
    yql/essentials/sql/v1/lexer/antlr4_ansi
    yql/essentials/sql/v1/proto_parser/antlr4
    yql/essentials/sql/v1/proto_parser/antlr4_ansi
    yql/essentials/utils/string
)

RESOURCE(
    yql/essentials/sql/v1/format/ut_antlr4/data/match/cast_with_else.fmt.yql match/cast_with_else.fmt.yql
    yql/essentials/sql/v1/format/ut_antlr4/data/match/cast_with_else.yql match/cast_with_else.yql
    yql/essentials/sql/v1/format/ut_antlr4/data/match/nested.fmt.yql match/nested.fmt.yql
    yql/essentials/sql/v1/format/ut_antlr4/data/match/nested.yql match/nested.yql
    yql/essentials/sql/v1/format/ut_antlr4/data/match/optional.fmt.yql match/optional.fmt.yql
    yql/essentials/sql/v1/format/ut_antlr4/data/match/optional.yql match/optional.yql
)

END()
