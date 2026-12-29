#ifndef CORE__INC__FIXED_STRING_H
#define CORE__INC__FIXED_STRING_H

#include <array>
#include <charconv>
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <string_view>

template <size_t Capacity>
class FixedString
{
public:
    constexpr FixedString() = default;

    // Constructor from string literal or string_view
    constexpr FixedString(std::string_view sv)
    {
        assign(sv);
    }

    constexpr void assign(std::string_view sv)
    {
        const size_t len = (sv.size() < (Capacity - 1)) ? sv.size() : (Capacity - 1);
        for (size_t i = 0; i < len; ++i)
        {
            buf_[i] = sv[i];
        }
        buf_[len] = '\0';
        size_ = len;
    }

    constexpr void append(std::string_view sv)
    {
        const size_t remaing = (Capacity - 1) - size_;
        const size_t len = (sv.size() < remaing) ? sv.size() : remaing;
        for (size_t i = 0; i < len; ++i)
        {
            buf_[size_ + i] = sv[i];
        }
        size_ += len;
        buf_[size_] = '\0';
    }

    // C+17 fast, zero-allocation integer append (replace sprintf for numbers)
    void appendInt(int value, int base = 10)
    {
        char *begin = buf_.data() + size_;
        char *end   = buf_.data() + (Capacity - 1);
        auto [ptr,ec] = std::to_chars(begin, end, value, base);
        if (ec == std::errc{}){
            size_ = static_cast<size_t>(ptr - buf_.data());
            buf_[size_] = '\0';
        } 
    }

    constexpr void clear(void)
    {
        buf_[0] = '\0';
        size_ = 0;
    }

    // Seamless conversion to C++17 std::string_view
    constexpr std::string_view view(void) const { return {buf_.data(), size_};}
    constexpr const char* c_str(void) const { return buf_.data(); }
    constexpr size_t size(void) const { return size_; }


private:
    std::array<char, Capacity> buf_{};
    size_t size_ = 0;
};

#endif // CORE__INC__FIXED_STRING_H