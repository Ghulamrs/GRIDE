extern const unsigned tab0[32768];
extern const unsigned tab1[32768];
extern const unsigned tab2[32768];
extern const unsigned tab3[32768];
extern const unsigned tab4[32768];
extern const unsigned tab5[32768];
extern const unsigned tab6[32768];
extern const unsigned tab7[32768];
extern const unsigned tab8[32768];
extern const unsigned tab9[32768];
extern const unsigned tab10[32768];
extern const unsigned tab11[32768];
unsigned f0(unsigned x)
{
    unsigned y = x * 0xd3e61f15u + 0x73eb83bdu;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xfe98ddb3u; else y ^= 0xa44ed103u;
    y -= x >> 4;
    y *= 0x64901881u;
    return y ^ (y >> 16);
}
unsigned f1(unsigned x)
{
    unsigned y = x * 0x189a710bu + 0x7fef5d7bu;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xef887799u; else y ^= 0xa91b6bf1u;
    y -= x >> 6;
    y *= 0x08f693d7u;
    return y ^ (y >> 16);
}
unsigned f2(unsigned x)
{
    unsigned y = x * 0xb41aa1b1u + 0x8abaa829u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x696c47afu; else y ^= 0x7f85b94fu;
    y -= x >> 2;
    y *= 0x6c8028ddu;
    return y ^ (y >> 16);
}
unsigned f3(unsigned x)
{
    unsigned y = x * 0x49b99e87u + 0x93f98347u;
    y ^= y >> 12;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x9726b775u; else y ^= 0x7f19a49du;
    y -= x >> 4;
    y *= 0x1c811d13u;
    return y ^ (y >> 16);
}
unsigned f4(unsigned x)
{
    unsigned y = x * 0x2e0d810du + 0x9459ca55u;
    y ^= y >> 8;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x989f3c6bu; else y ^= 0x2431355bu;
    y -= x >> 2;
    y *= 0xc697a1f9u;
    return y ^ (y >> 16);
}
unsigned f5(unsigned x)
{
    unsigned y = x * 0x0cc6eec3u + 0xf97ef4d3u;
    y ^= y >> 7;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xd7d8b811u; else y ^= 0x5bbb6f09u;
    y -= x >> 3;
    y *= 0x5499350fu;
    return y ^ (y >> 16);
}
unsigned f6(unsigned x)
{
    unsigned y = x * 0x3e337929u + 0x07c4f641u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x492ad7e7u; else y ^= 0x96ea3127u;
    y -= x >> 2;
    y *= 0x87daffd5u;
    return y ^ (y >> 16);
}
unsigned f7(unsigned x)
{
    unsigned y = x * 0xe942fdbfu + 0x39ca1e1fu;
    y ^= y >> 15;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x5b36756du; else y ^= 0xab7f1735u;
    y -= x >> 2;
    y *= 0x262d37cbu;
    return y ^ (y >> 16);
}
unsigned f8(unsigned x)
{
    unsigned y = x * 0xb1a80605u + 0x8177f7edu;
    y ^= y >> 5;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x9becf623u; else y ^= 0x972f58b3u;
    y -= x >> 3;
    y *= 0xd9a17e71u;
    return y ^ (y >> 16);
}
unsigned f9(unsigned x)
{
    unsigned y = x * 0x4a6b277bu + 0xd8032b2bu;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x3ec2ab89u; else y ^= 0x3c56a921u;
    y -= x >> 1;
    y *= 0x48f44147u;
    return y ^ (y >> 16);
}
unsigned f10(unsigned x)
{
    unsigned y = x * 0x840963a1u + 0xc21a5b59u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0xece4331fu; else y ^= 0x8bf117ffu;
    y -= x >> 6;
    y *= 0x593119cdu;
    return y ^ (y >> 16);
}
unsigned f11(unsigned x)
{
    unsigned y = x * 0x81f587f7u + 0xc33c07f7u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x4b06d665u; else y ^= 0x3c93f0cdu;
    y -= x >> 1;
    y *= 0x29ea2d83u;
    return y ^ (y >> 16);
}
unsigned f12(unsigned x)
{
    unsigned y = x * 0x5e148dfdu + 0x1eeb6c85u;
    y ^= y >> 13;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x992beadbu; else y ^= 0x97dd9b0bu;
    y -= x >> 3;
    y *= 0xe41a8de9u;
    return y ^ (y >> 16);
}
unsigned f13(unsigned x)
{
    unsigned y = x * 0xd18cfb33u + 0x283c6083u;
    y ^= y >> 7;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x6f6f3201u; else y ^= 0xff947a39u;
    y -= x >> 6;
    y *= 0x108b987fu;
    return y ^ (y >> 16);
}
unsigned f14(unsigned x)
{
    unsigned y = x * 0x31014119u + 0xafee3771u;
    y ^= y >> 3;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x0fb83957u; else y ^= 0x016ccdd7u;
    y -= x >> 1;
    y *= 0x8d5556c5u;
    return y ^ (y >> 16);
}
unsigned f15(unsigned x)
{
    unsigned y = x * 0x570d1d2fu + 0x4f0da0cfu;
    y ^= y >> 8;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xbee6ba5du; else y ^= 0x142d9165u;
    y -= x >> 2;
    y *= 0x92d1de3bu;
    return y ^ (y >> 16);
}
unsigned f16(unsigned x)
{
    unsigned y = x * 0xaa9df8f5u + 0x47d5881du;
    y ^= y >> 6;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x48d1fa93u; else y ^= 0xdaac5c63u;
    y -= x >> 3;
    y *= 0x371bb061u;
    return y ^ (y >> 16);
}
unsigned f17(unsigned x)
{
    unsigned y = x * 0x777e49ebu + 0xf046f4dbu;
    y ^= y >> 12;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xe9332b79u; else y ^= 0xf8d84251u;
    y -= x >> 6;
    y *= 0xb3ef1ab7u;
    return y ^ (y >> 16);
}
unsigned f18(unsigned x)
{
    unsigned y = x * 0xfe2bf191u + 0x01afea89u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x8052ca8fu; else y ^= 0x94cbb2afu;
    y -= x >> 5;
    y *= 0x0d8696bdu;
    return y ^ (y >> 16);
}
unsigned f19(unsigned x)
{
    unsigned y = x * 0x24d19d67u + 0x2e1948a7u;
    y ^= y >> 5;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xed110155u; else y ^= 0x799d58fdu;
    y -= x >> 5;
    y *= 0xc9ca29f3u;
    return y ^ (y >> 16);
}
unsigned f20(unsigned x)
{
    unsigned y = x * 0x3dfb26edu + 0xf053aab5u;
    y ^= y >> 6;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xcea1054bu; else y ^= 0xeb67fcbbu;
    y -= x >> 5;
    y *= 0xdde9c5d9u;
    return y ^ (y >> 16);
}
unsigned f21(unsigned x)
{
    unsigned y = x * 0x1a5cf3a3u + 0x1d1b4833u;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x7f0f77f1u; else y ^= 0x83c16169u;
    y -= x >> 3;
    y *= 0x053aa7efu;
    return y ^ (y >> 16);
}
unsigned f22(unsigned x)
{
    unsigned y = x * 0x41c65509u + 0x3b8ad4a1u;
    y ^= y >> 5;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0xfc6bc6c7u; else y ^= 0x53982687u;
    y -= x >> 2;
    y *= 0x06efb9b5u;
    return y ^ (y >> 16);
}
unsigned f23(unsigned x)
{
    unsigned y = x * 0xec16e89fu + 0x88d55f7fu;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x612c8b4du; else y ^= 0xfb30a795u;
    y -= x >> 2;
    y *= 0x3904f0abu;
    return y ^ (y >> 16);
}
unsigned f24(unsigned x)
{
    unsigned y = x * 0xd5cef7e5u + 0xb6ff344du;
    y ^= y >> 8;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xad26eb03u; else y ^= 0xdab8dc13u;
    y -= x >> 2;
    y *= 0x7d75ae51u;
    return y ^ (y >> 16);
}
unsigned f25(unsigned x)
{
    unsigned y = x * 0x8492d85bu + 0x600dba8bu;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xa730f769u; else y ^= 0xddab3781u;
    y -= x >> 7;
    y *= 0x3b962027u;
    return y ^ (y >> 16);
}
unsigned f26(unsigned x)
{
    unsigned y = x * 0xaeb94b81u + 0xbee655b9u;
    y ^= y >> 8;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xbc470dffu; else y ^= 0x20f8895fu;
    y -= x >> 2;
    y *= 0x22279fadu;
    return y ^ (y >> 16);
}
unsigned f27(unsigned x)
{
    unsigned y = x * 0x6dbcded7u + 0xf4d44557u;
    y ^= y >> 11;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xa3cc3845u; else y ^= 0xbfb0dd2du;
    y -= x >> 2;
    y *= 0xff801263u;
    return y ^ (y >> 16);
}
unsigned f28(unsigned x)
{
    unsigned y = x * 0x5e284bddu + 0xe66d84e5u;
    y ^= y >> 6;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x693d8bbbu; else y ^= 0xdba35a6bu;
    y -= x >> 7;
    y *= 0x63dc49c9u;
    return y ^ (y >> 16);
}
unsigned f29(unsigned x)
{
    unsigned y = x * 0x0055d813u + 0xfc4eabe3u;
    y ^= y >> 4;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xfa7089e1u; else y ^= 0x6f2d2499u;
    y -= x >> 2;
    y *= 0x3eb5635fu;
    return y ^ (y >> 16);
}
unsigned f30(unsigned x)
{
    unsigned y = x * 0x4419b4f9u + 0xc3e5cdd1u;
    y ^= y >> 12;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xae348037u; else y ^= 0x0b2f3b37u;
    y -= x >> 5;
    y *= 0xeab128a5u;
    return y ^ (y >> 16);
}
unsigned f31(unsigned x)
{
    unsigned y = x * 0x562f600fu + 0xfa445a2fu;
    y ^= y >> 6;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x11eee83du; else y ^= 0x47e359c5u;
    y -= x >> 7;
    y *= 0x54856f1bu;
    return y ^ (y >> 16);
}
unsigned f32(unsigned x)
{
    unsigned y = x * 0x390202d5u + 0xe6affc7du;
    y ^= y >> 13;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xdd8ac773u; else y ^= 0xd107d7c3u;
    y -= x >> 1;
    y *= 0xc7e67841u;
    return y ^ (y >> 16);
}
unsigned f33(unsigned x)
{
    unsigned y = x * 0x9b27d2cbu + 0x846a7c3bu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xe3d30f59u; else y ^= 0x859a88b1u;
    y -= x >> 6;
    y *= 0xa2585197u;
    return y ^ (y >> 16);
}
unsigned f34(unsigned x)
{
    unsigned y = x * 0x6ca87171u + 0xc2e89ce9u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x620ffd6fu; else y ^= 0x911a9c0fu;
    y -= x >> 5;
    y *= 0x667b349du;
    return y ^ (y >> 16);
}
unsigned f35(unsigned x)
{
    unsigned y = x * 0x18e64c47u + 0x896ffe07u;
    y ^= y >> 9;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xe47f7b35u; else y ^= 0xa0097d5du;
    y -= x >> 2;
    y *= 0x9b2ae6d3u;
    return y ^ (y >> 16);
}
unsigned f36(unsigned x)
{
    unsigned y = x * 0xb5c2fccdu + 0x1ed3fb15u;
    y ^= y >> 7;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x3e007e2bu; else y ^= 0xcb22b41bu;
    y -= x >> 2;
    y *= 0x388919b9u;
    return y ^ (y >> 16);
}
unsigned f37(unsigned x)
{
    unsigned y = x * 0x1956a883u + 0x87c98b93u;
    y ^= y >> 8;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x800967d1u; else y ^= 0x7c82c3c9u;
    y -= x >> 5;
    y *= 0x51cacacfu;
    return y ^ (y >> 16);
}
unsigned f38(unsigned x)
{
    unsigned y = x * 0x4e5260e9u + 0x4e0a2301u;
    y ^= y >> 15;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xa4c165a7u; else y ^= 0xd7b50be7u;
    y -= x >> 3;
    y *= 0xdd60a395u;
    return y ^ (y >> 16);
}
unsigned f39(unsigned x)
{
    unsigned y = x * 0x7be5837fu + 0x603d90dfu;
    y ^= y >> 3;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x67d4d12du; else y ^= 0x0160a7f5u;
    y -= x >> 4;
    y *= 0x25d2598bu;
    return y ^ (y >> 16);
}
unsigned f40(unsigned x)
{
    unsigned y = x * 0xb8be19c5u + 0x4662e0adu;
    y ^= y >> 15;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xcb5c8fe3u; else y ^= 0x750c4f73u;
    y -= x >> 2;
    y *= 0x3c650e31u;
    return y ^ (y >> 16);
}
unsigned f41(unsigned x)
{
    unsigned y = x * 0x997c393bu + 0x303039ebu;
    y ^= y >> 5;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xacf07349u; else y ^= 0x573135e1u;
    y -= x >> 3;
    y *= 0xeb64af07u;
    return y ^ (y >> 16);
}
unsigned f42(unsigned x)
{
    unsigned y = x * 0x49b06361u + 0x5aa1c019u;
    y ^= y >> 6;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xcbbc98dfu; else y ^= 0xcf94eabfu;
    y -= x >> 3;
    y *= 0xd0a8558du;
    return y ^ (y >> 16);
}
unsigned f43(unsigned x)
{
    unsigned y = x * 0xd33ce5b7u + 0x5faf72b7u;
    y ^= y >> 8;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x6331ca25u; else y ^= 0xe3a2398du;
    y -= x >> 4;
    y *= 0xa9a9a743u;
    return y ^ (y >> 16);
}
unsigned f44(unsigned x)
{
    unsigned y = x * 0x92b239bdu + 0x26e20d45u;
    y ^= y >> 13;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x36a8dc9bu; else y ^= 0x723909cbu;
    y -= x >> 7;
    y *= 0x214735a9u;
    return y ^ (y >> 16);
}
unsigned f45(unsigned x)
{
    unsigned y = x * 0xe7fe64f3u + 0xcf3ee743u;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x491111c1u; else y ^= 0xca2d3ef9u;
    y -= x >> 7;
    y *= 0xcc09de3fu;
    return y ^ (y >> 16);
}
unsigned f46(unsigned x)
{
    unsigned y = x * 0xa98758d9u + 0xfac2d431u;
    y ^= y >> 11;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0xb0817717u; else y ^= 0x4a6c9897u;
    y -= x >> 7;
    y *= 0x22852a85u;
    return y ^ (y >> 16);
}
unsigned f47(unsigned x)
{
    unsigned y = x * 0xec8852efu + 0xd164038fu;
    y ^= y >> 7;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xb045461du; else y ^= 0x7e839225u;
    y -= x >> 7;
    y *= 0x622aaffbu;
    return y ^ (y >> 16);
}
unsigned f48(unsigned x)
{
    unsigned y = x * 0x084a3cb5u + 0xcd52e0ddu;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xb4bb4453u; else y ^= 0xabf94323u;
    y -= x >> 2;
    y *= 0xfba87021u;
    return y ^ (y >> 16);
}
unsigned f49(unsigned x)
{
    unsigned y = x * 0x828f0babu + 0x5bf1f39bu;
    y ^= y >> 6;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xa3202339u; else y ^= 0xb4ba3f11u;
    y -= x >> 2;
    y *= 0xcaaa3877u;
    return y ^ (y >> 16);
}
unsigned f50(unsigned x)
{
    unsigned y = x * 0x82482151u + 0x86bcbf49u;
    y ^= y >> 3;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x5c1be04fu; else y ^= 0x008a756fu;
    y -= x >> 2;
    y *= 0x6d96027du;
    return y ^ (y >> 16);
}
unsigned f51(unsigned x)
{
    unsigned y = x * 0xaa6fab27u + 0x9d15a367u;
    y ^= y >> 9;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x02aa2515u; else y ^= 0xbb3611bdu;
    y -= x >> 2;
    y *= 0xe49b53b3u;
    return y ^ (y >> 16);
}
unsigned f52(unsigned x)
{
    unsigned y = x * 0x899d02adu + 0x2bb2bb75u;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xc1b5a70bu; else y ^= 0x8ef95b7bu;
    y -= x >> 5;
    y *= 0xd62d9d99u;
    return y ^ (y >> 16);
}
unsigned f53(unsigned x)
{
    unsigned y = x * 0x4bac0d63u + 0xe021bef3u;
    y ^= y >> 10;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x197e87b1u; else y ^= 0x0a579629u;
    y -= x >> 4;
    y *= 0xa3c19dafu;
    return y ^ (y >> 16);
}
unsigned f54(unsigned x)
{
    unsigned y = x * 0xc18f9cc9u + 0x369ae161u;
    y ^= y >> 11;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x62a3b487u; else y ^= 0x8658e147u;
    y -= x >> 3;
    y *= 0x8c65bd75u;
    return y ^ (y >> 16);
}
unsigned f55(unsigned x)
{
    unsigned y = x * 0x5026ce5fu + 0x6e1ab23fu;
    y ^= y >> 6;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xdf67470du; else y ^= 0x95e71855u;
    y -= x >> 4;
    y *= 0xa38d726bu;
    return y ^ (y >> 16);
}
unsigned f56(unsigned x)
{
    unsigned y = x * 0x99ad6ba5u + 0x2a7afd0du;
    y ^= y >> 8;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x9485e4c3u; else y ^= 0x38c1b2d3u;
    y -= x >> 1;
    y *= 0x11279e11u;
    return y ^ (y >> 16);
}
unsigned f57(unsigned x)
{
    unsigned y = x * 0xee1f4a1bu + 0xd602a94bu;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xe9b91f29u; else y ^= 0x2c40a441u;
    y -= x >> 3;
    y *= 0x14d7ede7u;
    return y ^ (y >> 16);
}
unsigned f58(unsigned x)
{
    unsigned y = x * 0x6da6ab41u + 0x2ba49a79u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xeebcd3bfu; else y ^= 0x31de3c1fu;
    y -= x >> 6;
    y *= 0x50eb3b6du;
    return y ^ (y >> 16);
}
unsigned f59(unsigned x)
{
    unsigned y = x * 0x7ced9c97u + 0xc8e59017u;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xc46f8c05u; else y ^= 0xef4005edu;
    y -= x >> 2;
    y *= 0x225eec23u;
    return y ^ (y >> 16);
}
unsigned f60(unsigned x)
{
    unsigned y = x * 0x65ea579du + 0x2a2105a5u;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x4265dd7bu; else y ^= 0x9536a92bu;
    y -= x >> 1;
    y *= 0xf2135189u;
    return y ^ (y >> 16);
}
unsigned f61(unsigned x)
{
    unsigned y = x * 0xf07ea1d3u + 0x75a512a3u;
    y ^= y >> 8;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x3008c9a1u; else y ^= 0xb2ecc959u;
    y -= x >> 1;
    y *= 0xa801091fu;
    return y ^ (y >> 16);
}
unsigned f62(unsigned x)
{
    unsigned y = x * 0x15022cb9u + 0xe9dd4a91u;
    y ^= y >> 10;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x7d171df7u; else y ^= 0xf03ce5f7u;
    y -= x >> 2;
    y *= 0x6c095c65u;
    return y ^ (y >> 16);
}
unsigned f63(unsigned x)
{
    unsigned y = x * 0xd78ff5cfu + 0x10849cefu;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x8021d3fdu; else y ^= 0xcde63a85u;
    y -= x >> 3;
    y *= 0xd8b9a0dbu;
    return y ^ (y >> 16);
}
unsigned f64(unsigned x)
{
    unsigned y = x * 0x8daea695u + 0xf496353du;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x925b7133u; else y ^= 0x6c189e83u;
    y -= x >> 3;
    y *= 0x63199801u;
    return y ^ (y >> 16);
}
unsigned f65(unsigned x)
{
    unsigned y = x * 0x78abf48bu + 0xf2755afbu;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x16d26719u; else y ^= 0xa78f6571u;
    y -= x >> 2;
    y *= 0x2f5ccf57u;
    return y ^ (y >> 16);
}
unsigned f66(unsigned x)
{
    unsigned y = x * 0x6dc30131u + 0x418451a9u;
    y ^= y >> 3;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x47ee732fu; else y ^= 0x0b333ecfu;
    y -= x >> 2;
    y *= 0x850f005du;
    return y ^ (y >> 16);
}
unsigned f67(unsigned x)
{
    unsigned y = x * 0x69e5ba07u + 0x7c2238c7u;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xb8c8fef5u; else y ^= 0x0ffb161du;
    y -= x >> 3;
    y *= 0xc6137093u;
    return y ^ (y >> 16);
}
unsigned f68(unsigned x)
{
    unsigned y = x * 0x19c1388du + 0x1ec7ebd5u;
    y ^= y >> 10;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x80b87febu; else y ^= 0x5e83f2dbu;
    y -= x >> 4;
    y *= 0xe28f5179u;
    return y ^ (y >> 16);
}
unsigned f69(unsigned x)
{
    unsigned y = x * 0xbf552243u + 0xa8bbe253u;
    y ^= y >> 10;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x3626d791u; else y ^= 0x2d97d889u;
    y -= x >> 4;
    y *= 0xf097208fu;
    return y ^ (y >> 16);
}
unsigned f70(unsigned x)
{
    unsigned y = x * 0x253608a9u + 0xa8950fc1u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x628ab367u; else y ^= 0xde9ba6a7u;
    y -= x >> 7;
    y *= 0x81370755u;
    return y ^ (y >> 16);
}
unsigned f71(unsigned x)
{
    unsigned y = x * 0xac52c93fu + 0xfc84c39fu;
    y ^= y >> 10;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xa41becedu; else y ^= 0x8c9bf8b5u;
    y -= x >> 6;
    y *= 0xb52e3b4bu;
    return y ^ (y >> 16);
}
unsigned f72(unsigned x)
{
    unsigned y = x * 0xa3d4ed85u + 0xda1f896du;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x729ae9a3u; else y ^= 0xd4710633u;
    y -= x >> 6;
    y *= 0xa2755df1u;
    return y ^ (y >> 16);
}
unsigned f73(unsigned x)
{
    unsigned y = x * 0x33740afbu + 0x3b1d08abu;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x2342fb09u; else y ^= 0x9c3182a1u;
    y -= x >> 6;
    y *= 0x8067dcc7u;
    return y ^ (y >> 16);
}
unsigned f74(unsigned x)
{
    unsigned y = x * 0xdf542321u + 0x0446e4d9u;
    y ^= y >> 4;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x84bfbe9fu; else y ^= 0x7dec7d7fu;
    y -= x >> 2;
    y *= 0xfb28514du;
    return y ^ (y >> 16);
}
unsigned f75(unsigned x)
{
    unsigned y = x * 0x41470377u + 0x118e9d77u;
    y ^= y >> 3;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xeebd7de5u; else y ^= 0xa562424du;
    y -= x >> 1;
    y *= 0x2f97e103u;
    return y ^ (y >> 16);
}
unsigned f76(unsigned x)
{
    unsigned y = x * 0xae08a57du + 0x36026e05u;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x196c8e5bu; else y ^= 0xda34388bu;
    y -= x >> 6;
    y *= 0xd7f89d69u;
    return y ^ (y >> 16);
}
unsigned f77(unsigned x)
{
    unsigned y = x * 0x4dce8eb3u + 0xa0192e03u;
    y ^= y >> 15;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x300fb181u; else y ^= 0x07c3c3b9u;
    y -= x >> 7;
    y *= 0x4e12e3ffu;
    return y ^ (y >> 16);
}
unsigned f78(unsigned x)
{
    unsigned y = x * 0x66423099u + 0xe28d30f1u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x866d74d7u; else y ^= 0x49b82357u;
    y -= x >> 3;
    y *= 0xea75be45u;
    return y ^ (y >> 16);
}
unsigned f79(unsigned x)
{
    unsigned y = x * 0x60be48afu + 0x8fbe264fu;
    y ^= y >> 10;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xd3bc91ddu; else y ^= 0x47e352e5u;
    y -= x >> 3;
    y *= 0x212a41bbu;
    return y ^ (y >> 16);
}
unsigned f80(unsigned x)
{
    unsigned y = x * 0x2a674075u + 0xd151f99du;
    y ^= y >> 11;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x06634e13u; else y ^= 0xedfde9e3u;
    y -= x >> 3;
    y *= 0x3af1efe1u;
    return y ^ (y >> 16);
}
unsigned f81(unsigned x)
{
    unsigned y = x * 0x14768d6bu + 0x1f8cb25bu;
    y ^= y >> 8;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x5aa1daf9u; else y ^= 0x3b71fbd1u;
    y -= x >> 7;
    y *= 0xdee81637u;
    return y ^ (y >> 16);
}
unsigned f82(unsigned x)
{
    unsigned y = x * 0x09d11111u + 0x23975409u;
    y ^= y >> 9;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x8affb60fu; else y ^= 0x752cf82fu;
    y -= x >> 1;
    y *= 0x7b1e2e3du;
    return y ^ (y >> 16);
}
unsigned f83(unsigned x)
{
    unsigned y = x * 0xf3c078e7u + 0x55adbe27u;
    y ^= y >> 12;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x641408d5u; else y ^= 0x5f308a7du;
    y -= x >> 1;
    y *= 0x2b8b3d73u;
    return y ^ (y >> 16);
}
unsigned f84(unsigned x)
{
    unsigned y = x * 0x32679e6du + 0xfbeb8c35u;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xee0108cbu; else y ^= 0xbd5a7a3bu;
    y -= x >> 2;
    y *= 0xb5663559u;
    return y ^ (y >> 16);
}
unsigned f85(unsigned x)
{
    unsigned y = x * 0x4e49e723u + 0x402ff5b3u;
    y ^= y >> 13;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x6cba5771u; else y ^= 0x229b8ae9u;
    y -= x >> 4;
    y *= 0xb9c3536fu;
    return y ^ (y >> 16);
}
unsigned f86(unsigned x)
{
    unsigned y = x * 0x2efda489u + 0x1350ae21u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xdcee6247u; else y ^= 0x7b955c07u;
    y -= x >> 6;
    y *= 0x150c8135u;
    return y ^ (y >> 16);
}
unsigned f87(unsigned x)
{
    unsigned y = x * 0x5fe1741fu + 0xf193c4ffu;
    y ^= y >> 6;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xfe2ac2cdu; else y ^= 0xb5574915u;
    y -= x >> 7;
    y *= 0xa9acb42bu;
    return y ^ (y >> 16);
}
unsigned f88(unsigned x)
{
    unsigned y = x * 0xee6c9f65u + 0x482885cdu;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x9b939e83u; else y ^= 0xd2b24993u;
    y -= x >> 1;
    y *= 0x43064dd1u;
    return y ^ (y >> 16);
}
unsigned f89(unsigned x)
{
    unsigned y = x * 0x66727bdbu + 0xa517580bu;
    y ^= y >> 10;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x4b4606e9u; else y ^= 0xa25bd101u;
    y -= x >> 7;
    y *= 0x028c7ba7u;
    return y ^ (y >> 16);
}
unsigned f90(unsigned x)
{
    unsigned y = x * 0x0f70cb01u + 0xf2e09f39u;
    y ^= y >> 6;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x793d597fu; else y ^= 0x85d7aedfu;
    y -= x >> 3;
    y *= 0x9397972du;
    return y ^ (y >> 16);
}
unsigned f91(unsigned x)
{
    unsigned y = x * 0x02c11a57u + 0x36c29ad7u;
    y ^= y >> 8;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xf5539fc5u; else y ^= 0x44e0eeadu;
    y -= x >> 2;
    y *= 0x634c85e3u;
    return y ^ (y >> 16);
}
unsigned f92(unsigned x)
{
    unsigned y = x * 0xad45235du + 0x8c5e4665u;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x94b4ef3bu; else y ^= 0x32c9b7ebu;
    y -= x >> 1;
    y *= 0x00af1949u;
    return y ^ (y >> 16);
}
unsigned f93(unsigned x)
{
    unsigned y = x * 0xffe62b93u + 0xdb333963u;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x75ddc961u; else y ^= 0xe30a2e19u;
    y -= x >> 2;
    y *= 0xc5b76edfu;
    return y ^ (y >> 16);
}
unsigned f94(unsigned x)
{
    unsigned y = x * 0xa8ff6479u + 0xf22a8751u;
    y ^= y >> 6;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x4afc7bb7u; else y ^= 0xbff650b7u;
    y -= x >> 6;
    y *= 0xad025025u;
    return y ^ (y >> 16);
}
unsigned f95(unsigned x)
{
    unsigned y = x * 0x5d8b4b8fu + 0xc3289fafu;
    y ^= y >> 15;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x694d7fbdu; else y ^= 0xfa52db45u;
    y -= x >> 4;
    y *= 0xf074929bu;
    return y ^ (y >> 16);
}
unsigned f96(unsigned x)
{
    unsigned y = x * 0x2bac0a55u + 0x545e2dfdu;
    y ^= y >> 5;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x6ccadaf3u; else y ^= 0xea412543u;
    y -= x >> 4;
    y *= 0x6be977c1u;
    return y ^ (y >> 16);
}
unsigned f97(unsigned x)
{
    unsigned y = x * 0x38e6d64bu + 0x16cff9bbu;
    y ^= y >> 3;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xb6467ed9u; else y ^= 0x09ba0231u;
    y -= x >> 5;
    y *= 0xf3c40d17u;
    return y ^ (y >> 16);
}
unsigned f98(unsigned x)
{
    unsigned y = x * 0xdd2a50f1u + 0x994dc669u;
    y ^= y >> 15;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x16c7a8efu; else y ^= 0x9e8fa18fu;
    y -= x >> 6;
    y *= 0x89fb8c1du;
    return y ^ (y >> 16);
}
unsigned f99(unsigned x)
{
    unsigned y = x * 0xf077e7c7u + 0x74d03387u;
    y ^= y >> 10;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x4dc342b5u; else y ^= 0xe5ae6eddu;
    y -= x >> 1;
    y *= 0xccfaba53u;
    return y ^ (y >> 16);
}
unsigned f100(unsigned x)
{
    unsigned y = x * 0x0bc8344du + 0xc2f59c95u;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xc88741abu; else y ^= 0x8b14f19bu;
    y -= x >> 2;
    y *= 0xd26a4939u;
    return y ^ (y >> 16);
}
unsigned f101(unsigned x)
{
    unsigned y = x * 0x9e825c03u + 0xe115f913u;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xfff10751u; else y ^= 0x61baad49u;
    y -= x >> 3;
    y *= 0x0cbe364fu;
    return y ^ (y >> 16);
}
unsigned f102(unsigned x)
{
    unsigned y = x * 0xc09e7069u + 0xa225bc81u;
    y ^= y >> 12;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x1646c127u; else y ^= 0x145e0167u;
    y -= x >> 2;
    y *= 0x8d1e2b15u;
    return y ^ (y >> 16);
}
unsigned f103(unsigned x)
{
    unsigned y = x * 0xc64aceffu + 0xcf5fb65fu;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xa1cbc8adu; else y ^= 0xdbf10975u;
    y -= x >> 5;
    y *= 0x1c00dd0bu;
    return y ^ (y >> 16);
}
unsigned f104(unsigned x)
{
    unsigned y = x * 0x7cac8145u + 0xe36df22du;
    y ^= y >> 12;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x11680363u; else y ^= 0x9a1d7cf3u;
    y -= x >> 4;
    y *= 0xf1926db1u;
    return y ^ (y >> 16);
}
unsigned f105(unsigned x)
{
    unsigned y = x * 0xd0129cbbu + 0xb589976bu;
    y ^= y >> 13;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x7f7a42c9u; else y ^= 0xf6178f61u;
    y -= x >> 6;
    y *= 0x7bbdca87u;
    return y ^ (y >> 16);
}
unsigned f106(unsigned x)
{
    unsigned y = x * 0x1ab4a2e1u + 0x41c9c999u;
    y ^= y >> 12;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x43ada45fu; else y ^= 0xb7b7d03fu;
    y -= x >> 4;
    y *= 0x4a710d0du;
    return y ^ (y >> 16);
}
unsigned f107(unsigned x)
{
    unsigned y = x * 0xafd3e137u + 0x51998837u;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xd769f1a5u; else y ^= 0x88940b0du;
    y -= x >> 2;
    y *= 0x1b74dac3u;
    return y ^ (y >> 16);
}
unsigned f108(unsigned x)
{
    unsigned y = x * 0x11d7d13du + 0x6b0c8ec5u;
    y ^= y >> 11;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xd937001bu; else y ^= 0xec8f274bu;
    y -= x >> 2;
    y *= 0xc5eec529u;
    return y ^ (y >> 16);
}
unsigned f109(unsigned x)
{
    unsigned y = x * 0xd2bd7873u + 0x8f8b34c3u;
    y ^= y >> 4;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xda2b1141u; else y ^= 0x9b180879u;
    y -= x >> 7;
    y *= 0xa266a9bfu;
    return y ^ (y >> 16);
}
unsigned f110(unsigned x)
{
    unsigned y = x * 0x14f1c859u + 0xe20d4db1u;
    y ^= y >> 13;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x553c3297u; else y ^= 0xd80f6e17u;
    y -= x >> 6;
    y *= 0xaee71205u;
    return y ^ (y >> 16);
}
unsigned f111(unsigned x)
{
    unsigned y = x * 0x2f6efe6fu + 0xbadc090fu;
    y ^= y >> 11;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x6b0c9d9du; else y ^= 0xef0cd3a5u;
    y -= x >> 4;
    y *= 0x4790937bu;
    return y ^ (y >> 16);
}
unsigned f112(unsigned x)
{
    unsigned y = x * 0xcab50435u + 0xea92d25du;
    y ^= y >> 15;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xed8a17d3u; else y ^= 0xf57a50a3u;
    y -= x >> 1;
    y *= 0x8ab82fa1u;
    return y ^ (y >> 16);
}
unsigned f113(unsigned x)
{
    unsigned y = x * 0x14f4cf2bu + 0x67d7311bu;
    y ^= y >> 9;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x9d7852b9u; else y ^= 0x67bf7891u;
    y -= x >> 6;
    y *= 0x9468b3f7u;
    return y ^ (y >> 16);
}
unsigned f114(unsigned x)
{
    unsigned y = x * 0x1a86c0d1u + 0x4affa8c9u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x68be4bcfu; else y ^= 0x83733aefu;
    y -= x >> 3;
    y *= 0x57df19fdu;
    return y ^ (y >> 16);
}
unsigned f115(unsigned x)
{
    unsigned y = x * 0x148406a7u + 0x40a198e7u;
    y ^= y >> 3;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xab0eac95u; else y ^= 0x5c4cc33du;
    y -= x >> 1;
    y *= 0x2e59e733u;
    return y ^ (y >> 16);
}
unsigned f116(unsigned x)
{
    unsigned y = x * 0x4a1afa2du + 0x6fbe1cf5u;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x1b432a8bu; else y ^= 0x034b58fbu;
    y -= x >> 2;
    y *= 0xe9538d19u;
    return y ^ (y >> 16);
}
unsigned f117(unsigned x)
{
    unsigned y = x * 0x21f680e3u + 0xa205ec73u;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xde82e731u; else y ^= 0x9f4d3fa9u;
    y -= x >> 1;
    y *= 0x82ffc92fu;
    return y ^ (y >> 16);
}
unsigned f118(unsigned x)
{
    unsigned y = x * 0xe7d06c49u + 0x3c6c3ae1u;
    y ^= y >> 9;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x5f0bd007u; else y ^= 0x7c0d96c7u;
    y -= x >> 4;
    y *= 0x1aa404f5u;
    return y ^ (y >> 16);
}
unsigned f119(unsigned x)
{
    unsigned y = x * 0xc706d9dfu + 0xb40097bfu;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xaf36fe8du; else y ^= 0xc84139d5u;
    y -= x >> 7;
    y *= 0xf322b5ebu;
    return y ^ (y >> 16);
}
unsigned f120(unsigned x)
{
    unsigned y = x * 0x3dcc9325u + 0x96c7ce8du;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xa2101843u; else y ^= 0x6d4aa053u;
    y -= x >> 1;
    y *= 0x58d1bd91u;
    return y ^ (y >> 16);
}
unsigned f121(unsigned x)
{
    unsigned y = x * 0x054c6d9bu + 0x6a0bc6cbu;
    y ^= y >> 9;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x0997aea9u; else y ^= 0x0abcbdc1u;
    y -= x >> 2;
    y *= 0xd873c967u;
    return y ^ (y >> 16);
}
unsigned f122(unsigned x)
{
    unsigned y = x * 0xc9d7aac1u + 0x775a63f9u;
    y ^= y >> 15;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xe7889f3fu; else y ^= 0x1da4e19fu;
    y -= x >> 6;
    y *= 0xbbecb2edu;
    return y ^ (y >> 16);
}
unsigned f123(unsigned x)
{
    unsigned y = x * 0x42f75817u + 0x972b6597u;
    y ^= y >> 8;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x80387385u; else y ^= 0xa753976du;
    y -= x >> 6;
    y *= 0x8208dfa3u;
    return y ^ (y >> 16);
}
unsigned f124(unsigned x)
{
    unsigned y = x * 0xf5f8af1du + 0x0be54725u;
    y ^= y >> 7;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x57eac0fbu; else y ^= 0xb11c86abu;
    y -= x >> 1;
    y *= 0xad6fa109u;
    return y ^ (y >> 16);
}
unsigned f125(unsigned x)
{
    unsigned y = x * 0x5e4c7553u + 0x01b92023u;
    y ^= y >> 6;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xe1af8921u; else y ^= 0xc24552d9u;
    y -= x >> 1;
    y *= 0x0398949fu;
    return y ^ (y >> 16);
}
unsigned f126(unsigned x)
{
    unsigned y = x * 0x0dd15c39u + 0x378d8411u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x3ba49977u; else y ^= 0x331b7b77u;
    y -= x >> 7;
    y *= 0xd75c03e5u;
    return y ^ (y >> 16);
}
unsigned f127(unsigned x)
{
    unsigned y = x * 0xc3e1614fu + 0x22f0626fu;
    y ^= y >> 6;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x6f31eb7du; else y ^= 0x2be93c05u;
    y -= x >> 6;
    y *= 0x7376445bu;
    return y ^ (y >> 16);
}
unsigned f128(unsigned x)
{
    unsigned y = x * 0x2cba2e15u + 0x7cc7e6bdu;
    y ^= y >> 12;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x7c9904b3u; else y ^= 0x80416c03u;
    y -= x >> 5;
    y *= 0xd8161781u;
    return y ^ (y >> 16);
}
unsigned f129(unsigned x)
{
    unsigned y = x * 0x2398780bu + 0xfe3a587bu;
    y ^= y >> 15;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xafef5699u; else y ^= 0x66da5ef1u;
    y -= x >> 2;
    y *= 0xf34e0ad7u;
    return y ^ (y >> 16);
}
unsigned f130(unsigned x)
{
    unsigned y = x * 0xa09e60b1u + 0x1d04fb29u;
    y ^= y >> 7;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x8a5b9eafu; else y ^= 0xbbefc44fu;
    y -= x >> 3;
    y *= 0xf700d7ddu;
    return y ^ (y >> 16);
}
unsigned f131(unsigned x)
{
    unsigned y = x * 0x205cd587u + 0x3c39ee47u;
    y ^= y >> 9;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x9d2e4675u; else y ^= 0xf7e3879du;
    y -= x >> 6;
    y *= 0x9fa0c413u;
    return y ^ (y >> 16);
}
unsigned f132(unsigned x)
{
    unsigned y = x * 0xfd97f00du + 0xfa1d0d55u;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x3d2cc36bu; else y ^= 0xbd95b05bu;
    y -= x >> 4;
    y *= 0xd5da00f9u;
    return y ^ (y >> 16);
}
unsigned f133(unsigned x)
{
    unsigned y = x * 0x169e55c3u + 0x7597cfd3u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xa327f711u; else y ^= 0xcbab4209u;
    y -= x >> 1;
    y *= 0x42000c0fu;
    return y ^ (y >> 16);
}
unsigned f134(unsigned x)
{
    unsigned y = x * 0xde4b9829u + 0x857c2941u;
    y ^= y >> 3;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x13b58ee7u; else y ^= 0xa1bc1c27u;
    y -= x >> 3;
    y *= 0xdad60ed5u;
    return y ^ (y >> 16);
}
unsigned f135(unsigned x)
{
    unsigned y = x * 0xd58d94bfu + 0x598e691fu;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xb2a4646du; else y ^= 0x3e1fda35u;
    y -= x >> 3;
    y *= 0x620a3ecbu;
    return y ^ (y >> 16);
}
unsigned f136(unsigned x)
{
    unsigned y = x * 0x0d04d505u + 0xc90e1aedu;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xe783dd23u; else y ^= 0x6ad1b3b3u;
    y -= x >> 3;
    y *= 0xcf7c3d71u;
    return y ^ (y >> 16);
}
unsigned f137(unsigned x)
{
    unsigned y = x * 0xe717ee7bu + 0x1c35e62bu;
    y ^= y >> 5;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x5f564a89u; else y ^= 0x0fa35c21u;
    y -= x >> 5;
    y *= 0x11267847u;
    return y ^ (y >> 16);
}
unsigned f138(unsigned x)
{
    unsigned y = x * 0x9191e2a1u + 0x55ea6e59u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xf4464a1fu; else y ^= 0x5db6e2ffu;
    y -= x >> 5;
    y *= 0xf04288cdu;
    return y ^ (y >> 16);
}
unsigned f139(unsigned x)
{
    unsigned y = x * 0xc2a37ef7u + 0x589032f7u;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0xc6f72565u; else y ^= 0x53f793cdu;
    y -= x >> 3;
    y *= 0x8d009483u;
    return y ^ (y >> 16);
}
unsigned f140(unsigned x)
{
    unsigned y = x * 0xdfdfbcfdu + 0xa4c06f85u;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xcdc831dbu; else y ^= 0x8609d60bu;
    y -= x >> 4;
    y *= 0x68e9ace9u;
    return y ^ (y >> 16);
}
unsigned f141(unsigned x)
{
    unsigned y = x * 0x068b2233u + 0x5254fb83u;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xbd233101u; else y ^= 0x26ea0d39u;
    y -= x >> 3;
    y *= 0x94c52f7fu;
    return y ^ (y >> 16);
}
unsigned f142(unsigned x)
{
    unsigned y = x * 0x23562019u + 0x34032a71u;
    y ^= y >> 12;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xa0adb057u; else y ^= 0x8e3278d7u;
    y -= x >> 4;
    y *= 0xf99925c5u;
    return y ^ (y >> 16);
}
unsigned f143(unsigned x)
{
    unsigned y = x * 0x945a742fu + 0x437dabcfu;
    y ^= y >> 4;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x77f5695du; else y ^= 0xb2c01465u;
    y -= x >> 7;
    y *= 0x0d1da53bu;
    return y ^ (y >> 16);
}
unsigned f144(unsigned x)
{
    unsigned y = x * 0x62f387f5u + 0x6fd56b1du;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xd9efa193u; else y ^= 0xd72e7763u;
    y -= x >> 5;
    y *= 0x40bb2f61u;
    return y ^ (y >> 16);
}
unsigned f145(unsigned x)
{
    unsigned y = x * 0x2bc9d0ebu + 0x21916fdbu;
    y ^= y >> 9;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xb9638a79u; else y ^= 0xd462b551u;
    y -= x >> 7;
    y *= 0x4eec11b7u;
    return y ^ (y >> 16);
}
unsigned f146(unsigned x)
{
    unsigned y = x * 0xfa293091u + 0x2fb5bd89u;
    y ^= y >> 13;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x1117a18fu; else y ^= 0x7c1d3dafu;
    y -= x >> 2;
    y *= 0xe598c5bdu;
    return y ^ (y >> 16);
}
unsigned f147(unsigned x)
{
    unsigned y = x * 0xe07a5467u + 0x06b133a7u;
    y ^= y >> 15;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x315a1055u; else y ^= 0x694abbfdu;
    y -= x >> 3;
    y *= 0x3cc750f3u;
    return y ^ (y >> 16);
}
unsigned f148(unsigned x)
{
    unsigned y = x * 0xa27715edu + 0x55ea6db5u;
    y ^= y >> 11;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xd13c0c4bu; else y ^= 0xad8bf7bbu;
    y -= x >> 7;
    y *= 0x9fb5a4d9u;
    return y ^ (y >> 16);
}
unsigned f149(unsigned x)
{
    unsigned y = x * 0x8671daa3u + 0x2a63a333u;
    y ^= y >> 14;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x949836f1u; else y ^= 0x132cb469u;
    y -= x >> 5;
    y *= 0xfb36feefu;
    return y ^ (y >> 16);
}
unsigned f150(unsigned x)
{
    unsigned y = x * 0x09c7f409u + 0xdcad87a1u;
    y ^= y >> 9;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x9cbbfdc7u; else y ^= 0x90819187u;
    y -= x >> 6;
    y *= 0xd6ec48b5u;
    return y ^ (y >> 16);
}
unsigned f151(unsigned x)
{
    unsigned y = x * 0xf156ff9fu + 0x16212a7fu;
    y ^= y >> 5;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xa44bfa4du; else y ^= 0xfd64ea95u;
    y -= x >> 3;
    y *= 0xe7af77abu;
    return y ^ (y >> 16);
}
unsigned f152(unsigned x)
{
    unsigned y = x * 0xb18d46e5u + 0x5d18d74du;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x47bb5203u; else y ^= 0x8d4ab713u;
    y -= x >> 4;
    y *= 0x5849ed51u;
    return y ^ (y >> 16);
}
unsigned f153(unsigned x)
{
    unsigned y = x * 0xa26d1f5bu + 0x819ff58bu;
    y ^= y >> 5;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x226e1669u; else y ^= 0xf0236a81u;
    y -= x >> 3;
    y *= 0x2a4dd727u;
    return y ^ (y >> 16);
}
unsigned f154(unsigned x)
{
    unsigned y = x * 0x929b4a81u + 0xdbd1e8b9u;
    y ^= y >> 12;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x855ea4ffu; else y ^= 0xba05d45fu;
    y -= x >> 2;
    y *= 0x5baa8eadu;
    return y ^ (y >> 16);
}
unsigned f155(unsigned x)
{
    unsigned y = x * 0x415055d7u + 0x02dff057u;
    y ^= y >> 3;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x6ede0745u; else y ^= 0xbd58002du;
    y -= x >> 7;
    y *= 0xfe53f963u;
    return y ^ (y >> 16);
}
unsigned f156(unsigned x)
{
    unsigned y = x * 0xc1c4faddu + 0x677607e5u;
    y ^= y >> 15;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x43c752bbu; else y ^= 0xccef156bu;
    y -= x >> 6;
    y *= 0xd614e8c9u;
    return y ^ (y >> 16);
}
unsigned f157(unsigned x)
{
    unsigned y = x * 0xfb717f13u + 0x7df6c6e3u;
    y ^= y >> 6;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x493e08e1u; else y ^= 0xd35e3799u;
    y -= x >> 2;
    y *= 0x8d647a5fu;
    return y ^ (y >> 16);
}
unsigned f158(unsigned x)
{
    unsigned y = x * 0x113813f9u + 0xd4c640d1u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x32cf7737u; else y ^= 0xc26c6637u;
    y -= x >> 1;
    y *= 0xd4d677a5u;
    return y ^ (y >> 16);
}
unsigned f159(unsigned x)
{
    unsigned y = x * 0xa652370fu + 0x009be52fu;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xf38f173du; else y ^= 0x81695cc5u;
    y -= x >> 3;
    y *= 0xf97eb61bu;
    return y ^ (y >> 16);
}
unsigned f160(unsigned x)
{
    unsigned y = x * 0x6a9911d5u + 0xa4935f7du;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x9185ee73u; else y ^= 0x22d972c3u;
    y -= x >> 1;
    y *= 0x5d5f7741u;
    return y ^ (y >> 16);
}
unsigned f161(unsigned x)
{
    unsigned y = x * 0x4080d9cbu + 0x7574773bu;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xb18cee59u; else y ^= 0x39b07bb1u;
    y -= x >> 1;
    y *= 0xf1bac897u;
    return y ^ (y >> 16);
}
unsigned f162(unsigned x)
{
    unsigned y = x * 0x5ddf3071u + 0xdf69efe9u;
    y ^= y >> 14;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x1e6a546fu; else y ^= 0x9413a70fu;
    y -= x >> 5;
    y *= 0x0ddee39du;
    return y ^ (y >> 16);
}
unsigned f163(unsigned x)
{
    unsigned y = x * 0x2d548347u + 0x5b1f6907u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x60ca0a35u; else y ^= 0xdd5a605du;
    y -= x >> 3;
    y *= 0xedc58dd3u;
    return y ^ (y >> 16);
}
unsigned f164(unsigned x)
{
    unsigned y = x * 0x20f06bcdu + 0x72fe3e15u;
    y ^= y >> 15;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xc669052bu; else y ^= 0x22c62f1bu;
    y -= x >> 2;
    y *= 0x7a9e78b9u;
    return y ^ (y >> 16);
}
unsigned f165(unsigned x)
{
    unsigned y = x * 0x47690f83u + 0x6b016693u;
    y ^= y >> 3;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xa58ba6d1u; else y ^= 0xde2996c9u;
    y -= x >> 7;
    y *= 0xec1ca1cfu;
    return y ^ (y >> 16);
}
unsigned f166(unsigned x)
{
    unsigned y = x * 0xfbfd7fe9u + 0x5d585601u;
    y ^= y >> 11;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x6e971ca7u; else y ^= 0x6f75f6e7u;
    y -= x >> 4;
    y *= 0x041eb295u;
    return y ^ (y >> 16);
}
unsigned f167(unsigned x)
{
    unsigned y = x * 0xa5db1a7fu + 0xdbd0dbdfu;
    y ^= y >> 10;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xe865c02du; else y ^= 0xc1e86af5u;
    y -= x >> 7;
    y *= 0x4f0a608bu;
    return y ^ (y >> 16);
}
unsigned f168(unsigned x)
{
    unsigned y = x * 0xde9de8c5u + 0xb1c003adu;
    y ^= y >> 12;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xf4ae76e3u; else y ^= 0xab4daa73u;
    y -= x >> 3;
    y *= 0xa1f2cd31u;
    return y ^ (y >> 16);
}
unsigned f169(unsigned x)
{
    unsigned y = x * 0xb044003bu + 0xabe1f4ebu;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x20971249u; else y ^= 0x5394e8e1u;
    y -= x >> 4;
    y *= 0x3461e607u;
    return y ^ (y >> 16);
}
unsigned f170(unsigned x)
{
    unsigned y = x * 0x99abe261u + 0x4368d319u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x4249afdfu; else y ^= 0x10a9b5bfu;
    y -= x >> 7;
    y *= 0xde5cc48du;
    return y ^ (y >> 16);
}
unsigned f171(unsigned x)
{
    unsigned y = x * 0xdd75dcb7u + 0x1f329db7u;
    y ^= y >> 3;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x27251925u; else y ^= 0x8e4cdc8du;
    y -= x >> 1;
    y *= 0x63fb0e43u;
    return y ^ (y >> 16);
}
unsigned f172(unsigned x)
{
    unsigned y = x * 0xf9e068bdu + 0x81de1045u;
    y ^= y >> 14;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x0ee0239bu; else y ^= 0x436444cbu;
    y -= x >> 5;
    y *= 0xfea954a9u;
    return y ^ (y >> 16);
}
unsigned f173(unsigned x)
{
    unsigned y = x * 0x38f78bf3u + 0x5d368243u;
    y ^= y >> 14;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x0eb810c1u; else y ^= 0x0df9d1f9u;
    y -= x >> 5;
    y *= 0xb0ee753fu;
    return y ^ (y >> 16);
}
unsigned f174(unsigned x)
{
    unsigned y = x * 0xbf2f37d9u + 0xd32ec731u;
    y ^= y >> 13;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xac81ee17u; else y ^= 0xc4e14397u;
    y -= x >> 1;
    y *= 0x144bf985u;
    return y ^ (y >> 16);
}
unsigned f175(unsigned x)
{
    unsigned y = x * 0x8b40a9efu + 0xda630e8fu;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xbc36f51du; else y ^= 0x91bd1525u;
    y -= x >> 4;
    y *= 0x699176fbu;
    return y ^ (y >> 16);
}
unsigned f176(unsigned x)
{
    unsigned y = x * 0x2ce2cbb5u + 0x77d9c3ddu;
    y ^= y >> 12;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xfb53eb53u; else y ^= 0x67da5e23u;
    y -= x >> 5;
    y *= 0x72baef21u;
    return y ^ (y >> 16);
}
unsigned f177(unsigned x)
{
    unsigned y = x * 0xc0b592abu + 0xf97b6e9bu;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xbc238239u; else y ^= 0xdc1bb211u;
    y -= x >> 3;
    y *= 0x32322f77u;
    return y ^ (y >> 16);
}
unsigned f178(unsigned x)
{
    unsigned y = x * 0xae786051u + 0xc4799249u;
    y ^= y >> 6;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x5fcbb74fu; else y ^= 0x6feb006fu;
    y -= x >> 1;
    y *= 0xc60b317du;
    return y ^ (y >> 16);
}
unsigned f179(unsigned x)
{
    unsigned y = x * 0xeb636227u + 0x109c8e67u;
    y ^= y >> 13;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x10b63415u; else y ^= 0xfcea74bdu;
    y -= x >> 7;
    y *= 0x66937ab3u;
    return y ^ (y >> 16);
}
unsigned f180(unsigned x)
{
    unsigned y = x * 0xcd3bf1adu + 0x3d307e75u;
    y ^= y >> 9;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x57abae0bu; else y ^= 0xc8dc567bu;
    y -= x >> 4;
    y *= 0xc64c7c99u;
    return y ^ (y >> 16);
}
unsigned f181(unsigned x)
{
    unsigned y = x * 0xfb7bf463u + 0xbe0919f3u;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x74ba46b1u; else y ^= 0xd0f9e929u;
    y -= x >> 3;
    y *= 0xde28f4afu;
    return y ^ (y >> 16);
}
unsigned f182(unsigned x)
{
    unsigned y = x * 0x72a43bc9u + 0xded49461u;
    y ^= y >> 12;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x09beeb87u; else y ^= 0x81b14c47u;
    y -= x >> 4;
    y *= 0x43a54c75u;
    return y ^ (y >> 16);
}
unsigned f183(unsigned x)
{
    unsigned y = x * 0x0a91e55fu + 0x38b57d3fu;
    y ^= y >> 10;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x4f29b60du; else y ^= 0x43825b55u;
    y -= x >> 7;
    y *= 0xaf12f96bu;
    return y ^ (y >> 16);
}
unsigned f184(unsigned x)
{
    unsigned y = x * 0x336ebaa5u + 0xa1dba00du;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xec554bc3u; else y ^= 0x77728dd3u;
    y -= x >> 4;
    y *= 0x072edd11u;
    return y ^ (y >> 16);
}
unsigned f185(unsigned x)
{
    unsigned y = x * 0xd594911bu + 0x0893e44bu;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x53893e29u; else y ^= 0x9d4fd741u;
    y -= x >> 1;
    y *= 0x4bdaa4e7u;
    return y ^ (y >> 16);
}
unsigned f186(unsigned x)
{
    unsigned y = x * 0x1f7baa41u + 0x03072d79u;
    y ^= y >> 10;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x5e7f6abfu; else y ^= 0xdbba871fu;
    y -= x >> 1;
    y *= 0xc4912a6du;
    return y ^ (y >> 16);
}
unsigned f187(unsigned x)
{
    unsigned y = x * 0xc18c1397u + 0x52a03b17u;
    y ^= y >> 13;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x8b045b05u; else y ^= 0xedae28edu;
    y -= x >> 5;
    y *= 0x17edd323u;
    return y ^ (y >> 16);
}
unsigned f188(unsigned x)
{
    unsigned y = x * 0x526a069du + 0x1dd088a5u;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xd00aa47bu; else y ^= 0x0301642bu;
    y -= x >> 4;
    y *= 0x185ef089u;
    return y ^ (y >> 16);
}
unsigned f189(unsigned x)
{
    unsigned y = x * 0x871548d3u + 0xa4ac2da3u;
    y ^= y >> 8;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x424948a1u; else y ^= 0x5914dc59u;
    y -= x >> 3;
    y *= 0x4edb201fu;
    return y ^ (y >> 16);
}
unsigned f190(unsigned x)
{
    unsigned y = x * 0x40f38bb9u + 0xa494bd91u;
    y ^= y >> 3;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xd43d14f7u; else y ^= 0xa6a910f7u;
    y -= x >> 1;
    y *= 0x4f31ab65u;
    return y ^ (y >> 16);
}
unsigned f191(unsigned x)
{
    unsigned y = x * 0x609dcccfu + 0xeceb27efu;
    y ^= y >> 3;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x182502fdu; else y ^= 0xd9933d85u;
    y -= x >> 2;
    y *= 0xda4de7dbu;
    return y ^ (y >> 16);
}
unsigned f192(unsigned x)
{
    unsigned y = x * 0x7f08b595u + 0xc280983du;
    y ^= y >> 5;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x3b519833u; else y ^= 0x86c93983u;
    y -= x >> 1;
    y *= 0x71859701u;
    return y ^ (y >> 16);
}
unsigned f193(unsigned x)
{
    unsigned y = x * 0x575ffb8bu + 0x093e55fbu;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x28df4619u; else y ^= 0xbcfc5871u;
    y -= x >> 4;
    y *= 0x72ca4657u;
    return y ^ (y >> 16);
}
unsigned f194(unsigned x)
{
    unsigned y = x * 0x7aacc031u + 0xb33ca4a9u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x0eb3ca2fu; else y ^= 0x17bb49cfu;
    y -= x >> 2;
    y *= 0xd055af5du;
    return y ^ (y >> 16);
}
unsigned f195(unsigned x)
{
    unsigned y = x * 0x0b1ef107u + 0x1a40a3c7u;
    y ^= y >> 15;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x12568df5u; else y ^= 0xecd2f91du;
    y -= x >> 1;
    y *= 0x27291793u;
    return y ^ (y >> 16);
}
unsigned f196(unsigned x)
{
    unsigned y = x * 0x6791a78du + 0x9c592ed5u;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x0bfc06ebu; else y ^= 0xa7666ddbu;
    y -= x >> 6;
    y *= 0x0e77b079u;
    return y ^ (y >> 16);
}
unsigned f197(unsigned x)
{
    unsigned y = x * 0x10a28943u + 0x8612bd53u;
    y ^= y >> 8;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x4cdc1691u; else y ^= 0xcbf5ab89u;
    y -= x >> 5;
    y *= 0x26d3f78fu;
    return y ^ (y >> 16);
}
unsigned f198(unsigned x)
{
    unsigned y = x * 0x577427a9u + 0xf47a42c1u;
    y ^= y >> 5;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xfaab6a67u; else y ^= 0x264b91a7u;
    y -= x >> 4;
    y *= 0x62b81655u;
    return y ^ (y >> 16);
}
unsigned f199(unsigned x)
{
    unsigned y = x * 0xc2f3603fu + 0x56e70e9fu;
    y ^= y >> 3;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x14cfdbedu; else y ^= 0x360abbb5u;
    y -= x >> 2;
    y *= 0x6ac1424bu;
    return y ^ (y >> 16);
}
unsigned f200(unsigned x)
{
    unsigned y = x * 0x3b37bc85u + 0x8443ac6du;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xf8a7d0a3u; else y ^= 0x80516133u;
    y -= x >> 7;
    y *= 0x8eb61cf1u;
    return y ^ (y >> 16);
}
unsigned f201(unsigned x)
{
    unsigned y = x * 0x2356d1fbu + 0x614dc3abu;
    y ^= y >> 14;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xe0fc9a09u; else y ^= 0xecac35a1u;
    y -= x >> 7;
    y *= 0x993013c7u;
    return y ^ (y >> 16);
}
unsigned f202(unsigned x)
{
    unsigned y = x * 0x48c2a221u + 0xcd04f7d9u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x9977d59fu; else y ^= 0x3150487fu;
    y -= x >> 5;
    y *= 0xc67fc04du;
    return y ^ (y >> 16);
}
unsigned f203(unsigned x)
{
    unsigned y = x * 0x240afa77u + 0x5e40c877u;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x21b3cce5u; else y ^= 0x7e53e54du;
    y -= x >> 4;
    y *= 0x40244803u;
    return y ^ (y >> 16);
}
unsigned f204(unsigned x)
{
    unsigned y = x * 0x0199d47du + 0x61257105u;
    y ^= y >> 11;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x743ed55bu; else y ^= 0x815e738bu;
    y -= x >> 4;
    y *= 0x84edbc69u;
    return y ^ (y >> 16);
}
unsigned f205(unsigned x)
{
    unsigned y = x * 0x79c2b5b3u + 0xe4efc903u;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xc4a9b081u; else y ^= 0x730756b9u;
    y -= x >> 7;
    y *= 0x42a27affu;
    return y ^ (y >> 16);
}
unsigned f206(unsigned x)
{
    unsigned y = x * 0xd63d0f99u + 0x7a5023f1u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x7c78ebd7u; else y ^= 0x94dbce57u;
    y -= x >> 1;
    y *= 0x08bf8d45u;
    return y ^ (y >> 16);
}
unsigned f207(unsigned x)
{
    unsigned y = x * 0xcfe19fafu + 0xf04c314fu;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xb99140ddu; else y ^= 0x4ac3d5e5u;
    y -= x >> 4;
    y *= 0x14ac08bbu;
    return y ^ (y >> 16);
}
unsigned f208(unsigned x)
{
    unsigned y = x * 0x2242cf75u + 0xd95fdc9du;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x4176f513u; else y ^= 0x3c3e04e3u;
    y -= x >> 4;
    y *= 0xf6776ee1u;
    return y ^ (y >> 16);
}
unsigned f209(unsigned x)
{
    unsigned y = x * 0xfb78146bu + 0x5c552d5bu;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x737839f9u; else y ^= 0x99aa6ed1u;
    y -= x >> 7;
    y *= 0x21fb0d37u;
    return y ^ (y >> 16);
}
unsigned f210(unsigned x)
{
    unsigned y = x * 0xfd345011u + 0xbc0b2709u;
    y ^= y >> 15;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xf09a8d0fu; else y ^= 0x2f9c832fu;
    y -= x >> 1;
    y *= 0x5af65d3du;
    return y ^ (y >> 16);
}
unsigned f211(unsigned x)
{
    unsigned y = x * 0x88ff2fe7u + 0x8723a927u;
    y ^= y >> 15;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x22e317d5u; else y ^= 0x4debed7du;
    y -= x >> 6;
    y *= 0x7b7e6473u;
    return y ^ (y >> 16);
}
unsigned f212(unsigned x)
{
    unsigned y = x * 0x1c298d6du + 0x74504f35u;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xb6520fcbu; else y ^= 0x21fc753bu;
    y -= x >> 7;
    y *= 0x0ad81459u;
    return y ^ (y >> 16);
}
unsigned f213(unsigned x)
{
    unsigned y = x * 0xc0d4ce23u + 0x01b650b3u;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x24a91671u; else y ^= 0xeb74dde9u;
    y -= x >> 7;
    y *= 0xa795aa6fu;
    return y ^ (y >> 16);
}
unsigned f214(unsigned x)
{
    unsigned y = x * 0xc0254389u + 0xeda16121u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xd9d49947u; else y ^= 0xd85cc707u;
    y -= x >> 1;
    y *= 0x1a8f1035u;
    return y ^ (y >> 16);
}
unsigned f215(unsigned x)
{
    unsigned y = x * 0xfe778b1fu + 0xfc7d8fffu;
    y ^= y >> 9;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xe19031cdu; else y ^= 0x49598c15u;
    y -= x >> 2;
    y *= 0x310d3b2bu;
    return y ^ (y >> 16);
}
unsigned f216(unsigned x)
{
    unsigned y = x * 0x6d30ee65u + 0x2bd028cdu;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xaf9e0583u; else y ^= 0x30822493u;
    y -= x >> 1;
    y *= 0xeb408cd1u;
    return y ^ (y >> 16);
}
unsigned f217(unsigned x)
{
    unsigned y = x * 0xf682c2dbu + 0xdba7930bu;
    y ^= y >> 7;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x1aa925e9u; else y ^= 0x1d020401u;
    y -= x >> 6;
    y *= 0x50da32a7u;
    return y ^ (y >> 16);
}
unsigned f218(unsigned x)
{
    unsigned y = x * 0xe638ca01u + 0x8fba3239u;
    y ^= y >> 14;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x3eaaf07fu; else y ^= 0xc382f9dfu;
    y -= x >> 3;
    y *= 0x0860862du;
    return y ^ (y >> 16);
}
unsigned f219(unsigned x)
{
    unsigned y = x * 0x476a9157u + 0x1f2c45d7u;
    y ^= y >> 12;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x5e6b6ec5u; else y ^= 0x5f1611adu;
    y -= x >> 1;
    y *= 0xce966ce3u;
    return y ^ (y >> 16);
}
unsigned f220(unsigned x)
{
    unsigned y = x * 0xa9a7d25du + 0x6db4c965u;
    y ^= y >> 9;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x3474b63bu; else y ^= 0x901372ebu;
    y -= x >> 3;
    y *= 0xd20db849u;
    return y ^ (y >> 16);
}
unsigned f221(unsigned x)
{
    unsigned y = x * 0x70f7d293u + 0x8a995463u;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x22914861u; else y ^= 0x56294119u;
    y -= x >> 5;
    y *= 0xf3bc85dfu;
    return y ^ (y >> 16);
}
unsigned f222(unsigned x)
{
    unsigned y = x * 0xeac3c379u + 0x41b8fa51u;
    y ^= y >> 4;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x83ad72b7u; else y ^= 0xd8917bb7u;
    y -= x >> 1;
    y *= 0xb02d9f25u;
    return y ^ (y >> 16);
}
unsigned f223(unsigned x)
{
    unsigned y = x * 0x0e84228fu + 0x389e2aafu;
    y ^= y >> 3;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xbeb3aebdu; else y ^= 0xd326de45u;
    y -= x >> 7;
    y *= 0x2da3d99bu;
    return y ^ (y >> 16);
}
unsigned f224(unsigned x)
{
    unsigned y = x * 0xc3c91955u + 0x8d4f90fdu;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xc9bc01f3u; else y ^= 0x20d0c043u;
    y -= x >> 3;
    y *= 0x4a4876c1u;
    return y ^ (y >> 16);
}
unsigned f225(unsigned x)
{
    unsigned y = x * 0xeff5dd4bu + 0x0657f4bbu;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x43a65dd9u; else y ^= 0xeb7df531u;
    y -= x >> 5;
    y *= 0xba3c8417u;
    return y ^ (y >> 16);
}
unsigned f226(unsigned x)
{
    unsigned y = x * 0x1cc70ff1u + 0x2b3d1969u;
    y ^= y >> 3;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x56f7ffefu; else y ^= 0xf7a6ac8fu;
    y -= x >> 1;
    y *= 0x00253b1du;
    return y ^ (y >> 16);
}
unsigned f227(unsigned x)
{
    unsigned y = x * 0x6d7c1ec7u + 0x825d9e87u;
    y ^= y >> 10;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xeb93d1b5u; else y ^= 0x3d0d51ddu;
    y -= x >> 1;
    y *= 0x7b8b6153u;
    return y ^ (y >> 16);
}
unsigned f228(unsigned x)
{
    unsigned y = x * 0x833ba34du + 0xa4eddf95u;
    y ^= y >> 12;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x75a5c8abu; else y ^= 0xf8366c9bu;
    y -= x >> 6;
    y *= 0x9f25a839u;
    return y ^ (y >> 16);
}
unsigned f229(unsigned x)
{
    unsigned y = x * 0x120ac303u + 0x4b8bd413u;
    y ^= y >> 8;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x9ed94651u; else y ^= 0x87cf8049u;
    y -= x >> 5;
    y *= 0xcde60d4fu;
    return y ^ (y >> 16);
}
unsigned f230(unsigned x)
{
    unsigned y = x * 0xee6f8f69u + 0xd5a1ef81u;
    y ^= y >> 3;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x4bb27827u; else y ^= 0x2efcec67u;
    y -= x >> 5;
    y *= 0x10623a15u;
    return y ^ (y >> 16);
}
unsigned f231(unsigned x)
{
    unsigned y = x * 0x789665ffu + 0x8b91015fu;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xc9a2b7adu; else y ^= 0x2946cc75u;
    y -= x >> 5;
    y *= 0xfceee40bu;
    return y ^ (y >> 16);
}
unsigned f232(unsigned x)
{
    unsigned y = x * 0x2c925045u + 0xe759152du;
    y ^= y >> 9;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x732fea63u; else y ^= 0xce9cd7f3u;
    y -= x >> 6;
    y *= 0x7b862cb1u;
    return y ^ (y >> 16);
}
unsigned f233(unsigned x)
{
    unsigned y = x * 0xf81063bbu + 0xf939526bu;
    y ^= y >> 13;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x7e46e1c9u; else y ^= 0xc5a94261u;
    y -= x >> 7;
    y *= 0xb3510187u;
    return y ^ (y >> 16);
}
unsigned f234(unsigned x)
{
    unsigned y = x * 0x749621e1u + 0x757edc99u;
    y ^= y >> 10;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x2590bb5fu; else y ^= 0xe06a9b3fu;
    y -= x >> 3;
    y *= 0x1a6b7c0du;
    return y ^ (y >> 16);
}
unsigned f235(unsigned x)
{
    unsigned y = x * 0x7a22d837u + 0x8e7ab337u;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xa06340a5u; else y ^= 0x2accae0du;
    y -= x >> 1;
    y *= 0x813c41c3u;
    return y ^ (y >> 16);
}
unsigned f236(unsigned x)
{
    unsigned y = x * 0x58cc003du + 0x615691c5u;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x95a4471bu; else y ^= 0x5cb8624bu;
    y -= x >> 7;
    y *= 0xb976e429u;
    return y ^ (y >> 16);
}
unsigned f237(unsigned x)
{
    unsigned y = x * 0x98ac9f73u + 0xde40cfc3u;
    y ^= y >> 7;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x94b81041u; else y ^= 0x38d29b79u;
    y -= x >> 7;
    y *= 0x55a140bfu;
    return y ^ (y >> 16);
}
unsigned f238(unsigned x)
{
    unsigned y = x * 0x163fa759u + 0xa42740b1u;
    y ^= y >> 9;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xd452a997u; else y ^= 0xd6e21917u;
    y -= x >> 6;
    y *= 0xa0b3e105u;
    return y ^ (y >> 16);
}
unsigned f239(unsigned x)
{
    unsigned y = x * 0xddfd556fu + 0xb5f9140fu;
    y ^= y >> 8;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xb1c44c9du; else y ^= 0x5c9456a5u;
    y -= x >> 4;
    y *= 0x862d5a7bu;
    return y ^ (y >> 16);
}
unsigned f240(unsigned x)
{
    unsigned y = x * 0xfcd39335u + 0x2b27b55du;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x5c18bed3u; else y ^= 0xa9196ba3u;
    y -= x >> 5;
    y *= 0x61b0aea1u;
    return y ^ (y >> 16);
}
unsigned f241(unsigned x)
{
    unsigned y = x * 0xc3d1562bu + 0x76deac1bu;
    y ^= y >> 11;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x6d21b1b9u; else y ^= 0xe7ceeb91u;
    y -= x >> 1;
    y *= 0xc206aaf7u;
    return y ^ (y >> 16);
}
unsigned f242(unsigned x)
{
    unsigned y = x * 0x6c1cffd1u + 0x892a7bc9u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x1f4422cfu; else y ^= 0x4bf1c5efu;
    y -= x >> 1;
    y *= 0xc61a48fdu;
    return y ^ (y >> 16);
}
unsigned f243(unsigned x)
{
    unsigned y = x * 0xcd0dbda7u + 0x530683e7u;
    y ^= y >> 14;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x01a0bb95u; else y ^= 0x530f263du;
    y -= x >> 2;
    y *= 0x0b480e33u;
    return y ^ (y >> 16);
}
unsigned f244(unsigned x)
{
    unsigned y = x * 0xa0ffe92du + 0x0a09dff5u;
    y ^= y >> 11;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xb4ef318bu; else y ^= 0x45ac53fbu;
    y -= x >> 5;
    y *= 0xdb186c19u;
    return y ^ (y >> 16);
}
unsigned f245(unsigned x)
{
    unsigned y = x * 0xd63c67e3u + 0x5a2b4773u;
    y ^= y >> 6;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x0a24a631u; else y ^= 0x355d92a9u;
    y -= x >> 1;
    y *= 0x933d202fu;
    return y ^ (y >> 16);
}
unsigned f246(unsigned x)
{
    unsigned y = x * 0x500b0b49u + 0x73d3ede1u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x00bd0707u; else y ^= 0xdd4401c7u;
    y -= x >> 5;
    y *= 0xd56993f5u;
    return y ^ (y >> 16);
}
unsigned f247(unsigned x)
{
    unsigned y = x * 0x78c7f0dfu + 0x023962bfu;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x4d3f6d8du; else y ^= 0x7daa7cd5u;
    y -= x >> 6;
    y *= 0x155e3cebu;
    return y ^ (y >> 16);
}
unsigned f248(unsigned x)
{
    unsigned y = x * 0xc893e225u + 0x81b6718du;
    y ^= y >> 15;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x71557f43u; else y ^= 0x7d397b53u;
    y -= x >> 6;
    y *= 0x4a3efc91u;
    return y ^ (y >> 16);
}
unsigned f249(unsigned x)
{
    unsigned y = x * 0x1cf7b49bu + 0x979b01cbu;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xb58dcda9u; else y ^= 0x39f9f0c1u;
    y -= x >> 7;
    y *= 0x0d0c8067u;
    return y ^ (y >> 16);
}
unsigned f250(unsigned x)
{
    unsigned y = x * 0x1c92a9c1u + 0xe4aaf6f9u;
    y ^= y >> 12;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xb1a1363fu; else y ^= 0x721f2c9fu;
    y -= x >> 6;
    y *= 0xf8d8a1edu;
    return y ^ (y >> 16);
}
unsigned f251(unsigned x)
{
    unsigned y = x * 0x16abcf17u + 0xc1441097u;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x32d34285u; else y ^= 0xf84fba6du;
    y -= x >> 7;
    y *= 0xe20dc6a3u;
    return y ^ (y >> 16);
}
unsigned f252(unsigned x)
{
    unsigned y = x * 0x893e5e1du + 0x55e2ca25u;
    y ^= y >> 12;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x68c587fbu; else y ^= 0x70e541abu;
    y -= x >> 6;
    y *= 0x20e14009u;
    return y ^ (y >> 16);
}
unsigned f253(unsigned x)
{
    unsigned y = x * 0xe8d91c53u + 0x047e3b23u;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xffd60821u; else y ^= 0x8d5b65d9u;
    y -= x >> 2;
    y *= 0xe7c8ab9fu;
    return y ^ (y >> 16);
}
unsigned f254(unsigned x)
{
    unsigned y = x * 0x1c68bb39u + 0x06f2f711u;
    y ^= y >> 11;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x64e09077u; else y ^= 0x10e5a677u;
    y -= x >> 2;
    y *= 0x218a52e5u;
    return y ^ (y >> 16);
}
unsigned f255(unsigned x)
{
    unsigned y = x * 0x8bc5384fu + 0xf474ed6fu;
    y ^= y >> 7;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x88fb1a7du; else y ^= 0xcce43f05u;
    y -= x >> 2;
    y *= 0xcb408b5bu;
    return y ^ (y >> 16);
}
unsigned f256(unsigned x)
{
    unsigned y = x * 0x529a3d15u + 0x7bc049bdu;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x4c852bb3u; else y ^= 0x25b00703u;
    y -= x >> 4;
    y *= 0xdd681681u;
    return y ^ (y >> 16);
}
unsigned f257(unsigned x)
{
    unsigned y = x * 0x52027f0bu + 0x7981537bu;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xefa23599u; else y ^= 0x7ff551f1u;
    y -= x >> 3;
    y *= 0xcbd181d7u;
    return y ^ (y >> 16);
}
unsigned f258(unsigned x)
{
    unsigned y = x * 0x29ee1fb1u + 0x9a2b4e29u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xb2f6f5afu; else y ^= 0xa495cf4fu;
    y -= x >> 1;
    y *= 0x1f0d86ddu;
    return y ^ (y >> 16);
}
unsigned f259(unsigned x)
{
    unsigned y = x * 0xc82c0c87u + 0x5c365947u;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xe641d575u; else y ^= 0xa4c96a9du;
    y -= x >> 2;
    y *= 0xdaac6b13u;
    return y ^ (y >> 16);
}
unsigned f260(unsigned x)
{
    unsigned y = x * 0xe5ae5f0du + 0x7b7c5055u;
    y ^= y >> 6;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x2b264a6bu; else y ^= 0x81f62b5bu;
    y -= x >> 7;
    y *= 0xfa685ff9u;
    return y ^ (y >> 16);
}
unsigned f261(unsigned x)
{
    unsigned y = x * 0xab61bcc3u + 0x002caad3u;
    y ^= y >> 15;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x61433611u; else y ^= 0xc4771509u;
    y -= x >> 3;
    y *= 0x7d12e30fu;
    return y ^ (y >> 16);
}
unsigned f262(unsigned x)
{
    unsigned y = x * 0x7eafb729u + 0x4b8f5c41u;
    y ^= y >> 15;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xb56c45e7u; else y ^= 0xb24a0727u;
    y -= x >> 1;
    y *= 0xe6dd1dd5u;
    return y ^ (y >> 16);
}
unsigned f263(unsigned x)
{
    unsigned y = x * 0xd2842bbfu + 0xfa8eb41fu;
    y ^= y >> 10;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x589e536du; else y ^= 0xea5c9d35u;
    y -= x >> 2;
    y *= 0x0d5345cbu;
    return y ^ (y >> 16);
}
unsigned f264(unsigned x)
{
    unsigned y = x * 0x7c6da405u + 0x41c03dedu;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xa406c423u; else y ^= 0x3af00eb3u;
    y -= x >> 1;
    y *= 0x0e22fc71u;
    return y ^ (y >> 16);
}
unsigned f265(unsigned x)
{
    unsigned y = x * 0xa630b57bu + 0xf064a12bu;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x9635e989u; else y ^= 0x894c0f21u;
    y -= x >> 6;
    y *= 0xb684af47u;
    return y ^ (y >> 16);
}
unsigned f266(unsigned x)
{
    unsigned y = x * 0xb2e661a1u + 0x7f968159u;
    y ^= y >> 4;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xd254611fu; else y ^= 0xfeb8adffu;
    y -= x >> 7;
    y *= 0x0bdff7cdu;
    return y ^ (y >> 16);
}
unsigned f267(unsigned x)
{
    unsigned y = x * 0x837d75f7u + 0xe8a05df7u;
    y ^= y >> 8;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x4cf37465u; else y ^= 0x5a7736cdu;
    y -= x >> 2;
    y *= 0x4702fb83u;
    return y ^ (y >> 16);
}
unsigned f268(unsigned x)
{
    unsigned y = x * 0x2136ebfdu + 0x61317285u;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xcad078dbu; else y ^= 0xb232110bu;
    y -= x >> 1;
    y *= 0x1a04cbe9u;
    return y ^ (y >> 16);
}
unsigned f269(unsigned x)
{
    unsigned y = x * 0x25754933u + 0xfde99683u;
    y ^= y >> 13;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xf4a33001u; else y ^= 0x021ba039u;
    y -= x >> 7;
    y *= 0xb5aac67fu;
    return y ^ (y >> 16);
}
unsigned f270(unsigned x)
{
    unsigned y = x * 0xecf6ff19u + 0x8b741d71u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x37cf2757u; else y ^= 0x23b423d7u;
    y -= x >> 4;
    y *= 0x65e8f4c5u;
    return y ^ (y >> 16);
}
unsigned f271(unsigned x)
{
    unsigned y = x * 0xf153cb2fu + 0x1c29b6cfu;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xa690185du; else y ^= 0x05ee9765u;
    y -= x >> 4;
    y *= 0xf5d56c3bu;
    return y ^ (y >> 16);
}
unsigned f272(unsigned x)
{
    unsigned y = x * 0x365516f5u + 0xc3f14e1du;
    y ^= y >> 3;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xbaf94893u; else y ^= 0xc32c9263u;
    y -= x >> 5;
    y *= 0x0a26ae61u;
    return y ^ (y >> 16);
}
unsigned f273(unsigned x)
{
    unsigned y = x * 0xc18157ebu + 0x35d7eadbu;
    y ^= y >> 7;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xf6dfe979u; else y ^= 0x61492851u;
    y -= x >> 6;
    y *= 0x761508b7u;
    return y ^ (y >> 16);
}
unsigned f274(unsigned x)
{
    unsigned y = x * 0x40f26f91u + 0x5e979089u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x0788788fu; else y ^= 0x15aac8afu;
    y -= x >> 1;
    y *= 0xe936f4bdu;
    return y ^ (y >> 16);
}
unsigned f275(unsigned x)
{
    unsigned y = x * 0x8b4f0b67u + 0x1d051ea7u;
    y ^= y >> 13;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x06af1f55u; else y ^= 0xc3141efdu;
    y -= x >> 7;
    y *= 0x65b077f3u;
    return y ^ (y >> 16);
}
unsigned f276(unsigned x)
{
    unsigned y = x * 0x2d7f04edu + 0xcd1d30b5u;
    y ^= y >> 10;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xdb43134bu; else y ^= 0x80abf2bbu;
    y -= x >> 3;
    y *= 0x64cd83d9u;
    return y ^ (y >> 16);
}
unsigned f277(unsigned x)
{
    unsigned y = x * 0xfb72c1a3u + 0xec27fe33u;
    y ^= y >> 8;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x4aecf5f1u; else y ^= 0x41740769u;
    y -= x >> 3;
    y *= 0x9cdf55efu;
    return y ^ (y >> 16);
}
unsigned f278(unsigned x)
{
    unsigned y = x * 0x40159309u + 0x9c2c3aa1u;
    y ^= y >> 9;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x323834c7u; else y ^= 0x9926fc87u;
    y -= x >> 7;
    y *= 0xadf4d7b5u;
    return y ^ (y >> 16);
}
unsigned f279(unsigned x)
{
    unsigned y = x * 0xe543169fu + 0xaaa8f57fu;
    y ^= y >> 12;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x43f7694du; else y ^= 0x0f352d95u;
    y -= x >> 6;
    y *= 0xc3c5feabu;
    return y ^ (y >> 16);
}
unsigned f280(unsigned x)
{
    unsigned y = x * 0x6f5795e5u + 0xea4e7a4du;
    y ^= y >> 3;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xd13bb903u; else y ^= 0xe2589213u;
    y -= x >> 6;
    y *= 0x29ea2c51u;
    return y ^ (y >> 16);
}
unsigned f281(unsigned x)
{
    unsigned y = x * 0x20b3665bu + 0x992e308bu;
    y ^= y >> 4;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x21f73569u; else y ^= 0x7ef79d81u;
    y -= x >> 1;
    y *= 0x14318e27u;
    return y ^ (y >> 16);
}
unsigned f282(unsigned x)
{
    unsigned y = x * 0xb8494981u + 0x24997bb9u;
    y ^= y >> 12;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x03223bffu; else y ^= 0xa84f1f5fu;
    y -= x >> 1;
    y *= 0x27b97dadu;
    return y ^ (y >> 16);
}
unsigned f283(unsigned x)
{
    unsigned y = x * 0x330fccd7u + 0x51a79b57u;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x11fbd645u; else y ^= 0x601b232du;
    y -= x >> 5;
    y *= 0xd213e063u;
    return y ^ (y >> 16);
}
unsigned f284(unsigned x)
{
    unsigned y = x * 0x72eda9ddu + 0x951a8ae5u;
    y ^= y >> 15;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x24bd19bbu; else y ^= 0x6236d06bu;
    y -= x >> 5;
    y *= 0xe29987c9u;
    return y ^ (y >> 16);
}
unsigned f285(unsigned x)
{
    unsigned y = x * 0xde792613u + 0xa71ae1e3u;
    y ^= y >> 13;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xafd787e1u; else y ^= 0x816b4a99u;
    y -= x >> 3;
    y *= 0x56bf915fu;
    return y ^ (y >> 16);
}
unsigned f286(unsigned x)
{
    unsigned y = x * 0xa3a272f9u + 0x0f02b3d1u;
    y ^= y >> 12;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x5b966e37u; else y ^= 0xc8659137u;
    y -= x >> 3;
    y *= 0x8d07c6a5u;
    return y ^ (y >> 16);
}
unsigned f287(unsigned x)
{
    unsigned y = x * 0x74210e0fu + 0xf12f702fu;
    y ^= y >> 8;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xd8bb463du; else y ^= 0xe58b5fc5u;
    y -= x >> 6;
    y *= 0x4ae3fd1bu;
    return y ^ (y >> 16);
}
unsigned f288(unsigned x)
{
    unsigned y = x * 0x053c20d5u + 0xc492c27du;
    y ^= y >> 9;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x936d1573u; else y ^= 0x8a270dc3u;
    y -= x >> 6;
    y *= 0xe0a47641u;
    return y ^ (y >> 16);
}
unsigned f289(unsigned x)
{
    unsigned y = x * 0x8545e0cbu + 0x2f7a723bu;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xda92cd59u; else y ^= 0xf5226eb1u;
    y -= x >> 1;
    y *= 0x6b493f97u;
    return y ^ (y >> 16);
}
unsigned f290(unsigned x)
{
    unsigned y = x * 0x47e1ef71u + 0x12c742e9u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x9e70ab6fu; else y ^= 0x4f48b20fu;
    y -= x >> 4;
    y *= 0x6ece929du;
    return y ^ (y >> 16);
}
unsigned f291(unsigned x)
{
    unsigned y = x * 0x4eeeba47u + 0x308ad407u;
    y ^= y >> 7;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xbc209935u; else y ^= 0xbac7435du;
    y -= x >> 4;
    y *= 0xf44c34d3u;
    return y ^ (y >> 16);
}
unsigned f292(unsigned x)
{
    unsigned y = x * 0xc0a9dacdu + 0xcec48115u;
    y ^= y >> 12;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x143d8c2bu; else y ^= 0x7165aa1bu;
    y -= x >> 5;
    y *= 0xadffd7b9u;
    return y ^ (y >> 16);
}
unsigned f293(unsigned x)
{
    unsigned y = x * 0xfc677683u + 0xa8b54193u;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x19d9e5d1u; else y ^= 0xf4ac69c9u;
    y -= x >> 4;
    y *= 0x901a78cfu;
    return y ^ (y >> 16);
}
unsigned f294(unsigned x)
{
    unsigned y = x * 0x85f49ee9u + 0x61028901u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x4b98d3a7u; else y ^= 0x98f2e1e7u;
    y -= x >> 3;
    y *= 0x7fe8c195u;
    return y ^ (y >> 16);
}
unsigned f295(unsigned x)
{
    unsigned y = x * 0x9c7cb17fu + 0xe4a026dfu;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xd382af2du; else y ^= 0x880c2df5u;
    y -= x >> 1;
    y *= 0x63ae678bu;
    return y ^ (y >> 16);
}
unsigned f296(unsigned x)
{
    unsigned y = x * 0xb489b7c5u + 0xba3926adu;
    y ^= y >> 14;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x8aec5de3u; else y ^= 0x2a0b0573u;
    y -= x >> 6;
    y *= 0xac4c8c31u;
    return y ^ (y >> 16);
}
unsigned f297(unsigned x)
{
    unsigned y = x * 0x6577c73bu + 0x838fafebu;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x8689b149u; else y ^= 0xa2549be1u;
    y -= x >> 1;
    y *= 0x968b1d07u;
    return y ^ (y >> 16);
}
unsigned f298(unsigned x)
{
    unsigned y = x * 0x59736161u + 0xee0be619u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x4b82c6dfu; else y ^= 0x2cfa80bfu;
    y -= x >> 3;
    y *= 0x8c9d338du;
    return y ^ (y >> 16);
}
unsigned f299(unsigned x)
{
    unsigned y = x * 0xa3dad3b7u + 0x6571c8b7u;
    y ^= y >> 12;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x91246825u; else y ^= 0x94137f8du;
    y -= x >> 4;
    y *= 0x71387543u;
    return y ^ (y >> 16);
}
unsigned f300(unsigned x)
{
    unsigned y = x * 0x3c9a97bdu + 0xff761345u;
    y ^= y >> 12;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x2b836a9bu; else y ^= 0x1e8b7fcbu;
    y -= x >> 4;
    y *= 0xe45773a9u;
    return y ^ (y >> 16);
}
unsigned f301(unsigned x)
{
    unsigned y = x * 0x6fdcb2f3u + 0xb8aa1d43u;
    y ^= y >> 10;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x1a2b0fc1u; else y ^= 0x31a264f9u;
    y -= x >> 1;
    y *= 0xee7f0c3fu;
    return y ^ (y >> 16);
}
unsigned f302(unsigned x)
{
    unsigned y = x * 0x882316d9u + 0x2af6ba31u;
    y ^= y >> 7;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xeaae6517u; else y ^= 0xd411ee97u;
    y -= x >> 7;
    y *= 0xa21ec885u;
    return y ^ (y >> 16);
}
unsigned f303(unsigned x)
{
    unsigned y = x * 0x05a500efu + 0xd39e198fu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x59b4a41du; else y ^= 0x45929825u;
    y -= x >> 7;
    y *= 0x5b643dfbu;
    return y ^ (y >> 16);
}
unsigned f304(unsigned x)
{
    unsigned y = x * 0x08875ab5u + 0xba7ca6ddu;
    y ^= y >> 8;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x8dd89253u; else y ^= 0x5f377923u;
    y -= x >> 6;
    y *= 0x05996e21u;
    return y ^ (y >> 16);
}
unsigned f305(unsigned x)
{
    unsigned y = x * 0x5c4819abu + 0x4600e99bu;
    y ^= y >> 7;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x1e72e139u; else y ^= 0x60d92511u;
    y -= x >> 5;
    y *= 0x61e62677u;
    return y ^ (y >> 16);
}
unsigned f306(unsigned x)
{
    unsigned y = x * 0x81749f51u + 0x2f126549u;
    y ^= y >> 13;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x85278e4fu; else y ^= 0x9d878b6fu;
    y -= x >> 4;
    y *= 0x660c607du;
    return y ^ (y >> 16);
}
unsigned f307(unsigned x)
{
    unsigned y = x * 0x57831927u + 0x4ddf7967u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x4bce4315u; else y ^= 0x14bad7bdu;
    y -= x >> 3;
    y *= 0x9a77a1b3u;
    return y ^ (y >> 16);
}
unsigned f308(unsigned x)
{
    unsigned y = x * 0x5366e0adu + 0x4c4a4175u;
    y ^= y >> 6;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x710db50bu; else y ^= 0xdfbb517bu;
    y -= x >> 2;
    y *= 0x95b75b99u;
    return y ^ (y >> 16);
}
unsigned f309(unsigned x)
{
    unsigned y = x * 0xb037db63u + 0x9c6c74f3u;
    y ^= y >> 6;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xccc205b1u; else y ^= 0x62783c29u;
    y -= x >> 6;
    y *= 0x803c4bafu;
    return y ^ (y >> 16);
}
unsigned f310(unsigned x)
{
    unsigned y = x * 0x6e04dac9u + 0x516a4761u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xe2062287u; else y ^= 0xd4c5b747u;
    y -= x >> 6;
    y *= 0x9df0db75u;
    return y ^ (y >> 16);
}
unsigned f311(unsigned x)
{
    unsigned y = x * 0x6fa8fc5fu + 0x168c483fu;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x3778250du; else y ^= 0xecb99e55u;
    y -= x >> 5;
    y *= 0x6404806bu;
    return y ^ (y >> 16);
}
unsigned f312(unsigned x)
{
    unsigned y = x * 0x4b3c09a5u + 0x6c58430du;
    y ^= y >> 13;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x2f10b2c3u; else y ^= 0xa49f68d3u;
    y -= x >> 7;
    y *= 0x50021c11u;
    return y ^ (y >> 16);
}
unsigned f313(unsigned x)
{
    unsigned y = x * 0x9975d81bu + 0xfd211f4bu;
    y ^= y >> 5;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x1da55d29u; else y ^= 0x36bb0a41u;
    y -= x >> 5;
    y *= 0xba095be7u;
    return y ^ (y >> 16);
}
unsigned f314(unsigned x)
{
    unsigned y = x * 0x6f1ca941u + 0x3245c079u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x3eee01bfu; else y ^= 0xe6d2d21fu;
    y -= x >> 2;
    y *= 0xe6c3196du;
    return y ^ (y >> 16);
}
unsigned f315(unsigned x)
{
    unsigned y = x * 0x60568a97u + 0xa916e617u;
    y ^= y >> 6;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xc5a52a05u; else y ^= 0xfd384bedu;
    y -= x >> 6;
    y *= 0xde68ba23u;
    return y ^ (y >> 16);
}
unsigned f316(unsigned x)
{
    unsigned y = x * 0xa875b59du + 0xaa1c0ba5u;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xe01b6b7bu; else y ^= 0xe0c81f2bu;
    y -= x >> 6;
    y *= 0xb4f68f89u;
    return y ^ (y >> 16);
}
unsigned f317(unsigned x)
{
    unsigned y = x * 0x0197efd3u + 0xc72f48a3u;
    y ^= y >> 3;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xc855c7a1u; else y ^= 0x7518ef59u;
    y -= x >> 7;
    y *= 0x2c61371fu;
    return y ^ (y >> 16);
}
unsigned f318(unsigned x)
{
    unsigned y = x * 0x0e30eab9u + 0x34a83091u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x0b8f0bf7u; else y ^= 0x37d13bf7u;
    y -= x >> 7;
    y *= 0x9c65fa65u;
    return y ^ (y >> 16);
}
unsigned f319(unsigned x)
{
    unsigned y = x * 0x2357a3cfu + 0xbf8db2efu;
    y ^= y >> 13;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xcfb431fdu; else y ^= 0xfbdc4085u;
    y -= x >> 6;
    y *= 0x044e2edbu;
    return y ^ (y >> 16);
}
unsigned f320(unsigned x)
{
    unsigned y = x * 0x756ec495u + 0x5e86fb3du;
    y ^= y >> 10;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x2e33bf33u; else y ^= 0x02f5d483u;
    y -= x >> 1;
    y *= 0xc9bd9601u;
    return y ^ (y >> 16);
}
unsigned f321(unsigned x)
{
    unsigned y = x * 0x5180028bu + 0xb50350fbu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x72382519u; else y ^= 0x85c54b71u;
    y -= x >> 4;
    y *= 0x1c63bd57u;
    return y ^ (y >> 16);
}
unsigned f322(unsigned x)
{
    unsigned y = x * 0xdc627f31u + 0x67d0f7a9u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x5525212fu; else y ^= 0xe87f54cfu;
    y -= x >> 4;
    y *= 0xf1285e5du;
    return y ^ (y >> 16);
}
unsigned f323(unsigned x)
{
    unsigned y = x * 0xf5842807u + 0x481b0ec7u;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xe6f01cf5u; else y ^= 0xd5c6dc1du;
    y -= x >> 5;
    y *= 0x382abe93u;
    return y ^ (y >> 16);
}
unsigned f324(unsigned x)
{
    unsigned y = x * 0x05ee168du + 0x0d8671d5u;
    y ^= y >> 10;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xd8ab8debu; else y ^= 0xb344e8dbu;
    y -= x >> 2;
    y *= 0x07ac0f79u;
    return y ^ (y >> 16);
}
unsigned f325(unsigned x)
{
    unsigned y = x * 0xe4dbf043u + 0x09e59853u;
    y ^= y >> 11;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x0e5d5591u; else y ^= 0x4b2f7e89u;
    y -= x >> 2;
    y *= 0x22bcce8fu;
    return y ^ (y >> 16);
}
unsigned f326(unsigned x)
{
    unsigned y = x * 0x41fe46a9u + 0xe0bb75c1u;
    y ^= y >> 7;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xe1f82167u; else y ^= 0x8bb77ca7u;
    y -= x >> 3;
    y *= 0x35452555u;
    return y ^ (y >> 16);
}
unsigned f327(unsigned x)
{
    unsigned y = x * 0x623ff73fu + 0x4a85599fu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x0c0fcaedu; else y ^= 0xd1157eb5u;
    y -= x >> 1;
    y *= 0x87c0494bu;
    return y ^ (y >> 16);
}
unsigned f328(unsigned x)
{
    unsigned y = x * 0x1ea68b85u + 0x3783cf6du;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xe7a0b7a3u; else y ^= 0xc0adbc33u;
    y -= x >> 6;
    y *= 0x7bc2dbf1u;
    return y ^ (y >> 16);
}
unsigned f329(unsigned x)
{
    unsigned y = x * 0x2da598fbu + 0xaf7a7eabu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x6d023909u; else y ^= 0x3b82e8a1u;
    y -= x >> 4;
    y *= 0x07244ac7u;
    return y ^ (y >> 16);
}
unsigned f330(unsigned x)
{
    unsigned y = x * 0x7dfd2121u + 0x839f0ad9u;
    y ^= y >> 14;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xfcdbec9fu; else y ^= 0xcbf0137fu;
    y -= x >> 2;
    y *= 0x4e632f4du;
    return y ^ (y >> 16);
}
unsigned f331(unsigned x)
{
    unsigned y = x * 0xfefaf177u + 0xbdaef377u;
    y ^= y >> 7;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x96b61be5u; else y ^= 0x1e61884du;
    y -= x >> 1;
    y *= 0x9f9caf03u;
    return y ^ (y >> 16);
}
unsigned f332(unsigned x)
{
    unsigned y = x * 0x4cb7037du + 0x9ae47405u;
    y ^= y >> 5;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x8f7d1c5bu; else y ^= 0xfe84ae8bu;
    y -= x >> 5;
    y *= 0x162edb69u;
    return y ^ (y >> 16);
}
unsigned f333(unsigned x)
{
    unsigned y = x * 0x87a2dcb3u + 0x43426403u;
    y ^= y >> 12;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xfb0faf81u; else y ^= 0xea26e9b9u;
    y -= x >> 6;
    y *= 0x4bde11ffu;
    return y ^ (y >> 16);
}
unsigned f334(unsigned x)
{
    unsigned y = x * 0xd583ee99u + 0x3d6f16f1u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xf0b062d7u; else y ^= 0x00bb7957u;
    y -= x >> 4;
    y *= 0x5f155c45u;
    return y ^ (y >> 16);
}
unsigned f335(unsigned x)
{
    unsigned y = x * 0xd6b0f6afu + 0x4d163c4fu;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x4cf1efddu; else y ^= 0xda4058e5u;
    y -= x >> 4;
    y *= 0x6e99cfbbu;
    return y ^ (y >> 16);
}
unsigned f336(unsigned x)
{
    unsigned y = x * 0x6d2a5e75u + 0xe589bf9du;
    y ^= y >> 11;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xc4769c13u; else y ^= 0x11fa1fe3u;
    y -= x >> 3;
    y *= 0x29c8ede1u;
    return y ^ (y >> 16);
}
unsigned f337(unsigned x)
{
    unsigned y = x * 0xbbe59b6bu + 0x1419a85bu;
    y ^= y >> 5;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xb19a98f9u; else y ^= 0x013ee1d1u;
    y -= x >> 5;
    y *= 0x693a0437u;
    return y ^ (y >> 16);
}
unsigned f338(unsigned x)
{
    unsigned y = x * 0xf3638f11u + 0xad5afa09u;
    y ^= y >> 14;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x33e1640fu; else y ^= 0xb4480e2fu;
    y -= x >> 5;
    y *= 0x9e5a8c3du;
    return y ^ (y >> 16);
}
unsigned f339(unsigned x)
{
    unsigned y = x * 0x8569e6e7u + 0x0e559427u;
    y ^= y >> 15;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xaabe26d5u; else y ^= 0x7ec3507du;
    y -= x >> 4;
    y *= 0x795d8b73u;
    return y ^ (y >> 16);
}
unsigned f340(unsigned x)
{
    unsigned y = x * 0x64777c6du + 0xd6511235u;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x7e0f16cbu; else y ^= 0x2f9a703bu;
    y -= x >> 6;
    y *= 0x1b95f359u;
    return y ^ (y >> 16);
}
unsigned f341(unsigned x)
{
    unsigned y = x * 0x344bb523u + 0x0fb8abb3u;
    y ^= y >> 13;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x3563d571u; else y ^= 0xab2a30e9u;
    y -= x >> 1;
    y *= 0xb914016fu;
    return y ^ (y >> 16);
}
unsigned f342(unsigned x)
{
    unsigned y = x * 0x7798e289u + 0x3e4e1421u;
    y ^= y >> 11;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x43e6d047u; else y ^= 0x18e03207u;
    y -= x >> 2;
    y *= 0x5f1d9f35u;
    return y ^ (y >> 16);
}
unsigned f343(unsigned x)
{
    unsigned y = x * 0x03b9a21fu + 0x26a35affu;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x5981a0cdu; else y ^= 0xc4f7cf15u;
    y -= x >> 3;
    y *= 0xddd9c22bu;
    return y ^ (y >> 16);
}
unsigned f344(unsigned x)
{
    unsigned y = x * 0x06013d65u + 0xce93cbcdu;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0xaa946c83u; else y ^= 0xc8cdff93u;
    y -= x >> 5;
    y *= 0x4246cbd1u;
    return y ^ (y >> 16);
}
unsigned f345(unsigned x)
{
    unsigned y = x * 0xdeff09dbu + 0xa033ce0bu;
    y ^= y >> 5;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x265844e9u; else y ^= 0x6c043701u;
    y -= x >> 6;
    y *= 0x1253e9a7u;
    return y ^ (y >> 16);
}
unsigned f346(unsigned x)
{
    unsigned y = x * 0xb6ccc901u + 0xb06fc539u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x30c4877fu; else y ^= 0x6e6a44dfu;
    y -= x >> 4;
    y *= 0x47b5752du;
    return y ^ (y >> 16);
}
unsigned f347(unsigned x)
{
    unsigned y = x * 0x22400857u + 0x6051f0d7u;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xd78f3dc5u; else y ^= 0xf66734adu;
    y -= x >> 4;
    y *= 0x06cc53e3u;
    return y ^ (y >> 16);
}
unsigned f348(unsigned x)
{
    unsigned y = x * 0x2b96815du + 0xd3a74c65u;
    y ^= y >> 11;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xd2a07d3bu; else y ^= 0x29592debu;
    y -= x >> 5;
    y *= 0xf5b85749u;
    return y ^ (y >> 16);
}
unsigned f349(unsigned x)
{
    unsigned y = x * 0xc1f57993u + 0x797b6f63u;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x9f10c761u; else y ^= 0x6b245419u;
    y -= x >> 5;
    y *= 0x146d9cdfu;
    return y ^ (y >> 16);
}
unsigned f350(unsigned x)
{
    unsigned y = x * 0xa9d42279u + 0x12a36d51u;
    y ^= y >> 15;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xd88a69b7u; else y ^= 0x57e8a6b7u;
    y -= x >> 4;
    y *= 0xb964ee25u;
    return y ^ (y >> 16);
}
unsigned f351(unsigned x)
{
    unsigned y = x * 0xb528f98fu + 0xb04fb5afu;
    y ^= y >> 13;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x4fa5ddbdu; else y ^= 0xae96e145u;
    y -= x >> 4;
    y *= 0x0f3f209bu;
    return y ^ (y >> 16);
}
unsigned f352(unsigned x)
{
    unsigned y = x * 0xfcf22855u + 0x005cf3fdu;
    y ^= y >> 15;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x6c9928f3u; else y ^= 0x04dc5b43u;
    y -= x >> 7;
    y *= 0xce7375c1u;
    return y ^ (y >> 16);
}
unsigned f353(unsigned x)
{
    unsigned y = x * 0x3e70e44bu + 0x56dbefbbu;
    y ^= y >> 12;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xe4523cd9u; else y ^= 0x2c9de831u;
    y -= x >> 5;
    y *= 0x22e0fb17u;
    return y ^ (y >> 16);
}
unsigned f354(unsigned x)
{
    unsigned y = x * 0x0d2fcef1u + 0x2c086c69u;
    y ^= y >> 15;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xd2d456efu; else y ^= 0x20f9b78fu;
    y -= x >> 4;
    y *= 0x67daea1du;
    return y ^ (y >> 16);
}
unsigned f355(unsigned x)
{
    unsigned y = x * 0x6fac55c7u + 0xaba70987u;
    y ^= y >> 15;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xa07060b5u; else y ^= 0x0c8834ddu;
    y -= x >> 5;
    y *= 0xd6080853u;
    return y ^ (y >> 16);
}
unsigned f356(unsigned x)
{
    unsigned y = x * 0x673b124du + 0x66822295u;
    y ^= y >> 12;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xe0304fabu; else y ^= 0xf453e79bu;
    y -= x >> 3;
    y *= 0x152d0739u;
    return y ^ (y >> 16);
}
unsigned f357(unsigned x)
{
    unsigned y = x * 0x047f2a03u + 0xa87daf13u;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x448d8551u; else y ^= 0xbac05349u;
    y -= x >> 4;
    y *= 0x10b9e44fu;
    return y ^ (y >> 16);
}
unsigned f358(unsigned x)
{
    unsigned y = x * 0xb08cae69u + 0x557a2281u;
    y ^= y >> 4;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x0c4a2f27u; else y ^= 0xf357d767u;
    y -= x >> 7;
    y *= 0x20b24915u;
    return y ^ (y >> 16);
}
unsigned f359(unsigned x)
{
    unsigned y = x * 0x6f8dfcffu + 0xecfe4c5fu;
    y ^= y >> 3;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x9405a6adu; else y ^= 0x54388f75u;
    y -= x >> 4;
    y *= 0xc148eb0bu;
    return y ^ (y >> 16);
}
unsigned f360(unsigned x)
{
    unsigned y = x * 0xc4841f45u + 0x6060382du;
    y ^= y >> 8;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x39e3d163u; else y ^= 0xe39832f3u;
    y -= x >> 3;
    y *= 0x6245ebb1u;
    return y ^ (y >> 16);
}
unsigned f361(unsigned x)
{
    unsigned y = x * 0xb67a2abbu + 0x30e50d6bu;
    y ^= y >> 8;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x275f80c9u; else y ^= 0x3f96f561u;
    y -= x >> 7;
    y *= 0x7c103887u;
    return y ^ (y >> 16);
}
unsigned f362(unsigned x)
{
    unsigned y = x * 0xf643a0e1u + 0xc30fef99u;
    y ^= y >> 14;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x121fd25fu; else y ^= 0xfc59663fu;
    y -= x >> 2;
    y *= 0xc2f1eb0du;
    return y ^ (y >> 16);
}
unsigned f363(unsigned x)
{
    unsigned y = x * 0x789dcf37u + 0x6a17de37u;
    y ^= y >> 13;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x47688fa5u; else y ^= 0x0021510du;
    y -= x >> 7;
    y *= 0x31efa8c3u;
    return y ^ (y >> 16);
}
unsigned f364(unsigned x)
{
    unsigned y = x * 0xb34c2f3du + 0x523c94c5u;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x8e7d8e1bu; else y ^= 0x6edd9d4bu;
    y -= x >> 6;
    y *= 0x6d4b0329u;
    return y ^ (y >> 16);
}
unsigned f365(unsigned x)
{
    unsigned y = x * 0x3c87c673u + 0x92726ac3u;
    y ^= y >> 12;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x4d110f41u; else y ^= 0x0e692e79u;
    y -= x >> 7;
    y *= 0xd987d7bfu;
    return y ^ (y >> 16);
}
unsigned f366(unsigned x)
{
    unsigned y = x * 0x82d98659u + 0x3d9d33b1u;
    y ^= y >> 5;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x0d952097u; else y ^= 0x8270c417u;
    y -= x >> 5;
    y *= 0x668cb005u;
    return y ^ (y >> 16);
}
unsigned f367(unsigned x)
{
    unsigned y = x * 0xe037ac6fu + 0xb9521f0fu;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xc207fb9du; else y ^= 0x42b7d9a5u;
    y -= x >> 3;
    y *= 0xa736217bu;
    return y ^ (y >> 16);
}
unsigned f368(unsigned x)
{
    unsigned y = x * 0x1dfe2235u + 0xdbd8985du;
    y ^= y >> 8;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x0e9365d3u; else y ^= 0x303486a3u;
    y -= x >> 3;
    y *= 0x0c752da1u;
    return y ^ (y >> 16);
}
unsigned f369(unsigned x)
{
    unsigned y = x * 0xc819dd2bu + 0xcce2271bu;
    y ^= y >> 9;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x3e1710b9u; else y ^= 0x1d3a5e91u;
    y -= x >> 3;
    y *= 0x2fd0a1f7u;
    return y ^ (y >> 16);
}
unsigned f370(unsigned x)
{
    unsigned y = x * 0x1c7f3ed1u + 0x4c314ec9u;
    y ^= y >> 13;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x6f75f9cfu; else y ^= 0xeaac50efu;
    y -= x >> 2;
    y *= 0xb3e177fdu;
    return y ^ (y >> 16);
}
unsigned f371(unsigned x)
{
    unsigned y = x * 0x28c374a7u + 0x47276ee7u;
    y ^= y >> 7;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xbd3eca95u; else y ^= 0xf7ed893du;
    y -= x >> 5;
    y *= 0x92223533u;
    return y ^ (y >> 16);
}
unsigned f372(unsigned x)
{
    unsigned y = x * 0x7270d82du + 0x79f1a2f5u;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xca07388bu; else y ^= 0xfd094efbu;
    y -= x >> 3;
    y *= 0x64294b19u;
    return y ^ (y >> 16);
}
unsigned f373(unsigned x)
{
    unsigned y = x * 0x876e4ee3u + 0xaacca273u;
    y ^= y >> 8;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xea926531u; else y ^= 0xee49e5a9u;
    y -= x >> 4;
    y *= 0x8326772fu;
    return y ^ (y >> 16);
}
unsigned f374(unsigned x)
{
    unsigned y = x * 0xba91aa49u + 0xcd97a0e1u;
    y ^= y >> 15;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x4b9a3e07u; else y ^= 0xae366cc7u;
    y -= x >> 2;
    y *= 0x6b3b22f5u;
    return y ^ (y >> 16);
}
unsigned f375(unsigned x)
{
    unsigned y = x * 0x4d3507dfu + 0x7bae2dbfu;
    y ^= y >> 12;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x9bd3dc8du; else y ^= 0x06afbfd5u;
    y -= x >> 7;
    y *= 0xd905c3ebu;
    return y ^ (y >> 16);
}
unsigned f376(unsigned x)
{
    unsigned y = x * 0x09673125u + 0x97c1148du;
    y ^= y >> 13;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x2386e643u; else y ^= 0x13a45653u;
    y -= x >> 7;
    y *= 0x46783b91u;
    return y ^ (y >> 16);
}
unsigned f377(unsigned x)
{
    unsigned y = x * 0x090efb9bu + 0x1f263ccbu;
    y ^= y >> 7;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x79cfeca9u; else y ^= 0xe99323c1u;
    y -= x >> 2;
    y *= 0xf0d13767u;
    return y ^ (y >> 16);
}
unsigned f378(unsigned x)
{
    unsigned y = x * 0xc519a8c1u + 0x01d789f9u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x6465cd3fu; else y ^= 0x3fd5779fu;
    y -= x >> 3;
    y *= 0x1c5090edu;
    return y ^ (y >> 16);
}
unsigned f379(unsigned x)
{
    unsigned y = x * 0xbc8c4617u + 0xd018bb97u;
    y ^= y >> 14;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x917a1185u; else y ^= 0x3267dd6du;
    y -= x >> 7;
    y *= 0x0afeada3u;
    return y ^ (y >> 16);
}
unsigned f380(unsigned x)
{
    unsigned y = x * 0xbe100d1du + 0x107c4d25u;
    y ^= y >> 8;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xf40c4efbu; else y ^= 0x38a9fcabu;
    y -= x >> 6;
    y *= 0xc29edf09u;
    return y ^ (y >> 16);
}
unsigned f381(unsigned x)
{
    unsigned y = x * 0x4f51c353u + 0x92bf5623u;
    y ^= y >> 8;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x49c88721u; else y ^= 0x264d78d9u;
    y -= x >> 7;
    y *= 0x7aa4c29fu;
    return y ^ (y >> 16);
}
unsigned f382(unsigned x)
{
    unsigned y = x * 0x844c1a39u + 0x03b46a11u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xe6488777u; else y ^= 0xe16bd177u;
    y -= x >> 2;
    y *= 0x0dc4a1e5u;
    return y ^ (y >> 16);
}
unsigned f383(unsigned x)
{
    unsigned y = x * 0x05550f4fu + 0xd435786fu;
    y ^= y >> 13;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xfa50497du; else y ^= 0x5c7b4205u;
    y -= x >> 7;
    y *= 0x4376d25bu;
    return y ^ (y >> 16);
}
unsigned f384(unsigned x)
{
    unsigned y = x * 0xb5864c15u + 0x20d4acbdu;
    y ^= y >> 14;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x5e5d52b3u; else y ^= 0xc49aa203u;
    y -= x >> 4;
    y *= 0xe4861581u;
    return y ^ (y >> 16);
}
unsigned f385(unsigned x)
{
    unsigned y = x * 0x93d8860bu + 0x21c44e7bu;
    y ^= y >> 8;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x1ea11499u; else y ^= 0xa46c44f1u;
    y -= x >> 1;
    y *= 0x8280f8d7u;
    return y ^ (y >> 16);
}
unsigned f386(unsigned x)
{
    unsigned y = x * 0xc009deb1u + 0xb22da129u;
    y ^= y >> 12;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xd33e4cafu; else y ^= 0x6977da4fu;
    y -= x >> 3;
    y *= 0x54a635ddu;
    return y ^ (y >> 16);
}
unsigned f387(unsigned x)
{
    unsigned y = x * 0x31274387u + 0x23eec447u;
    y ^= y >> 6;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xe2616475u; else y ^= 0x35cb4d9du;
    y -= x >> 5;
    y *= 0xbda41213u;
    return y ^ (y >> 16);
}
unsigned f388(unsigned x)
{
    unsigned y = x * 0x5650ce0du + 0xc8779355u;
    y ^= y >> 13;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x528bd16bu; else y ^= 0xa152a65bu;
    y -= x >> 5;
    y *= 0xa442bef9u;
    return y ^ (y >> 16);
}
unsigned f389(unsigned x)
{
    unsigned y = x * 0xbb1123c3u + 0xc93d85d3u;
    y ^= y >> 4;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x822a7511u; else y ^= 0xf61ee809u;
    y -= x >> 3;
    y *= 0xf5d1ba0fu;
    return y ^ (y >> 16);
}
unsigned f390(unsigned x)
{
    unsigned y = x * 0x8f5fd629u + 0x09fe8f41u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x1e4efce7u; else y ^= 0xf893f227u;
    y -= x >> 2;
    y *= 0x1bf02cd5u;
    return y ^ (y >> 16);
}
unsigned f391(unsigned x)
{
    unsigned y = x * 0xd026c2bfu + 0x4ccaff1fu;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xbd24426du; else y ^= 0x60356035u;
    y -= x >> 4;
    y *= 0x18084ccbu;
    return y ^ (y >> 16);
}
unsigned f392(unsigned x)
{
    unsigned y = x * 0x6fe27305u + 0x9b8e60edu;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xc175ab23u; else y ^= 0x378a69b3u;
    y -= x >> 1;
    y *= 0x0595bb71u;
    return y ^ (y >> 16);
}
unsigned f393(unsigned x)
{
    unsigned y = x * 0x77b57c7bu + 0x848f5c2bu;
    y ^= y >> 15;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x53618889u; else y ^= 0x5950c221u;
    y -= x >> 2;
    y *= 0x290ee647u;
    return y ^ (y >> 16);
}
unsigned f394(unsigned x)
{
    unsigned y = x * 0x5806e0a1u + 0xef1e9459u;
    y ^= y >> 3;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x770e781fu; else y ^= 0x9ef678ffu;
    y -= x >> 2;
    y *= 0x1c0966cdu;
    return y ^ (y >> 16);
}
unsigned f395(unsigned x)
{
    unsigned y = x * 0xb4836cf7u + 0xa36c88f7u;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x4cfbc365u; else y ^= 0x0012d9cdu;
    y -= x >> 3;
    y *= 0x47f16283u;
    return y ^ (y >> 16);
}
unsigned f396(unsigned x)
{
    unsigned y = x * 0x921a1afdu + 0x043e7585u;
    y ^= y >> 4;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x8044bfdbu; else y ^= 0x4c564c0bu;
    y -= x >> 1;
    y *= 0x676beae9u;
    return y ^ (y >> 16);
}
unsigned f397(unsigned x)
{
    unsigned y = x * 0x1e4b7033u + 0x5afa3183u;
    y ^= y >> 9;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x85ef2f01u; else y ^= 0x41293339u;
    y -= x >> 6;
    y *= 0x633c5d7fu;
    return y ^ (y >> 16);
}
unsigned f398(unsigned x)
{
    unsigned y = x * 0xfde3de19u + 0x66411071u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0xc51c9e57u; else y ^= 0xf1f1ced7u;
    y -= x >> 1;
    y *= 0x4244c3c5u;
    return y ^ (y >> 16);
}
unsigned f399(unsigned x)
{
    unsigned y = x * 0x5df9222fu + 0x0911c1cfu;
    y ^= y >> 13;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xbab6c75du; else y ^= 0xbdb91a65u;
    y -= x >> 1;
    y *= 0x3cf9333bu;
    return y ^ (y >> 16);
}
unsigned f400(unsigned x)
{
    unsigned y = x * 0x94c2a5f5u + 0xf429311du;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xdbeeef93u; else y ^= 0xcea6ad63u;
    y -= x >> 3;
    y *= 0x035e2d61u;
    return y ^ (y >> 16);
}
unsigned f401(unsigned x)
{
    unsigned y = x * 0x28a4deebu + 0x5d1a65dbu;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x11a84879u; else y ^= 0x4f8b9b51u;
    y -= x >> 5;
    y *= 0x1969ffb7u;
    return y ^ (y >> 16);
}
unsigned f402(unsigned x)
{
    unsigned y = x * 0x4287ae91u + 0x3e556389u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x53a54f8fu; else y ^= 0x917453afu;
    y -= x >> 2;
    y *= 0x886123bdu;
    return y ^ (y >> 16);
}
unsigned f403(unsigned x)
{
    unsigned y = x * 0x154fc267u + 0xa11509a7u;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xdd102e55u; else y ^= 0x36f981fdu;
    y -= x >> 4;
    y *= 0x34859ef3u;
    return y ^ (y >> 16);
}
unsigned f404(unsigned x)
{
    unsigned y = x * 0x4f12f3edu + 0x05ebf3b5u;
    y ^= y >> 10;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xdcb61a4bu; else y ^= 0x94c7edbbu;
    y -= x >> 3;
    y *= 0x9d3162d9u;
    return y ^ (y >> 16);
}
unsigned f405(unsigned x)
{
    unsigned y = x * 0x695fa8a3u + 0x92685933u;
    y ^= y >> 11;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x120db4f1u; else y ^= 0xbe975a69u;
    y -= x >> 5;
    y *= 0xda33acefu;
    return y ^ (y >> 16);
}
unsigned f406(unsigned x)
{
    unsigned y = x * 0x54af3209u + 0x2a06eda1u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xace06bc7u; else y ^= 0x9d886787u;
    y -= x >> 5;
    y *= 0xfc0966b5u;
    return y ^ (y >> 16);
}
unsigned f407(unsigned x)
{
    unsigned y = x * 0xb7db2d9fu + 0x766cc07fu;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xb02ed84du; else y ^= 0xe0a17095u;
    y -= x >> 2;
    y *= 0xbd4885abu;
    return y ^ (y >> 16);
}
unsigned f408(unsigned x)
{
    unsigned y = x * 0x7f2de4e5u + 0x0ea01d4du;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x39a82003u; else y ^= 0x09e26d13u;
    y -= x >> 1;
    y *= 0x62566b51u;
    return y ^ (y >> 16);
}
unsigned f409(unsigned x)
{
    unsigned y = x * 0xef65ad5bu + 0xd6b86b8bu;
    y ^= y >> 15;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x15cc5469u; else y ^= 0x3a27d081u;
    y -= x >> 3;
    y *= 0xe9414527u;
    return y ^ (y >> 16);
}
unsigned f410(unsigned x)
{
    unsigned y = x * 0x8fc34881u + 0x493d0eb9u;
    y ^= y >> 10;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x2591d2ffu; else y ^= 0x1bd46a5fu;
    y -= x >> 3;
    y *= 0xf6546cadu;
    return y ^ (y >> 16);
}
unsigned f411(unsigned x)
{
    unsigned y = x * 0x32fb43d7u + 0x112b4657u;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xfd25a545u; else y ^= 0x57fa462du;
    y -= x >> 5;
    y *= 0x6abfc763u;
    return y ^ (y >> 16);
}
unsigned f412(unsigned x)
{
    unsigned y = x * 0xe1a258ddu + 0x1f5b0de5u;
    y ^= y >> 13;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xfc1ee0bbu; else y ^= 0xcb7a8b6bu;
    y -= x >> 5;
    y *= 0xf96a26c9u;
    return y ^ (y >> 16);
}
unsigned f413(unsigned x)
{
    unsigned y = x * 0x996ccd13u + 0xa7bafce3u;
    y ^= y >> 12;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x9e3d06e1u; else y ^= 0x29545d99u;
    y -= x >> 3;
    y *= 0x8ac6a85fu;
    return y ^ (y >> 16);
}
unsigned f414(unsigned x)
{
    unsigned y = x * 0x6b58d1f9u + 0x229b26d1u;
    y ^= y >> 7;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x18896537u; else y ^= 0x4d1abc37u;
    y -= x >> 1;
    y *= 0x834515a5u;
    return y ^ (y >> 16);
}
unsigned f415(unsigned x)
{
    unsigned y = x * 0xaf9be50fu + 0xfbfefb2fu;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x3173753du; else y ^= 0x244962c5u;
    y -= x >> 1;
    y *= 0x38b5441bu;
    return y ^ (y >> 16);
}
unsigned f416(unsigned x)
{
    unsigned y = x * 0x78eb2fd5u + 0xf6ae257du;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xd3403c73u; else y ^= 0x36f0a8c3u;
    y -= x >> 2;
    y *= 0xc1b57541u;
    return y ^ (y >> 16);
}
unsigned f417(unsigned x)
{
    unsigned y = x * 0x5976e7cbu + 0xe27c6d3bu;
    y ^= y >> 11;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xcee4ac59u; else y ^= 0x67f061b1u;
    y -= x >> 1;
    y *= 0xff03b697u;
    return y ^ (y >> 16);
}
unsigned f418(unsigned x)
{
    unsigned y = x * 0x9ab0ae71u + 0x0d0095e9u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xd223026fu; else y ^= 0xf2b9bd0fu;
    y -= x >> 3;
    y *= 0xf94a419du;
    return y ^ (y >> 16);
}
unsigned f419(unsigned x)
{
    unsigned y = x * 0x6db4f147u + 0x39b23f07u;
    y ^= y >> 13;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x66832835u; else y ^= 0xe850265du;
    y -= x >> 3;
    y *= 0x9ebedbd3u;
    return y ^ (y >> 16);
}
unsigned f420(unsigned x)
{
    unsigned y = x * 0x04ef49cdu + 0xe226c415u;
    y ^= y >> 9;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x177e132bu; else y ^= 0xe701251bu;
    y -= x >> 4;
    y *= 0x42ad36b9u;
    return y ^ (y >> 16);
}
unsigned f421(unsigned x)
{
    unsigned y = x * 0x2851dd83u + 0x70e51c93u;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x4cf424d1u; else y ^= 0x700b3cc9u;
    y -= x >> 7;
    y *= 0x2dc44fcfu;
    return y ^ (y >> 16);
}
unsigned f422(unsigned x)
{
    unsigned y = x * 0x5c37bde9u + 0x0908bc01u;
    y ^= y >> 8;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x2bc68aa7u; else y ^= 0x842bcce7u;
    y -= x >> 2;
    y *= 0xc0bed095u;
    return y ^ (y >> 16);
}
unsigned f423(unsigned x)
{
    unsigned y = x * 0x4fca487fu + 0xaaab71dfu;
    y ^= y >> 8;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x992b9e2du; else y ^= 0x03cbf0f5u;
    y -= x >> 2;
    y *= 0x53be6e8bu;
    return y ^ (y >> 16);
}
unsigned f424(unsigned x)
{
    unsigned y = x * 0xaa8186c5u + 0x0fce49adu;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x7e1644e3u; else y ^= 0x21446073u;
    y -= x >> 4;
    y *= 0xcb724b31u;
    return y ^ (y >> 16);
}
unsigned f425(unsigned x)
{
    unsigned y = x * 0xa9178e3bu + 0xe7396aebu;
    y ^= y >> 11;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x4ec85049u; else y ^= 0xf3704ee1u;
    y -= x >> 4;
    y *= 0x01e05407u;
    return y ^ (y >> 16);
}
unsigned f426(unsigned x)
{
    unsigned y = x * 0xf906e061u + 0x0a8af919u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xd767dddfu; else y ^= 0x54874bbfu;
    y -= x >> 1;
    y *= 0x4b69a28du;
    return y ^ (y >> 16);
}
unsigned f427(unsigned x)
{
    unsigned y = x * 0x166bcab7u + 0x626cf3b7u;
    y ^= y >> 5;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x112fb725u; else y ^= 0xa4f6228du;
    y -= x >> 1;
    y *= 0xc161dc43u;
    return y ^ (y >> 16);
}
unsigned f428(unsigned x)
{
    unsigned y = x * 0xcae0c6bdu + 0x4faa1645u;
    y ^= y >> 13;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x7c92b19bu; else y ^= 0x33aebacbu;
    y -= x >> 1;
    y *= 0x425192a9u;
    return y ^ (y >> 16);
}
unsigned f429(unsigned x)
{
    unsigned y = x * 0x7cadd9f3u + 0x1199b843u;
    y ^= y >> 15;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xdb6a0ec1u; else y ^= 0xe526f7f9u;
    y -= x >> 3;
    y *= 0x74bba33fu;
    return y ^ (y >> 16);
}
unsigned f430(unsigned x)
{
    unsigned y = x * 0x7462f5d9u + 0xb21aad31u;
    y ^= y >> 13;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x5b06dc17u; else y ^= 0xa7fe9997u;
    y -= x >> 4;
    y *= 0x3bfd9785u;
    return y ^ (y >> 16);
}
unsigned f431(unsigned x)
{
    unsigned y = x * 0x4bb557efu + 0xed15248fu;
    y ^= y >> 11;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xf8be531du; else y ^= 0x4a041b25u;
    y -= x >> 7;
    y *= 0x27a304fbu;
    return y ^ (y >> 16);
}
unsigned f432(unsigned x)
{
    unsigned y = x * 0x0b37e9b5u + 0x453b89ddu;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x5c493953u; else y ^= 0xc2109423u;
    y -= x >> 1;
    y *= 0x2443ed21u;
    return y ^ (y >> 16);
}
unsigned f433(unsigned x)
{
    unsigned y = x * 0x4546a0abu + 0x7182649bu;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x3a0e4039u; else y ^= 0xf2f29811u;
    y -= x >> 7;
    y *= 0x49c61d77u;
    return y ^ (y >> 16);
}
unsigned f434(unsigned x)
{
    unsigned y = x * 0x6b3cde51u + 0x76873849u;
    y ^= y >> 5;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xbc2f654fu; else y ^= 0xb960166fu;
    y -= x >> 1;
    y *= 0xbd998f7du;
    return y ^ (y >> 16);
}
unsigned f435(unsigned x)
{
    unsigned y = x * 0xdeced027u + 0x84de6467u;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x23f25215u; else y ^= 0xb2a73abdu;
    y -= x >> 1;
    y *= 0x7047c8b3u;
    return y ^ (y >> 16);
}
unsigned f436(unsigned x)
{
    unsigned y = x * 0x8c1dcfadu + 0x09000475u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xfddbbc0bu; else y ^= 0x03964c7bu;
    y -= x >> 2;
    y *= 0xb46e3a99u;
    return y ^ (y >> 16);
}
unsigned f437(unsigned x)
{
    unsigned y = x * 0x59dfc263u + 0xab4bcff3u;
    y ^= y >> 3;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x9195c4b1u; else y ^= 0x6ed28f29u;
    y -= x >> 7;
    y *= 0x79fba2afu;
    return y ^ (y >> 16);
}
unsigned f438(unsigned x)
{
    unsigned y = x * 0x23b179c9u + 0x3e5bfa61u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xdb795987u; else y ^= 0xaf962247u;
    y -= x >> 2;
    y *= 0x0b486a75u;
    return y ^ (y >> 16);
}
unsigned f439(unsigned x)
{
    unsigned y = x * 0x6f6c135fu + 0x379f133fu;
    y ^= y >> 11;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x0852940du; else y ^= 0x418ce155u;
    y -= x >> 3;
    y *= 0xb262076bu;
    return y ^ (y >> 16);
}
unsigned f440(unsigned x)
{
    unsigned y = x * 0x511558a5u + 0x39f0e60du;
    y ^= y >> 9;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x4cb819c3u; else y ^= 0xf04843d3u;
    y -= x >> 3;
    y *= 0x5ba15b11u;
    return y ^ (y >> 16);
}
unsigned f441(unsigned x)
{
    unsigned y = x * 0x29c31f1bu + 0xe3aa5a4bu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xb80d7c29u; else y ^= 0xa8823d41u;
    y -= x >> 1;
    y *= 0x4f6412e7u;
    return y ^ (y >> 16);
}
unsigned f442(unsigned x)
{
    unsigned y = x * 0xcc89a841u + 0x69605379u;
    y ^= y >> 3;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x800898bfu; else y ^= 0x83271d1fu;
    y -= x >> 4;
    y *= 0x2781086du;
    return y ^ (y >> 16);
}
unsigned f443(unsigned x)
{
    unsigned y = x * 0x494d0197u + 0xfc499117u;
    y ^= y >> 15;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xe451f905u; else y ^= 0xcdde6eedu;
    y -= x >> 4;
    y *= 0x65cfa123u;
    return y ^ (y >> 16);
}
unsigned f444(unsigned x)
{
    unsigned y = x * 0xd80d649du + 0x7f038ea5u;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x6298327bu; else y ^= 0x5e8ada2bu;
    y -= x >> 6;
    y *= 0x37da2e89u;
    return y ^ (y >> 16);
}
unsigned f445(unsigned x)
{
    unsigned y = x * 0x500696d3u + 0x0d2e63a3u;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x322e46a1u; else y ^= 0xb6f90259u;
    y -= x >> 1;
    y *= 0x30934e1fu;
    return y ^ (y >> 16);
}
unsigned f446(unsigned x)
{
    unsigned y = x * 0xecba49b9u + 0x4a17a391u;
    y ^= y >> 14;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x130d02f7u; else y ^= 0xd3b566f7u;
    y -= x >> 2;
    y *= 0xc3a64965u;
    return y ^ (y >> 16);
}
unsigned f447(unsigned x)
{
    unsigned y = x * 0x0fbd7acfu + 0xb86c3defu;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x16cf60fdu; else y ^= 0xe4c14385u;
    y -= x >> 5;
    y *= 0x46ba75dbu;
    return y ^ (y >> 16);
}
unsigned f448(unsigned x)
{
    unsigned y = x * 0xe0e0d395u + 0x78a95e3du;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x5b01e633u; else y ^= 0x109e6f83u;
    y -= x >> 2;
    y *= 0xdbc19501u;
    return y ^ (y >> 16);
}
unsigned f449(unsigned x)
{
    unsigned y = x * 0x570c098bu + 0x25c44bfbu;
    y ^= y >> 13;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x62dd0419u; else y ^= 0xb1ea3e71u;
    y -= x >> 3;
    y *= 0x1c293457u;
    return y ^ (y >> 16);
}
unsigned f450(unsigned x)
{
    unsigned y = x * 0x02e43e31u + 0x0f414aa9u;
    y ^= y >> 8;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x0b42782fu; else y ^= 0xad7f5fcfu;
    y -= x >> 1;
    y *= 0x57870d5du;
    return y ^ (y >> 16);
}
unsigned f451(unsigned x)
{
    unsigned y = x * 0x19155f07u + 0x35b179c7u;
    y ^= y >> 8;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xa695abf5u; else y ^= 0x7ad6bf1du;
    y -= x >> 5;
    y *= 0xe9186593u;
    return y ^ (y >> 16);
}
unsigned f452(unsigned x)
{
    unsigned y = x * 0x64d6858du + 0x224fb4d5u;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xd6c714ebu; else y ^= 0xb21f63dbu;
    y -= x >> 6;
    y *= 0x3e2c6e79u;
    return y ^ (y >> 16);
}
unsigned f453(unsigned x)
{
    unsigned y = x * 0x2c015743u + 0x64347353u;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xeaaa9491u; else y ^= 0x5b455189u;
    y -= x >> 3;
    y *= 0xd451a58fu;
    return y ^ (y >> 16);
}
unsigned f454(unsigned x)
{
    unsigned y = x * 0x54d465a9u + 0x1d58a8c1u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x0870d867u; else y ^= 0x3edf67a7u;
    y -= x >> 3;
    y *= 0x68de3455u;
    return y ^ (y >> 16);
}
unsigned f455(unsigned x)
{
    unsigned y = x * 0x7a388e3fu + 0x075fa49fu;
    y ^= y >> 4;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xf9dbb9edu; else y ^= 0x0dbc41b5u;
    y -= x >> 7;
    y *= 0xfc2b504bu;
    return y ^ (y >> 16);
}
unsigned f456(unsigned x)
{
    unsigned y = x * 0xbe215a85u + 0xa3dff26du;
    y ^= y >> 9;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x2f859ea3u; else y ^= 0xc5861733u;
    y -= x >> 7;
    y *= 0xd99b9af1u;
    return y ^ (y >> 16);
}
unsigned f457(unsigned x)
{
    unsigned y = x * 0x42605ffbu + 0x55a339abu;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x3753d809u; else y ^= 0x38b59ba1u;
    y -= x >> 6;
    y *= 0xba4481c7u;
    return y ^ (y >> 16);
}
unsigned f458(unsigned x)
{
    unsigned y = x * 0xef03a021u + 0xd8151dd9u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x9eec039fu; else y ^= 0x7dcbde7fu;
    y -= x >> 1;
    y *= 0x02d29e4du;
    return y ^ (y >> 16);
}
unsigned f459(unsigned x)
{
    unsigned y = x * 0xc216e877u + 0x5fd91e77u;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xbdc46ae5u; else y ^= 0x358b2b4du;
    y -= x >> 5;
    y *= 0x3e011603u;
    return y ^ (y >> 16);
}
unsigned f460(unsigned x)
{
    unsigned y = x * 0xff60327du + 0x933f7705u;
    y ^= y >> 5;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x5b27635bu; else y ^= 0x81a6e98bu;
    y -= x >> 2;
    y *= 0xfbbbfa69u;
    return y ^ (y >> 16);
}
unsigned f461(unsigned x)
{
    unsigned y = x * 0x676f03b3u + 0xeb10ff03u;
    y ^= y >> 5;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x4341ae81u; else y ^= 0x1d227cb9u;
    y -= x >> 6;
    y *= 0x59c5a8ffu;
    return y ^ (y >> 16);
}
unsigned f462(unsigned x)
{
    unsigned y = x * 0xd416cd99u + 0xdbea09f1u;
    y ^= y >> 9;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xd313d9d7u; else y ^= 0xbd572457u;
    y -= x >> 6;
    y *= 0x5d772b45u;
    return y ^ (y >> 16);
}
unsigned f463(unsigned x)
{
    unsigned y = x * 0x652c4dafu + 0xd61c474fu;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xfdde9eddu; else y ^= 0xa658dbe5u;
    y -= x >> 5;
    y *= 0x1ef396bbu;
    return y ^ (y >> 16);
}
unsigned f464(unsigned x)
{
    unsigned y = x * 0x7b1ded75u + 0xa5cfa29du;
    y ^= y >> 3;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x7f624313u; else y ^= 0x9f323ae3u;
    y -= x >> 7;
    y *= 0x44e66ce1u;
    return y ^ (y >> 16);
}
unsigned f465(unsigned x)
{
    unsigned y = x * 0x45bf226bu + 0x76da235bu;
    y ^= y >> 13;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x8508f7f9u; else y ^= 0x222f54d1u;
    y -= x >> 5;
    y *= 0xa4a4fb37u;
    return y ^ (y >> 16);
}
unsigned f466(unsigned x)
{
    unsigned y = x * 0x5c5ece11u + 0xa786cd09u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x44d43b0fu; else y ^= 0x332f992fu;
    y -= x >> 5;
    y *= 0xb54abb3du;
    return y ^ (y >> 16);
}
unsigned f467(unsigned x)
{
    unsigned y = x * 0xd9009de7u + 0x1b437f27u;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x6ba535d5u; else y ^= 0xa1b6b37du;
    y -= x >> 3;
    y *= 0x1528b273u;
    return y ^ (y >> 16);
}
unsigned f468(unsigned x)
{
    unsigned y = x * 0x7b516b6du + 0xd1edd535u;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x35381dcbu; else y ^= 0x16346b3bu;
    y -= x >> 5;
    y *= 0x579fd259u;
    return y ^ (y >> 16);
}
unsigned f469(unsigned x)
{
    unsigned y = x * 0x98ae9c23u + 0x9a3706b3u;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x0eea9471u; else y ^= 0x11bb83e9u;
    y -= x >> 2;
    y *= 0xde3e586fu;
    return y ^ (y >> 16);
}
unsigned f470(unsigned x)
{
    unsigned y = x * 0xc5588189u + 0xb556c721u;
    y ^= y >> 8;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x0b250747u; else y ^= 0x6d1f9d07u;
    y -= x >> 4;
    y *= 0x52b82e35u;
    return y ^ (y >> 16);
}
unsigned f471(unsigned x)
{
    unsigned y = x * 0x5fa7b91fu + 0xa00525ffu;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0xd5ff0fcdu; else y ^= 0xd8321215u;
    y -= x >> 1;
    y *= 0xa012492bu;
    return y ^ (y >> 16);
}
unsigned f472(unsigned x)
{
    unsigned y = x * 0x28dd8c65u + 0xe0736ecdu;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x7c76d383u; else y ^= 0xcb95da93u;
    y -= x >> 5;
    y *= 0xb8190ad1u;
    return y ^ (y >> 16);
}
unsigned f473(unsigned x)
{
    unsigned y = x * 0x0fe750dbu + 0x22bc090bu;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xde5363e9u; else y ^= 0x3f626a01u;
    y -= x >> 2;
    y *= 0x36f9a0a7u;
    return y ^ (y >> 16);
}
unsigned f474(unsigned x)
{
    unsigned y = x * 0xf12cc801u + 0x05015839u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x3f8a1e7fu; else y ^= 0xb68d8fdfu;
    y -= x >> 6;
    y *= 0xc196642du;
    return y ^ (y >> 16);
}
unsigned f475(unsigned x)
{
    unsigned y = x * 0x83417f57u + 0x2a339bd7u;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xd0bf0cc5u; else y ^= 0xbad457adu;
    y -= x >> 2;
    y *= 0xfbee3ae3u;
    return y ^ (y >> 16);
}
unsigned f476(unsigned x)
{
    unsigned y = x * 0xa311305du + 0x6e35cf65u;
    y ^= y >> 12;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x5f38443bu; else y ^= 0x2e9ae8ebu;
    y -= x >> 4;
    y *= 0xdbaef649u;
    return y ^ (y >> 16);
}
unsigned f477(unsigned x)
{
    unsigned y = x * 0xe2df2093u + 0xd7d98a63u;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x5b5c4661u; else y ^= 0xd1fb6719u;
    y -= x >> 6;
    y *= 0x17cab3dfu;
    return y ^ (y >> 16);
}
unsigned f478(unsigned x)
{
    unsigned y = x * 0x56308179u + 0x14e9e051u;
    y ^= y >> 7;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x399360b7u; else y ^= 0x6dfbd1b7u;
    y -= x >> 1;
    y *= 0x38a83d25u;
    return y ^ (y >> 16);
}
unsigned f479(unsigned x)
{
    unsigned y = x * 0x4179d08fu + 0x5a3d40afu;
    y ^= y >> 7;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x8c240cbdu; else y ^= 0x3ca2e445u;
    y -= x >> 4;
    y *= 0x8546679bu;
    return y ^ (y >> 16);
}
unsigned f480(unsigned x)
{
    unsigned y = x * 0x47273755u + 0x5d8656fdu;
    y ^= y >> 5;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x45624ff3u; else y ^= 0xc663f643u;
    y -= x >> 2;
    y *= 0x686a74c1u;
    return y ^ (y >> 16);
}
unsigned f481(unsigned x)
{
    unsigned y = x * 0x1457eb4bu + 0x385beabbu;
    y ^= y >> 14;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x084a1bd9u; else y ^= 0x7d19db31u;
    y -= x >> 1;
    y *= 0x1db17217u;
    return y ^ (y >> 16);
}
unsigned f482(unsigned x)
{
    unsigned y = x * 0x1e648df1u + 0x4bafbf69u;
    y ^= y >> 10;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x7a5cadefu; else y ^= 0x4a88c28fu;
    y -= x >> 1;
    y *= 0x311c991du;
    return y ^ (y >> 16);
}
unsigned f483(unsigned x)
{
    unsigned y = x * 0xe7088cc7u + 0x20ac7487u;
    y ^= y >> 3;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xdc58efb5u; else y ^= 0x041f17ddu;
    y -= x >> 1;
    y *= 0xcc70af53u;
    return y ^ (y >> 16);
}
unsigned f484(unsigned x)
{
    unsigned y = x * 0x27c6814du + 0xb7b26595u;
    y ^= y >> 9;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xf826d6abu; else y ^= 0xaf6d629bu;
    y -= x >> 6;
    y *= 0xa4806639u;
    return y ^ (y >> 16);
}
unsigned f485(unsigned x)
{
    unsigned y = x * 0x65df9103u + 0x27eb8a13u;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x610dc451u; else y ^= 0xaa8d2649u;
    y -= x >> 2;
    y *= 0xc539bb4fu;
    return y ^ (y >> 16);
}
unsigned f486(unsigned x)
{
    unsigned y = x * 0x76f5cd69u + 0xd1ae5581u;
    y ^= y >> 13;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x480de627u; else y ^= 0x916ec267u;
    y -= x >> 4;
    y *= 0x2e0e5815u;
    return y ^ (y >> 16);
}
unsigned f487(unsigned x)
{
    unsigned y = x * 0x9b3193ffu + 0x23a7975fu;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x70f495adu; else y ^= 0x0cc65275u;
    y -= x >> 7;
    y *= 0x590ef20bu;
    return y ^ (y >> 16);
}
unsigned f488(unsigned x)
{
    unsigned y = x * 0xb481ee45u + 0xfe835b2du;
    y ^= y >> 12;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x5583b863u; else y ^= 0x090f8df3u;
    y -= x >> 2;
    y *= 0x15d1aab1u;
    return y ^ (y >> 16);
}
unsigned f489(unsigned x)
{
    unsigned y = x * 0xfb4ff1bbu + 0x8c8cc86bu;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xeac41fc9u; else y ^= 0x13e0a861u;
    y -= x >> 5;
    y *= 0xc5fb6f87u;
    return y ^ (y >> 16);
}
unsigned f490(unsigned x)
{
    unsigned y = x * 0x0fbd1fe1u + 0xda7d0299u;
    y ^= y >> 14;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xf95ae95fu; else y ^= 0x3b84313fu;
    y -= x >> 5;
    y *= 0xb4045a0du;
    return y ^ (y >> 16);
}
unsigned f491(unsigned x)
{
    unsigned y = x * 0x9b44c637u + 0x14710937u;
    y ^= y >> 4;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x3c79dea5u; else y ^= 0xb891f40du;
    y -= x >> 4;
    y *= 0x1d8f0fc3u;
    return y ^ (y >> 16);
}
unsigned f492(unsigned x)
{
    unsigned y = x * 0x91585e3du + 0xedbe97c5u;
    y ^= y >> 10;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xb3c2d51bu; else y ^= 0x52fed84bu;
    y -= x >> 6;
    y *= 0x516b2229u;
    return y ^ (y >> 16);
}
unsigned f493(unsigned x)
{
    unsigned y = x * 0xae4eed73u + 0xdc2005c3u;
    y ^= y >> 7;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x73360e41u; else y ^= 0xcbdbc179u;
    y -= x >> 2;
    y *= 0x1e1a6ebfu;
    return y ^ (y >> 16);
}
unsigned f494(unsigned x)
{
    unsigned y = x * 0xcabf6559u + 0x5e6f26b1u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xf1039797u; else y ^= 0x0abb6f17u;
    y -= x >> 7;
    y *= 0x70717f05u;
    return y ^ (y >> 16);
}
unsigned f495(unsigned x)
{
    unsigned y = x * 0x261e036fu + 0xf4e72a0fu;
    y ^= y >> 15;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x0bd7aa9du; else y ^= 0x51775ca5u;
    y -= x >> 4;
    y *= 0x9aaae87bu;
    return y ^ (y >> 16);
}
unsigned f496(unsigned x)
{
    unsigned y = x * 0x9e34b135u + 0xaca57b5du;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xf4fa0cd3u; else y ^= 0xbacba1a3u;
    y -= x >> 2;
    y *= 0xfb05aca1u;
    return y ^ (y >> 16);
}
unsigned f497(unsigned x)
{
    unsigned y = x * 0x11ce642bu + 0x99e1a21bu;
    y ^= y >> 3;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x80586fb9u; else y ^= 0xb801d191u;
    y -= x >> 4;
    y *= 0xcdc698f7u;
    return y ^ (y >> 16);
}
unsigned f498(unsigned x)
{
    unsigned y = x * 0x9bad7dd1u + 0x441421c9u;
    y ^= y >> 4;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x4953d0cfu; else y ^= 0x8fa2dbefu;
    y -= x >> 5;
    y *= 0x9134a6fdu;
    return y ^ (y >> 16);
}
unsigned f499(unsigned x)
{
    unsigned y = x * 0x17a52ba7u + 0x4d0459e7u;
    y ^= y >> 4;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x4de8d995u; else y ^= 0xfae7ec3du;
    y -= x >> 1;
    y *= 0xb2e85c33u;
    return y ^ (y >> 16);
}
