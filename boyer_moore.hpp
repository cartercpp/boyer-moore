#pragma once

#include <concepts>
#include <cstddef>

template <auto LeftValue, auto RightValue>
constexpr bool are_the_same_v = []() {
	if constexpr (std::same_as<decltype(LeftValue), decltype(RightValue)>)
		return LeftValue == RightValue;
	else
		return false;
}();

template <bool Cond, auto LeftValue, auto RightValue>
constexpr auto conditional_v = LeftValue;

template <auto LeftValue, auto RightValue>
constexpr auto conditional_v<false, LeftValue, RightValue> = RightValue;

template <auto, std::size_t, auto...>
struct boyer_moore_impl;

template <auto MostCommonValue, std::size_t Count, auto FirstValue, auto... OtherValues>
	requires are_the_same_v<MostCommonValue, FirstValue>
struct boyer_moore_impl<MostCommonValue, Count, FirstValue, OtherValues...>
{
	static constexpr auto value = boyer_moore_impl<
		MostCommonValue,
		Count + 1,
		OtherValues...
	>::value;
};

template <auto MostCommonValue, std::size_t Count, auto FirstValue, auto... OtherValues>
	requires (!are_the_same_v<MostCommonValue, FirstValue>)
struct boyer_moore_impl<MostCommonValue, Count, FirstValue, OtherValues...>
{
	static constexpr auto value = boyer_moore_impl<
		conditional_v<(Count > 1), MostCommonValue, FirstValue>,
		(Count > 1) ? (Count - 1) : 1,
		OtherValues...
	>::value;
};

template <auto MostCommonValue, std::size_t Count>
struct boyer_moore_impl<MostCommonValue, Count>
{
	static constexpr auto value = MostCommonValue;
};

template <auto FirstValue, auto... OtherValues>
constexpr auto boyer_moore = boyer_moore_impl<FirstValue, 1, OtherValues...>::value;