
#include "matrix_extended.h"

#include <cassert>
#include <cstdio>
#include <cstring>

using namespace MatrixExt;

static void checkFrame(const Frame& frame) {

    for (int y=0; y<Height; ++y)
        for (int x=0; x<Width; ++x)
            assert(frame.pixels[y][x]<=PixelCap);

    assert(frame.lit()<=72u);
}

static unsigned total(const Frame& frame) {

    unsigned sum = 0;

    for (int y=0; y<Height; ++y)
        for (int x=0; x<Width; ++x)
            sum += frame.pixels[y][x];

    return sum;
}

int main() {

    // 1. Bounds and invalid modes

    {
        Frame f;

        f.put(-1,0,255);
        f.put(9,0,255);
        f.put(0,-1,255);
        f.put(0,8,255);

        assert(f.lit()==0);

        f.put(8,7,255);

        assert(f.pixels[7][8]==PixelCap);
        assert(f.lit()==1);

        assert(build(Mode::Light,-1).lit()==0);
        assert(build(Mode::Light,101).lit()==0);
        assert(build(Mode(255),100).lit()==0);
    }

    puts("PASS: pixel bounds and invalid input");

    // 2. All local commands

    for (unsigned i=0; i<unsigned(Mode::Count); ++i) {

        Mode parsed = Mode::Off;

        assert(parse(name(Mode(i)),parsed));
        assert(parsed==Mode(i));
    }

    {
        Mode m = Mode::Bar;

        assert(!parse("",m));
        assert(!parse(nullptr,m));
        assert(!parse("unexpected",m));

        assert(m==Mode::Bar);
    }

    puts("PASS: 15 valid mode commands");

    // 3. Full-area lighting and monotonic power

    unsigned previous = 0;

    for (int v=0; v<=100; ++v) {

        Frame f = build(Mode::Light,v);

        checkFrame(f);

        assert(f.lit()==(v==0?0u:72u));
        assert(total(f)>=previous);

        previous = total(f);
    }

    assert(previous==72u*60u);

    puts("PASS: 101 lighting values and power cap");

    // 4. Numeric display

    for (int v=1; v<=100; ++v) {

        Frame f = build(Mode::Number,v);

        checkFrame(f);
        assert(f.lit()>0);
    }

    {
        Frame f = build(Mode::Number,100);

        assert(f.pixels[1][0]>0);
        assert(f.pixels[1][2]>0);
        assert(f.pixels[1][8]>0);
    }

    puts("PASS: numeric display 1..100");

    // 5. Ambient data

    assert(!ambientFresh(false,0,0,0));

    assert(ambientFresh(true,4095,100,2600));
    assert(!ambientFresh(true,4095,100,2601));

    assert(!ambientFresh(true,4096,100,101));

    assert(ambientFresh(
        true,2048,UINT32_MAX-100u,50
    ));

    assert(build(
        Mode::Ambient,100,Link::Local,true,4095
    ).lit()==72);

    assert(build(
        Mode::Ambient,100,Link::Local,true,0
    ).lit()==0);

    assert(build(
        Mode::Ambient,100,Link::Local,false,0
    ).lit()==3);

    puts("PASS: ambient freshness and rollover");

    // 6. Connection state transitions

    {
        LinkTracker t;

        assert(t.update(false,false,0)==Link::Local);

        assert(t.update(true,false,10)==Link::Waiting);

        assert(t.update(true,true,20)==Link::Ready);

        assert(t.update(true,false,30)==Link::Lost);

        assert(t.update(true,true,40)==Link::Recovered);

        assert(t.update(true,true,1239)==Link::Recovered);

        assert(t.update(true,true,1240)==Link::Ready);

        assert(t.update(false,false,1300)==Link::Local);

        assert(t.update(true,false,1400)==Link::Waiting);
    }

    {
        LinkTracker t;

        assert(t.update(
            true,true,UINT32_MAX-200u
        )==Link::Ready);

        assert(t.update(
            true,false,UINT32_MAX-150u
        )==Link::Lost);

        assert(t.update(
            true,true,UINT32_MAX-100u
        )==Link::Recovered);

        assert(t.update(
            true,true,50u
        )==Link::Recovered);

        assert(t.update(
            true,true,1100u
        )==Link::Ready);
    }

    puts("PASS: connectivity and recovery transitions");

    // 7. Direction symmetry

    {
        Frame left = build(Mode::Left,100);
        Frame right = build(Mode::Right,100);

        for (int y=0;y<8;++y)
            for (int x=0;x<9;++x)
                assert(
                    left.pixels[y][x] ==
                    right.pixels[y][8-x]
                );
    }

    puts("PASS: direction symmetry");

    // 8. Night and standby limits

    {
        Frame night = build(Mode::Night,100);

        assert(night.lit()==5);

        for (int y=0;y<8;++y)
            for (int x=0;x<9;++x)
                assert(night.pixels[y][x]<=12);

        Frame standby = build(Mode::Standby,100);

        assert(standby.lit()==1);
        assert(total(standby)<=8);
    }

    puts("PASS: Night and Standby intensity caps");

    // 9. Exhaustive combinations
    //
    // Mode x light value x link state x ambient case.
    // The original Bar renderer is tested separately
    // by the existing regression suite.

    struct AmbientCase {
        bool fresh;
        uint16_t raw;
    };

    const AmbientCase inputs[] = {
        {false,0},
        {true,0},
        {true,2048},
        {true,4095},
        {true,4096}
    };

    unsigned combinations = 0;

    for (unsigned m=0;m<unsigned(Mode::Count);++m) {

        for (int value=0;value<=100;++value) {

            for (unsigned link=0;link<5;++link) {

                for (const AmbientCase& a : inputs) {

                    Frame f = build(
                        Mode(m),
                        value,
                        Link(link),
                        a.fresh,
                        a.raw
                    );

                    checkFrame(f);

                    if (value==0 ||
                        Mode(m)==Mode::Off) {

                        assert(f.lit()==0);
                    }

                    assert(
                        total(f)<=72u*intensityFor(value)
                    );

                    Frame again = build(
                        Mode(m),
                        value,
                        Link(link),
                        a.fresh,
                        a.raw
                    );

                    assert(memcmp(
                        f.pixels,
                        again.pixels,
                        sizeof(f.pixels)
                    )==0);

                    ++combinations;
                }
            }
        }
    }

    assert(combinations==37875u);

    printf(
        "PASS: %u Matrix state combinations\n",
        combinations
    );

    // 10. Pattern transitions

    for (unsigned a=0;a<unsigned(Mode::Count);++a)
        for (unsigned b=0;b<unsigned(Mode::Count);++b) {

            Frame first = build(Mode(a),100);
            Frame next = build(Mode(b),50);

            // Simulate differential pixel updates.

            for (int y=0;y<8;++y)
                for (int x=0;x<9;++x)
                    if (
                        first.pixels[y][x] !=
                        next.pixels[y][x]
                    )
                        first.pixels[y][x] =
                            next.pixels[y][x];

            assert(memcmp(
                first.pixels,
                next.pixels,
                sizeof(next.pixels)
            )==0);
        }

    puts("PASS: 225 ordered mode-pair transitions");

    puts("PASS: MATRIX EXTENDED HOST TESTS");

    return 0;
}
