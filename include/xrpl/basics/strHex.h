#pragma once

#include <iterator>
#include <string>
#include <type_traits>

namespace xrpl {

template <class FwdIt>
std::string
strHex(FwdIt begin, FwdIt end)
{
    static_assert(
        std::is_convertible_v<
            typename std::iterator_traits<FwdIt>::iterator_category,
            std::forward_iterator_tag>,
        "FwdIt must be a forward iterator");
    static_assert(
        sizeof(typename std::iterator_traits<FwdIt>::value_type) == 1,
        "FwdIt must iterate over bytes");
    static constexpr char kDigits[] = "0123456789ABCDEF";
    std::string result;
    result.reserve(2 * std::distance(begin, end));
    for (; begin != end; ++begin)
    {
        auto const byte = static_cast<unsigned char>(*begin);
        result.push_back(kDigits[byte >> 4]);
        result.push_back(kDigits[byte & 0xF]);
    }
    return result;
}

template <class T, class = decltype(std::declval<T>().begin())>
std::string
strHex(T const& from)
{
    return strHex(from.begin(), from.end());
}

}  // namespace xrpl
