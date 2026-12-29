// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"

namespace dial {

constexpr bool valid(Input x) noexcept { return x.lon>=-180 && x.lon<=180; }

// Longitude is supplied as a double. Resolve the meridian correction once
// to the input clock's microsecond resolution, ties away from zero. From
// there the display and the deadline follow the same integer phase.
constexpr Time phase(Input x) noexcept
{
    const auto delta = x.lon * 240'000'000.0L;
    const Time correction = static_cast<Time>(delta + (delta < 0 ? -0.5L : 0.5L));
    return modulo(x.us % day + correction,day);
}
struct Reading { unsigned seconds; bool fine; };
constexpr Reading read(Input x) noexcept
{
    return {static_cast<unsigned>(phase(x)/second), x.fine};
}
constexpr std::uint32_t next(Input x) noexcept
{
    const Time step = x.fine ? second : 60*second;
    return milliseconds(step - phase(x)%step);
}
inline void write(Text &out, Reading v, bool vertical, const char *) noexcept
{
    out.hms(v.seconds,v.fine,vertical);
    out.suffix("LMT",vertical);
}
static_assert(next({108'000,0,true,0,0}) == 892);
static_assert(next({2'037'000,0,false,0,0}) == 57'963);
} // namespace dial
