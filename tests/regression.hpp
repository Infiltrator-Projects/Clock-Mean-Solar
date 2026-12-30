// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "05:40 LMT", 9},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "05:40 LMT", 9},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "05:40 LMT", 9},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n40\nLMT", 9},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n40\nLMT", 9},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "05\n40\nLMT", 9},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "05:40:41 LMT", 12},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "05:40:41 LMT", 12},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "05:40:41 LMT", 12},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n40\n41\nLMT", 12},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n40\n41\nLMT", 12},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "05\n40\n41\nLMT", 12},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "13:42 LMT", 9},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "13:42 LMT", 9},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "13:42 LMT", 9},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "13\n42\nLMT", 9},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "13\n42\nLMT", 9},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "13\n42\nLMT", 9},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "13:42:30 LMT", 12},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "13:42:30 LMT", 12},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "13:42:30 LMT", 12},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "13\n42\n30\nLMT", 12},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "13\n42\n30\nLMT", 12},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "13\n42\n30\nLMT", 12},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "09:41 LMT", 9},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "09:41 LMT", 9},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "09:41 LMT", 9},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n41\nLMT", 9},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n41\nLMT", 9},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n41\nLMT", 9},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "09:41:35 LMT", 12},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "09:41:35 LMT", 12},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "09:41:35 LMT", 12},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n41\n35\nLMT", 12},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n41\n35\nLMT", 12},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n41\n35\nLMT", 12},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "09:41 LMT", 9},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "09:41 LMT", 9},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "09:41 LMT", 9},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n41\nLMT", 9},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n41\nLMT", 9},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "09\n41\nLMT", 9},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "09:41:36 LMT", 12},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "09:41:36 LMT", 12},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "09:41:36 LMT", 12},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n41\n36\nLMT", 12},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n41\n36\nLMT", 12},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "09\n41\n36\nLMT", 12},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "21:41 LMT", 9},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "21:41 LMT", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "21:41 LMT", 9},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n41\nLMT", 9},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n41\nLMT", 9},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n41\nLMT", 9},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "21:41:36 LMT", 12},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "21:41:36 LMT", 12},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "21:41:36 LMT", 12},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n41\n36\nLMT", 12},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n41\n36\nLMT", 12},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n41\n36\nLMT", 12},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "21:41 LMT", 9},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "21:41 LMT", 9},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "21:41 LMT", 9},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n41\nLMT", 9},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n41\nLMT", 9},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "21\n41\nLMT", 9},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "21:41:36 LMT", 12},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "21:41:36 LMT", 12},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "21:41:36 LMT", 12},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n41\n36\nLMT", 12},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n41\n36\nLMT", 12},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "21\n41\n36\nLMT", 12},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "21:34 LMT", 9},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "21\n34\nLMT", 9},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "21:34:56 LMT", 12},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "21\n34\n56\nLMT", 12},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "07\n22\nLMT", 9},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "07:22:52 LMT", 12},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "07\n22\n52\nLMT", 12},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "12\n50\nLMT", 9},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "12:50:50 LMT", 12},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "12\n50\n50\nLMT", 12},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "17\n54\nLMT", 9},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "17:54:01 LMT", 12},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "17\n54\n01\nLMT", 12},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "13:11 LMT", 9},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "13:11:19 LMT", 12},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "13\n11\n19\nLMT", 12},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "18:23 LMT", 9},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "18:23:14 LMT", 12},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "18\n23\n14\nLMT", 12},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "12:34 LMT", 9},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "12:34:56 LMT", 12},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "12\n34\n56\nLMT", 12},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "11:14 LMT", 9},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "11\n14\nLMT", 9},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "11\n14\n56\nLMT", 12},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "21:34 LMT", 9},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "21\n34\nLMT", 9},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "21\n34\n56\nLMT", 12},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "17:52 LMT", 9},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "17\n52\nLMT", 9},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "17\n52\n03\nLMT", 12},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "00:34 LMT", 9},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "00\n34\nLMT", 9},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "00\n34\n56\nLMT", 12},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "22:14 LMT", 9},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "22\n14\nLMT", 9},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "22:14:32 LMT", 12},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "13:54 LMT", 9},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "13\n54\nLMT", 9},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "13:54:56 LMT", 12},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "00:34 LMT", 9},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "00\n34\nLMT", 9},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "00:34:56 LMT", 12},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "21:21 LMT", 9},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "21\n21\nLMT", 9},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "21:21:45 LMT", 12},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "21\n21\n45\nLMT", 12},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "11\n14\nLMT", 9},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "11:14:56 LMT", 12},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "11\n14\n56\nLMT", 12},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "19\n25\nLMT", 9},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "19:25:18 LMT", 12},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "19\n25\n18\nLMT", 12},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "06\n51\nLMT", 9},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "06:51:41 LMT", 12},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "06\n51\n41\nLMT", 12},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "13\n00\nLMT", 9},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "13:00:11 LMT", 12},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "13\n00\n11\nLMT", 12},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "22:14 LMT", 9},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "22:14:32 LMT", 12},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "22\n14\n32\nLMT", 12},
        {{INT64_MIN, 19800, 65, 20, false, false}, nullptr, 512, true, "21:19 LMT", 9},
        {{INT64_MIN, 19800, 65, 20, true, false}, nullptr, 512, true, "21:19:05 LMT", 12},
        {{INT64_MIN, 19800, 65, 20, true, true}, nullptr, 512, true, "21\n19\n05\nLMT", 12},
        {{INT64_MAX, 19800, -65, -20, false, false}, nullptr, 512, true, "02:40 LMT", 9},
        {{INT64_MAX, 19800, -65, -20, true, false}, nullptr, 512, true, "02:40:54 LMT", 12},
        {{INT64_MAX, 19800, -65, -20, true, true}, nullptr, 512, true, "02\n40\n54\nLMT", 12},
        {{-210866803200000000LL, -43200, 90, 180, false, false}, nullptr, 512, true, "12:00 LMT", 9},
        {{-210866803200000000LL, -43200, 90, 180, false, true}, nullptr, 512, true, "12\n00\nLMT", 9},
        {{-210866803200000000LL, -43200, 90, 180, true, true}, nullptr, 512, true, "12\n00\n00\nLMT", 12},
        {{-210866760000000001LL, 0, -90, -180, false, false}, nullptr, 512, true, "23:59 LMT", 9},
        {{-210866760000000001LL, 0, -90, -180, false, true}, nullptr, 512, true, "23\n59\nLMT", 9},
        {{-210866760000000001LL, 0, -90, -180, true, true}, nullptr, 512, true, "23\n59\n59\nLMT", 12},
        {{-3506760000000000LL, 19800, 35, 135, false, false}, nullptr, 512, true, "21:00 LMT", 9},
        {{-3506760000000000LL, 19800, 35, 135, false, true}, nullptr, 512, true, "21\n00\nLMT", 9},
        {{-3506760000000000LL, 19800, 35, 135, true, true}, nullptr, 512, true, "21\n00\n00\nLMT", 12},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "09:39 LMT", 9},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "09\n39\nLMT", 9},
        {{-3506716800000001LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "09\n39\n35\nLMT", 12},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 18776},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 776},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, true, 29225},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, true, 225},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 24001},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 1},
        {{0, 39600, -36.4, 145.4, false, false}, true, 24000},
        {{0, 39600, -36.4, 145.4, true, false}, true, 1000},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 24000},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 1000},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 24000},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 1000},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        if(latitude) reject(p,{0,0,x,0,false,false});
        if(longitude) reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    // Two deterministic sweeps include the Gregorian century exceptions,
    // extreme offsets, both poles and fractionally displaced observations.
    for (int run=0;run<=(extended?1:0);++run) {
        uint64_t state=20261230;
        const int zone[]={0,19800,39600,-43200,50400,INT32_MIN,INT32_MAX,1234};
        for(int i=0;i<(run?146097:1827);++i) {
            state=state*6364136223846793005ULL+1442695040888963407ULL;
            Time u=(Time(i)+(run?-62091:18628))*day+Time(state%day);
            double y=i%13 ? (int(state%17801)-8900)*0.01 : 90.;
            double z=i%17 ? (int((state>>20)%36001)-18000)*0.01 : -180.;
            for(bool fine:{false,true}) transition(p,{u,zone[i%8],y,z,fine,false});
        }
    }
    for (Time j:{-25567,-1,0,10957,11016,19723,20089,47482})
        for(int d:{-60000001,-1000000,-1001,-1000,-1,0,1,1000,999999,60000000})
            for(bool fine:{false,true}) transition(p,{j*day+d,39600,-36.4,145.35,fine,false});
    for(uint32_t m=0;m<60000;++m) for(bool fine:{true,false}) {
        uint32_t unit=fine?1000:60000;
        REQUIRE(wait(p,{I(m)*1000,0,0,0,fine,false})==unit-m%unit);
    }
    REQUIRE(wait(p,{2037000,0,0,0,false,false})==57963);
}
