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
unsigned f2000(unsigned x)
{
    unsigned y = x * 0xd030a175u + 0xc99e469du;
    y ^= y >> 6;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x8c561713u; else y ^= 0x659b7ee3u;
    y -= x >> 7;
    y *= 0x6a7060e1u;
    return y ^ (y >> 16);
}
unsigned f2001(unsigned x)
{
    unsigned y = x * 0x5ad9766bu + 0x70a7e75bu;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x2b5d6bf9u; else y ^= 0x677cb8d1u;
    y -= x >> 1;
    y *= 0x13108f37u;
    return y ^ (y >> 16);
}
unsigned f2002(unsigned x)
{
    unsigned y = x * 0x824dc211u + 0x549cb109u;
    y ^= y >> 10;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xfa9e4f0fu; else y ^= 0xa4521d2fu;
    y -= x >> 2;
    y *= 0x7d34ef3du;
    return y ^ (y >> 16);
}
unsigned f2003(unsigned x)
{
    unsigned y = x * 0x937931e7u + 0xb5b28327u;
    y ^= y >> 4;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x1821e9d5u; else y ^= 0x49a7577du;
    y -= x >> 6;
    y *= 0xc0968673u;
    return y ^ (y >> 16);
}
unsigned f2004(unsigned x)
{
    unsigned y = x * 0xbc309f6du + 0xaacef935u;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xfe0c71cbu; else y ^= 0x42342f3bu;
    y -= x >> 6;
    y *= 0x993e4659u;
    return y ^ (y >> 16);
}
unsigned f2005(unsigned x)
{
    unsigned y = x * 0xf5397023u + 0x45eb4ab3u;
    y ^= y >> 13;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0xaf638871u; else y ^= 0xf79367e9u;
    y -= x >> 1;
    y *= 0xdaa26c6fu;
    return y ^ (y >> 16);
}
unsigned f2006(unsigned x)
{
    unsigned y = x * 0x757bf589u + 0x39c72b21u;
    y ^= y >> 3;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x05779b47u; else y ^= 0xa360a107u;
    y -= x >> 3;
    y *= 0x539ee235u;
    return y ^ (y >> 16);
}
unsigned f2007(unsigned x)
{
    unsigned y = x * 0x5738cd1fu + 0xb4e2a9ffu;
    y ^= y >> 8;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x4e8843cdu; else y ^= 0x30753615u;
    y -= x >> 6;
    y *= 0x81a09d2bu;
    return y ^ (y >> 16);
}
unsigned f2008(unsigned x)
{
    unsigned y = x * 0x1ad94065u + 0xd17712cdu;
    y ^= y >> 8;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x0efba783u; else y ^= 0x9ebc1e93u;
    y -= x >> 6;
    y *= 0xe01bfed1u;
    return y ^ (y >> 16);
}
unsigned f2009(unsigned x)
{
    unsigned y = x * 0xabb2a4dbu + 0x63e6cd0bu;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x3d40d7e9u; else y ^= 0xbbd4ce01u;
    y -= x >> 5;
    y *= 0x662634a7u;
    return y ^ (y >> 16);
}
unsigned f2010(unsigned x)
{
    unsigned y = x * 0x29d4bc01u + 0x08dc3c39u;
    y ^= y >> 3;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xed35327fu; else y ^= 0x407d13dfu;
    y -= x >> 3;
    y *= 0x8ec9982du;
    return y ^ (y >> 16);
}
unsigned f2011(unsigned x)
{
    unsigned y = x * 0x30bb1357u + 0x8a0f9fd7u;
    y ^= y >> 9;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0xc2a4c0c5u; else y ^= 0xee79fbadu;
    y -= x >> 2;
    y *= 0x496d0ee3u;
    return y ^ (y >> 16);
}
unsigned f2012(unsigned x)
{
    unsigned y = x * 0x4d79645du + 0xf46bf365u;
    y ^= y >> 4;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xdb3d983bu; else y ^= 0x9477acebu;
    y -= x >> 6;
    y *= 0x16666a49u;
    return y ^ (y >> 16);
}
unsigned f2013(unsigned x)
{
    unsigned y = x * 0x07baf493u + 0x7c0ace63u;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xdf0e3a61u; else y ^= 0xd5184b19u;
    y -= x >> 6;
    y *= 0x908fc7dfu;
    return y ^ (y >> 16);
}
unsigned f2014(unsigned x)
{
    unsigned y = x * 0xf7acf579u + 0x7a3f4451u;
    y ^= y >> 4;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xbb66f4b7u; else y ^= 0xa429d5b7u;
    y -= x >> 5;
    y *= 0x6777f125u;
    return y ^ (y >> 16);
}
unsigned f2015(unsigned x)
{
    unsigned y = x * 0x0fabe48fu + 0xdfa7c4afu;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xe6b640bdu; else y ^= 0x90bb0845u;
    y -= x >> 1;
    y *= 0x8685bb9bu;
    return y ^ (y >> 16);
}
unsigned f2016(unsigned x)
{
    unsigned y = x * 0x334beb55u + 0x4ffefafdu;
    y ^= y >> 11;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x1cb823f3u; else y ^= 0x94873a43u;
    y -= x >> 2;
    y *= 0x842668c1u;
    return y ^ (y >> 16);
}
unsigned f2017(unsigned x)
{
    unsigned y = x * 0x9e143f4bu + 0x3723aebbu;
    y ^= y >> 10;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xf9108fd9u; else y ^= 0x30f13f31u;
    y -= x >> 7;
    y *= 0xa8df0617u;
    return y ^ (y >> 16);
}
unsigned f2018(unsigned x)
{
    unsigned y = x * 0x2b0581f1u + 0x6e8fa369u;
    y ^= y >> 9;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xe328c1efu; else y ^= 0x8f85468fu;
    y -= x >> 4;
    y *= 0x98d8cd1du;
    return y ^ (y >> 16);
}
unsigned f2019(unsigned x)
{
    unsigned y = x * 0x72c320c7u + 0xf0357887u;
    y ^= y >> 15;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x10e7a3b5u; else y ^= 0x17b9bbddu;
    y -= x >> 5;
    y *= 0x1b408353u;
    return y ^ (y >> 16);
}
unsigned f2020(unsigned x)
{
    unsigned y = x * 0xa0f7b54du + 0x877d8995u;
    y ^= y >> 9;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x2e9d2aabu; else y ^= 0xe567269bu;
    y -= x >> 2;
    y *= 0x5190da39u;
    return y ^ (y >> 16);
}
unsigned f2021(unsigned x)
{
    unsigned y = x * 0x024c6503u + 0xe2d9ce13u;
    y ^= y >> 12;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x2938b851u; else y ^= 0xb32f0a49u;
    y -= x >> 4;
    y *= 0x1d9fcf4fu;
    return y ^ (y >> 16);
}
unsigned f2022(unsigned x)
{
    unsigned y = x * 0x530b4169u + 0xc828b981u;
    y ^= y >> 4;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xdca27a27u; else y ^= 0x91c9c667u;
    y -= x >> 2;
    y *= 0x28070c15u;
    return y ^ (y >> 16);
}
unsigned f2023(unsigned x)
{
    unsigned y = x * 0xf344a7ffu + 0xebdf1b5fu;
    y ^= y >> 15;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xb2cfc9adu; else y ^= 0x18f37675u;
    y -= x >> 3;
    y *= 0x213f460bu;
    return y ^ (y >> 16);
}
unsigned f2024(unsigned x)
{
    unsigned y = x * 0x080fa245u + 0xf6b0ff2du;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xc0ea8c63u; else y ^= 0x106fd1f3u;
    y -= x >> 6;
    y *= 0x26869eb1u;
    return y ^ (y >> 16);
}
unsigned f2025(unsigned x)
{
    unsigned y = x * 0x6a3d45bbu + 0x0f318c6bu;
    y ^= y >> 15;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x56a393c9u; else y ^= 0xcf5d0c61u;
    y -= x >> 7;
    y *= 0xd86a0387u;
    return y ^ (y >> 16);
}
unsigned f2026(unsigned x)
{
    unsigned y = x * 0xc19713e1u + 0xb4a1e699u;
    y ^= y >> 7;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x7087fd5fu; else y ^= 0x2dcdb53fu;
    y -= x >> 2;
    y *= 0x5b898e0du;
    return y ^ (y >> 16);
}
unsigned f2027(unsigned x)
{
    unsigned y = x * 0x80805a37u + 0x4de70d37u;
    y ^= y >> 14;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xc0f192a5u; else y ^= 0xd061980du;
    y -= x >> 5;
    y *= 0x5cefe3c3u;
    return y ^ (y >> 16);
}
unsigned f2028(unsigned x)
{
    unsigned y = x * 0x4e92923du + 0x735ebbc5u;
    y ^= y >> 7;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x3bea291bu; else y ^= 0x3f559c4bu;
    y -= x >> 2;
    y *= 0xfa149629u;
    return y ^ (y >> 16);
}
unsigned f2029(unsigned x)
{
    unsigned y = x * 0x018cc173u + 0x1c0b49c3u;
    y ^= y >> 14;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xf11a0241u; else y ^= 0x9242a579u;
    y -= x >> 1;
    y *= 0x496182bfu;
    return y ^ (y >> 16);
}
unsigned f2030(unsigned x)
{
    unsigned y = x * 0x3aadd959u + 0x664e8ab1u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0xb3992b97u; else y ^= 0xef837317u;
    y -= x >> 6;
    y *= 0xe2d33305u;
    return y ^ (y >> 16);
}
unsigned f2031(unsigned x)
{
    unsigned y = x * 0x4b52176fu + 0x222bae0fu;
    y ^= y >> 6;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x4a3bde9du; else y ^= 0xa1f980a5u;
    y -= x >> 6;
    y *= 0x610c3c7bu;
    return y ^ (y >> 16);
}
unsigned f2032(unsigned x)
{
    unsigned y = x * 0xd66b6535u + 0x7ec81f5du;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0xd3b1e0d3u; else y ^= 0x89a8e5a3u;
    y -= x >> 3;
    y *= 0x11f3a0a1u;
    return y ^ (y >> 16);
}
unsigned f2033(unsigned x)
{
    unsigned y = x * 0xed2cb82bu + 0xb6a3661bu;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x6090e3b9u; else y ^= 0x1b633591u;
    y -= x >> 2;
    y *= 0x22b62cf7u;
    return y ^ (y >> 16);
}
unsigned f2034(unsigned x)
{
    unsigned y = x * 0xd40071d1u + 0x3dbe05c9u;
    y ^= y >> 4;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xb221e4cfu; else y ^= 0x71795fefu;
    y -= x >> 2;
    y *= 0x2dc2dafdu;
    return y ^ (y >> 16);
}
unsigned f2035(unsigned x)
{
    unsigned y = x * 0x61a1bfa7u + 0x3aa75de7u;
    y ^= y >> 14;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x3f898d95u; else y ^= 0x0b2c903du;
    y -= x >> 3;
    y *= 0x621a3033u;
    return y ^ (y >> 16);
}
unsigned f2036(unsigned x)
{
    unsigned y = x * 0xb4f0fb2du + 0xe72a89f5u;
    y ^= y >> 4;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x4ba3938bu; else y ^= 0x32560dfbu;
    y -= x >> 3;
    y *= 0x32089e19u;
    return y ^ (y >> 16);
}
unsigned f2037(unsigned x)
{
    unsigned y = x * 0xfedb09e3u + 0x47124173u;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xa4a91831u; else y ^= 0x867e1ca9u;
    y -= x >> 2;
    y *= 0xc423e22fu;
    return y ^ (y >> 16);
}
unsigned f2038(unsigned x)
{
    unsigned y = x * 0x046bbd49u + 0x633bb7e1u;
    y ^= y >> 3;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xcb7a0907u; else y ^= 0x5259dbc7u;
    y -= x >> 7;
    y *= 0xf42365f5u;
    return y ^ (y >> 16);
}
unsigned f2039(unsigned x)
{
    unsigned y = x * 0xf9e332dfu + 0x54f07cbfu;
    y ^= y >> 13;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x6b217f8du; else y ^= 0x046826d5u;
    y -= x >> 1;
    y *= 0xb9eb9eebu;
    return y ^ (y >> 16);
}
unsigned f2040(unsigned x)
{
    unsigned y = x * 0x1a663425u + 0xd93f5b8du;
    y ^= y >> 5;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x69ed2143u; else y ^= 0xd5257553u;
    y -= x >> 7;
    y *= 0xfbe46e91u;
    return y ^ (y >> 16);
}
unsigned f2041(unsigned x)
{
    unsigned y = x * 0x18a1969bu + 0x4dcc3bcbu;
    y ^= y >> 3;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x242f7fa9u; else y ^= 0x450ebac1u;
    y -= x >> 7;
    y *= 0x56728267u;
    return y ^ (y >> 16);
}
unsigned f2042(unsigned x)
{
    unsigned y = x * 0xe3789bc1u + 0xd04f00f9u;
    y ^= y >> 13;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xbd85783fu; else y ^= 0x1a6b469fu;
    y -= x >> 2;
    y *= 0xed2bb3edu;
    return y ^ (y >> 16);
}
unsigned f2043(unsigned x)
{
    unsigned y = x * 0x6e965117u + 0x2fb96a97u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x98369485u; else y ^= 0xd295a46du;
    y -= x >> 1;
    y *= 0x1b1e68a3u;
    return y ^ (y >> 16);
}
unsigned f2044(unsigned x)
{
    unsigned y = x * 0xe979f01du + 0x61bbf425u;
    y ^= y >> 9;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x1b0869fbu; else y ^= 0x843b7babu;
    y -= x >> 7;
    y *= 0x7e43f209u;
    return y ^ (y >> 16);
}
unsigned f2045(unsigned x)
{
    unsigned y = x * 0x40563e53u + 0xb121b523u;
    y ^= y >> 15;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xac9cfa21u; else y ^= 0xe7cc6fd9u;
    y -= x >> 2;
    y *= 0x96f5ed9fu;
    return y ^ (y >> 16);
}
unsigned f2046(unsigned x)
{
    unsigned y = x * 0x98dbed39u + 0xc93b4111u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x60341277u; else y ^= 0x11100077u;
    y -= x >> 3;
    y *= 0xb6fea4e5u;
    return y ^ (y >> 16);
}
unsigned f2047(unsigned x)
{
    unsigned y = x * 0xe9c6fa4fu + 0x9050876fu;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xea67ac7du; else y ^= 0x489a6905u;
    y -= x >> 7;
    y *= 0x749c6d5bu;
    return y ^ (y >> 16);
}
unsigned f2048(unsigned x)
{
    unsigned y = x * 0x7ec70f15u + 0x5ed1b3bdu;
    y ^= y >> 10;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x453b4db3u; else y ^= 0xd5988103u;
    y -= x >> 3;
    y *= 0xf4900881u;
    return y ^ (y >> 16);
}
unsigned f2049(unsigned x)
{
    unsigned y = x * 0x631ae10bu + 0xfabf0d7bu;
    y ^= y >> 13;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xa1966799u; else y ^= 0x582a9bf1u;
    y -= x >> 5;
    y *= 0x530e03d7u;
    return y ^ (y >> 16);
}
unsigned f2050(unsigned x)
{
    unsigned y = x * 0xfbf691b1u + 0xc67fd829u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x1101b7afu; else y ^= 0x0246694fu;
    y -= x >> 5;
    y *= 0xee2b18ddu;
    return y ^ (y >> 16);
}
unsigned f2051(unsigned x)
{
    unsigned y = x * 0xc08d0e87u + 0x38203347u;
    y ^= y >> 12;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x653fa775u; else y ^= 0x78d7d49du;
    y -= x >> 7;
    y *= 0x851b8d13u;
    return y ^ (y >> 16);
}
unsigned f2052(unsigned x)
{
    unsigned y = x * 0xa854710du + 0xe1adfa55u;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x4c17ac6bu; else y ^= 0xe098e55bu;
    y -= x >> 6;
    y *= 0xb65d91f9u;
    return y ^ (y >> 16);
}
unsigned f2053(unsigned x)
{
    unsigned y = x * 0xc8dd5ec3u + 0x852ca4d3u;
    y ^= y >> 4;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x5c6ca811u; else y ^= 0x81d89f09u;
    y -= x >> 3;
    y *= 0x93a6a50fu;
    return y ^ (y >> 16);
}
unsigned f2054(unsigned x)
{
    unsigned y = x * 0x63556929u + 0xce582641u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xce7647e7u; else y ^= 0xf428e127u;
    y -= x >> 1;
    y *= 0x752befd5u;
    return y ^ (y >> 16);
}
unsigned f2055(unsigned x)
{
    unsigned y = x * 0x7e8c6dbfu + 0xca2ece1fu;
    y ^= y >> 15;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0xa3b5656du; else y ^= 0xd6ab4735u;
    y -= x >> 5;
    y *= 0x1e9da7cbu;
    return y ^ (y >> 16);
}
unsigned f2056(unsigned x)
{
    unsigned y = x * 0xcd14f605u + 0xfffa27edu;
    y ^= y >> 10;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x43fb6623u; else y ^= 0x2b7508b3u;
    y -= x >> 7;
    y *= 0x56ed6e71u;
    return y ^ (y >> 16);
}
unsigned f2057(unsigned x)
{
    unsigned y = x * 0x37d7977bu + 0x994edb2bu;
    y ^= y >> 9;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xbb9c9b89u; else y ^= 0x6c41d921u;
    y -= x >> 3;
    y *= 0x78b7b147u;
    return y ^ (y >> 16);
}
unsigned f2058(unsigned x)
{
    unsigned y = x * 0xa43153a1u + 0x3e3b8b59u;
    y ^= y >> 8;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x03a5a31fu; else y ^= 0xcc6dc7ffu;
    y -= x >> 4;
    y *= 0xebe809cdu;
    return y ^ (y >> 16);
}
unsigned f2059(unsigned x)
{
    unsigned y = x * 0xa174f7f7u + 0xa09eb7f7u;
    y ^= y >> 8;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xbfabc665u; else y ^= 0xc7ee20cdu;
    y -= x >> 3;
    y *= 0x19f09d83u;
    return y ^ (y >> 16);
}
unsigned f2060(unsigned x)
{
    unsigned y = x * 0x44677dfdu + 0x155b9c85u;
    y ^= y >> 11;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xd5905adbu; else y ^= 0x88c14b0bu;
    y -= x >> 6;
    y *= 0xf4ac7de9u;
    return y ^ (y >> 16);
}
unsigned f2061(unsigned x)
{
    unsigned y = x * 0xc80f6b33u + 0x7be61083u;
    y ^= y >> 10;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xe24f2201u; else y ^= 0xc40daa39u;
    y -= x >> 3;
    y *= 0xc4c5087fu;
    return y ^ (y >> 16);
}
unsigned f2062(unsigned x)
{
    unsigned y = x * 0x41ef3119u + 0x045d6771u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x03afa957u; else y ^= 0xe5e77dd7u;
    y -= x >> 2;
    y *= 0x573246c5u;
    return y ^ (y >> 16);
}
unsigned f2063(unsigned x)
{
    unsigned y = x * 0x04828d2fu + 0x922e50cfu;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x6971aa5du; else y ^= 0xa675c165u;
    y -= x >> 3;
    y *= 0xfa2e4e3bu;
    return y ^ (y >> 16);
}
unsigned f2064(unsigned x)
{
    unsigned y = x * 0xdd96e8f5u + 0x74f3b81du;
    y ^= y >> 10;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xd14c6a93u; else y ^= 0xe4ee0c63u;
    y -= x >> 7;
    y *= 0xb8b3a061u;
    return y ^ (y >> 16);
}
unsigned f2065(unsigned x)
{
    unsigned y = x * 0x66d6b9ebu + 0x6b0ea4dbu;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x27d91b79u; else y ^= 0xd49f7251u;
    y -= x >> 1;
    y *= 0x185e8ab7u;
    return y ^ (y >> 16);
}
unsigned f2066(unsigned x)
{
    unsigned y = x * 0xcd9fe191u + 0x492d1a89u;
    y ^= y >> 11;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x35403a8fu; else y ^= 0x960462afu;
    y -= x >> 2;
    y *= 0xf84986bdu;
    return y ^ (y >> 16);
}
unsigned f2067(unsigned x)
{
    unsigned y = x * 0xfbfd0d67u + 0xa7b7f8a7u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x2f41f155u; else y ^= 0x319388fdu;
    y -= x >> 7;
    y *= 0x403c99f3u;
    return y ^ (y >> 16);
}
unsigned f2068(unsigned x)
{
    unsigned y = x * 0x975a16edu + 0x8adfdab5u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x72f1754bu; else y ^= 0x03c7acbbu;
    y -= x >> 6;
    y *= 0x8647b5d9u;
    return y ^ (y >> 16);
}
unsigned f2069(unsigned x)
{
    unsigned y = x * 0x0a4b63a3u + 0x8bc0f833u;
    y ^= y >> 13;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x373b67f1u; else y ^= 0xf1969169u;
    y -= x >> 5;
    y *= 0xdda017efu;
    return y ^ (y >> 16);
}
unsigned f2070(unsigned x)
{
    unsigned y = x * 0x75804509u + 0x88d604a1u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xee0f36c7u; else y ^= 0xa24ed687u;
    y -= x >> 7;
    y *= 0x5458a9b5u;
    return y ^ (y >> 16);
}
unsigned f2071(unsigned x)
{
    unsigned y = x * 0x20b8589fu + 0xc1b20f7fu;
    y ^= y >> 5;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xf4c37b4du; else y ^= 0x6f94d795u;
    y -= x >> 7;
    y *= 0x6e4d60abu;
    return y ^ (y >> 16);
}
unsigned f2072(unsigned x)
{
    unsigned y = x * 0x8753e7e5u + 0x6db9644du;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x550d5b03u; else y ^= 0x2df68c13u;
    y -= x >> 4;
    y *= 0xda599e51u;
    return y ^ (y >> 16);
}
unsigned f2073(unsigned x)
{
    unsigned y = x * 0x94d7485bu + 0xc7516a8bu;
    y ^= y >> 9;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x5ea2e769u; else y ^= 0x504e6781u;
    y -= x >> 4;
    y *= 0xe3b19027u;
    return y ^ (y >> 16);
}
unsigned f2074(unsigned x)
{
    unsigned y = x * 0xc4793b81u + 0x1cbf85b9u;
    y ^= y >> 9;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xfe607dffu; else y ^= 0xa5ed395fu;
    y -= x >> 5;
    y *= 0x6bf68fadu;
    return y ^ (y >> 16);
}
unsigned f2075(unsigned x)
{
    unsigned y = x * 0xcb944ed7u + 0x2daef557u;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x9a892845u; else y ^= 0xff430d2du;
    y -= x >> 3;
    y *= 0xbb5e8263u;
    return y ^ (y >> 16);
}
unsigned f2076(unsigned x)
{
    unsigned y = x * 0xf1933bddu + 0xe015b4e5u;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x1479fbbbu; else y ^= 0xce7f0a6bu;
    y -= x >> 2;
    y *= 0xdb0639c9u;
    return y ^ (y >> 16);
}
unsigned f2077(unsigned x)
{
    unsigned y = x * 0x68b04813u + 0x98f05be3u;
    y ^= y >> 10;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x0ee879e1u; else y ^= 0x515e5499u;
    y -= x >> 2;
    y *= 0xaa46d35fu;
    return y ^ (y >> 16);
}
unsigned f2078(unsigned x)
{
    unsigned y = x * 0x919fa4f9u + 0x350cfdd1u;
    y ^= y >> 6;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xec83f037u; else y ^= 0x6721eb37u;
    y -= x >> 1;
    y *= 0x22a618a5u;
    return y ^ (y >> 16);
}
unsigned f2079(unsigned x)
{
    unsigned y = x * 0x40fcd00fu + 0x2bdd0a2fu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xd591d83du; else y ^= 0xd96389c5u;
    y -= x >> 6;
    y *= 0x76b9df1bu;
    return y ^ (y >> 16);
}
unsigned f2080(unsigned x)
{
    unsigned y = x * 0x9012f2d5u + 0xc2062c7du;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xa3dd3773u; else y ^= 0x004187c3u;
    y -= x >> 7;
    y *= 0x97166841u;
    return y ^ (y >> 16);
}
unsigned f2081(unsigned x)
{
    unsigned y = x * 0xab5842cbu + 0xcb2a2c3bu;
    y ^= y >> 6;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x8b10ff59u; else y ^= 0x3a19b8b1u;
    y -= x >> 3;
    y *= 0x5d1fc197u;
    return y ^ (y >> 16);
}
unsigned f2082(unsigned x)
{
    unsigned y = x * 0x1fb46171u + 0x421dcce9u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xe0556d6fu; else y ^= 0x1ccb4c0fu;
    y -= x >> 6;
    y *= 0xd656249du;
    return y ^ (y >> 16);
}
unsigned f2083(unsigned x)
{
    unsigned y = x * 0x8c69bc47u + 0x6486ae07u;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x36c86b35u; else y ^= 0x8237ad5du;
    y -= x >> 5;
    y *= 0x1b7556d3u;
    return y ^ (y >> 16);
}
unsigned f2084(unsigned x)
{
    unsigned y = x * 0x0a39eccdu + 0xf2982b15u;
    y ^= y >> 6;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x4f28ee2bu; else y ^= 0x0b7a641bu;
    y -= x >> 6;
    y *= 0x757f09b9u;
    return y ^ (y >> 16);
}
unsigned f2085(unsigned x)
{
    unsigned y = x * 0x391d1883u + 0x25673b93u;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xc7cd57d1u; else y ^= 0x5e0ff3c9u;
    y -= x >> 3;
    y *= 0x7f883acfu;
    return y ^ (y >> 16);
}
unsigned f2086(unsigned x)
{
    unsigned y = x * 0x6ca450e9u + 0xce0d5301u;
    y ^= y >> 15;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x3ebcd5a7u; else y ^= 0xa3e3bbe7u;
    y -= x >> 4;
    y *= 0x26e19395u;
    return y ^ (y >> 16);
}
unsigned f2087(unsigned x)
{
    unsigned y = x * 0x0bdef37fu + 0x4d9240dfu;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x6283c12du; else y ^= 0xaafcd7f5u;
    y -= x >> 1;
    y *= 0x13f2c98bu;
    return y ^ (y >> 16);
}
unsigned f2088(unsigned x)
{
    unsigned y = x * 0x9c5b09c5u + 0xa15510adu;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x6f1affe3u; else y ^= 0xd341ff73u;
    y -= x >> 4;
    y *= 0xd4e0fe31u;
    return y ^ (y >> 16);
}
unsigned f2089(unsigned x)
{
    unsigned y = x * 0x4898a93bu + 0x096be9ebu;
    y ^= y >> 7;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x7afa6349u; else y ^= 0xb88c65e1u;
    y -= x >> 1;
    y *= 0x47d81f07u;
    return y ^ (y >> 16);
}
unsigned f2090(unsigned x)
{
    unsigned y = x * 0xb1085361u + 0xc632f019u;
    y ^= y >> 7;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xf52e08dfu; else y ^= 0xa5019abfu;
    y -= x >> 3;
    y *= 0xed8f458du;
    return y ^ (y >> 16);
}
unsigned f2091(unsigned x)
{
    unsigned y = x * 0xab6c55b7u + 0x800222b7u;
    y ^= y >> 6;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x7806ba25u; else y ^= 0x436c698du;
    y -= x >> 3;
    y *= 0x2d601743u;
    return y ^ (y >> 16);
}
unsigned f2092(unsigned x)
{
    unsigned y = x * 0xef3529bdu + 0x0fc23d45u;
    y ^= y >> 5;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xccbd4c9bu; else y ^= 0x330cb9cbu;
    y -= x >> 6;
    y *= 0xdb0925a9u;
    return y ^ (y >> 16);
}
unsigned f2093(unsigned x)
{
    unsigned y = x * 0xbe30d4f3u + 0x00d89743u;
    y ^= y >> 13;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x5b2101c1u; else y ^= 0xf6166ef9u;
    y -= x >> 1;
    y *= 0xaaf34e3fu;
    return y ^ (y >> 16);
}
unsigned f2094(unsigned x)
{
    unsigned y = x * 0x0fa548d9u + 0x34a20431u;
    y ^= y >> 4;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x7528e717u; else y ^= 0xa9d74897u;
    y -= x >> 2;
    y *= 0x64921a85u;
    return y ^ (y >> 16);
}
unsigned f2095(unsigned x)
{
    unsigned y = x * 0xd0adc2efu + 0xfd74b38fu;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xa900361du; else y ^= 0xfb3bc225u;
    y -= x >> 1;
    y *= 0xbb371ffbu;
    return y ^ (y >> 16);
}
unsigned f2096(unsigned x)
{
    unsigned y = x * 0x1f732cb5u + 0xc2e110ddu;
    y ^= y >> 9;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xb4e5b453u; else y ^= 0x4c2af323u;
    y -= x >> 6;
    y *= 0x74706021u;
    return y ^ (y >> 16);
}
unsigned f2097(unsigned x)
{
    unsigned y = x * 0x2f977babu + 0x3aa9a39bu;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x8ef61339u; else y ^= 0xedf16f11u;
    y -= x >> 4;
    y *= 0x17c9a877u;
    return y ^ (y >> 16);
}
unsigned f2098(unsigned x)
{
    unsigned y = x * 0x74ec1151u + 0x69a9ef49u;
    y ^= y >> 12;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x5fb9504fu; else y ^= 0x22b3256fu;
    y -= x >> 5;
    y *= 0x7e88f27du;
    return y ^ (y >> 16);
}
unsigned f2099(unsigned x)
{
    unsigned y = x * 0xf64b1b27u + 0x65a45367u;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x010b1515u; else y ^= 0x339c41bdu;
    y -= x >> 1;
    y *= 0x6abdc3b3u;
    return y ^ (y >> 16);
}
unsigned f2100(unsigned x)
{
    unsigned y = x * 0xf52bf2adu + 0x24aeeb75u;
    y ^= y >> 8;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xbbb6170bu; else y ^= 0xc3490b7bu;
    y -= x >> 2;
    y *= 0x83bb8d99u;
    return y ^ (y >> 16);
}
unsigned f2101(unsigned x)
{
    unsigned y = x * 0x974a7d63u + 0xf8b76ef3u;
    y ^= y >> 9;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x4cda77b1u; else y ^= 0x8b9cc629u;
    y -= x >> 6;
    y *= 0xe2d70dafu;
    return y ^ (y >> 16);
}
unsigned f2102(unsigned x)
{
    unsigned y = x * 0xa6798cc9u + 0x95561161u;
    y ^= y >> 15;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xe0f72487u; else y ^= 0x5bff9147u;
    y -= x >> 1;
    y *= 0x6dfead75u;
    return y ^ (y >> 16);
}
unsigned f2103(unsigned x)
{
    unsigned y = x * 0xf7783e5fu + 0x1be7623fu;
    y ^= y >> 9;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x5d2e370du; else y ^= 0x60bb4855u;
    y -= x >> 7;
    y *= 0xc685e26bu;
    return y ^ (y >> 16);
}
unsigned f2104(unsigned x)
{
    unsigned y = x * 0x4b625ba5u + 0x95a52d0du;
    y ^= y >> 5;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x301c54c3u; else y ^= 0xedef62d3u;
    y -= x >> 1;
    y *= 0x413b8e11u;
    return y ^ (y >> 16);
}
unsigned f2105(unsigned x)
{
    unsigned y = x * 0xb813ba1bu + 0xed36594bu;
    y ^= y >> 8;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xaa5b0f29u; else y ^= 0x2853d441u;
    y -= x >> 5;
    y *= 0x61a35de7u;
    return y ^ (y >> 16);
}
unsigned f2106(unsigned x)
{
    unsigned y = x * 0x82969b41u + 0xd0edca79u;
    y ^= y >> 12;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xbb8643bfu; else y ^= 0x63c2ec1fu;
    y -= x >> 2;
    y *= 0x5cea2b6du;
    return y ^ (y >> 16);
}
unsigned f2107(unsigned x)
{
    unsigned y = x * 0x0b750c97u + 0x5cb04017u;
    y ^= y >> 8;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x935c7c05u; else y ^= 0xdb4235edu;
    y -= x >> 1;
    y *= 0x69ed5c23u;
    return y ^ (y >> 16);
}
unsigned f2108(unsigned x)
{
    unsigned y = x * 0xa785479du + 0xee3935a5u;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x3f524d7bu; else y ^= 0xf002592bu;
    y -= x >> 2;
    y *= 0xca6d4189u;
    return y ^ (y >> 16);
}
unsigned f2109(unsigned x)
{
    unsigned y = x * 0x308911d3u + 0x8836c2a3u;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x9bb0b9a1u; else y ^= 0x548df959u;
    y -= x >> 4;
    y *= 0xb642791fu;
    return y ^ (y >> 16);
}
unsigned f2110(unsigned x)
{
    unsigned y = x * 0x6fb81cb9u + 0x98747a91u;
    y ^= y >> 10;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x04168df7u; else y ^= 0xdf1f95f7u;
    y -= x >> 4;
    y *= 0x542e4c65u;
    return y ^ (y >> 16);
}
unsigned f2111(unsigned x)
{
    unsigned y = x * 0x710d65cfu + 0x430d4cefu;
    y ^= y >> 3;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xc9f4c3fdu; else y ^= 0x21d66a85u;
    y -= x >> 2;
    y *= 0xe49e10dbu;
    return y ^ (y >> 16);
}
unsigned f2112(unsigned x)
{
    unsigned y = x * 0x00ef9695u + 0x705c653du;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xc85de133u; else y ^= 0xc9424e83u;
    y -= x >> 5;
    y *= 0xe1798801u;
    return y ^ (y >> 16);
}
unsigned f2113(unsigned x)
{
    unsigned y = x * 0x3e8c648bu + 0x35250afbu;
    y ^= y >> 7;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x23405719u; else y ^= 0x117e9571u;
    y -= x >> 2;
    y *= 0x4ad43f57u;
    return y ^ (y >> 16);
}
unsigned f2114(unsigned x)
{
    unsigned y = x * 0xfbfef131u + 0xb42981a9u;
    y ^= y >> 5;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x8ce3e32fu; else y ^= 0xcfd3eecfu;
    y -= x >> 7;
    y *= 0x5319f05du;
    return y ^ (y >> 16);
}
unsigned f2115(unsigned x)
{
    unsigned y = x * 0xca192a07u + 0xbe28e8c7u;
    y ^= y >> 6;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xff41eef5u; else y ^= 0x8a99461du;
    y -= x >> 1;
    y *= 0x4e0de093u;
    return y ^ (y >> 16);
}
unsigned f2116(unsigned x)
{
    unsigned y = x * 0xb868288du + 0x28fc1bd5u;
    y ^= y >> 4;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xdf90efebu; else y ^= 0x52cba2dbu;
    y -= x >> 7;
    y *= 0xdcb54179u;
    return y ^ (y >> 16);
}
unsigned f2117(unsigned x)
{
    unsigned y = x * 0x32cb9243u + 0x88499253u;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xb11ac791u; else y ^= 0x7a950889u;
    y -= x >> 4;
    y *= 0xfd04908fu;
    return y ^ (y >> 16);
}
unsigned f2118(unsigned x)
{
    unsigned y = x * 0xacb7f8a9u + 0x92083fc1u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x01362367u; else y ^= 0x49ba56a7u;
    y -= x >> 3;
    y *= 0x96e7f755u;
    return y ^ (y >> 16);
}
unsigned f2119(unsigned x)
{
    unsigned y = x * 0x26fc393fu + 0x76c9739fu;
    y ^= y >> 8;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xc0fadcedu; else y ^= 0x64a828b5u;
    y -= x >> 1;
    y *= 0x88feab4bu;
    return y ^ (y >> 16);
}
unsigned f2120(unsigned x)
{
    unsigned y = x * 0xbfa1dd85u + 0xc181b96du;
    y ^= y >> 13;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x020959a3u; else y ^= 0x2c96b633u;
    y -= x >> 3;
    y *= 0xc6214df1u;
    return y ^ (y >> 16);
}
unsigned f2121(unsigned x)
{
    unsigned y = x * 0x94407afbu + 0x5c48b8abu;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xb27ceb09u; else y ^= 0xdefcb2a1u;
    y -= x >> 5;
    y *= 0xf98b4cc7u;
    return y ^ (y >> 16);
}
unsigned f2122(unsigned x)
{
    unsigned y = x * 0xfddc1321u + 0x0f4814d9u;
    y ^= y >> 11;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xb0e12e9fu; else y ^= 0x18492d7fu;
    y -= x >> 4;
    y *= 0x123f414du;
    return y ^ (y >> 16);
}
unsigned f2123(unsigned x)
{
    unsigned y = x * 0xc2267377u + 0xa4d14d77u;
    y ^= y >> 5;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x13c26de5u; else y ^= 0x899c724du;
    y -= x >> 2;
    y *= 0x36fe5103u;
    return y ^ (y >> 16);
}
unsigned f2124(unsigned x)
{
    unsigned y = x * 0xf0bb957du + 0xc1529e05u;
    y ^= y >> 13;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xf930fe5bu; else y ^= 0x9af7e88bu;
    y -= x >> 4;
    y *= 0xaaea8d69u;
    return y ^ (y >> 16);
}
unsigned f2125(unsigned x)
{
    unsigned y = x * 0xf3b0feb3u + 0xdfa2de03u;
    y ^= y >> 11;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x514fa181u; else y ^= 0x4b1cf3b9u;
    y -= x >> 6;
    y *= 0x47ac53ffu;
    return y ^ (y >> 16);
}
unsigned f2126(unsigned x)
{
    unsigned y = x * 0x91902099u + 0xb1dc60f1u;
    y ^= y >> 10;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x0bc4e4d7u; else y ^= 0x5412d357u;
    y -= x >> 6;
    y *= 0x14b2ae45u;
    return y ^ (y >> 16);
}
unsigned f2127(unsigned x)
{
    unsigned y = x * 0x6b93b8afu + 0xd4bed64fu;
    y ^= y >> 7;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x8aa781ddu; else y ^= 0x5f0b82e5u;
    y -= x >> 1;
    y *= 0x5be6b1bbu;
    return y ^ (y >> 16);
}
unsigned f2128(unsigned x)
{
    unsigned y = x * 0x95c03075u + 0x3f50299du;
    y ^= y >> 4;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x6e3dbe13u; else y ^= 0x541f99e3u;
    y -= x >> 3;
    y *= 0x1ae9dfe1u;
    return y ^ (y >> 16);
}
unsigned f2129(unsigned x)
{
    unsigned y = x * 0x6f2efd6bu + 0x9234625bu;
    y ^= y >> 4;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x63a7caf9u; else y ^= 0x82192bd1u;
    y -= x >> 1;
    y *= 0x04b78637u;
    return y ^ (y >> 16);
}
unsigned f2130(unsigned x)
{
    unsigned y = x * 0x8fa50111u + 0x51f48409u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xcd4d260fu; else y ^= 0xe845a82fu;
    y -= x >> 7;
    y *= 0x22411e3du;
    return y ^ (y >> 16);
}
unsigned f2131(unsigned x)
{
    unsigned y = x * 0xa44be8e7u + 0x9d2c6e27u;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x8ea4f8d5u; else y ^= 0x4806ba7du;
    y -= x >> 6;
    y *= 0xb15dad73u;
    return y ^ (y >> 16);
}
unsigned f2132(unsigned x)
{
    unsigned y = x * 0x20268e6du + 0x0357bc35u;
    y ^= y >> 3;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x2db178cbu; else y ^= 0x3d9a2a3bu;
    y -= x >> 2;
    y *= 0xd8242559u;
    return y ^ (y >> 16);
}
unsigned f2133(unsigned x)
{
    unsigned y = x * 0xe5985723u + 0x32b5a5b3u;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x8b464771u; else y ^= 0x6750bae9u;
    y -= x >> 4;
    y *= 0x4f88c36fu;
    return y ^ (y >> 16);
}
unsigned f2134(unsigned x)
{
    unsigned y = x * 0x35179489u + 0x337bde21u;
    y ^= y >> 9;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xd7f1d247u; else y ^= 0x082c0c07u;
    y -= x >> 4;
    y *= 0xfad57135u;
    return y ^ (y >> 16);
}
unsigned f2135(unsigned x)
{
    unsigned y = x * 0x69e2e41fu + 0x445074ffu;
    y ^= y >> 8;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xd621b2cdu; else y ^= 0x869b7915u;
    y -= x >> 6;
    y *= 0xaa55242bu;
    return y ^ (y >> 16);
}
unsigned f2136(unsigned x)
{
    unsigned y = x * 0x10518f65u + 0x17c2b5cdu;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x1ada0e83u; else y ^= 0x19cff993u;
    y -= x >> 2;
    y *= 0xb64a3dd1u;
    return y ^ (y >> 16);
}
unsigned f2137(unsigned x)
{
    unsigned y = x * 0xda16ebdbu + 0x9c3b080bu;
    y ^= y >> 6;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x8517f6e9u; else y ^= 0xd7df0101u;
    y -= x >> 2;
    y *= 0xe407eba7u;
    return y ^ (y >> 16);
}
unsigned f2138(unsigned x)
{
    unsigned y = x * 0x9390bb01u + 0x8f99cf39u;
    y ^= y >> 14;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xc0b6c97fu; else y ^= 0x94ac5edfu;
    y -= x >> 6;
    y *= 0xd1c6872du;
    return y ^ (y >> 16);
}
unsigned f2139(unsigned x)
{
    unsigned y = x * 0xb1f88a57u + 0x557d4ad7u;
    y ^= y >> 11;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x0c708fc5u; else y ^= 0x8d531eadu;
    y -= x >> 7;
    y *= 0x268af5e3u;
    return y ^ (y >> 16);
}
unsigned f2140(unsigned x)
{
    unsigned y = x * 0x0d10135du + 0xcae67665u;
    y ^= y >> 15;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xd3515f3bu; else y ^= 0x258567ebu;
    y -= x >> 5;
    y *= 0xaa390949u;
    return y ^ (y >> 16);
}
unsigned f2141(unsigned x)
{
    unsigned y = x * 0x07a09b93u + 0x93b4e963u;
    y ^= y >> 14;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xa8b5b961u; else y ^= 0xf41b5e19u;
    y -= x >> 2;
    y *= 0x66a8dedfu;
    return y ^ (y >> 16);
}
unsigned f2142(unsigned x)
{
    unsigned y = x * 0x80e55479u + 0x8e31b751u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x0aabebb7u; else y ^= 0x71c900b7u;
    y -= x >> 7;
    y *= 0xb5574025u;
    return y ^ (y >> 16);
}
unsigned f2143(unsigned x)
{
    unsigned y = x * 0x95b8bb8fu + 0x26a14fafu;
    y ^= y >> 13;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xa9506fbdu; else y ^= 0xc0b30b45u;
    y -= x >> 5;
    y *= 0xd609029bu;
    return y ^ (y >> 16);
}
unsigned f2144(unsigned x)
{
    unsigned y = x * 0x2b1cfa55u + 0x20945dfdu;
    y ^= y >> 4;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x027d4af3u; else y ^= 0xa55ad543u;
    y -= x >> 6;
    y *= 0x097967c1u;
    return y ^ (y >> 16);
}
unsigned f2145(unsigned x)
{
    unsigned y = x * 0xa477464bu + 0x856fa9bbu;
    y ^= y >> 8;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x97e46ed9u; else y ^= 0xd9193231u;
    y -= x >> 3;
    y *= 0x5feb7d17u;
    return y ^ (y >> 16);
}
unsigned f2146(unsigned x)
{
    unsigned y = x * 0xb69640f1u + 0xaf62f669u;
    y ^= y >> 4;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x126d18efu; else y ^= 0xcc20518fu;
    y -= x >> 5;
    y *= 0x26367c1du;
    return y ^ (y >> 16);
}
unsigned f2147(unsigned x)
{
    unsigned y = x * 0x2d5b57c7u + 0x4dc6e387u;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xf86c32b5u; else y ^= 0xa8bc9eddu;
    y -= x >> 5;
    y *= 0x4ca52a53u;
    return y ^ (y >> 16);
}
unsigned f2148(unsigned x)
{
    unsigned y = x * 0x649f244du + 0xb399cc95u;
    y ^= y >> 7;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x650fb1abu; else y ^= 0x634ca19bu;
    y -= x >> 4;
    y *= 0xf9c03939u;
    return y ^ (y >> 16);
}
unsigned f2149(unsigned x)
{
    unsigned y = x * 0x55a8cc03u + 0x3293a913u;
    y ^= y >> 12;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x1e14f751u; else y ^= 0xca27dd49u;
    y -= x >> 7;
    y *= 0xe7dba64fu;
    return y ^ (y >> 16);
}
unsigned f2150(unsigned x)
{
    unsigned y = x * 0x21506069u + 0xa508ec81u;
    y ^= y >> 8;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xa9a23127u; else y ^= 0x4e6cb167u;
    y -= x >> 3;
    y *= 0xdeff1b15u;
    return y ^ (y >> 16);
}
unsigned f2151(unsigned x)
{
    unsigned y = x * 0x1ba43effu + 0x0694665fu;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x50dab8adu; else y ^= 0x926d3975u;
    y -= x >> 4;
    y *= 0xc5814d0bu;
    return y ^ (y >> 16);
}
unsigned f2152(unsigned x)
{
    unsigned y = x * 0x40a97145u + 0x0740222du;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x7c867363u; else y ^= 0x1c332cf3u;
    y -= x >> 2;
    y *= 0x106e5db1u;
    return y ^ (y >> 16);
}
unsigned f2153(unsigned x)
{
    unsigned y = x * 0xd28f0cbbu + 0x4ea5476bu;
    y ^= y >> 15;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x3fe432c9u; else y ^= 0xca52bf61u;
    y -= x >> 4;
    y *= 0x01913a87u;
    return y ^ (y >> 16);
}
unsigned f2154(unsigned x)
{
    unsigned y = x * 0x606c92e1u + 0x9c3af999u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x627f145fu; else y ^= 0x4704803fu;
    y -= x >> 4;
    y *= 0xcbb7fd0du;
    return y ^ (y >> 16);
}
unsigned f2155(unsigned x)
{
    unsigned y = x * 0xc9635137u + 0x87cc3837u;
    y ^= y >> 8;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x7c9ee1a5u; else y ^= 0xa13e3b0du;
    y -= x >> 3;
    y *= 0x968b4ac3u;
    return y ^ (y >> 16);
}
unsigned f2156(unsigned x)
{
    unsigned y = x * 0xaabac13du + 0x48ccbec5u;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xf2ab701bu; else y ^= 0xdd42d74bu;
    y -= x >> 3;
    y *= 0x2210b529u;
    return y ^ (y >> 16);
}
unsigned f2157(unsigned x)
{
    unsigned y = x * 0x384fe873u + 0x0d04e4c3u;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x7a9b0141u; else y ^= 0xa5e13879u;
    y -= x >> 3;
    y *= 0xa6b019bfu;
    return y ^ (y >> 16);
}
unsigned f2158(unsigned x)
{
    unsigned y = x * 0x756fb859u + 0xf6cc7db1u;
    y ^= y >> 5;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x8b43a297u; else y ^= 0xbd5a1e17u;
    y -= x >> 3;
    y *= 0x31540205u;
    return y ^ (y >> 16);
}
unsigned f2159(unsigned x)
{
    unsigned y = x * 0x50f46e6fu + 0x48ccb90fu;
    y ^= y >> 14;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x50278d9du; else y ^= 0x50a503a5u;
    y -= x >> 1;
    y *= 0x53fd037bu;
    return y ^ (y >> 16);
}
unsigned f2160(unsigned x)
{
    unsigned y = x * 0xfa3df435u + 0x8101025du;
    y ^= y >> 8;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xad1487d3u; else y ^= 0x518c00a3u;
    y -= x >> 1;
    y *= 0x41e01fa1u;
    return y ^ (y >> 16);
}
unsigned f2161(unsigned x)
{
    unsigned y = x * 0x0d5d3f2bu + 0x9e6ee11bu;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x33ae42b9u; else y ^= 0x6bd6a891u;
    y -= x >> 7;
    y *= 0x82e823f7u;
    return y ^ (y >> 16);
}
unsigned f2162(unsigned x)
{
    unsigned y = x * 0xa38ab0d1u + 0x74ccd8c9u;
    y ^= y >> 6;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xd9bbbbcfu; else y ^= 0x777beaefu;
    y -= x >> 1;
    y *= 0x053209fdu;
    return y ^ (y >> 16);
}
unsigned f2163(unsigned x)
{
    unsigned y = x * 0x19bf76a7u + 0x371048e7u;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x71cf9c95u; else y ^= 0x6592f33du;
    y -= x >> 3;
    y *= 0xa3dc5733u;
    return y ^ (y >> 16);
}
unsigned f2164(unsigned x)
{
    unsigned y = x * 0x2a09ea2du + 0x359a4cf5u;
    y ^= y >> 15;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x90a39a8bu; else y ^= 0xff7b08fbu;
    y -= x >> 1;
    y *= 0xf1417d19u;
    return y ^ (y >> 16);
}
unsigned f2165(unsigned x)
{
    unsigned y = x * 0xf4f4f0e3u + 0x9e7b9c73u;
    y ^= y >> 13;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x583ed731u; else y ^= 0x57726fa9u;
    y -= x >> 7;
    y *= 0x5f75392fu;
    return y ^ (y >> 16);
}
unsigned f2166(unsigned x)
{
    unsigned y = x * 0x7f1a5c49u + 0xce076ae1u;
    y ^= y >> 3;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xc6bf4007u; else y ^= 0xef9446c7u;
    y -= x >> 5;
    y *= 0x749cf4f5u;
    return y ^ (y >> 16);
}
unsigned f2167(unsigned x)
{
    unsigned y = x * 0x23b849dfu + 0xdbad47bfu;
    y ^= y >> 8;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x515dee8du; else y ^= 0x4ff569d5u;
    y -= x >> 7;
    y *= 0xc17b25ebu;
    return y ^ (y >> 16);
}
unsigned f2168(unsigned x)
{
    unsigned y = x * 0x3fe18325u + 0x7ad1fe8du;
    y ^= y >> 11;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xf5068843u; else y ^= 0x76585053u;
    y -= x >> 7;
    y *= 0x7f45ad91u;
    return y ^ (y >> 16);
}
unsigned f2169(unsigned x)
{
    unsigned y = x * 0x12a0dd9bu + 0x711f76cbu;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x2c999ea9u; else y ^= 0x29afedc1u;
    y -= x >> 2;
    y *= 0x3e9f3967u;
    return y ^ (y >> 16);
}
unsigned f2170(unsigned x)
{
    unsigned y = x * 0x2d279ac1u + 0xbb8393f9u;
    y ^= y >> 4;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x99b20f3fu; else y ^= 0x3969919fu;
    y -= x >> 2;
    y *= 0x9c4ba2edu;
    return y ^ (y >> 16);
}
unsigned f2171(unsigned x)
{
    unsigned y = x * 0x02dec817u + 0x70d61597u;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x4f856385u; else y ^= 0xfc35c76du;
    y -= x >> 5;
    y *= 0xb0f74fa3u;
    return y ^ (y >> 16);
}
unsigned f2172(unsigned x)
{
    unsigned y = x * 0xe3f39f1du + 0x74dd7725u;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xc83730fbu; else y ^= 0x6bc836abu;
    y -= x >> 7;
    y *= 0x98299109u;
    return y ^ (y >> 16);
}
unsigned f2173(unsigned x)
{
    unsigned y = x * 0x1db6e553u + 0x902ad023u;
    y ^= y >> 9;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x4bb77921u; else y ^= 0xf2c682d9u;
    y -= x >> 4;
    y *= 0x273a049fu;
    return y ^ (y >> 16);
}
unsigned f2174(unsigned x)
{
    unsigned y = x * 0xd2e74c39u + 0x7104b411u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x24040977u; else y ^= 0xd7de2b77u;
    y -= x >> 7;
    y *= 0x6fe0f3e5u;
    return y ^ (y >> 16);
}
unsigned f2175(unsigned x)
{
    unsigned y = x * 0x8abed14fu + 0xe759126fu;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x1564db7du; else y ^= 0x14b96c05u;
    y -= x >> 3;
    y *= 0x22bab45bu;
    return y ^ (y >> 16);
}
unsigned f2176(unsigned x)
{
    unsigned y = x * 0x285b1e15u + 0x496e16bdu;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x61fb74b3u; else y ^= 0xc94b1c03u;
    y -= x >> 6;
    y *= 0x04d60781u;
    return y ^ (y >> 16);
}
unsigned f2177(unsigned x)
{
    unsigned y = x * 0x24d8e80bu + 0xc8ca087bu;
    y ^= y >> 15;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xd6bd4699u; else y ^= 0x4ba98ef1u;
    y -= x >> 6;
    y *= 0xa0257ad7u;
    return y ^ (y >> 16);
}
unsigned f2178(unsigned x)
{
    unsigned y = x * 0x353a50b1u + 0x868a2b29u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x2cb10eafu; else y ^= 0x8270744fu;
    y -= x >> 6;
    y *= 0xd16bc7ddu;
    return y ^ (y >> 16);
}
unsigned f2179(unsigned x)
{
    unsigned y = x * 0x29f04587u + 0xdc209e47u;
    y ^= y >> 4;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x1c073675u; else y ^= 0xb361b79du;
    y -= x >> 1;
    y *= 0x06fb3413u;
    return y ^ (y >> 16);
}
unsigned f2180(unsigned x)
{
    unsigned y = x * 0x809ee00du + 0x81313d55u;
    y ^= y >> 10;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x0765336bu; else y ^= 0xa9bd605bu;
    y -= x >> 5;
    y *= 0x9a5ff0f9u;
    return y ^ (y >> 16);
}
unsigned f2181(unsigned x)
{
    unsigned y = x * 0x0174c5c3u + 0x69057fd3u;
    y ^= y >> 13;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xd47be711u; else y ^= 0xff887209u;
    y -= x >> 7;
    y *= 0xdbcd7c0fu;
    return y ^ (y >> 16);
}
unsigned f2182(unsigned x)
{
    unsigned y = x * 0x882d8829u + 0x51cf5941u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x8bc0fee7u; else y ^= 0xdabacc27u;
    y -= x >> 6;
    y *= 0xd8e6fed5u;
    return y ^ (y >> 16);
}
unsigned f2183(unsigned x)
{
    unsigned y = x * 0xf59704bfu + 0x7db3191fu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x63e3546du; else y ^= 0x830c0a35u;
    y -= x >> 4;
    y *= 0xd13aaecbu;
    return y ^ (y >> 16);
}
unsigned f2184(unsigned x)
{
    unsigned y = x * 0xe931c505u + 0xd9504aedu;
    y ^= y >> 10;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x1e524d23u; else y ^= 0x46d763b3u;
    y -= x >> 2;
    y *= 0x59882d71u;
    return y ^ (y >> 16);
}
unsigned f2185(unsigned x)
{
    unsigned y = x * 0x7b445e7bu + 0x5d41962bu;
    y ^= y >> 5;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xc0f03a89u; else y ^= 0x254e8c21u;
    y -= x >> 3;
    y *= 0x93a9e847u;
    return y ^ (y >> 16);
}
unsigned f2186(unsigned x)
{
    unsigned y = x * 0x6e79d2a1u + 0xafcb9e59u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xf5c7ba1fu; else y ^= 0x11f392ffu;
    y -= x >> 6;
    y *= 0x4bb978cdu;
    return y ^ (y >> 16);
}
unsigned f2187(unsigned x)
{
    unsigned y = x * 0x64e2eef7u + 0x61b2e2f7u;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x5c5c1565u; else y ^= 0x5111c3cdu;
    y -= x >> 2;
    y *= 0x6bc70483u;
    return y ^ (y >> 16);
}
unsigned f2188(unsigned x)
{
    unsigned y = x * 0x3ef2acfdu + 0x84f09f85u;
    y ^= y >> 9;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x10eca1dbu; else y ^= 0xd6ad860bu;
    y -= x >> 7;
    y *= 0xbe3b9ce9u;
    return y ^ (y >> 16);
}
unsigned f2189(unsigned x)
{
    unsigned y = x * 0x1bcd9233u + 0x3dbeab83u;
    y ^= y >> 4;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x4cc32101u; else y ^= 0xa9233d39u;
    y -= x >> 7;
    y *= 0x93be9f7fu;
    return y ^ (y >> 16);
}
unsigned f2190(unsigned x)
{
    unsigned y = x * 0x29041019u + 0x3e325a71u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x77652057u; else y ^= 0x7e6d28d7u;
    y -= x >> 5;
    y *= 0x443615c5u;
    return y ^ (y >> 16);
}
unsigned f2191(unsigned x)
{
    unsigned y = x * 0xbc8fe42fu + 0x4a5e5bcfu;
    y ^= y >> 9;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xfb40595du; else y ^= 0x0ec84465u;
    y -= x >> 1;
    y *= 0xdb3a153bu;
    return y ^ (y >> 16);
}
unsigned f2192(unsigned x)
{
    unsigned y = x * 0xc6ac77f5u + 0xdeb39b1du;
    y ^= y >> 10;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xe12a1193u; else y ^= 0x59302763u;
    y -= x >> 4;
    y *= 0x3f131f61u;
    return y ^ (y >> 16);
}
unsigned f2193(unsigned x)
{
    unsigned y = x * 0xb1e240ebu + 0x4c191fdbu;
    y ^= y >> 8;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x4cc97a79u; else y ^= 0x45e9e551u;
    y -= x >> 6;
    y *= 0xf61b81b7u;
    return y ^ (y >> 16);
}
unsigned f2194(unsigned x)
{
    unsigned y = x * 0xf65d2091u + 0x04f2ed89u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xa0c5118fu; else y ^= 0x2115edafu;
    y -= x >> 2;
    y *= 0x091bb5bdu;
    return y ^ (y >> 16);
}
unsigned f2195(unsigned x)
{
    unsigned y = x * 0x2a65c467u + 0xdc0fe3a7u;
    y ^= y >> 7;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x044b0055u; else y ^= 0x4300ebfdu;
    y -= x >> 7;
    y *= 0x91f9c0f3u;
    return y ^ (y >> 16);
}
unsigned f2196(unsigned x)
{
    unsigned y = x * 0xe49605edu + 0x8a369db5u;
    y ^= y >> 7;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x6c4c7c4bu; else y ^= 0x55aba7bbu;
    y -= x >> 5;
    y *= 0xfcd394d9u;
    return y ^ (y >> 16);
}
unsigned f2197(unsigned x)
{
    unsigned y = x * 0x85204aa3u + 0x60c95333u;
    y ^= y >> 3;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xd98426f1u; else y ^= 0xeec1e469u;
    y -= x >> 2;
    y *= 0x0e5c6eefu;
    return y ^ (y >> 16);
}
unsigned f2198(unsigned x)
{
    unsigned y = x * 0xa241e409u + 0x8fb8b7a1u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x611f6dc7u; else y ^= 0x1af84187u;
    y -= x >> 7;
    y *= 0x151538b5u;
    return y ^ (y >> 16);
}
unsigned f2199(unsigned x)
{
    unsigned y = x * 0x90b86f9fu + 0x42bdda7fu;
    y ^= y >> 11;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x80a2ea4du; else y ^= 0xeb891a95u;
    y -= x >> 2;
    y *= 0x73b7e7abu;
    return y ^ (y >> 16);
}
unsigned f2200(unsigned x)
{
    unsigned y = x * 0x03d236e5u + 0x0593074du;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x5e61c203u; else y ^= 0x88486713u;
    y -= x >> 7;
    y *= 0xa1eddd51u;
    return y ^ (y >> 16);
}
unsigned f2201(unsigned x)
{
    unsigned y = x * 0x39718f5bu + 0xc8a3a58bu;
    y ^= y >> 6;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x9ea00669u; else y ^= 0xa8869a81u;
    y -= x >> 6;
    y *= 0x05294727u;
    return y ^ (y >> 16);
}
unsigned f2202(unsigned x)
{
    unsigned y = x * 0x451b3a81u + 0x776b18b9u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x923814ffu; else y ^= 0x12ba845fu;
    y -= x >> 4;
    y *= 0x4e397eadu;
    return y ^ (y >> 16);
}
unsigned f2203(unsigned x)
{
    unsigned y = x * 0x01e7c5d7u + 0xc77aa057u;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x665af745u; else y ^= 0xceaa302du;
    y -= x >> 5;
    y *= 0x88f26963u;
    return y ^ (y >> 16);
}
unsigned f2204(unsigned x)
{
    unsigned y = x * 0xadefeaddu + 0xaade37e5u;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xd5c3c2bbu; else y ^= 0x7f8ac56bu;
    y -= x >> 4;
    y *= 0x71fed8c9u;
    return y ^ (y >> 16);
}
unsigned f2205(unsigned x)
{
    unsigned y = x * 0x628bef13u + 0x125876e3u;
    y ^= y >> 13;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x5a75f8e1u; else y ^= 0xd34f6799u;
    y -= x >> 2;
    y *= 0x23b5ea5fu;
    return y ^ (y >> 16);
}
unsigned f2206(unsigned x)
{
    unsigned y = x * 0x337e03f9u + 0x5bad70d1u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x33dee737u; else y ^= 0x8a1f1637u;
    y -= x >> 3;
    y *= 0x6d8b67a5u;
    return y ^ (y >> 16);
}
unsigned f2207(unsigned x)
{
    unsigned y = x * 0xebdfa70fu + 0x55f4952fu;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x6ff2073du; else y ^= 0x3ca98cc5u;
    y -= x >> 1;
    y *= 0x6273261bu;
    return y ^ (y >> 16);
}
unsigned f2208(unsigned x)
{
    unsigned y = x * 0xd26a01d5u + 0x21a98f7du;
    y ^= y >> 9;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xb6985e73u; else y ^= 0x29d322c3u;
    y -= x >> 1;
    y *= 0x894f6741u;
    return y ^ (y >> 16);
}
unsigned f2209(unsigned x)
{
    unsigned y = x * 0xc77149cbu + 0xcbf4273bu;
    y ^= y >> 5;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x8d8ade59u; else y ^= 0xe3efabb1u;
    y -= x >> 2;
    y *= 0xcf423897u;
    return y ^ (y >> 16);
}
unsigned f2210(unsigned x)
{
    unsigned y = x * 0x1dab2071u + 0x4c5f1fe9u;
    y ^= y >> 10;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x576fc46fu; else y ^= 0x2384570fu;
    y -= x >> 1;
    y *= 0x9679d39du;
    return y ^ (y >> 16);
}
unsigned f2211(unsigned x)
{
    unsigned y = x * 0xf397f347u + 0xf1f61907u;
    y ^= y >> 14;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x23d2fa35u; else y ^= 0x4148905du;
    y -= x >> 4;
    y *= 0x2ccffdd3u;
    return y ^ (y >> 16);
}
unsigned f2212(unsigned x)
{
    unsigned y = x * 0x3e275bcdu + 0x40826e15u;
    y ^= y >> 14;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xae51752bu; else y ^= 0x52dddf1bu;
    y -= x >> 5;
    y *= 0x4c5468b9u;
    return y ^ (y >> 16);
}
unsigned f2213(unsigned x)
{
    unsigned y = x * 0x55ef7f83u + 0x305f1693u;
    y ^= y >> 9;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x5a0f96d1u; else y ^= 0x8d76c6c9u;
    y -= x >> 3;
    y *= 0x349a11cfu;
    return y ^ (y >> 16);
}
unsigned f2214(unsigned x)
{
    unsigned y = x * 0x5f0f6fe9u + 0xa31b8601u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xbb528ca7u; else y ^= 0xd764a6e7u;
    y -= x >> 1;
    y *= 0x1e5fa295u;
    return y ^ (y >> 16);
}
unsigned f2215(unsigned x)
{
    unsigned y = x * 0x80948a7fu + 0x1ce58bdfu;
    y ^= y >> 3;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x0bd4b02du; else y ^= 0x45449af5u;
    y -= x >> 4;
    y *= 0x73ead08bu;
    return y ^ (y >> 16);
}
unsigned f2216(unsigned x)
{
    unsigned y = x * 0x42fad8c5u + 0x5e7233adu;
    y ^= y >> 13;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xe72ce6e3u; else y ^= 0x11435a73u;
    y -= x >> 3;
    y *= 0x072ebd31u;
    return y ^ (y >> 16);
}
unsigned f2217(unsigned x)
{
    unsigned y = x * 0xc620703bu + 0xc4dda4ebu;
    y ^= y >> 10;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x93610249u; else y ^= 0x5ab018e1u;
    y -= x >> 4;
    y *= 0xa3955607u;
    return y ^ (y >> 16);
}
unsigned f2218(unsigned x)
{
    unsigned y = x * 0x7dc3d261u + 0x4cba0319u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x167b1fdfu; else y ^= 0x19d665bfu;
    y -= x >> 6;
    y *= 0x8403b48du;
    return y ^ (y >> 16);
}
unsigned f2219(unsigned x)
{
    unsigned y = x * 0xf8654cb7u + 0x2b454db7u;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x1cba0925u; else y ^= 0x1fd70c8du;
    y -= x >> 3;
    y *= 0x96717e43u;
    return y ^ (y >> 16);
}
unsigned f2220(unsigned x)
{
    unsigned y = x * 0x8f2358bdu + 0x147e4045u;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x6bb4939bu; else y ^= 0x23f7f4cbu;
    y -= x >> 3;
    y *= 0xbd2b44a9u;
    return y ^ (y >> 16);
}
unsigned f2221(unsigned x)
{
    unsigned y = x * 0xede9fbf3u + 0xe6903243u;
    y ^= y >> 6;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xfd8800c1u; else y ^= 0xb7a301f9u;
    y -= x >> 2;
    y *= 0x9a97e53fu;
    return y ^ (y >> 16);
}
unsigned f2222(unsigned x)
{
    unsigned y = x * 0xda0d27d9u + 0x82cdf731u;
    y ^= y >> 14;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x13e95e17u; else y ^= 0xf00bf397u;
    y -= x >> 2;
    y *= 0x9718e985u;
    return y ^ (y >> 16);
}
unsigned f2223(unsigned x)
{
    unsigned y = x * 0xaa2619efu + 0x8a33be8fu;
    y ^= y >> 14;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x4db1e51du; else y ^= 0x98354525u;
    y -= x >> 7;
    y *= 0xe95de6fbu;
    return y ^ (y >> 16);
}
unsigned f2224(unsigned x)
{
    unsigned y = x * 0x34cbbbb5u + 0x6f27f3ddu;
    y ^= y >> 4;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x3a3e5b53u; else y ^= 0x3fcc0e23u;
    y -= x >> 3;
    y *= 0x2842df21u;
    return y ^ (y >> 16);
}
unsigned f2225(unsigned x)
{
    unsigned y = x * 0xc47e02abu + 0x47f31e9bu;
    y ^= y >> 6;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xbcb97239u; else y ^= 0x6b12e211u;
    y -= x >> 2;
    y *= 0x82119f77u;
    return y ^ (y >> 16);
}
unsigned f2226(unsigned x)
{
    unsigned y = x * 0x8ddc5051u + 0xf526c249u;
    y ^= y >> 7;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xfe29274fu; else y ^= 0xf5d3b06fu;
    y -= x >> 6;
    y *= 0xcfbe217du;
    return y ^ (y >> 16);
}
unsigned f2227(unsigned x)
{
    unsigned y = x * 0x69fed227u + 0xf4eb3e67u;
    y ^= y >> 14;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x5fd72415u; else y ^= 0x5710a4bdu;
    y -= x >> 4;
    y *= 0x8b75eab3u;
    return y ^ (y >> 16);
}
unsigned f2228(unsigned x)
{
    unsigned y = x * 0xe18ae1adu + 0x8fecae75u;
    y ^= y >> 9;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x086c1e0bu; else y ^= 0x4cec067bu;
    y -= x >> 4;
    y *= 0xe89a6c99u;
    return y ^ (y >> 16);
}
unsigned f2229(unsigned x)
{
    unsigned y = x * 0x15da6463u + 0x5e5ec9f3u;
    y ^= y >> 9;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xf4d636b1u; else y ^= 0x7fff1929u;
    y -= x >> 6;
    y *= 0x17fe64afu;
    return y ^ (y >> 16);
}
unsigned f2230(unsigned x)
{
    unsigned y = x * 0x7c4e2bc9u + 0x634fc461u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x1ad25b87u; else y ^= 0x5317fc47u;
    y -= x >> 4;
    y *= 0xd5fe3c75u;
    return y ^ (y >> 16);
}
unsigned f2231(unsigned x)
{
    unsigned y = x * 0xdca3555fu + 0x9a422d3fu;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xd5b0a60du; else y ^= 0x48168b55u;
    y -= x >> 3;
    y *= 0xe8cb696bu;
    return y ^ (y >> 16);
}
unsigned f2232(unsigned x)
{
    unsigned y = x * 0x45e3aaa5u + 0xbec5d00du;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xb6abbbc3u; else y ^= 0x94603dd3u;
    y -= x >> 4;
    y *= 0xe402cd11u;
    return y ^ (y >> 16);
}
unsigned f2233(unsigned x)
{
    unsigned y = x * 0xe649011bu + 0xbf87944bu;
    y ^= y >> 4;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x98eb2e29u; else y ^= 0x9f230741u;
    y -= x >> 5;
    y *= 0x8b6614e7u;
    return y ^ (y >> 16);
}
unsigned f2234(unsigned x)
{
    unsigned y = x * 0x912b9a41u + 0xa6105d79u;
    y ^= y >> 12;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xb608dabfu; else y ^= 0xa15f371fu;
    y -= x >> 6;
    y *= 0x39501a6du;
    return y ^ (y >> 16);
}
unsigned f2235(unsigned x)
{
    unsigned y = x * 0x72d38397u + 0x322aeb17u;
    y ^= y >> 13;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x1ab14b05u; else y ^= 0x6b7058edu;
    y -= x >> 3;
    y *= 0xee3c4323u;
    return y ^ (y >> 16);
}
unsigned f2236(unsigned x)
{
    unsigned y = x * 0xacc4f69du + 0xeba8b8a5u;
    y ^= y >> 11;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x73b7147bu; else y ^= 0xdd8d142bu;
    y -= x >> 4;
    y *= 0xd578e089u;
    return y ^ (y >> 16);
}
unsigned f2237(unsigned x)
{
    unsigned y = x * 0x85dfb8d3u + 0x6efddda3u;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x6ab138a1u; else y ^= 0xd8760c59u;
    y -= x >> 5;
    y *= 0x47dc901fu;
    return y ^ (y >> 16);
}
unsigned f2238(unsigned x)
{
    unsigned y = x * 0x30697bb9u + 0x28ebed91u;
    y ^= y >> 3;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xddfc84f7u; else y ^= 0xc14bc0f7u;
    y -= x >> 5;
    y *= 0x58169b65u;
    return y ^ (y >> 16);
}
unsigned f2239(unsigned x)
{
    unsigned y = x * 0x14db3ccfu + 0x0333d7efu;
    y ^= y >> 7;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xdab7f2fdu; else y ^= 0x17436d85u;
    y -= x >> 3;
    y *= 0xecf257dbu;
    return y ^ (y >> 16);
}
unsigned f2240(unsigned x)
{
    unsigned y = x * 0xc309a595u + 0xa006c83du;
    y ^= y >> 7;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x90140833u; else y ^= 0x7bb2e983u;
    y -= x >> 4;
    y *= 0x0ca58701u;
    return y ^ (y >> 16);
}
unsigned f2241(unsigned x)
{
    unsigned y = x * 0x54006b8bu + 0x1bae05fbu;
    y ^= y >> 13;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x2a0d3619u; else y ^= 0xdcab8871u;
    y -= x >> 4;
    y *= 0x7101b657u;
    return y ^ (y >> 16);
}
unsigned f2242(unsigned x)
{
    unsigned y = x * 0xd5a8b031u + 0xd3a1d4a9u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xce693a2fu; else y ^= 0xa01bf9cfu;
    y -= x >> 5;
    y *= 0x77209f5du;
    return y ^ (y >> 16);
}
unsigned f2243(unsigned x)
{
    unsigned y = x * 0x7e126107u + 0xd80753c7u;
    y ^= y >> 7;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x898f7df5u; else y ^= 0xa931291du;
    y -= x >> 3;
    y *= 0x2de38793u;
    return y ^ (y >> 16);
}
unsigned f2244(unsigned x)
{
    unsigned y = x * 0x8ef8978du + 0x604d5ed5u;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x019476ebu; else y ^= 0x4b6e1ddbu;
    y -= x >> 4;
    y *= 0x5d5da079u;
    return y ^ (y >> 16);
}
unsigned f2245(unsigned x)
{
    unsigned y = x * 0x32d8f943u + 0x4d606d53u;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xf4900691u; else y ^= 0xa6b2db89u;
    y -= x >> 6;
    y *= 0x0e01678fu;
    return y ^ (y >> 16);
}
unsigned f2246(unsigned x)
{
    unsigned y = x * 0xe3b617a9u + 0x63ad72c1u;
    y ^= y >> 15;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x0c16da67u; else y ^= 0xed2a41a7u;
    y -= x >> 5;
    y *= 0x09290655u;
    return y ^ (y >> 16);
}
unsigned f2247(unsigned x)
{
    unsigned y = x * 0x485cd03fu + 0xe4ebbe9fu;
    y ^= y >> 5;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x1a6ecbedu; else y ^= 0xa7d6ebb5u;
    y -= x >> 1;
    y *= 0x3551b24bu;
    return y ^ (y >> 16);
}
unsigned f2248(unsigned x)
{
    unsigned y = x * 0x97c4ac85u + 0x7d65dc6du;
    y ^= y >> 4;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x96d640a3u; else y ^= 0xa0371133u;
    y -= x >> 4;
    y *= 0x3f220cf1u;
    return y ^ (y >> 16);
}
unsigned f2249(unsigned x)
{
    unsigned y = x * 0xaae341fbu + 0x823973abu;
    y ^= y >> 3;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xd4f68a09u; else y ^= 0x953765a1u;
    y -= x >> 4;
    y *= 0xe51383c7u;
    return y ^ (y >> 16);
}
unsigned f2250(unsigned x)
{
    unsigned y = x * 0xa40a9221u + 0x35c627d9u;
    y ^= y >> 4;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x3059459fu; else y ^= 0xbf6cf87fu;
    y -= x >> 1;
    y *= 0x2656b04du;
    return y ^ (y >> 16);
}
unsigned f2251(unsigned x)
{
    unsigned y = x * 0xa7aa6a77u + 0x9d437877u;
    y ^= y >> 7;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xe778bce5u; else y ^= 0x544e154du;
    y -= x >> 7;
    y *= 0xb64ab803u;
    return y ^ (y >> 16);
}
unsigned f2252(unsigned x)
{
    unsigned y = x * 0x3d0cc47du + 0x5635a105u;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xdac3455bu; else y ^= 0x21e2238bu;
    y -= x >> 4;
    y *= 0x1c9fac69u;
    return y ^ (y >> 16);
}
unsigned f2253(unsigned x)
{
    unsigned y = x * 0xbe6525b3u + 0x3c397903u;
    y ^= y >> 4;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x82a9a081u; else y ^= 0xf42086b9u;
    y -= x >> 5;
    y *= 0x06fbeaffu;
    return y ^ (y >> 16);
}
unsigned f2254(unsigned x)
{
    unsigned y = x * 0x764aff99u + 0x7f5f53f1u;
    y ^= y >> 7;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x64905bd7u; else y ^= 0x2af67e57u;
    y -= x >> 2;
    y *= 0x33bc7d45u;
    return y ^ (y >> 16);
}
unsigned f2255(unsigned x)
{
    unsigned y = x * 0xd5770fafu + 0x790ce14fu;
    y ^= y >> 13;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xc93c30ddu; else y ^= 0xabac05e5u;
    y -= x >> 3;
    y *= 0x362878bbu;
    return y ^ (y >> 16);
}
unsigned f2256(unsigned x)
{
    unsigned y = x * 0x3e5bbf75u + 0x091e0c9du;
    y ^= y >> 7;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xa8116513u; else y ^= 0x9a1fb4e3u;
    y -= x >> 1;
    y *= 0xd32f5ee1u;
    return y ^ (y >> 16);
}
unsigned f2257(unsigned x)
{
    unsigned y = x * 0x6cf0846bu + 0xfebcdd5bu;
    y ^= y >> 12;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x513e29f9u; else y ^= 0xf6119ed1u;
    y -= x >> 4;
    y *= 0x0a8a7d37u;
    return y ^ (y >> 16);
}
unsigned f2258(unsigned x)
{
    unsigned y = x * 0x2fc84011u + 0xf8285709u;
    y ^= y >> 5;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x8da7fd0fu; else y ^= 0xc675332fu;
    y -= x >> 5;
    y *= 0xbad94d3du;
    return y ^ (y >> 16);
}
unsigned f2259(unsigned x)
{
    unsigned y = x * 0x2c4a9fe7u + 0xaa625927u;
    y ^= y >> 4;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x5e3407d5u; else y ^= 0xd8821d7du;
    y -= x >> 1;
    y *= 0x6010d473u;
    return y ^ (y >> 16);
}
unsigned f2260(unsigned x)
{
    unsigned y = x * 0x72a87d6du + 0x957c7f35u;
    y ^= y >> 12;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x6cc27fcbu; else y ^= 0xb1fc253bu;
    y -= x >> 2;
    y *= 0x62560459u;
    return y ^ (y >> 16);
}
unsigned f2261(unsigned x)
{
    unsigned y = x * 0xe6e33e23u + 0x3bfc00b3u;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x4ff50671u; else y ^= 0x1dea0de9u;
    y -= x >> 7;
    y *= 0xf81b1a6fu;
    return y ^ (y >> 16);
}
unsigned f2262(unsigned x)
{
    unsigned y = x * 0xaaff3389u + 0xf38c9121u;
    y ^= y >> 12;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x27980947u; else y ^= 0x20b37707u;
    y -= x >> 4;
    y *= 0x71180035u;
    return y ^ (y >> 16);
}
unsigned f2263(unsigned x)
{
    unsigned y = x * 0xf338fb1fu + 0xc2fa3fffu;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x824721cdu; else y ^= 0x145dbc15u;
    y -= x >> 4;
    y *= 0x0875ab2bu;
    return y ^ (y >> 16);
}
unsigned f2264(unsigned x)
{
    unsigned y = x * 0xafd5de65u + 0x6d2a58cdu;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x1da47583u; else y ^= 0x9f5fd493u;
    y -= x >> 2;
    y *= 0xcb447cd1u;
    return y ^ (y >> 16);
}
unsigned f2265(unsigned x)
{
    unsigned y = x * 0x70e732dbu + 0x328b430bu;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x993b15e9u; else y ^= 0x18453401u;
    y -= x >> 2;
    y *= 0xe515a2a7u;
    return y ^ (y >> 16);
}
unsigned f2266(unsigned x)
{
    unsigned y = x * 0x8718ba01u + 0xea336239u;
    y ^= y >> 4;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xd0e4607fu; else y ^= 0x2617a9dfu;
    y -= x >> 7;
    y *= 0x6f4f762du;
    return y ^ (y >> 16);
}
unsigned f2267(unsigned x)
{
    unsigned y = x * 0xd9620157u + 0x49a6f5d7u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xf6485ec5u; else y ^= 0xf94841adu;
    y -= x >> 1;
    y *= 0xe094dce3u;
    return y ^ (y >> 16);
}
unsigned f2268(unsigned x)
{
    unsigned y = x * 0xe232c25du + 0x75fcf965u;
    y ^= y >> 3;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xd9d1263bu; else y ^= 0xc28f22ebu;
    y -= x >> 1;
    y *= 0x2057a849u;
    return y ^ (y >> 16);
}
unsigned f2269(unsigned x)
{
    unsigned y = x * 0xf7724293u + 0xbadb0463u;
    y ^= y >> 13;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xd2293861u; else y ^= 0x04fa7119u;
    y -= x >> 4;
    y *= 0x3f6df5dfu;
    return y ^ (y >> 16);
}
unsigned f2270(unsigned x)
{
    unsigned y = x * 0x1769b379u + 0x73802a51u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x861ce2b7u; else y ^= 0x76242bb7u;
    y -= x >> 7;
    y *= 0x99428f25u;
    return y ^ (y >> 16);
}
unsigned f2271(unsigned x)
{
    unsigned y = x * 0x2171928fu + 0x3fd6daafu;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x37769ebdu; else y ^= 0x43470e45u;
    y -= x >> 5;
    y *= 0xd9f8499bu;
    return y ^ (y >> 16);
}
unsigned f2272(unsigned x)
{
    unsigned y = x * 0x53fa0955u + 0x7b45c0fdu;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x3e2e71f3u; else y ^= 0x33aa7043u;
    y -= x >> 1;
    y *= 0xc49866c1u;
    return y ^ (y >> 16);
}
unsigned f2273(unsigned x)
{
    unsigned y = x * 0x52464d4bu + 0x04b7a4bbu;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xda044dd9u; else y ^= 0x309d2531u;
    y -= x >> 5;
    y *= 0xc923f417u;
    return y ^ (y >> 16);
}
unsigned f2274(unsigned x)
{
    unsigned y = x * 0x82f2fff1u + 0xaf124969u;
    y ^= y >> 3;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x8d5d6fefu; else y ^= 0xa8f75c8fu;
    y -= x >> 4;
    y *= 0x35202b1du;
    return y ^ (y >> 16);
}
unsigned f2275(unsigned x)
{
    unsigned y = x * 0x7d1f8ec7u + 0x97144e87u;
    y ^= y >> 3;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x86fcc1b5u; else y ^= 0x01db81ddu;
    y -= x >> 5;
    y *= 0x39f5d153u;
    return y ^ (y >> 16);
}
unsigned f2276(unsigned x)
{
    unsigned y = x * 0x24d2934du + 0x0f520f95u;
    y ^= y >> 6;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x68ee38abu; else y ^= 0x402e1c9bu;
    y -= x >> 6;
    y *= 0xdb3b9839u;
    return y ^ (y >> 16);
}
unsigned f2277(unsigned x)
{
    unsigned y = x * 0x37f13303u + 0x44c98413u;
    y ^= y >> 3;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xa9bd3651u; else y ^= 0x3dfcb049u;
    y -= x >> 2;
    y *= 0x43c37d4fu;
    return y ^ (y >> 16);
}
unsigned f2278(unsigned x)
{
    unsigned y = x * 0x13e17f69u + 0x1e451f81u;
    y ^= y >> 11;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x11cde827u; else y ^= 0x84cb9c67u;
    y -= x >> 7;
    y *= 0xb3032a15u;
    return y ^ (y >> 16);
}
unsigned f2279(unsigned x)
{
    unsigned y = x * 0x98afd5ffu + 0x9685b15fu;
    y ^= y >> 13;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x2171a7adu; else y ^= 0x3982fc75u;
    y -= x >> 3;
    y *= 0x5d2f540bu;
    return y ^ (y >> 16);
}
unsigned f2280(unsigned x)
{
    unsigned y = x * 0xf14f4045u + 0xdceb452du;
    y ^= y >> 9;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xad0e5a63u; else y ^= 0xd87287f3u;
    y -= x >> 7;
    y *= 0xe7221cb1u;
    return y ^ (y >> 16);
}
unsigned f2281(unsigned x)
{
    unsigned y = x * 0xe14cd3bbu + 0x5215026bu;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x6370d1c9u; else y ^= 0xbfa47261u;
    y -= x >> 2;
    y *= 0xcbe47187u;
    return y ^ (y >> 16);
}
unsigned f2282(unsigned x)
{
    unsigned y = x * 0xb70e11e1u + 0xedb00c99u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x6f222b5fu; else y ^= 0x23774b3fu;
    y -= x >> 3;
    y *= 0xa4726c0du;
    return y ^ (y >> 16);
}
unsigned f2283(unsigned x)
{
    unsigned y = x * 0x56724837u + 0x306d6337u;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xa65830a5u; else y ^= 0xf536de0du;
    y -= x >> 7;
    y *= 0x2b12b1c3u;
    return y ^ (y >> 16);
}
unsigned f2284(unsigned x)
{
    unsigned y = x * 0xaa6ef03du + 0x68d6c1c5u;
    y ^= y >> 8;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xf5d8b71bu; else y ^= 0xed2c124bu;
    y -= x >> 5;
    y *= 0x9a58d429u;
    return y ^ (y >> 16);
}
unsigned f2285(unsigned x)
{
    unsigned y = x * 0x5cff0f73u + 0x337a7fc3u;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x91e80041u; else y ^= 0x415bcb79u;
    y -= x >> 4;
    y *= 0xe4aab0bfu;
    return y ^ (y >> 16);
}
unsigned f2286(unsigned x)
{
    unsigned y = x * 0xab7d9759u + 0xaea670b1u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x2d1a1997u; else y ^= 0x07ecc917u;
    y -= x >> 3;
    y *= 0xe3e0d105u;
    return y ^ (y >> 16);
}
unsigned f2287(unsigned x)
{
    unsigned y = x * 0xba42c56fu + 0x47a9c40fu;
    y ^= y >> 3;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xaf9f3c9du; else y ^= 0xc7ec86a5u;
    y -= x >> 1;
    y *= 0x3959ca7bu;
    return y ^ (y >> 16);
}
unsigned f2288(unsigned x)
{
    unsigned y = x * 0x9d1c8335u + 0x4355e55du;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xda632ed3u; else y ^= 0xbceb1ba3u;
    y -= x >> 7;
    y *= 0xd5989ea1u;
    return y ^ (y >> 16);
}
unsigned f2289(unsigned x)
{
    unsigned y = x * 0x92f9c62bu + 0x9d365c1bu;
    y ^= y >> 12;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x9817a1b9u; else y ^= 0xc1a61b91u;
    y -= x >> 4;
    y *= 0x33461af7u;
    return y ^ (y >> 16);
}
unsigned f2290(unsigned x)
{
    unsigned y = x * 0x61e0efd1u + 0x80b7abc9u;
    y ^= y >> 13;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xab0192cfu; else y ^= 0x23ba75efu;
    y -= x >> 3;
    y *= 0xec2d38fdu;
    return y ^ (y >> 16);
}
unsigned f2291(unsigned x)
{
    unsigned y = x * 0x85092da7u + 0xe53533e7u;
    y ^= y >> 13;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x9921ab95u; else y ^= 0xbe15563du;
    y -= x >> 7;
    y *= 0x9f8a7e33u;
    return y ^ (y >> 16);
}
unsigned f2292(unsigned x)
{
    unsigned y = x * 0xa9aed92du + 0xa9a60ff5u;
    y ^= y >> 13;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x610fa18bu; else y ^= 0x119c03fbu;
    y -= x >> 1;
    y *= 0xd7c65c19u;
    return y ^ (y >> 16);
}
unsigned f2293(unsigned x)
{
    unsigned y = x * 0xf7fad7e3u + 0x5e60f773u;
    y ^= y >> 9;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x50a09631u; else y ^= 0x9b42c2a9u;
    y -= x >> 3;
    y *= 0xea72902fu;
    return y ^ (y >> 16);
}
unsigned f2294(unsigned x)
{
    unsigned y = x * 0x8c14fb49u + 0xab2f1de1u;
    y ^= y >> 8;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x7b307707u; else y ^= 0xcc8ab1c7u;
    y -= x >> 3;
    y *= 0x602283f5u;
    return y ^ (y >> 16);
}
unsigned f2295(unsigned x)
{
    unsigned y = x * 0x803960dfu + 0x5da612bfu;
    y ^= y >> 6;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x78265d8du; else y ^= 0xbf1eacd5u;
    y -= x >> 4;
    y *= 0x7a76acebu;
    return y ^ (y >> 16);
}
unsigned f2296(unsigned x)
{
    unsigned y = x * 0xab68d225u + 0x9780a18du;
    y ^= y >> 13;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x730bef43u; else y ^= 0x6e072b53u;
    y -= x >> 7;
    y *= 0x9d72ec91u;
    return y ^ (y >> 16);
}
unsigned f2297(unsigned x)
{
    unsigned y = x * 0xf10c249bu + 0xbe6eb1cbu;
    y ^= y >> 5;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xdd4fbda9u; else y ^= 0xdead20c1u;
    y -= x >> 7;
    y *= 0xe5f7f067u;
    return y ^ (y >> 16);
}
unsigned f2298(unsigned x)
{
    unsigned y = x * 0x5ca299c1u + 0xa69426f9u;
    y ^= y >> 15;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x6e8aa63fu; else y ^= 0xa1a3dc9fu;
    y -= x >> 2;
    y *= 0xc1f791edu;
    return y ^ (y >> 16);
}
unsigned f2299(unsigned x)
{
    unsigned y = x * 0x79533f17u + 0x66aec097u;
    y ^= y >> 12;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x42e03285u; else y ^= 0x5ef1ea6du;
    y -= x >> 3;
    y *= 0x1fbc36a3u;
    return y ^ (y >> 16);
}
unsigned f2300(unsigned x)
{
    unsigned y = x * 0x0ff94e1du + 0x489afa25u;
    y ^= y >> 11;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xffd1f7fbu; else y ^= 0x2b50f1abu;
    y -= x >> 2;
    y *= 0x705b3009u;
    return y ^ (y >> 16);
}
unsigned f2301(unsigned x)
{
    unsigned y = x * 0xe7038c53u + 0xcaafeb23u;
    y ^= y >> 9;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xa69df821u; else y ^= 0x1b9c95d9u;
    y -= x >> 2;
    y *= 0x762a1b9fu;
    return y ^ (y >> 16);
}
unsigned f2302(unsigned x)
{
    unsigned y = x * 0xf63eab39u + 0x962a2711u;
    y ^= y >> 6;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x50000077u; else y ^= 0x61685677u;
    y -= x >> 2;
    y *= 0x5acf42e5u;
    return y ^ (y >> 16);
}
unsigned f2303(unsigned x)
{
    unsigned y = x * 0xed62a84fu + 0x1c9d9d6fu;
    y ^= y >> 8;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x27ee0a7du; else y ^= 0x1f746f05u;
    y -= x >> 6;
    y *= 0x0144fb5bu;
    return y ^ (y >> 16);
}
unsigned f2304(unsigned x)
{
    unsigned y = x * 0x9efb2d15u + 0x2a2679bdu;
    y ^= y >> 6;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xd0a79bb3u; else y ^= 0x8679b703u;
    y -= x >> 7;
    y *= 0xa6e80681u;
    return y ^ (y >> 16);
}
unsigned f2305(unsigned x)
{
    unsigned y = x * 0x0a02ef0bu + 0x93d1037bu;
    y ^= y >> 13;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x8b302599u; else y ^= 0x9a8481f1u;
    y -= x >> 5;
    y *= 0xdb68f1d7u;
    return y ^ (y >> 16);
}
unsigned f2306(unsigned x)
{
    unsigned y = x * 0x0b4a0fb1u + 0x31707e29u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x500c65afu; else y ^= 0xaed67f4fu;
    y -= x >> 4;
    y *= 0x523876ddu;
    return y ^ (y >> 16);
}
unsigned f2307(unsigned x)
{
    unsigned y = x * 0x647f7c87u + 0xf7dd0947u;
    y ^= y >> 7;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x15dac575u; else y ^= 0x22079a9du;
    y -= x >> 3;
    y *= 0x40c6db13u;
    return y ^ (y >> 16);
}
unsigned f2308(unsigned x)
{
    unsigned y = x * 0x71754f0du + 0x3c508055u;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x0c1eba6bu; else y ^= 0x9ddddb5bu;
    y -= x >> 5;
    y *= 0x93ae4ff9u;
    return y ^ (y >> 16);
}
unsigned f2309(unsigned x)
{
    unsigned y = x * 0xc4f82cc3u + 0x5b5a5ad3u;
    y ^= y >> 3;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x3f572611u; else y ^= 0x06144509u;
    y -= x >> 1;
    y *= 0x71a0530fu;
    return y ^ (y >> 16);
}
unsigned f2310(unsigned x)
{
    unsigned y = x * 0xad51a729u + 0x1da28c41u;
    y ^= y >> 6;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x2037b5e7u; else y ^= 0xc708b727u;
    y -= x >> 7;
    y *= 0xf5ae0dd5u;
    return y ^ (y >> 16);
}
unsigned f2311(unsigned x)
{
    unsigned y = x * 0x7d4d9bbfu + 0xb273641fu;
    y ^= y >> 9;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x729d436du; else y ^= 0x4908cd35u;
    y -= x >> 1;
    y *= 0xf343b5cbu;
    return y ^ (y >> 16);
}
unsigned f2312(unsigned x)
{
    unsigned y = x * 0x195a9405u + 0xe3c26dedu;
    y ^= y >> 6;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x69953423u; else y ^= 0x5eb5beb3u;
    y -= x >> 6;
    y *= 0xa4eeec71u;
    return y ^ (y >> 16);
}
unsigned f2313(unsigned x)
{
    unsigned y = x * 0xe11d257bu + 0xb130512bu;
    y ^= y >> 10;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xdc8fd989u; else y ^= 0x84b73f21u;
    y -= x >> 7;
    y *= 0x8bc81f47u;
    return y ^ (y >> 16);
}
unsigned f2314(unsigned x)
{
    unsigned y = x * 0x4c8e51a1u + 0xb737b159u;
    y ^= y >> 9;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xbe95d11fu; else y ^= 0x26b55dffu;
    y -= x >> 1;
    y *= 0x3016e7cdu;
    return y ^ (y >> 16);
}
unsigned f2315(unsigned x)
{
    unsigned y = x * 0xa87ce5f7u + 0x1d830df7u;
    y ^= y >> 10;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x03186465u; else y ^= 0xc95166cdu;
    y -= x >> 5;
    y *= 0x14896b83u;
    return y ^ (y >> 16);
}
unsigned f2316(unsigned x)
{
    unsigned y = x * 0xf909dbfdu + 0x2b21a285u;
    y ^= y >> 14;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x14b4e8dbu; else y ^= 0x6295c10bu;
    y -= x >> 4;
    y *= 0xb416bbe9u;
    return y ^ (y >> 16);
}
unsigned f2317(unsigned x)
{
    unsigned y = x * 0x5977b933u + 0x81134683u;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xa1032001u; else y ^= 0x4214d039u;
    y -= x >> 5;
    y *= 0xff64367fu;
    return y ^ (y >> 16);
}
unsigned f2318(unsigned x)
{
    unsigned y = x * 0xe764ef19u + 0x4b634d71u;
    y ^= y >> 9;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xf1469757u; else y ^= 0x1faed3d7u;
    y -= x >> 1;
    y *= 0x3145e4c5u;
    return y ^ (y >> 16);
}
unsigned f2319(unsigned x)
{
    unsigned y = x * 0x94493b2fu + 0xe6ca66cfu;
    y ^= y >> 14;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x029b085du; else y ^= 0x2bb6c765u;
    y -= x >> 1;
    y *= 0x2ab1dc3bu;
    return y ^ (y >> 16);
}
unsigned f2320(unsigned x)
{
    unsigned y = x * 0xcace06f5u + 0x748f7e1du;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x40f3b893u; else y ^= 0xbcee4263u;
    y -= x >> 6;
    y *= 0x853e9e61u;
    return y ^ (y >> 16);
}
unsigned f2321(unsigned x)
{
    unsigned y = x * 0xde59c7ebu + 0x101f9adbu;
    y ^= y >> 15;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xdf05d979u; else y ^= 0x68905851u;
    y -= x >> 3;
    y *= 0x600478b7u;
    return y ^ (y >> 16);
}
unsigned f2322(unsigned x)
{
    unsigned y = x * 0x69e65f91u + 0xc194c089u;
    y ^= y >> 11;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x71f5e88fu; else y ^= 0x5e6378afu;
    y -= x >> 4;
    y *= 0x4579e4bdu;
    return y ^ (y >> 16);
}
unsigned f2323(unsigned x)
{
    unsigned y = x * 0x47fa7b67u + 0x4e23cea7u;
    y ^= y >> 5;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x6a600f55u; else y ^= 0xbe8a4efdu;
    y -= x >> 2;
    y *= 0x99a2e7f3u;
    return y ^ (y >> 16);
}
unsigned f2324(unsigned x)
{
    unsigned y = x * 0x585df4edu + 0x9b2960b5u;
    y ^= y >> 10;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x6d13834bu; else y ^= 0xb88ba2bbu;
    y -= x >> 4;
    y *= 0x76ab73d9u;
    return y ^ (y >> 16);
}
unsigned f2325(unsigned x)
{
    unsigned y = x * 0x08e131a3u + 0xea4dae33u;
    y ^= y >> 6;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x1c98e5f1u; else y ^= 0x8ac93769u;
    y -= x >> 2;
    y *= 0xeac4c5efu;
    return y ^ (y >> 16);
}
unsigned f2326(unsigned x)
{
    unsigned y = x * 0x3d4f8309u + 0xb4f76aa1u;
    y ^= y >> 15;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xc95ba4c7u; else y ^= 0x5f5dac87u;
    y -= x >> 4;
    y *= 0xdcddc7b5u;
    return y ^ (y >> 16);
}
unsigned f2327(unsigned x)
{
    unsigned y = x * 0xef64869fu + 0xcb05a57fu;
    y ^= y >> 7;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x690e594du; else y ^= 0x77195d95u;
    y -= x >> 6;
    y *= 0xa68e6eabu;
    return y ^ (y >> 16);
}
unsigned f2328(unsigned x)
{
    unsigned y = x * 0x625c85e5u + 0x8488aa4du;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x56a22903u; else y ^= 0x85164213u;
    y -= x >> 7;
    y *= 0x604e1c51u;
    return y ^ (y >> 16);
}
unsigned f2329(unsigned x)
{
    unsigned y = x * 0x3e77d65bu + 0xbff1e08bu;
    y ^= y >> 10;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x62e92569u; else y ^= 0x7d1acd81u;
    y -= x >> 3;
    y *= 0x21ccfe27u;
    return y ^ (y >> 16);
}
unsigned f2330(unsigned x)
{
    unsigned y = x * 0x07893981u + 0xfdf2abb9u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xdabbabffu; else y ^= 0xd4c3cf5fu;
    y -= x >> 6;
    y *= 0xc3086dadu;
    return y ^ (y >> 16);
}
unsigned f2331(unsigned x)
{
    unsigned y = x * 0x56673cd7u + 0xa2024b57u;
    y ^= y >> 12;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x0a38c645u; else y ^= 0x432d532du;
    y -= x >> 3;
    y *= 0x2b725063u;
    return y ^ (y >> 16);
}
unsigned f2332(unsigned x)
{
    unsigned y = x * 0xb7d899ddu + 0x2242bae5u;
    y ^= y >> 4;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x9d7989bbu; else y ^= 0xd492806bu;
    y -= x >> 3;
    y *= 0xa34377c9u;
    return y ^ (y >> 16);
}
unsigned f2333(unsigned x)
{
    unsigned y = x * 0x44539613u + 0x333c91e3u;
    y ^= y >> 12;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xbdcf77e1u; else y ^= 0x9f1c7a99u;
    y -= x >> 3;
    y *= 0x17d1015fu;
    return y ^ (y >> 16);
}
unsigned f2334(unsigned x)
{
    unsigned y = x * 0x9aa862f9u + 0xaba9e3d1u;
    y ^= y >> 8;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x1f65de37u; else y ^= 0xfbd84137u;
    y -= x >> 1;
    y *= 0x867cb6a5u;
    return y ^ (y >> 16);
}
unsigned f2335(unsigned x)
{
    unsigned y = x * 0x146e7e0fu + 0x6a48202fu;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x0dde363du; else y ^= 0xca8b8fc5u;
    y -= x >> 7;
    y *= 0xfa986d1bu;
    return y ^ (y >> 16);
}
unsigned f2336(unsigned x)
{
    unsigned y = x * 0x7dcd10d5u + 0xe368f27du;
    y ^= y >> 6;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x173f8573u; else y ^= 0x68e0bdc3u;
    y -= x >> 4;
    y *= 0x69546641u;
    return y ^ (y >> 16);
}
unsigned f2337(unsigned x)
{
    unsigned y = x * 0x82f650cbu + 0x95ba223bu;
    y ^= y >> 10;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xeb50bd59u; else y ^= 0x95219eb1u;
    y -= x >> 3;
    y *= 0x6b90af97u;
    return y ^ (y >> 16);
}
unsigned f2338(unsigned x)
{
    unsigned y = x * 0x146ddf71u + 0x6d7c72e9u;
    y ^= y >> 7;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x92361b6fu; else y ^= 0xe279620fu;
    y -= x >> 3;
    y *= 0x1029829du;
    return y ^ (y >> 16);
}
unsigned f2339(unsigned x)
{
    unsigned y = x * 0x67f22a47u + 0x83218407u;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0xefe98935u; else y ^= 0xa075735du;
    y -= x >> 3;
    y *= 0xf216a4d3u;
    return y ^ (y >> 16);
}
unsigned f2340(unsigned x)
{
    unsigned y = x * 0xa6a0cacdu + 0x9608b115u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xd2e5fc2bu; else y ^= 0x913d5a1bu;
    y -= x >> 4;
    y *= 0x1475c7b9u;
    return y ^ (y >> 16);
}
unsigned f2341(unsigned x)
{
    unsigned y = x * 0xf9ade683u + 0x95d2f193u;
    y ^= y >> 7;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x3b1dd5d1u; else y ^= 0x71b999c9u;
    y -= x >> 1;
    y *= 0xf357e8cfu;
    return y ^ (y >> 16);
}
unsigned f2342(unsigned x)
{
    unsigned y = x * 0x2dc68ee9u + 0x6c85b901u;
    y ^= y >> 12;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x4b1443a7u; else y ^= 0x9ca191e7u;
    y -= x >> 2;
    y *= 0x6ae9b195u;
    return y ^ (y >> 16);
}
unsigned f2343(unsigned x)
{
    unsigned y = x * 0xc1f6217fu + 0x7974d6dfu;
    y ^= y >> 3;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x1fb19f2du; else y ^= 0xe5285df5u;
    y -= x >> 2;
    y *= 0xbf4ed78bu;
    return y ^ (y >> 16);
}
unsigned f2344(unsigned x)
{
    unsigned y = x * 0x99a6a7c5u + 0xb8ab56adu;
    y ^= y >> 10;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xcc2acde3u; else y ^= 0x97c0b573u;
    y -= x >> 7;
    y *= 0xde487c31u;
    return y ^ (y >> 16);
}
unsigned f2345(unsigned x)
{
    unsigned y = x * 0xe214373bu + 0xdc4b5febu;
    y ^= y >> 6;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x9e13a149u; else y ^= 0x4f2fcbe1u;
    y -= x >> 7;
    y *= 0x187e8d07u;
    return y ^ (y >> 16);
}
unsigned f2346(unsigned x)
{
    unsigned y = x * 0xba4b5161u + 0x951d1619u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xca7436dfu; else y ^= 0x69e730bfu;
    y -= x >> 4;
    y *= 0xbb04238du;
    return y ^ (y >> 16);
}
unsigned f2347(unsigned x)
{
    unsigned y = x * 0x018a43b7u + 0x5d4478b7u;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x67795825u; else y ^= 0x575daf8du;
    y -= x >> 2;
    y *= 0x526ee543u;
    return y ^ (y >> 16);
}
unsigned f2348(unsigned x)
{
    unsigned y = x * 0x0a9d87bdu + 0x3bd64345u;
    y ^= y >> 13;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x4f17da9bu; else y ^= 0x1edf2fcbu;
    y -= x >> 5;
    y *= 0xa79963a9u;
    return y ^ (y >> 16);
}
unsigned f2349(unsigned x)
{
    unsigned y = x * 0x038f22f3u + 0x99c3cd43u;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xe5baffc1u; else y ^= 0x590b94f9u;
    y -= x >> 1;
    y *= 0xe2e87c3fu;
    return y ^ (y >> 16);
}
unsigned f2350(unsigned x)
{
    unsigned y = x * 0x57c106d9u + 0x5055ea31u;
    y ^= y >> 12;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xf4d5d517u; else y ^= 0xcafc9e97u;
    y -= x >> 7;
    y *= 0x65abb885u;
    return y ^ (y >> 16);
}
unsigned f2351(unsigned x)
{
    unsigned y = x * 0x5f4a70efu + 0x072ec98fu;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x83ef941du; else y ^= 0xd5cac825u;
    y -= x >> 5;
    y *= 0x01f0adfbu;
    return y ^ (y >> 16);
}
unsigned f2352(unsigned x)
{
    unsigned y = x * 0x01304ab5u + 0xb38ad6ddu;
    y ^= y >> 6;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x0b830253u; else y ^= 0x6ee92923u;
    y -= x >> 1;
    y *= 0xf7e15e21u;
    return y ^ (y >> 16);
}
unsigned f2353(unsigned x)
{
    unsigned y = x * 0xb6d089abu + 0x0438999bu;
    y ^= y >> 5;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x33c8d139u; else y ^= 0x45905511u;
    y -= x >> 1;
    y *= 0xb4859677u;
    return y ^ (y >> 16);
}
unsigned f2354(unsigned x)
{
    unsigned y = x * 0x4d988f51u + 0xad7f9549u;
    y ^= y >> 10;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xbe44fe4fu; else y ^= 0x87303b6fu;
    y -= x >> 1;
    y *= 0x687f507du;
    return y ^ (y >> 16);
}
unsigned f2355(unsigned x)
{
    unsigned y = x * 0x08de8927u + 0x4dee2967u;
    y ^= y >> 14;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xebaf3315u; else y ^= 0x50a107bdu;
    y -= x >> 1;
    y *= 0x5e1a11b3u;
    return y ^ (y >> 16);
}
unsigned f2356(unsigned x)
{
    unsigned y = x * 0x1075d0adu + 0xf8c67175u;
    y ^= y >> 11;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xd88e250bu; else y ^= 0xb38b017bu;
    y -= x >> 1;
    y *= 0x2cc54b99u;
    return y ^ (y >> 16);
}
unsigned f2357(unsigned x)
{
    unsigned y = x * 0x99564b63u + 0xc48224f3u;
    y ^= y >> 8;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x999df5b1u; else y ^= 0x3f3d6c29u;
    y -= x >> 6;
    y *= 0xb4d1bbafu;
    return y ^ (y >> 16);
}
unsigned f2358(unsigned x)
{
    unsigned y = x * 0x9c6ecac9u + 0xfba57761u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x85d99287u; else y ^= 0xa1ec6747u;
    y -= x >> 1;
    y *= 0xe109cb75u;
    return y ^ (y >> 16);
}
unsigned f2359(unsigned x)
{
    unsigned y = x * 0x6c7a6c5fu + 0x2bd8f83fu;
    y ^= y >> 14;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xc6bf150du; else y ^= 0x2b0dce55u;
    y -= x >> 5;
    y *= 0xb47cf06bu;
    return y ^ (y >> 16);
}
unsigned f2360(unsigned x)
{
    unsigned y = x * 0xbe70f9a5u + 0x3b02730du;
    y ^= y >> 5;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x282722c3u; else y ^= 0x294d18d3u;
    y -= x >> 1;
    y *= 0xd9960c11u;
    return y ^ (y >> 16);
}
unsigned f2361(unsigned x)
{
    unsigned y = x * 0xf0ea481bu + 0x53d4cf4bu;
    y ^= y >> 13;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xe7c74d29u; else y ^= 0x3e4e3a41u;
    y -= x >> 7;
    y *= 0xec54cbe7u;
    return y ^ (y >> 16);
}
unsigned f2362(unsigned x)
{
    unsigned y = x * 0x3d8c9941u + 0xd30ef079u;
    y ^= y >> 5;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x213771bfu; else y ^= 0x4037821fu;
    y -= x >> 5;
    y *= 0xc442096du;
    return y ^ (y >> 16);
}
unsigned f2363(unsigned x)
{
    unsigned y = x * 0x345dfa97u + 0xd4619617u;
    y ^= y >> 3;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x16121a05u; else y ^= 0x0cba7bedu;
    y -= x >> 3;
    y *= 0x43772a23u;
    return y ^ (y >> 16);
}
unsigned f2364(unsigned x)
{
    unsigned y = x * 0x1b90a59du + 0x81b43ba5u;
    y ^= y >> 13;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x2a87db7bu; else y ^= 0x3b13cf2bu;
    y -= x >> 1;
    y *= 0x56d07f89u;
    return y ^ (y >> 16);
}
unsigned f2365(unsigned x)
{
    unsigned y = x * 0xbf225fd3u + 0x4940f8a3u;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xad7db7a1u; else y ^= 0xd23a1f59u;
    y -= x >> 5;
    y *= 0x1022a71fu;
    return y ^ (y >> 16);
}
unsigned f2366(unsigned x)
{
    unsigned y = x * 0x9266dab9u + 0x8ebf6091u;
    y ^= y >> 9;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x980e7bf7u; else y ^= 0x7e33ebf7u;
    y -= x >> 6;
    y *= 0xc60aea65u;
    return y ^ (y >> 16);
}
unsigned f2367(unsigned x)
{
    unsigned y = x * 0xf25513cfu + 0xb99662efu;
    y ^= y >> 12;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x0b0721fdu; else y ^= 0x234c7085u;
    y -= x >> 5;
    y *= 0x1db29edbu;
    return y ^ (y >> 16);
}
unsigned f2368(unsigned x)
{
    unsigned y = x * 0x8a2fb495u + 0x9dcd2b3du;
    y ^= y >> 10;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xa1b62f33u; else y ^= 0x8f9f8483u;
    y -= x >> 4;
    y *= 0x819d8601u;
    return y ^ (y >> 16);
}
unsigned f2369(unsigned x)
{
    unsigned y = x * 0x84e0728bu + 0x973300fbu;
    y ^= y >> 13;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x68261519u; else y ^= 0x5b347b71u;
    y -= x >> 4;
    y *= 0xfd5b2d57u;
    return y ^ (y >> 16);
}
unsigned f2370(unsigned x)
{
    unsigned y = x * 0x041e6f31u + 0x35f627a9u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x8f9a912fu; else y ^= 0x34a004cfu;
    y -= x >> 2;
    y *= 0x70b34e5du;
    return y ^ (y >> 16);
}
unsigned f2371(unsigned x)
{
    unsigned y = x * 0x7b379807u + 0x81a1bec7u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x8ee90cf5u; else y ^= 0xd3e50c1du;
    y -= x >> 7;
    y *= 0xbda52e93u;
    return y ^ (y >> 16);
}
unsigned f2372(unsigned x)
{
    unsigned y = x * 0xb615068du + 0x8b3aa1d5u;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x6503fdebu; else y ^= 0x070c98dbu;
    y -= x >> 2;
    y *= 0xab51ff79u;
    return y ^ (y >> 16);
}
unsigned f2373(unsigned x)
{
    unsigned y = x * 0xb5d26043u + 0xb8f34853u;
    y ^= y >> 3;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xe2d14591u; else y ^= 0xb3acae89u;
    y -= x >> 7;
    y *= 0xe4aa3e8fu;
    return y ^ (y >> 16);
}
unsigned f2374(unsigned x)
{
    unsigned y = x * 0xd30036a9u + 0xd5aea5c1u;
    y ^= y >> 15;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x66239167u; else y ^= 0xae562ca7u;
    y -= x >> 2;
    y *= 0x6c761555u;
    return y ^ (y >> 16);
}
unsigned f2375(unsigned x)
{
    unsigned y = x * 0xf269673fu + 0xec4a099fu;
    y ^= y >> 14;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xfa6ebaedu; else y ^= 0xdca1aeb5u;
    y -= x >> 6;
    y *= 0x4910b94bu;
    return y ^ (y >> 16);
}
unsigned f2376(unsigned x)
{
    unsigned y = x * 0xbbf37b85u + 0x4265ff6du;
    y ^= y >> 14;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x948f27a3u; else y ^= 0xa8536c33u;
    y -= x >> 7;
    y *= 0xb8eecbf1u;
    return y ^ (y >> 16);
}
unsigned f2377(unsigned x)
{
    unsigned y = x * 0xdbf208fbu + 0xd0262eabu;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xc5bc2909u; else y ^= 0x49ce18a1u;
    y -= x >> 6;
    y *= 0x25c7bac7u;
    return y ^ (y >> 16);
}
unsigned f2378(unsigned x)
{
    unsigned y = x * 0x16051121u + 0x4a203ad9u;
    y ^= y >> 15;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xfe7d5c9fu; else y ^= 0x4dccc37fu;
    y -= x >> 7;
    y *= 0xf6fa1f4du;
    return y ^ (y >> 16);
}
unsigned f2379(unsigned x)
{
    unsigned y = x * 0x855a6177u + 0xa871a377u;
    y ^= y >> 4;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xfd3b0be5u; else y ^= 0xe61bb84du;
    y -= x >> 3;
    y *= 0x84831f03u;
    return y ^ (y >> 16);
}
unsigned f2380(unsigned x)
{
    unsigned y = x * 0x80e9f37du + 0xf9b4a405u;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x7cc18c5bu; else y ^= 0x7ec85e8bu;
    y -= x >> 7;
    y *= 0x72a0cb69u;
    return y ^ (y >> 16);
}
unsigned f2381(unsigned x)
{
    unsigned y = x * 0x6b054cb3u + 0xb24c1403u;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x55cf9f81u; else y ^= 0xa90019b9u;
    y -= x >> 6;
    y *= 0xdaf781ffu;
    return y ^ (y >> 16);
}
unsigned f2382(unsigned x)
{
    unsigned y = x * 0xea51de99u + 0x783e46f1u;
    y ^= y >> 4;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x3b87d2d7u; else y ^= 0x22962957u;
    y -= x >> 3;
    y *= 0x8ad24c45u;
    return y ^ (y >> 16);
}
unsigned f2383(unsigned x)
{
    unsigned y = x * 0xd70666afu + 0x1996ec4fu;
    y ^= y >> 4;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xb55cdfddu; else y ^= 0x84e888e5u;
    y -= x >> 1;
    y *= 0x76d63fbbu;
    return y ^ (y >> 16);
}
unsigned f2384(unsigned x)
{
    unsigned y = x * 0x3a034e75u + 0xd707ef9du;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x29d10c13u; else y ^= 0x679bcfe3u;
    y -= x >> 7;
    y *= 0x0340dde1u;
    return y ^ (y >> 16);
}
unsigned f2385(unsigned x)
{
    unsigned y = x * 0x441e0b6bu + 0xe641585bu;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x642088f9u; else y ^= 0x736611d1u;
    y -= x >> 1;
    y *= 0x14897437u;
    return y ^ (y >> 16);
}
unsigned f2386(unsigned x)
{
    unsigned y = x * 0xd2b77f11u + 0xf7382a09u;
    y ^= y >> 14;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x2baed40fu; else y ^= 0x6ee0be2fu;
    y -= x >> 3;
    y *= 0xb6fd7c3du;
    return y ^ (y >> 16);
}
unsigned f2387(unsigned x)
{
    unsigned y = x * 0x1b7556e7u + 0x0d544427u;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xf6cf16d5u; else y ^= 0xab19807du;
    y -= x >> 6;
    y *= 0xbcaffb73u;
    return y ^ (y >> 16);
}
unsigned f2388(unsigned x)
{
    unsigned y = x * 0x23b66c6du + 0x113d4235u;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xab3f86cbu; else y ^= 0xcf5a203bu;
    y -= x >> 2;
    y *= 0xa7d3e359u;
    return y ^ (y >> 16);
}
unsigned f2389(unsigned x)
{
    unsigned y = x * 0xe91a2523u + 0x91be5bb3u;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x6d6fc571u; else y ^= 0xcb5f60e9u;
    y -= x >> 1;
    y *= 0xc459716fu;
    return y ^ (y >> 16);
}
unsigned f2390(unsigned x)
{
    unsigned y = x * 0x4732d289u + 0x29f94421u;
    y ^= y >> 10;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xe46a4047u; else y ^= 0x1cf6e207u;
    y -= x >> 6;
    y *= 0x26668f35u;
    return y ^ (y >> 16);
}
unsigned f2391(unsigned x)
{
    unsigned y = x * 0xe33b121fu + 0x60e00affu;
    y ^= y >> 5;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xc2f890cdu; else y ^= 0x89bbff15u;
    y -= x >> 4;
    y *= 0x8c02322bu;
    return y ^ (y >> 16);
}
unsigned f2392(unsigned x)
{
    unsigned y = x * 0x69662d65u + 0x81adfbcdu;
    y ^= y >> 6;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x075adc83u; else y ^= 0x5f6baf93u;
    y -= x >> 2;
    y *= 0x8f0abbd1u;
    return y ^ (y >> 16);
}
unsigned f2393(unsigned x)
{
    unsigned y = x * 0x602379dbu + 0x56d77e0bu;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xe9aa34e9u; else y ^= 0x2d076701u;
    y -= x >> 3;
    y *= 0x594f59a7u;
    return y ^ (y >> 16);
}
unsigned f2394(unsigned x)
{
    unsigned y = x * 0x746cb901u + 0xc8a8f539u;
    y ^= y >> 15;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x0dbdf77fu; else y ^= 0x24bef4dfu;
    y -= x >> 2;
    y *= 0xd764652du;
    return y ^ (y >> 16);
}
unsigned f2395(unsigned x)
{
    unsigned y = x * 0x96f77857u + 0x968ca0d7u;
    y ^= y >> 11;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xf02c2dc5u; else y ^= 0xe25964adu;
    y -= x >> 2;
    y *= 0x678ac3e3u;
    return y ^ (y >> 16);
}
unsigned f2396(unsigned x)
{
    unsigned y = x * 0x3ce1715du + 0xa5af7c65u;
    y ^= y >> 9;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xdebced3bu; else y ^= 0x9b94ddebu;
    y -= x >> 1;
    y *= 0xe8c24749u;
    return y ^ (y >> 16);
}
unsigned f2397(unsigned x)
{
    unsigned y = x * 0xc72fe993u + 0x217d1f63u;
    y ^= y >> 11;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xcb68b761u; else y ^= 0xb7b58419u;
    y -= x >> 2;
    y *= 0x0adf0cdfu;
    return y ^ (y >> 16);
}
unsigned f2398(unsigned x)
{
    unsigned y = x * 0x2b3a1279u + 0xda2a9d51u;
    y ^= y >> 8;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x1db9d9b7u; else y ^= 0xe13b56b7u;
    y -= x >> 4;
    y *= 0x8339de25u;
    return y ^ (y >> 16);
}
unsigned f2399(unsigned x)
{
    unsigned y = x * 0xa2d6698fu + 0x5b4865afu;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x0128cdbdu; else y ^= 0xc8771145u;
    y -= x >> 3;
    y *= 0x8253909bu;
    return y ^ (y >> 16);
}
unsigned f2400(unsigned x)
{
    unsigned y = x * 0x1de31855u + 0x101323fdu;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xbfcb98f3u; else y ^= 0x6f760b43u;
    y -= x >> 1;
    y *= 0x258365c1u;
    return y ^ (y >> 16);
}
unsigned f2401(unsigned x)
{
    unsigned y = x * 0x9781544bu + 0xe4fb9fbbu;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x2f702cd9u; else y ^= 0xe77d1831u;
    y -= x >> 1;
    y *= 0xd4886b17u;
    return y ^ (y >> 16);
}
unsigned f2402(unsigned x)
{
    unsigned y = x * 0x001bbef1u + 0x1d9d9c69u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x43f9c6efu; else y ^= 0x560a678fu;
    y -= x >> 1;
    y *= 0x3595da1du;
    return y ^ (y >> 16);
}
unsigned f2403(unsigned x)
{
    unsigned y = x * 0x520fc5c7u + 0xfc1db987u;
    y ^= y >> 6;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x2c9950b5u; else y ^= 0xd31664ddu;
    y -= x >> 2;
    y *= 0xd3327853u;
    return y ^ (y >> 16);
}
unsigned f2404(unsigned x)
{
    unsigned y = x * 0x5192024du + 0x4aa65295u;
    y ^= y >> 4;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x2a38bfabu; else y ^= 0xac0b979bu;
    y -= x >> 4;
    y *= 0x6602f739u;
    return y ^ (y >> 16);
}
unsigned f2405(unsigned x)
{
    unsigned y = x * 0x99259a03u + 0x497b5f13u;
    y ^= y >> 7;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x3c317551u; else y ^= 0xbead8349u;
    y -= x >> 1;
    y *= 0x2157544fu;
    return y ^ (y >> 16);
}
unsigned f2406(unsigned x)
{
    unsigned y = x * 0x9abe9e69u + 0xe3dd5281u;
    y ^= y >> 11;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x05259f27u; else y ^= 0x64e68767u;
    y -= x >> 6;
    y *= 0x14133915u;
    return y ^ (y >> 16);
}
unsigned f2407(unsigned x)
{
    unsigned y = x * 0x5a676cffu + 0xcbb2fc5fu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x949496adu; else y ^= 0xbe34bf75u;
    y -= x >> 4;
    y *= 0xd8495b0bu;
    return y ^ (y >> 16);
}
unsigned f2408(unsigned x)
{
    unsigned y = x * 0x8a010f45u + 0x27b2682du;
    y ^= y >> 5;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x42824163u; else y ^= 0x752de2f3u;
    y -= x >> 7;
    y *= 0x1aa1dbb1u;
    return y ^ (y >> 16);
}
unsigned f2409(unsigned x)
{
    unsigned y = x * 0x86769abbu + 0x4980bd6bu;
    y ^= y >> 8;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x314970c9u; else y ^= 0x5f522561u;
    y -= x >> 6;
    y *= 0x2763a887u;
    return y ^ (y >> 16);
}
unsigned f2410(unsigned x)
{
    unsigned y = x * 0x357b90e1u + 0x59011f99u;
    y ^= y >> 12;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x8671425fu; else y ^= 0xf326163fu;
    y -= x >> 3;
    y *= 0x55b8db0du;
    return y ^ (y >> 16);
}
unsigned f2411(unsigned x)
{
    unsigned y = x * 0x17ad3f37u + 0x77ca8e37u;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xae1d7fa5u; else y ^= 0x7c4b810du;
    y -= x >> 7;
    y *= 0x0a8618c3u;
    return y ^ (y >> 16);
}
unsigned f2412(unsigned x)
{
    unsigned y = x * 0xbdaf1f3du + 0x837cc4c5u;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x3571fe1bu; else y ^= 0x9f114d4bu;
    y -= x >> 5;
    y *= 0xd2ecf329u;
    return y ^ (y >> 16);
}
unsigned f2413(unsigned x)
{
    unsigned y = x * 0x5f9a3673u + 0xbf6c1ac3u;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xa700ff41u; else y ^= 0x14b25e79u;
    y -= x >> 2;
    y *= 0xf35147bfu;
    return y ^ (y >> 16);
}
unsigned f2414(unsigned x)
{
    unsigned y = x * 0x4cd77659u + 0x3ddc63b1u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x891c9097u; else y ^= 0xff3b7417u;
    y -= x >> 3;
    y *= 0x6a79a005u;
    return y ^ (y >> 16);
}
unsigned f2415(unsigned x)
{
    unsigned y = x * 0x773d1c6fu + 0x4ec2cf0fu;
    y ^= y >> 8;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xd8a2eb9du; else y ^= 0xb7d009a5u;
    y -= x >> 1;
    y *= 0x0122917bu;
    return y ^ (y >> 16);
}
unsigned f2416(unsigned x)
{
    unsigned y = x * 0x2f071235u + 0x75c6c85du;
    y ^= y >> 4;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x4b9dd5d3u; else y ^= 0xfbc636a3u;
    y -= x >> 1;
    y *= 0x3d1d1da1u;
    return y ^ (y >> 16);
}
unsigned f2417(unsigned x)
{
    unsigned y = x * 0x6e024d2bu + 0xe2f9d71bu;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xfdcd00b9u; else y ^= 0xccd18e91u;
    y -= x >> 5;
    y *= 0x23d011f7u;
    return y ^ (y >> 16);
}
unsigned f2418(unsigned x)
{
    unsigned y = x * 0x7f032ed1u + 0x117e7ec9u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x15f369cfu; else y ^= 0xa63500efu;
    y -= x >> 4;
    y *= 0x52b467fdu;
    return y ^ (y >> 16);
}
unsigned f2419(unsigned x)
{
    unsigned y = x * 0x937ee4a7u + 0x75161ee7u;
    y ^= y >> 9;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x257fba95u; else y ^= 0xc4b3b93du;
    y -= x >> 6;
    y *= 0x4524a533u;
    return y ^ (y >> 16);
}
unsigned f2420(unsigned x)
{
    unsigned y = x * 0xa3dfc82du + 0xf34dd2f5u;
    y ^= y >> 9;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xace7a88bu; else y ^= 0x98b8fefbu;
    y -= x >> 7;
    y *= 0x55973b19u;
    return y ^ (y >> 16);
}
unsigned f2421(unsigned x)
{
    unsigned y = x * 0xf7ecbee3u + 0xb6c25273u;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xfdce5531u; else y ^= 0x01ef15a9u;
    y -= x >> 2;
    y *= 0x551be72fu;
    return y ^ (y >> 16);
}
unsigned f2422(unsigned x)
{
    unsigned y = x * 0x9b5b9a49u + 0xaab2d0e1u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xd8cdae07u; else y ^= 0x193d1cc7u;
    y -= x >> 7;
    y *= 0x26b412f5u;
    return y ^ (y >> 16);
}
unsigned f2423(unsigned x)
{
    unsigned y = x * 0xff6677dfu + 0x0adaddbfu;
    y ^= y >> 12;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x4f7acc8du; else y ^= 0x01e3efd5u;
    y -= x >> 4;
    y *= 0xd4de33ebu;
    return y ^ (y >> 16);
}
unsigned f2424(unsigned x)
{
    unsigned y = x * 0xccfc2125u + 0xdf4b448du;
    y ^= y >> 13;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xd3fd5643u; else y ^= 0xec320653u;
    y -= x >> 7;
    y *= 0xc66c2b91u;
    return y ^ (y >> 16);
}
unsigned f2425(unsigned x)
{
    unsigned y = x * 0xa3e36b9bu + 0x65b9eccbu;
    y ^= y >> 11;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xa651dca9u; else y ^= 0x140653c1u;
    y -= x >> 2;
    y *= 0x3c7ca767u;
    return y ^ (y >> 16);
}
unsigned f2426(unsigned x)
{
    unsigned y = x * 0xe1e998c1u + 0x4180b9f9u;
    y ^= y >> 5;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x2c0f3d3fu; else y ^= 0x831a279fu;
    y -= x >> 6;
    y *= 0xce2f80edu;
    return y ^ (y >> 16);
}
unsigned f2427(unsigned x)
{
    unsigned y = x * 0xc1f3b617u + 0x41436b97u;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0xe2470185u; else y ^= 0xaaca0d6du;
    y -= x >> 4;
    y *= 0x576d1da3u;
    return y ^ (y >> 16);
}
unsigned f2428(unsigned x)
{
    unsigned y = x * 0xdd8afd1du + 0x8cf47d25u;
    y ^= y >> 12;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0xb1d8befbu; else y ^= 0xf2d5acabu;
    y -= x >> 3;
    y *= 0x76d8cf09u;
    return y ^ (y >> 16);
}
unsigned f2429(unsigned x)
{
    unsigned y = x * 0x8c3c3353u + 0x90b10623u;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x2d507721u; else y ^= 0x124ea8d9u;
    y -= x >> 5;
    y *= 0x73c6329fu;
    return y ^ (y >> 16);
}
unsigned f2430(unsigned x)
{
    unsigned y = x * 0x72e20a39u + 0xe8ab9a11u;
    y ^= y >> 14;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xd427f777u; else y ^= 0xddae8177u;
    y -= x >> 6;
    y *= 0xe7c991e5u;
    return y ^ (y >> 16);
}
unsigned f2431(unsigned x)
{
    unsigned y = x * 0x01b27f4fu + 0x601e286fu;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x9203397du; else y ^= 0x18cb7205u;
    y -= x >> 7;
    y *= 0x003b425bu;
    return y ^ (y >> 16);
}
unsigned f2432(unsigned x)
{
    unsigned y = x * 0x52a73c15u + 0xb0fadcbdu;
    y ^= y >> 6;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x813fc2b3u; else y ^= 0x3d245203u;
    y -= x >> 6;
    y *= 0x4ac60581u;
    return y ^ (y >> 16);
}
unsigned f2433(unsigned x)
{
    unsigned y = x * 0x0298f60bu + 0x8bd3fe7bu;
    y ^= y >> 3;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x2eef0499u; else y ^= 0xf4bb74f1u;
    y -= x >> 5;
    y *= 0xf4d868d7u;
    return y ^ (y >> 16);
}
unsigned f2434(unsigned x)
{
    unsigned y = x * 0xee25ceb1u + 0x7732d129u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x6b13bcafu; else y ^= 0xb7788a4fu;
    y -= x >> 2;
    y *= 0xe09125ddu;
    return y ^ (y >> 16);
}
unsigned f2435(unsigned x)
{
    unsigned y = x * 0x603ab387u + 0xbb557447u;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xc2ba5475u; else y ^= 0x74c97d9du;
    y -= x >> 1;
    y *= 0x227e8213u;
    return y ^ (y >> 16);
}
unsigned f2436(unsigned x)
{
    unsigned y = x * 0xead7be0du + 0xc30bc355u;
    y ^= y >> 7;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x4a44416bu; else y ^= 0xecfa565bu;
    y -= x >> 3;
    y *= 0x1248aef9u;
    return y ^ (y >> 16);
}
unsigned f2437(unsigned x)
{
    unsigned y = x * 0x036793c3u + 0x8c2b35d3u;
    y ^= y >> 5;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x0cfe6511u; else y ^= 0x457c1809u;
    y -= x >> 7;
    y *= 0x451f2a0fu;
    return y ^ (y >> 16);
}
unsigned f2438(unsigned x)
{
    unsigned y = x * 0x42c1c629u + 0xe1d1bf41u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x7bda6ce7u; else y ^= 0xe912a227u;
    y -= x >> 4;
    y *= 0x3b811cd5u;
    return y ^ (y >> 16);
}
unsigned f2439(unsigned x)
{
    unsigned y = x * 0x05b032bfu + 0x986faf1fu;
    y ^= y >> 9;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x3fe3326du; else y ^= 0xd8a19035u;
    y -= x >> 1;
    y *= 0x74b8bccbu;
    return y ^ (y >> 16);
}
unsigned f2440(unsigned x)
{
    unsigned y = x * 0xcd8f6305u + 0xcf5090edu;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x15c41b23u; else y ^= 0xa31019b3u;
    y -= x >> 1;
    y *= 0xa921ab71u;
    return y ^ (y >> 16);
}
unsigned f2441(unsigned x)
{
    unsigned y = x * 0x5961ec7bu + 0xc51b0c2bu;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x7e7b7889u; else y ^= 0x3a7bf221u;
    y -= x >> 3;
    y *= 0x51125647u;
    return y ^ (y >> 16);
}
unsigned f2442(unsigned x)
{
    unsigned y = x * 0xae6ed0a1u + 0x047fc459u;
    y ^= y >> 14;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x4e0fe81fu; else y ^= 0x3ab328ffu;
    y -= x >> 6;
    y *= 0x090056cdu;
    return y ^ (y >> 16);
}
unsigned f2443(unsigned x)
{
    unsigned y = x * 0x5c42dcf7u + 0x040f38f7u;
    y ^= y >> 14;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x23e0b365u; else y ^= 0xe0ad09cdu;
    y -= x >> 3;
    y *= 0x0437d283u;
    return y ^ (y >> 16);
}
unsigned f2444(unsigned x)
{
    unsigned y = x * 0xe2ad0afdu + 0xb7eea585u;
    y ^= y >> 11;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xd0e92fdbu; else y ^= 0x5c79fc0bu;
    y -= x >> 4;
    y *= 0x463ddae9u;
    return y ^ (y >> 16);
}
unsigned f2445(unsigned x)
{
    unsigned y = x * 0x710de033u + 0x75e3e183u;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x4f0f1f01u; else y ^= 0x3ee26339u;
    y -= x >> 4;
    y *= 0xf7b5cd7fu;
    return y ^ (y >> 16);
}
unsigned f2446(unsigned x)
{
    unsigned y = x * 0xed11ce19u + 0xdbf04071u;
    y ^= y >> 3;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x61540e57u; else y ^= 0xf9ac7ed7u;
    y -= x >> 1;
    y *= 0x8e61b3c5u;
    return y ^ (y >> 16);
}
unsigned f2447(unsigned x)
{
    unsigned y = x * 0x7bae922fu + 0x977271cfu;
    y ^= y >> 9;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xef81b75du; else y ^= 0xad414a65u;
    y -= x >> 4;
    y *= 0xd895a33bu;
    return y ^ (y >> 16);
}
unsigned f2448(unsigned x)
{
    unsigned y = x * 0x59fb95f5u + 0xe687611du;
    y ^= y >> 6;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xe0a95f93u; else y ^= 0x40285d63u;
    y -= x >> 2;
    y *= 0xfb361d61u;
    return y ^ (y >> 16);
}
unsigned f2449(unsigned x)
{
    unsigned y = x * 0xdc3d4eebu + 0xe72215dbu;
    y ^= y >> 10;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x4e8e3879u; else y ^= 0xec92cb51u;
    y -= x >> 7;
    y *= 0x46196fb7u;
    return y ^ (y >> 16);
}
unsigned f2450(unsigned x)
{
    unsigned y = x * 0x983b9e91u + 0x2f129389u;
    y ^= y >> 8;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x98d2bf8fu; else y ^= 0x7ded03afu;
    y -= x >> 1;
    y *= 0x1d6413bdu;
    return y ^ (y >> 16);
}
unsigned f2451(unsigned x)
{
    unsigned y = x * 0x44bb3267u + 0x2df3b9a7u;
    y ^= y >> 13;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xd1811e55u; else y ^= 0x542fb1fdu;
    y -= x >> 5;
    y *= 0x47380ef3u;
    return y ^ (y >> 16);
}
unsigned f2452(unsigned x)
{
    unsigned y = x * 0x62b1e3edu + 0x6db823b5u;
    y ^= y >> 14;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x65468a4bu; else y ^= 0x5c679dbbu;
    y -= x >> 7;
    y *= 0x63cf52d9u;
    return y ^ (y >> 16);
}
unsigned f2453(unsigned x)
{
    unsigned y = x * 0x858e18a3u + 0x584e0933u;
    y ^= y >> 5;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x7079a4f1u; else y ^= 0x75ac8a69u;
    y -= x >> 2;
    y *= 0x62d91cefu;
    return y ^ (y >> 16);
}
unsigned f2454(unsigned x)
{
    unsigned y = x * 0xb6a92209u + 0xa8921da1u;
    y ^= y >> 10;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x16c3dbc7u; else y ^= 0x9f7f1787u;
    y -= x >> 1;
    y *= 0x1bb256b5u;
    return y ^ (y >> 16);
}
unsigned f2455(unsigned x)
{
    unsigned y = x * 0x2cbc9d9fu + 0x8a89707fu;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x1e05c84du; else y ^= 0xc245a095u;
    y -= x >> 3;
    y *= 0xf6d0f5abu;
    return y ^ (y >> 16);
}
unsigned f2456(unsigned x)
{
    unsigned y = x * 0x12f2d4e5u + 0x9a9a4d4du;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x2dce9003u; else y ^= 0x54601d13u;
    y -= x >> 4;
    y *= 0x857a5b51u;
    return y ^ (y >> 16);
}
unsigned f2457(unsigned x)
{
    unsigned y = x * 0x93ea1d5bu + 0xdd3c1b8bu;
    y ^= y >> 13;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x1b7e4469u; else y ^= 0x7e0b0081u;
    y -= x >> 1;
    y *= 0x299cb527u;
    return y ^ (y >> 16);
}
unsigned f2458(unsigned x)
{
    unsigned y = x * 0x7bc33881u + 0x60563eb9u;
    y ^= y >> 8;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xc7eb42ffu; else y ^= 0x1c091a5fu;
    y -= x >> 7;
    y *= 0x3a635cadu;
    return y ^ (y >> 16);
}
unsigned f2459(unsigned x)
{
    unsigned y = x * 0xb912b3d7u + 0xed45f657u;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xf6229545u; else y ^= 0x0ccc762du;
    y -= x >> 6;
    y *= 0x92de3763u;
    return y ^ (y >> 16);
}
unsigned f2460(unsigned x)
{
    unsigned y = x * 0x7f4d48ddu + 0xf6433de5u;
    y ^= y >> 4;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x5b9b50bbu; else y ^= 0xfd963b6bu;
    y -= x >> 2;
    y *= 0xded416c9u;
    return y ^ (y >> 16);
}
unsigned f2461(unsigned x)
{
    unsigned y = x * 0xfe073d13u + 0x2b9cace3u;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xa8f4f6e1u; else y ^= 0x64c58d99u;
    y -= x >> 6;
    y *= 0x7698185fu;
    return y ^ (y >> 16);
}
unsigned f2462(unsigned x)
{
    unsigned y = x * 0x371ec1f9u + 0xd50256d1u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x9f18d537u; else y ^= 0xec4d6c37u;
    y -= x >> 5;
    y *= 0xdd7a05a5u;
    return y ^ (y >> 16);
}
unsigned f2463(unsigned x)
{
    unsigned y = x * 0xaaa9550fu + 0x98d7ab2fu;
    y ^= y >> 8;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x1f56653du; else y ^= 0x330992c5u;
    y -= x >> 4;
    y *= 0x2f29b41bu;
    return y ^ (y >> 16);
}
unsigned f2464(unsigned x)
{
    unsigned y = x * 0x023c1fd5u + 0xb744557du;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xb5d2ac73u; else y ^= 0xed6a58c3u;
    y -= x >> 1;
    y *= 0xa7256541u;
    return y ^ (y >> 16);
}
unsigned f2465(unsigned x)
{
    unsigned y = x * 0xcde757cbu + 0x587c1d3bu;
    y ^= y >> 8;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x14629c59u; else y ^= 0xfdaf91b1u;
    y -= x >> 4;
    y *= 0x220b2697u;
    return y ^ (y >> 16);
}
unsigned f2466(unsigned x)
{
    unsigned y = x * 0x73fc9e71u + 0x5575c5e9u;
    y ^= y >> 14;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x80a8726fu; else y ^= 0x89aa6d0fu;
    y -= x >> 4;
    y *= 0xb365319du;
    return y ^ (y >> 16);
}
unsigned f2467(unsigned x)
{
    unsigned y = x * 0xd9786147u + 0x4808ef07u;
    y ^= y >> 5;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x0b0c1835u; else y ^= 0x4fbe565du;
    y -= x >> 7;
    y *= 0x5b494bd3u;
    return y ^ (y >> 16);
}
unsigned f2468(unsigned x)
{
    unsigned y = x * 0xb3a639cdu + 0xa32af415u;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xace6832bu; else y ^= 0xf698d51bu;
    y -= x >> 6;
    y *= 0x3de326b9u;
    return y ^ (y >> 16);
}
unsigned f2469(unsigned x)
{
    unsigned y = x * 0x14584d83u + 0x85c2cc93u;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xdaf814d1u; else y ^= 0xbad86cc9u;
    y -= x >> 2;
    y *= 0xabc1bfcfu;
    return y ^ (y >> 16);
}
unsigned f2470(unsigned x)
{
    unsigned y = x * 0x48c9ade9u + 0xda4bec01u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xde01faa7u; else y ^= 0x239a7ce7u;
    y -= x >> 7;
    y *= 0x7c7fc095u;
    return y ^ (y >> 16);
}
unsigned f2471(unsigned x)
{
    unsigned y = x * 0xc003b87fu + 0x934021dfu;
    y ^= y >> 11;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x0e1a8e2du; else y ^= 0x3aa820f5u;
    y -= x >> 4;
    y *= 0xe61ede8bu;
    return y ^ (y >> 16);
}
unsigned f2472(unsigned x)
{
    unsigned y = x * 0x105e76c5u + 0x600079adu;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x0e14b4e3u; else y ^= 0x96ba1073u;
    y -= x >> 6;
    y *= 0xca2e3b31u;
    return y ^ (y >> 16);
}
unsigned f2473(unsigned x)
{
    unsigned y = x * 0x8c73fe3bu + 0x7fb51aebu;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x0b124049u; else y ^= 0x460b7ee1u;
    y -= x >> 5;
    y *= 0x9693c407u;
    return y ^ (y >> 16);
}
unsigned f2474(unsigned x)
{
    unsigned y = x * 0xd69ed061u + 0x4f5c2919u;
    y ^= y >> 4;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x01194ddfu; else y ^= 0xc533fbbfu;
    y -= x >> 1;
    y *= 0x0290928du;
    return y ^ (y >> 16);
}
unsigned f2475(unsigned x)
{
    unsigned y = x * 0xb6db3ab7u + 0x45ffa3b7u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xc844a725u; else y ^= 0x9a00528du;
    y -= x >> 2;
    y *= 0x51584c43u;
    return y ^ (y >> 16);
}
unsigned f2476(unsigned x)
{
    unsigned y = x * 0xd1a3b6bdu + 0x35ca4645u;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x66e7219bu; else y ^= 0x53c26acbu;
    y -= x >> 1;
    y *= 0x0a5382a9u;
    return y ^ (y >> 16);
}
unsigned f2477(unsigned x)
{
    unsigned y = x * 0xef2049f3u + 0x4a736843u;
    y ^= y >> 14;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x83b9fec1u; else y ^= 0x8a5027f9u;
    y -= x >> 6;
    y *= 0x73e5133fu;
    return y ^ (y >> 16);
}
unsigned f2478(unsigned x)
{
    unsigned y = x * 0xf8c0e5d9u + 0x4d39dd31u;
    y ^= y >> 4;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x07ee4c17u; else y ^= 0x6aa94997u;
    y -= x >> 6;
    y *= 0x404a8785u;
    return y ^ (y >> 16);
}
unsigned f2479(unsigned x)
{
    unsigned y = x * 0xe01ac7efu + 0xa465d48fu;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xbbb9431du; else y ^= 0x63fc4b25u;
    y -= x >> 3;
    y *= 0xf4ef74fbu;
    return y ^ (y >> 16);
}
unsigned f2480(unsigned x)
{
    unsigned y = x * 0xf4a0d9b5u + 0x4009b9ddu;
    y ^= y >> 9;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x18b3a953u; else y ^= 0x09824423u;
    y -= x >> 1;
    y *= 0x534bdd21u;
    return y ^ (y >> 16);
}
unsigned f2481(unsigned x)
{
    unsigned y = x * 0xf68f10abu + 0x9f7a149bu;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x64243039u; else y ^= 0x2d69c811u;
    y -= x >> 3;
    y *= 0x9f258d77u;
    return y ^ (y >> 16);
}
unsigned f2482(unsigned x)
{
    unsigned y = x * 0x2420ce51u + 0x42b46849u;
    y ^= y >> 11;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x900cd54fu; else y ^= 0x06c8c66fu;
    y -= x >> 4;
    y *= 0xb8cc7f7du;
    return y ^ (y >> 16);
}
unsigned f2483(unsigned x)
{
    unsigned y = x * 0xc2ea4027u + 0xa0ad1467u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x14934215u; else y ^= 0xd04d6abdu;
    y -= x >> 7;
    y *= 0xd2aa38b3u;
    return y ^ (y >> 16);
}
unsigned f2484(unsigned x)
{
    unsigned y = x * 0xf1ecbfadu + 0x0f3c3475u;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x1c1c2c0bu; else y ^= 0x2725fc7bu;
    y -= x >> 7;
    y *= 0xc03c2a99u;
    return y ^ (y >> 16);
}
unsigned f2485(unsigned x)
{
    unsigned y = x * 0x11be3263u + 0x5b217ff3u;
    y ^= y >> 11;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xab31b4b1u; else y ^= 0x7957bf29u;
    y -= x >> 5;
    y *= 0xa95112afu;
    return y ^ (y >> 16);
}
unsigned f2486(unsigned x)
{
    unsigned y = x * 0x76db69c9u + 0x0e572a61u;
    y ^= y >> 4;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x120cc987u; else y ^= 0x787cd247u;
    y -= x >> 6;
    y *= 0xff215a75u;
    return y ^ (y >> 16);
}
unsigned f2487(unsigned x)
{
    unsigned y = x * 0x96fd835fu + 0x00abc33fu;
    y ^= y >> 15;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xa059840du; else y ^= 0xb9a11155u;
    y -= x >> 3;
    y *= 0x199a776bu;
    return y ^ (y >> 16);
}
unsigned f2488(unsigned x)
{
    unsigned y = x * 0x250a48a5u + 0xba5b160du;
    y ^= y >> 9;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x748e89c3u; else y ^= 0xdcb5f3d3u;
    y -= x >> 1;
    y *= 0x91f54b11u;
    return y ^ (y >> 16);
}
unsigned f2489(unsigned x)
{
    unsigned y = x * 0xc7f78f1bu + 0xda1e0a4bu;
    y ^= y >> 13;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x06ef6c29u; else y ^= 0xb5d56d41u;
    y -= x >> 2;
    y *= 0x746f82e7u;
    return y ^ (y >> 16);
}
unsigned f2490(unsigned x)
{
    unsigned y = x * 0xf7b99841u + 0x07e98379u;
    y ^= y >> 11;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xed1208bfu; else y ^= 0x704bcd1fu;
    y -= x >> 6;
    y *= 0x6dbff86du;
    return y ^ (y >> 16);
}
unsigned f2491(unsigned x)
{
    unsigned y = x * 0x40147197u + 0x73544117u;
    y ^= y >> 13;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xf57ee905u; else y ^= 0x6f209eedu;
    y -= x >> 7;
    y *= 0x599e1123u;
    return y ^ (y >> 16);
}
unsigned f2492(unsigned x)
{
    unsigned y = x * 0x63e8549du + 0x605bbea5u;
    y ^= y >> 7;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x53c4a27bu; else y ^= 0x38968a2bu;
    y -= x >> 7;
    y *= 0xbe741e89u;
    return y ^ (y >> 16);
}
unsigned f2493(unsigned x)
{
    unsigned y = x * 0xcc5106d3u + 0x470013a3u;
    y ^= y >> 8;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xd41636a1u; else y ^= 0xf1da3259u;
    y -= x >> 1;
    y *= 0xff14be1fu;
    return y ^ (y >> 16);
}
unsigned f2494(unsigned x)
{
    unsigned y = x * 0x05b039b9u + 0x79eed391u;
    y ^= y >> 5;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x224c72f7u; else y ^= 0x45d816f7u;
    y -= x >> 3;
    y *= 0x0e0b3965u;
    return y ^ (y >> 16);
}
unsigned f2495(unsigned x)
{
    unsigned y = x * 0xf97aeacfu + 0x9634edefu;
    y ^= y >> 5;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xcae250fdu; else y ^= 0xf5f17385u;
    y -= x >> 2;
    y *= 0x66dee5dbu;
    return y ^ (y >> 16);
}
unsigned f2496(unsigned x)
{
    unsigned y = x * 0xc661c395u + 0x19af8e3du;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xed445633u; else y ^= 0x35081f83u;
    y -= x >> 5;
    y *= 0xb0618501u;
    return y ^ (y >> 16);
}
unsigned f2497(unsigned x)
{
    unsigned y = x * 0xc12c798bu + 0xd7b3fbfbu;
    y ^= y >> 3;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x4d8af419u; else y ^= 0x3d196e71u;
    y -= x >> 3;
    y *= 0xdfe0a457u;
    return y ^ (y >> 16);
}
unsigned f2498(unsigned x)
{
    unsigned y = x * 0xf7602e31u + 0x8b267aa9u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xc077e82fu; else y ^= 0xbd600fcfu;
    y -= x >> 4;
    y *= 0xafd1fd5du;
    return y ^ (y >> 16);
}
unsigned f2499(unsigned x)
{
    unsigned y = x * 0xb188cf07u + 0xeaf829c7u;
    y ^= y >> 3;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x7f4e9bf5u; else y ^= 0xbab4ef1du;
    y -= x >> 1;
    y *= 0xed52d593u;
    return y ^ (y >> 16);
}
