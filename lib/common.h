#ifndef COMMON_INCLUDED
#define COMMON_INCLUDED

constexpr bool is_nan(double x)
{
    return x != x;
}

struct noncopyable
{
    noncopyable() = default;
    noncopyable(const noncopyable&) = delete;
    void operator=(const noncopyable&) = delete;
};

#endif  // COMMON_INCLUDED
