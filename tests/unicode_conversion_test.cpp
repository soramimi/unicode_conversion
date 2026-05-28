#include <gtest/gtest.h>

#include <string>

#include "../unicode_conversion.h"

int main(int argc, char **argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}

namespace {

TEST(UtfConversionTest, ConvertsUtf16RoundTrip)
{
	const std::u16string input = u"Hello, world! 吾輩は猫である";
	const std::string utf8 = convert_utf16_to_utf8(input);
	EXPECT_EQ(convert_utf8_to_utf16(utf8), input);
}

TEST(UtfConversionTest, ConvertsEmptyStrings)
{
	EXPECT_TRUE(convert_utf8_to_utf16("").empty());
	EXPECT_TRUE(convert_utf16_to_utf8(u"").empty());
}

TEST(UtfConversionTest, ConvertsBoundaryCodePointsRoundTrip)
{
	const std::u16string input = {
		0x007f,
		0x0080,
		0x07ff,
		0x0800,
		0xffff,
		0xd800,
		0xdc00,
	};
	const std::string utf8 = convert_utf16_to_utf8(input);
	EXPECT_EQ(convert_utf8_to_utf16(utf8), input);
}

TEST(UtfConversionTest, PreservesReplacementCharacterRoundTrip)
{
	const std::u16string input(1, u'\uFFFD');
	const std::string utf8 = convert_utf16_to_utf8(input);
	EXPECT_EQ(utf8, std::string("\xEF\xBF\xBD", 3));
	EXPECT_EQ(convert_utf8_to_utf16(utf8), input);
	}

TEST(UtfConversionTest, ReplacesOutOfRangeUtf8CodePoint)
{
	const std::string input("\xF4\x90\x80\x80", 4);
	EXPECT_EQ(convert_utf8_to_utf16(input), std::u16string(1, u'\uFFFD'));
}

TEST(UtfConversionTest, AcceptsMaximumValidUtf8CodePoint)
{
	const std::string input("\xF4\x8F\xBF\xBF", 4);
	const std::u16string expected = {0xdbff, 0xdfff};
	EXPECT_EQ(convert_utf8_to_utf16(input), expected);
}

TEST(UtfConversionTest, ReplacesOverlongUtf8Sequence)
{
	const std::string input("\xC0\x80", 2);
	EXPECT_EQ(convert_utf8_to_utf16(input), std::u16string(1, u'\uFFFD'));
}

TEST(UtfConversionTest, ReplacesUtf8EncodedSurrogate)
{
	const std::string input("\xED\xA0\x80", 3);
	EXPECT_EQ(convert_utf8_to_utf16(input), std::u16string(1, u'\uFFFD'));
}

TEST(UtfConversionTest, ReplacesIncompleteUtf8Sequences)
{
	EXPECT_EQ(convert_utf8_to_utf16(std::string("\xC2", 1)), std::u16string(1, u'\uFFFD'));
	EXPECT_EQ(convert_utf8_to_utf16(std::string("\xE3\x81", 2)), std::u16string(1, u'\uFFFD'));
	EXPECT_EQ(convert_utf8_to_utf16(std::string("\xF0\x9F\x98", 3)), std::u16string(1, u'\uFFFD'));
}

TEST(UtfConversionTest, ReplacesStandaloneContinuationBytes)
{
	EXPECT_EQ(convert_utf8_to_utf16(std::string("\x80", 1)), std::u16string(1, u'\uFFFD'));
	EXPECT_EQ(convert_utf8_to_utf16(std::string("\x80\xBF", 2)), std::u16string({u'\uFFFD', u'\uFFFD'}));
}

TEST(UtfConversionTest, ReplacesMalformedUtf8InsideText)
{
	const std::string input = std::string("A", 1) + std::string("\x80", 1) + "B";
	EXPECT_EQ(convert_utf8_to_utf16(input), std::u16string({u'A', u'\uFFFD', u'B'}));
}

TEST(UtfConversionTest, ReplacesUnpairedLowSurrogate)
{
	const std::u16string input(1, 0xDC00);
	EXPECT_EQ(convert_utf16_to_utf8(input), std::string("\xEF\xBF\xBD", 3));
}

TEST(UtfConversionTest, ReplacesUnpairedHighSurrogate)
{
	const std::u16string input(1, 0xD800);
	EXPECT_EQ(convert_utf16_to_utf8(input), std::string("\xEF\xBF\xBD", 3));
}

TEST(UtfConversionTest, ReplacesHighSurrogateFollowedByNonLowSurrogate)
{
	const std::u16string input = {0xd800, u'A'};
	EXPECT_EQ(convert_utf16_to_utf8(input), std::string("\xEF\xBF\xBD", 3) + "A");
}

TEST(UtfConversionTest, ReplacesMalformedUtf16InsideText)
{
	const std::u16string input = {u'A', 0xdc00, u'B'};
	EXPECT_EQ(convert_utf16_to_utf8(input), std::string("A", 1) + std::string("\xEF\xBF\xBD", 3) + "B");
}

TEST(UtfConversionTest, EncodesValidSurrogatePair)
{
	std::u16string input;
	input.push_back(0xD83D);
	input.push_back(0xDE00);
	EXPECT_EQ(convert_utf16_to_utf8(input), std::string("\xF0\x9F\x98\x80", 4));
}

TEST(UtfConversionTest, EncodesMaximumValidSurrogatePair)
{
	const std::u16string input = {0xdbff, 0xdfff};
	EXPECT_EQ(convert_utf16_to_utf8(input), std::string("\xF4\x8F\xBF\xBF", 4));
}

} // namespace