#include <gtest/gtest.h>
#include <torro.hpp>
#include <string>

namespace {

spExpr parse(const std::string &source) {
    Scanner scanner(source);
    return Parser(scanner.scanTokens()).parse();
}

std::string evaluate(const std::string &source) {
    auto interpreter = std::make_shared<Interpretor>();
    testing::internal::CaptureStdout();
    interpreter->interpret(parse(source));
    return testing::internal::GetCapturedStdout();
}

}  // namespace

TEST(Scanner, SplitsAnExpressionIntoTokens) {
    Scanner scanner("12 >= 3");
    std::vector<Token> tokens = scanner.scanTokens();

    ASSERT_EQ(tokens.size(), 4u);
    EXPECT_EQ(tokens[0].type, NUMBER);
    EXPECT_EQ(tokens[1].type, GREATER_EQUAL);
    EXPECT_EQ(tokens[2].type, NUMBER);
    EXPECT_EQ(tokens[3].type, ENDOF);
}

TEST(Interpreter, MultipliesBeforeAdding) {
    EXPECT_EQ(evaluate("1 + 2 * 3"), "7\n");
}

TEST(Interpreter, GroupingOverridesPrecedence) {
    EXPECT_EQ(evaluate("(1 + 2) * 3"), "9\n");
}

TEST(Interpreter, NegatesAndDivides) {
    EXPECT_EQ(evaluate("-4 + 10"), "6\n");
    EXPECT_EQ(evaluate("7 / 2"), "3.5\n");
}

TEST(Interpreter, ConcatenatesStrings) {
    EXPECT_EQ(evaluate("\"ab\" + \"cd\""), "abcd\n");
}

TEST(Parser, RejectsAnUnclosedGrouping) {
    EXPECT_EQ(parse("(1"), nullptr);
}

TEST(RunDeathTest, ExitsCleanlyOnASyntaxError) {
    std::string source = "(1";
    EXPECT_EXIT(Torro::run(source), testing::ExitedWithCode(65), "Expect");
}
