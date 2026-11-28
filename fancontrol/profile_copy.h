#pragma once

template<class Dest, class Src> void copy_profile1_entry(Dest& dst, const Src& src) {
    dst.temp = src.temp1;
    dst.fan = src.fan1;
    dst.hystUp = src.hystUp1;
    dst.hystDown = src.hystDown1;
}
template<class Dest, class Src> void copy_profile2_entry(Dest& dst, const Src& src) {
    dst.temp = src.temp2;
    dst.fan = src.fan2;
    dst.hystUp = src.hystUp2;
    dst.hystDown = src.hystDown2;
}
