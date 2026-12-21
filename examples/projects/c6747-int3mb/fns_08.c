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
unsigned f4000(unsigned x)
{
    unsigned y = x * 0x9918d3d5u + 0x6a14f97du;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x42a08073u; else y ^= 0x8fa59cc3u;
    y -= x >> 1;
    y *= 0x61195941u;
    return y ^ (y >> 16);
}
unsigned f4001(unsigned x)
{
    unsigned y = x * 0x441babcbu + 0x965be13bu;
    y ^= y >> 3;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x32611059u; else y ^= 0x025ef5b1u;
    y -= x >> 1;
    y *= 0xe930ba97u;
    return y ^ (y >> 16);
}
unsigned f4002(unsigned x)
{
    unsigned y = x * 0x1cd59271u + 0x0c2da9e9u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xac6c866fu; else y ^= 0x623ef10fu;
    y -= x >> 4;
    y *= 0x42d9659du;
    return y ^ (y >> 16);
}
unsigned f4003(unsigned x)
{
    unsigned y = x * 0x8f2af547u + 0x8629f307u;
    y ^= y >> 8;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xa652cc35u; else y ^= 0x2fb0fa5du;
    y -= x >> 6;
    y *= 0x7b911fd3u;
    return y ^ (y >> 16);
}
unsigned f4004(unsigned x)
{
    unsigned y = x * 0xb28f6dcdu + 0x724e1815u;
    y ^= y >> 10;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x6bd4d72bu; else y ^= 0xd7aa991bu;
    y -= x >> 5;
    y *= 0x142b9ab9u;
    return y ^ (y >> 16);
}
unsigned f4005(unsigned x)
{
    unsigned y = x * 0xd03d2183u + 0x36c91093u;
    y ^= y >> 13;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xbb5b08d1u; else y ^= 0x235250c9u;
    y -= x >> 2;
    y *= 0xa31fd3cfu;
    return y ^ (y >> 16);
}
unsigned f4006(unsigned x)
{
    unsigned y = x * 0x0c1721e9u + 0x539e5001u;
    y ^= y >> 6;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xf88e8ea7u; else y ^= 0xbe8d80e7u;
    y -= x >> 4;
    y *= 0x99307495u;
    return y ^ (y >> 16);
}
unsigned f4007(unsigned x)
{
    unsigned y = x * 0x650ecc7fu + 0xb10fa5dfu;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x11adc22du; else y ^= 0xd22d44f5u;
    y -= x >> 3;
    y *= 0xd2c7328bu;
    return y ^ (y >> 16);
}
unsigned f4008(unsigned x)
{
    unsigned y = x * 0xa4a42ac5u + 0xf6861dadu;
    y ^= y >> 12;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xb4f388e3u; else y ^= 0x80325473u;
    y -= x >> 5;
    y *= 0x6f1b2f31u;
    return y ^ (y >> 16);
}
unsigned f4009(unsigned x)
{
    unsigned y = x * 0x2dd9523bu + 0x0f71deebu;
    y ^= y >> 11;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x5a29b449u; else y ^= 0xd05fe2e1u;
    y -= x >> 1;
    y *= 0x8afa5807u;
    return y ^ (y >> 16);
}
unsigned f4010(unsigned x)
{
    unsigned y = x * 0x9ab0c461u + 0xfb590d19u;
    y ^= y >> 11;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xa13e61dfu; else y ^= 0xb9157fbfu;
    y -= x >> 3;
    y *= 0xa7cdc68du;
    return y ^ (y >> 16);
}
unsigned f4011(unsigned x)
{
    unsigned y = x * 0xec0eceb7u + 0x1c0da7b7u;
    y ^= y >> 7;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x49745b25u; else y ^= 0x5c27f68du;
    y -= x >> 4;
    y *= 0xe8312043u;
    return y ^ (y >> 16);
}
unsigned f4012(unsigned x)
{
    unsigned y = x * 0x6a95eabdu + 0x58c26a45u;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xbd86759bu; else y ^= 0xb9312ecbu;
    y -= x >> 1;
    y *= 0x9234f6a9u;
    return y ^ (y >> 16);
}
unsigned f4013(unsigned x)
{
    unsigned y = x * 0x67d61df3u + 0x0e76ac43u;
    y ^= y >> 13;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x8fd5f2c1u; else y ^= 0xee8f0bf9u;
    y -= x >> 4;
    y *= 0xa424273fu;
    return y ^ (y >> 16);
}
unsigned f4014(unsigned x)
{
    unsigned y = x * 0x85e759d9u + 0xd5f14131u;
    y ^= y >> 14;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x767be017u; else y ^= 0x18094d97u;
    y -= x >> 1;
    y *= 0x6b643b85u;
    return y ^ (y >> 16);
}
unsigned f4015(unsigned x)
{
    unsigned y = x * 0x3846dbefu + 0x1542588fu;
    y ^= y >> 8;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x11d5771du; else y ^= 0xddd66f25u;
    y -= x >> 3;
    y *= 0x25c8c8fbu;
    return y ^ (y >> 16);
}
unsigned f4016(unsigned x)
{
    unsigned y = x * 0x838f8db5u + 0x0e845dddu;
    y ^= y >> 15;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x38e37d53u; else y ^= 0x48778823u;
    y -= x >> 7;
    y *= 0x7471d121u;
    return y ^ (y >> 16);
}
unsigned f4017(unsigned x)
{
    unsigned y = x * 0xca6564abu + 0x1753d89bu;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x5d94a439u; else y ^= 0x5da32c11u;
    y -= x >> 6;
    y *= 0xfc0d2177u;
    return y ^ (y >> 16);
}
unsigned f4018(unsigned x)
{
    unsigned y = x * 0x64abc251u + 0xcc364c49u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x07d2e94fu; else y ^= 0xd8374a6fu;
    y -= x >> 2;
    y *= 0xa912b37du;
    return y ^ (y >> 16);
}
unsigned f4019(unsigned x)
{
    unsigned y = x * 0x02ded427u + 0xd8e81867u;
    y ^= y >> 5;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x18ebf615u; else y ^= 0xe8ea0ebdu;
    y -= x >> 3;
    y *= 0xdf540cb3u;
    return y ^ (y >> 16);
}
unsigned f4020(unsigned x)
{
    unsigned y = x * 0x2a27f3adu + 0x42495875u;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xb1ac800bu; else y ^= 0xc731c07bu;
    y -= x >> 6;
    y *= 0x12f69e99u;
    return y ^ (y >> 16);
}
unsigned f4021(unsigned x)
{
    unsigned y = x * 0x96850663u + 0x7061c3f3u;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xe446a8b1u; else y ^= 0xe19ba329u;
    y -= x >> 5;
    y *= 0x15b126afu;
    return y ^ (y >> 16);
}
unsigned f4022(unsigned x)
{
    unsigned y = x * 0xb71addc9u + 0x76b38e61u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xffdb5d87u; else y ^= 0x2289d647u;
    y -= x >> 7;
    y *= 0x75e40e75u;
    return y ^ (y >> 16);
}
unsigned f4023(unsigned x)
{
    unsigned y = x * 0xf58a975fu + 0xb6d5473fu;
    y ^= y >> 9;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xee3eb80du; else y ^= 0xf2103555u;
    y -= x >> 6;
    y *= 0xd5e4cb6bu;
    return y ^ (y >> 16);
}
unsigned f4024(unsigned x)
{
    unsigned y = x * 0xbbe1fca5u + 0xe50aba0du;
    y ^= y >> 9;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xfd4f5dc3u; else y ^= 0xcf6837d3u;
    y -= x >> 7;
    y *= 0xd0943f11u;
    return y ^ (y >> 16);
}
unsigned f4025(unsigned x)
{
    unsigned y = x * 0x657ee31bu + 0x2054ce4bu;
    y ^= y >> 7;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x33f8e029u; else y ^= 0x7c33d141u;
    y -= x >> 3;
    y *= 0x051816e7u;
    return y ^ (y >> 16);
}
unsigned f4026(unsigned x)
{
    unsigned y = x * 0x25fd8c41u + 0x27306779u;
    y ^= y >> 11;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x2fb91cbfu; else y ^= 0x3187511fu;
    y -= x >> 7;
    y *= 0xee4f2c6du;
    return y ^ (y >> 16);
}
unsigned f4027(unsigned x)
{
    unsigned y = x * 0xa60a0597u + 0x27fc4517u;
    y ^= y >> 14;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x2a409d05u; else y ^= 0x227242edu;
    y -= x >> 3;
    y *= 0x6b58e523u;
    return y ^ (y >> 16);
}
unsigned f4028(unsigned x)
{
    unsigned y = x * 0x50ac889du + 0x2fbde2a5u;
    y ^= y >> 11;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x5f85f67bu; else y ^= 0x197f4e2bu;
    y -= x >> 3;
    y *= 0x05479289u;
    return y ^ (y >> 16);
}
unsigned f4029(unsigned x)
{
    unsigned y = x * 0x3c68dad3u + 0x3bbd57a3u;
    y ^= y >> 8;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x4b642aa1u; else y ^= 0x36631659u;
    y -= x >> 3;
    y *= 0x3ad5d21fu;
    return y ^ (y >> 16);
}
unsigned f4030(unsigned x)
{
    unsigned y = x * 0xf248adb9u + 0x62303791u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x4a9c06f7u; else y ^= 0x26d21af7u;
    y -= x >> 1;
    y *= 0x1db6ed65u;
    return y ^ (y >> 16);
}
unsigned f4031(unsigned x)
{
    unsigned y = x * 0x41a8fecfu + 0xd3eb71efu;
    y ^= y >> 5;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xc5d084fdu; else y ^= 0x99359785u;
    y -= x >> 3;
    y *= 0x85da39dbu;
    return y ^ (y >> 16);
}
unsigned f4032(unsigned x)
{
    unsigned y = x * 0x82627795u + 0x94d4323du;
    y ^= y >> 7;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x5dd62a33u; else y ^= 0x89b76383u;
    y -= x >> 6;
    y *= 0xbdb97901u;
    return y ^ (y >> 16);
}
unsigned f4033(unsigned x)
{
    unsigned y = x * 0x4fa4cd8bu + 0x2287bffbu;
    y ^= y >> 13;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x476d6819u; else y ^= 0x59dcd271u;
    y -= x >> 1;
    y *= 0xff8a3857u;
    return y ^ (y >> 16);
}
unsigned f4034(unsigned x)
{
    unsigned y = x * 0x949d2231u + 0xc8725ea9u;
    y ^= y >> 8;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x513ffc2fu; else y ^= 0xd0a893cfu;
    y -= x >> 3;
    y *= 0x15ea315du;
    return y ^ (y >> 16);
}
unsigned f4035(unsigned x)
{
    unsigned y = x * 0xe8bf6307u + 0x864d2dc7u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xa1b94ff5u; else y ^= 0x1cfb931du;
    y -= x >> 7;
    y *= 0x235ea993u;
    return y ^ (y >> 16);
}
unsigned f4036(unsigned x)
{
    unsigned y = x * 0x644aa98du + 0x21bb08d5u;
    y ^= y >> 10;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x4311d8ebu; else y ^= 0x2dacd7dbu;
    y -= x >> 7;
    y *= 0xaabed279u;
    return y ^ (y >> 16);
}
unsigned f4037(unsigned x)
{
    unsigned y = x * 0x76609b43u + 0xad7c6753u;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xc2a57891u; else y ^= 0x1a906589u;
    y -= x >> 6;
    y *= 0x9f61298fu;
    return y ^ (y >> 16);
}
unsigned f4038(unsigned x)
{
    unsigned y = x * 0x8cc7c9a9u + 0x70723cc1u;
    y ^= y >> 13;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xad6cdc67u; else y ^= 0x5f651ba7u;
    y -= x >> 1;
    y *= 0x36a3d855u;
    return y ^ (y >> 16);
}
unsigned f4039(unsigned x)
{
    unsigned y = x * 0xba31123fu + 0x1467d89fu;
    y ^= y >> 9;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x3e31ddedu; else y ^= 0x3d6195b5u;
    y -= x >> 7;
    y *= 0x9d28144bu;
    return y ^ (y >> 16);
}
unsigned f4040(unsigned x)
{
    unsigned y = x * 0xaa97fe85u + 0x505bc66du;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x52d6e2a3u; else y ^= 0x29d80b33u;
    y -= x >> 4;
    y *= 0x40d87ef1u;
    return y ^ (y >> 16);
}
unsigned f4041(unsigned x)
{
    unsigned y = x * 0x4e1623fbu + 0x4bbfadabu;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x64c93c09u; else y ^= 0xb0292fa1u;
    y -= x >> 3;
    y *= 0x459285c7u;
    return y ^ (y >> 16);
}
unsigned f4042(unsigned x)
{
    unsigned y = x * 0x61418421u + 0xafe731d9u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xfd76879fu; else y ^= 0x0afe127fu;
    y -= x >> 4;
    y *= 0xa50ac24du;
    return y ^ (y >> 16);
}
unsigned f4043(unsigned x)
{
    unsigned y = x * 0x8eedec77u + 0x329dd277u;
    y ^= y >> 9;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xa25d0ee5u; else y ^= 0xe480ff4du;
    y -= x >> 6;
    y *= 0x9b445a03u;
    return y ^ (y >> 16);
}
unsigned f4044(unsigned x)
{
    unsigned y = x * 0x01e9567du + 0x489bcb05u;
    y ^= y >> 6;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xad0f275bu; else y ^= 0x970d5d8bu;
    y -= x >> 5;
    y *= 0x07b35e69u;
    return y ^ (y >> 16);
}
unsigned f4045(unsigned x)
{
    unsigned y = x * 0x0e0b47b3u + 0x1051f303u;
    y ^= y >> 14;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xa2419281u; else y ^= 0xdf8e90b9u;
    y -= x >> 5;
    y *= 0x87e22cffu;
    return y ^ (y >> 16);
}
unsigned f4046(unsigned x)
{
    unsigned y = x * 0xceaf3199u + 0x55449df1u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x8fbcddd7u; else y ^= 0xa885d857u;
    y -= x >> 5;
    y *= 0xf331cf45u;
    return y ^ (y >> 16);
}
unsigned f4047(unsigned x)
{
    unsigned y = x * 0x6571d1afu + 0x39ed7b4fu;
    y ^= y >> 6;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x73c9c2ddu; else y ^= 0x586f2fe5u;
    y -= x >> 6;
    y *= 0xb80d5abbu;
    return y ^ (y >> 16);
}
unsigned f4048(unsigned x)
{
    unsigned y = x * 0x96c99175u + 0x91dc769du;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xe1708713u; else y ^= 0x4ffd2ee3u;
    y -= x >> 7;
    y *= 0x19a850e1u;
    return y ^ (y >> 16);
}
unsigned f4049(unsigned x)
{
    unsigned y = x * 0x0ad1e66bu + 0xaf8f975bu;
    y ^= y >> 7;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xaba35bf9u; else y ^= 0xf463e8d1u;
    y -= x >> 7;
    y *= 0xa21fff37u;
    return y ^ (y >> 16);
}
unsigned f4050(unsigned x)
{
    unsigned y = x * 0x2761b211u + 0x5139e109u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x8e2bbf0fu; else y ^= 0x2faacd2fu;
    y -= x >> 2;
    y *= 0xf797df3du;
    return y ^ (y >> 16);
}
unsigned f4051(unsigned x)
{
    unsigned y = x * 0x7d44a1e7u + 0xdd713327u;
    y ^= y >> 13;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x3df2d9d5u; else y ^= 0xacbd877du;
    y -= x >> 4;
    y *= 0xd3a8f673u;
    return y ^ (y >> 16);
}
unsigned f4052(unsigned x)
{
    unsigned y = x * 0xcd2f8f6du + 0x347b2935u;
    y ^= y >> 4;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x32fce1cbu; else y ^= 0xaeb3df3bu;
    y -= x >> 6;
    y *= 0xd33c3659u;
    return y ^ (y >> 16);
}
unsigned f4053(unsigned x)
{
    unsigned y = x * 0xe9c7e023u + 0x6cb0fab3u;
    y ^= y >> 15;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x8d2f7871u; else y ^= 0x2a8897e9u;
    y -= x >> 3;
    y *= 0x61a7dc6fu;
    return y ^ (y >> 16);
}
unsigned f4054(unsigned x)
{
    unsigned y = x * 0xe2d5e589u + 0xd0325b21u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xd9bb0b47u; else y ^= 0x30375107u;
    y -= x >> 4;
    y *= 0xd4a7d235u;
    return y ^ (y >> 16);
}
unsigned f4055(unsigned x)
{
    unsigned y = x * 0x227a3d1fu + 0xcfdf59ffu;
    y ^= y >> 15;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xe9bf33cdu; else y ^= 0xa3f96615u;
    y -= x >> 4;
    y *= 0x17890d2bu;
    return y ^ (y >> 16);
}
unsigned f4056(unsigned x)
{
    unsigned y = x * 0x27fe3065u + 0x4b5142cdu;
    y ^= y >> 12;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x8b821783u; else y ^= 0x3a19ce93u;
    y -= x >> 3;
    y *= 0xb29feed1u;
    return y ^ (y >> 16);
}
unsigned f4057(unsigned x)
{
    unsigned y = x * 0x849714dbu + 0xf74a7d0bu;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x7e52c7e9u; else y ^= 0x8797fe01u;
    y -= x >> 4;
    y *= 0xc0e1a4a7u;
    return y ^ (y >> 16);
}
unsigned f4058(unsigned x)
{
    unsigned y = x * 0x5d34ac01u + 0xc3d56c39u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x95eea27fu; else y ^= 0x3791c3dfu;
    y -= x >> 7;
    y *= 0x3038882du;
    return y ^ (y >> 16);
}
unsigned f4059(unsigned x)
{
    unsigned y = x * 0x29328357u + 0x590a4fd7u;
    y ^= y >> 8;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x6501b0c5u; else y ^= 0x012c2badu;
    y -= x >> 2;
    y *= 0xa9eb7ee3u;
    return y ^ (y >> 16);
}
unsigned f4060(unsigned x)
{
    unsigned y = x * 0x6084545du + 0x05342365u;
    y ^= y >> 8;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x1f1a083bu; else y ^= 0x43735cebu;
    y -= x >> 3;
    y *= 0x67305a49u;
    return y ^ (y >> 16);
}
unsigned f4061(unsigned x)
{
    unsigned y = x * 0x7cb56493u + 0x38cc7e63u;
    y ^= y >> 4;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x61262a61u; else y ^= 0x24697b19u;
    y -= x >> 4;
    y *= 0x32c137dfu;
    return y ^ (y >> 16);
}
unsigned f4062(unsigned x)
{
    unsigned y = x * 0xc6d2e579u + 0xdc867451u;
    y ^= y >> 9;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x645664b7u; else y ^= 0x263c85b7u;
    y -= x >> 6;
    y *= 0x9b0ce125u;
    return y ^ (y >> 16);
}
unsigned f4063(unsigned x)
{
    unsigned y = x * 0x1919548fu + 0xdb6074afu;
    y ^= y >> 10;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x79f930bdu; else y ^= 0x495b3845u;
    y -= x >> 3;
    y *= 0x115a2b9bu;
    return y ^ (y >> 16);
}
unsigned f4064(unsigned x)
{
    unsigned y = x * 0xadfcdb55u + 0x16752afdu;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xbfaa93f3u; else y ^= 0x73e0ea43u;
    y -= x >> 4;
    y *= 0x10f658c1u;
    return y ^ (y >> 16);
}
unsigned f4065(unsigned x)
{
    unsigned y = x * 0x7ee4af4bu + 0x12035ebbu;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x71ee7fd9u; else y ^= 0xe6906f31u;
    y -= x >> 7;
    y *= 0x9e467617u;
    return y ^ (y >> 16);
}
unsigned f4066(unsigned x)
{
    unsigned y = x * 0x43b171f1u + 0xf2e4d369u;
    y ^= y >> 4;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x500e31efu; else y ^= 0x7555f68fu;
    y -= x >> 1;
    y *= 0x2853bd1du;
    return y ^ (y >> 16);
}
unsigned f4067(unsigned x)
{
    unsigned y = x * 0x08e690c7u + 0x496c2887u;
    y ^= y >> 14;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xd6d093b5u; else y ^= 0xf507ebddu;
    y -= x >> 6;
    y *= 0x482af353u;
    return y ^ (y >> 16);
}
unsigned f4068(unsigned x)
{
    unsigned y = x * 0x3d0ea54du + 0x9a61b995u;
    y ^= y >> 8;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xe0659aabu; else y ^= 0x49ded69bu;
    y -= x >> 1;
    y *= 0xb026ca39u;
    return y ^ (y >> 16);
}
unsigned f4069(unsigned x)
{
    unsigned y = x * 0x36b2d503u + 0x08977e13u;
    y ^= y >> 13;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x269ca851u; else y ^= 0xa9dc3a49u;
    y -= x >> 4;
    y *= 0x09fd3f4fu;
    return y ^ (y >> 16);
}
unsigned f4070(unsigned x)
{
    unsigned y = x * 0x3afd3169u + 0xe14be981u;
    y ^= y >> 3;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x693dea27u; else y ^= 0x6c187667u;
    y -= x >> 3;
    y *= 0x3527fc15u;
    return y ^ (y >> 16);
}
unsigned f4071(unsigned x)
{
    unsigned y = x * 0x29de17ffu + 0x8b53cb5fu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x451eb9adu; else y ^= 0x11afa675u;
    y -= x >> 2;
    y *= 0x7fffb60bu;
    return y ^ (y >> 16);
}
unsigned f4072(unsigned x)
{
    unsigned y = x * 0xd74c9245u + 0x64c32f2du;
    y ^= y >> 8;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x4948fc63u; else y ^= 0x86c581f3u;
    y -= x >> 1;
    y *= 0xc4a28eb1u;
    return y ^ (y >> 16);
}
unsigned f4073(unsigned x)
{
    unsigned y = x * 0xf1f9b5bbu + 0xe48d3c6bu;
    y ^= y >> 11;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x3e4d83c9u; else y ^= 0xd9d83c61u;
    y -= x >> 2;
    y *= 0xf77d7387u;
    return y ^ (y >> 16);
}
unsigned f4074(unsigned x)
{
    unsigned y = x * 0xd68f03e1u + 0xcd531699u;
    y ^= y >> 4;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x10996d5fu; else y ^= 0x455a653fu;
    y -= x >> 7;
    y *= 0x60107e0du;
    return y ^ (y >> 16);
}
unsigned f4075(unsigned x)
{
    unsigned y = x * 0x034fca37u + 0xd459bd37u;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x116682a5u; else y ^= 0x534bc80du;
    y -= x >> 5;
    y *= 0x954653c3u;
    return y ^ (y >> 16);
}
unsigned f4076(unsigned x)
{
    unsigned y = x * 0xbab5823du + 0xc35eebc5u;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x7a9e991bu; else y ^= 0x8c494c4bu;
    y -= x >> 7;
    y *= 0x1d768629u;
    return y ^ (y >> 16);
}
unsigned f4077(unsigned x)
{
    unsigned y = x * 0xf45f3173u + 0x3dc4f9c3u;
    y ^= y >> 3;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x00c9f241u; else y ^= 0x7b4bd579u;
    y -= x >> 5;
    y *= 0x6eeaf2bfu;
    return y ^ (y >> 16);
}
unsigned f4078(unsigned x)
{
    unsigned y = x * 0xb26bc959u + 0xe14dbab1u;
    y ^= y >> 6;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xf2e09b97u; else y ^= 0x450e2317u;
    y -= x >> 3;
    y *= 0xb0802305u;
    return y ^ (y >> 16);
}
unsigned f4079(unsigned x)
{
    unsigned y = x * 0x5e17876fu + 0xe85c5e0fu;
    y ^= y >> 4;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xa296ce9du; else y ^= 0x95d1b0a5u;
    y -= x >> 1;
    y *= 0x32b8ac7bu;
    return y ^ (y >> 16);
}
unsigned f4080(unsigned x)
{
    unsigned y = x * 0xa1345535u + 0xaf764f5du;
    y ^= y >> 8;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xc07c50d3u; else y ^= 0xa9fa95a3u;
    y -= x >> 7;
    y *= 0xd85b90a1u;
    return y ^ (y >> 16);
}
unsigned f4081(unsigned x)
{
    unsigned y = x * 0x7ad5282bu + 0xf97b161bu;
    y ^= y >> 4;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xae06d3b9u; else y ^= 0xa5ba6591u;
    y -= x >> 6;
    y *= 0xba759cf7u;
    return y ^ (y >> 16);
}
unsigned f4082(unsigned x)
{
    unsigned y = x * 0xbc4461d1u + 0x75cb35c9u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xb45f54cfu; else y ^= 0xbdc20fefu;
    y -= x >> 5;
    y *= 0xee55cafdu;
    return y ^ (y >> 16);
}
unsigned f4083(unsigned x)
{
    unsigned y = x * 0xe01d2fa7u + 0x51560de7u;
    y ^= y >> 9;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x418a7d95u; else y ^= 0xceb2c03du;
    y -= x >> 2;
    y *= 0xa4dca033u;
    return y ^ (y >> 16);
}
unsigned f4084(unsigned x)
{
    unsigned y = x * 0xf81feb2du + 0x6f46b9f5u;
    y ^= y >> 10;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xf644038bu; else y ^= 0x5ac5bdfbu;
    y -= x >> 6;
    y *= 0x91368e19u;
    return y ^ (y >> 16);
}
unsigned f4085(unsigned x)
{
    unsigned y = x * 0x6f1979e3u + 0xb7c7f173u;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x1da50831u; else y ^= 0x6ce34ca9u;
    y -= x >> 1;
    y *= 0xd1d9522fu;
    return y ^ (y >> 16);
}
unsigned f4086(unsigned x)
{
    unsigned y = x * 0x42f5ad49u + 0xab16e7e1u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x4c6d7907u; else y ^= 0x06208bc7u;
    y -= x >> 5;
    y *= 0x295c55f5u;
    return y ^ (y >> 16);
}
unsigned f4087(unsigned x)
{
    unsigned y = x * 0x57d4a2dfu + 0x84dd2cbfu;
    y ^= y >> 14;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x10886f8du; else y ^= 0x6e5c56d5u;
    y -= x >> 1;
    y *= 0x5d840eebu;
    return y ^ (y >> 16);
}
unsigned f4088(unsigned x)
{
    unsigned y = x * 0x47bb2425u + 0xa7898b8du;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xfa239143u; else y ^= 0x72732553u;
    y -= x >> 3;
    y *= 0xc1985e91u;
    return y ^ (y >> 16);
}
unsigned f4089(unsigned x)
{
    unsigned y = x * 0xcb36069bu + 0x311febcbu;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x8e716fa9u; else y ^= 0x3a41eac1u;
    y -= x >> 1;
    y *= 0x75ddf267u;
    return y ^ (y >> 16);
}
unsigned f4090(unsigned x)
{
    unsigned y = x * 0x36088bc1u + 0x72b830f9u;
    y ^= y >> 14;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x10eee83fu; else y ^= 0x5e6ff69fu;
    y -= x >> 3;
    y *= 0x70caa3edu;
    return y ^ (y >> 16);
}
unsigned f4091(unsigned x)
{
    unsigned y = x * 0xb7bdc117u + 0xf9a41a97u;
    y ^= y >> 11;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x32c38485u; else y ^= 0x31b7d46du;
    y -= x >> 6;
    y *= 0x274cd8a3u;
    return y ^ (y >> 16);
}
unsigned f4092(unsigned x)
{
    unsigned y = x * 0xcab4e01du + 0xdcf42425u;
    y ^= y >> 7;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xd094d9fbu; else y ^= 0x3b272babu;
    y -= x >> 4;
    y *= 0x503de209u;
    return y ^ (y >> 16);
}
unsigned f4093(unsigned x)
{
    unsigned y = x * 0xad00ae53u + 0x83d36523u;
    y ^= y >> 9;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xa5e4ea21u; else y ^= 0x968d9fd9u;
    y -= x >> 7;
    y *= 0xfbd75d9fu;
    return y ^ (y >> 16);
}
unsigned f4094(unsigned x)
{
    unsigned y = x * 0x9531dd39u + 0x08f27111u;
    y ^= y >> 5;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x71d38277u; else y ^= 0xc612b077u;
    y -= x >> 4;
    y *= 0xbac394e5u;
    return y ^ (y >> 16);
}
unsigned f4095(unsigned x)
{
    unsigned y = x * 0xc1e46a4fu + 0x2cf9376fu;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x23da9c7du; else y ^= 0x63aa9905u;
    y -= x >> 6;
    y *= 0x0920dd5bu;
    return y ^ (y >> 16);
}
unsigned f4096(unsigned x)
{
    unsigned y = x * 0x35a7ff15u + 0x65b7e3bdu;
    y ^= y >> 14;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x77ddbdb3u; else y ^= 0x82e23103u;
    y -= x >> 5;
    y *= 0x508ff881u;
    return y ^ (y >> 16);
}
unsigned f4097(unsigned x)
{
    unsigned y = x * 0x199b510bu + 0x718ebd7bu;
    y ^= y >> 10;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x9fa45799u; else y ^= 0x6339cbf1u;
    y -= x >> 5;
    y *= 0xc92573d7u;
    return y ^ (y >> 16);
}
unsigned f4098(unsigned x)
{
    unsigned y = x * 0x0fd281b1u + 0xde450829u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x649727afu; else y ^= 0xc107194fu;
    y -= x >> 7;
    y *= 0xfbd608ddu;
    return y ^ (y >> 16);
}
unsigned f4099(unsigned x)
{
    unsigned y = x * 0x63607e87u + 0x9846e347u;
    y ^= y >> 10;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x3f589775u; else y ^= 0x8e96049du;
    y -= x >> 3;
    y *= 0xd9b5fd13u;
    return y ^ (y >> 16);
}
unsigned f4100(unsigned x)
{
    unsigned y = x * 0xae9b610du + 0xcb022a55u;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x6b901c6bu; else y ^= 0x9900955bu;
    y -= x >> 1;
    y *= 0xf22381f9u;
    return y ^ (y >> 16);
}
unsigned f4101(unsigned x)
{
    unsigned y = x * 0x70f3cec3u + 0x8cda54d3u;
    y ^= y >> 13;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xad009811u; else y ^= 0x83f5cf09u;
    y -= x >> 6;
    y *= 0x7eb4150fu;
    return y ^ (y >> 16);
}
unsigned f4102(unsigned x)
{
    unsigned y = x * 0xd4775929u + 0xf0eb5641u;
    y ^= y >> 12;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x7fc1b7e7u; else y ^= 0x0d679127u;
    y -= x >> 1;
    y *= 0x6e7cdfd5u;
    return y ^ (y >> 16);
}
unsigned f4103(unsigned x)
{
    unsigned y = x * 0xbfd5ddbfu + 0x96937e1fu;
    y ^= y >> 7;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x7834556du; else y ^= 0x9dd77735u;
    y -= x >> 3;
    y *= 0x830e17cbu;
    return y ^ (y >> 16);
}
unsigned f4104(unsigned x)
{
    unsigned y = x * 0xf481e605u + 0x9a7c57edu;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xd809d623u; else y ^= 0x3bbab8b3u;
    y -= x >> 4;
    y *= 0xa0395e71u;
    return y ^ (y >> 16);
}
unsigned f4105(unsigned x)
{
    unsigned y = x * 0x9144077bu + 0x569a8b2bu;
    y ^= y >> 15;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x84768b89u; else y ^= 0xf82d0921u;
    y -= x >> 3;
    y *= 0xd47b2147u;
    return y ^ (y >> 16);
}
unsigned f4106(unsigned x)
{
    unsigned y = x * 0x905943a1u + 0x965cbb59u;
    y ^= y >> 6;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xc667131fu; else y ^= 0x48ea77ffu;
    y -= x >> 1;
    y *= 0x0a9ef9cdu;
    return y ^ (y >> 16);
}
unsigned f4107(unsigned x)
{
    unsigned y = x * 0xecf467f7u + 0x3a0167f7u;
    y ^= y >> 9;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x4050b665u; else y ^= 0x6f4850cdu;
    y -= x >> 2;
    y *= 0xf5f70d83u;
    return y ^ (y >> 16);
}
unsigned f4108(unsigned x)
{
    unsigned y = x * 0xb6ba6dfdu + 0xa7cbcc85u;
    y ^= y >> 6;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x7df4cadbu; else y ^= 0x75a4fb0bu;
    y -= x >> 7;
    y *= 0x513e6de9u;
    return y ^ (y >> 16);
}
unsigned f4109(unsigned x)
{
    unsigned y = x * 0xaa91db33u + 0x4b8fc083u;
    y ^= y >> 8;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x212f1201u; else y ^= 0x6486da39u;
    y -= x >> 6;
    y *= 0x24fe787fu;
    return y ^ (y >> 16);
}
unsigned f4110(unsigned x)
{
    unsigned y = x * 0x9edd2119u + 0xb4cc9771u;
    y ^= y >> 4;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x23a71957u; else y ^= 0x86622dd7u;
    y -= x >> 4;
    y *= 0x2d0f36c5u;
    return y ^ (y >> 16);
}
unsigned f4111(unsigned x)
{
    unsigned y = x * 0x5df7fd2fu + 0x114f00cfu;
    y ^= y >> 6;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x9ffc9a5du; else y ^= 0xd4bdf165u;
    y -= x >> 3;
    y *= 0xcd8abe3bu;
    return y ^ (y >> 16);
}
unsigned f4112(unsigned x)
{
    unsigned y = x * 0x1c8fd8f5u + 0xbe11e81du;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x45c6da93u; else y ^= 0x6b2fbc63u;
    y -= x >> 4;
    y *= 0x064b9061u;
    return y ^ (y >> 16);
}
unsigned f4113(unsigned x)
{
    unsigned y = x * 0xc22f29ebu + 0xe1d654dbu;
    y ^= y >> 15;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xb27f0b79u; else y ^= 0x0c66a251u;
    y -= x >> 7;
    y *= 0xa8cdfab7u;
    return y ^ (y >> 16);
}
unsigned f4114(unsigned x)
{
    unsigned y = x * 0x6913d191u + 0x6caa4a89u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x962daa8fu; else y ^= 0xd33d12afu;
    y -= x >> 5;
    y *= 0x6f0c76bdu;
    return y ^ (y >> 16);
}
unsigned f4115(unsigned x)
{
    unsigned y = x * 0xff287d67u + 0xdd56a8a7u;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x7d72e155u; else y ^= 0x0589b8fdu;
    y -= x >> 2;
    y *= 0xa2af09f3u;
    return y ^ (y >> 16);
}
unsigned f4116(unsigned x)
{
    unsigned y = x * 0x7cb906edu + 0xc16c0ab5u;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x8341e54bu; else y ^= 0x18275cbbu;
    y -= x >> 2;
    y *= 0x7aa5a5d9u;
    return y ^ (y >> 16);
}
unsigned f4117(unsigned x)
{
    unsigned y = x * 0xe639d3a3u + 0x7666a833u;
    y ^= y >> 14;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xbb6757f1u; else y ^= 0x3b6bc169u;
    y -= x >> 6;
    y *= 0x620587efu;
    return y ^ (y >> 16);
}
unsigned f4118(unsigned x)
{
    unsigned y = x * 0xf53a3509u + 0x322134a1u;
    y ^= y >> 3;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x0bb2a6c7u; else y ^= 0xad058687u;
    y -= x >> 2;
    y *= 0xadc199b5u;
    return y ^ (y >> 16);
}
unsigned f4119(unsigned x)
{
    unsigned y = x * 0x0159c89fu + 0x368ebf7fu;
    y ^= y >> 5;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x145a6b4du; else y ^= 0x7ff90795u;
    y -= x >> 3;
    y *= 0x0f95d0abu;
    return y ^ (y >> 16);
}
unsigned f4120(unsigned x)
{
    unsigned y = x * 0x44d8d7e5u + 0x4073944du;
    y ^= y >> 13;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xe8f3cb03u; else y ^= 0xfd343c13u;
    y -= x >> 5;
    y *= 0x033d8e51u;
    return y ^ (y >> 16);
}
unsigned f4121(unsigned x)
{
    unsigned y = x * 0x111bb85bu + 0x2a951a8bu;
    y ^= y >> 11;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x6214d769u; else y ^= 0x1ef19781u;
    y -= x >> 5;
    y *= 0xb7cd0027u;
    return y ^ (y >> 16);
}
unsigned f4122(unsigned x)
{
    unsigned y = x * 0xa6392b81u + 0x5698b5b9u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xec79edffu; else y ^= 0x66e1e95fu;
    y -= x >> 3;
    y *= 0x41c57fadu;
    return y ^ (y >> 16);
}
unsigned f4123(unsigned x)
{
    unsigned y = x * 0x556bbed7u + 0x2289a557u;
    y ^= y >> 3;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x9d461845u; else y ^= 0x5ad53d2du;
    y -= x >> 1;
    y *= 0x633cf263u;
    return y ^ (y >> 16);
}
unsigned f4124(unsigned x)
{
    unsigned y = x * 0x10fe2bddu + 0x75bde4e5u;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x2bb66bbbu; else y ^= 0xbd5aba6bu;
    y -= x >> 5;
    y *= 0x9e3029c9u;
    return y ^ (y >> 16);
}
unsigned f4125(unsigned x)
{
    unsigned y = x * 0xbd0ab813u + 0xb1920be3u;
    y ^= y >> 11;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xef6069e1u; else y ^= 0x0f8f8499u;
    y -= x >> 5;
    y *= 0xc1d8435fu;
    return y ^ (y >> 16);
}
unsigned f4126(unsigned x)
{
    unsigned y = x * 0x2b2594f9u + 0x02342dd1u;
    y ^= y >> 11;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x56d36037u; else y ^= 0x7f149b37u;
    y -= x >> 1;
    y *= 0x669b08a5u;
    return y ^ (y >> 16);
}
unsigned f4127(unsigned x)
{
    unsigned y = x * 0xd7ca400fu + 0x9975ba2fu;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x2534c83du; else y ^= 0x06e3b9c5u;
    y -= x >> 7;
    y *= 0x04ee4f1bu;
    return y ^ (y >> 16);
}
unsigned f4128(unsigned x)
{
    unsigned y = x * 0xf323e2d5u + 0xb95c5c7du;
    y ^= y >> 10;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x562fa773u; else y ^= 0xab7b37c3u;
    y -= x >> 2;
    y *= 0x32465841u;
    return y ^ (y >> 16);
}
unsigned f4129(unsigned x)
{
    unsigned y = x * 0x2788b2cbu + 0x0de9dc3bu;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x7e4eef59u; else y ^= 0x4a98e8b1u;
    y -= x >> 1;
    y *= 0x43e73197u;
    return y ^ (y >> 16);
}
unsigned f4130(unsigned x)
{
    unsigned y = x * 0x9ec05171u + 0x9d52fce9u;
    y ^= y >> 12;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x0a9add6fu; else y ^= 0xe47bfc0fu;
    y -= x >> 2;
    y *= 0xd231149du;
    return y ^ (y >> 16);
}
unsigned f4131(unsigned x)
{
    unsigned y = x * 0x2bed2c47u + 0xfb9d5e07u;
    y ^= y >> 10;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x95115b35u; else y ^= 0x8065dd5du;
    y -= x >> 5;
    y *= 0x87bfc6d3u;
    return y ^ (y >> 16);
}
unsigned f4132(unsigned x)
{
    unsigned y = x * 0xeab0dccdu + 0x625c5b15u;
    y ^= y >> 10;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xcc515e2bu; else y ^= 0x47d2141bu;
    y -= x >> 4;
    y *= 0xfe74f9b9u;
    return y ^ (y >> 16);
}
unsigned f4133(unsigned x)
{
    unsigned y = x * 0x44e38883u + 0x3f04eb93u;
    y ^= y >> 13;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xdb9147d1u; else y ^= 0x1b9d23c9u;
    y -= x >> 7;
    y *= 0x5945aacfu;
    return y ^ (y >> 16);
}
unsigned f4134(unsigned x)
{
    unsigned y = x * 0xd6f640e9u + 0xaa108301u;
    y ^= y >> 13;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x04b845a7u; else y ^= 0x2c126be7u;
    y -= x >> 6;
    y *= 0x7c628395u;
    return y ^ (y >> 16);
}
unsigned f4135(unsigned x)
{
    unsigned y = x * 0x47d8637fu + 0x76e6f0dfu;
    y ^= y >> 10;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xe932b12du; else y ^= 0xf09907f5u;
    y -= x >> 3;
    y *= 0x6e13398bu;
    return y ^ (y >> 16);
}
unsigned f4136(unsigned x)
{
    unsigned y = x * 0x8bf7f9c5u + 0x184740adu;
    y ^= y >> 13;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0xfed96fe3u; else y ^= 0xad77af73u;
    y -= x >> 3;
    y *= 0x395cee31u;
    return y ^ (y >> 16);
}
unsigned f4137(unsigned x)
{
    unsigned y = x * 0x63b5193bu + 0xdea799ebu;
    y ^= y >> 6;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x95045349u; else y ^= 0x75e795e1u;
    y -= x >> 7;
    y *= 0xd04b8f07u;
    return y ^ (y >> 16);
}
unsigned f4138(unsigned x)
{
    unsigned y = x * 0xe4604361u + 0x0dc42019u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xca9f78dfu; else y ^= 0xb66e4abfu;
    y -= x >> 2;
    y *= 0x9676358du;
    return y ^ (y >> 16);
}
unsigned f4139(unsigned x)
{
    unsigned y = x * 0xaf9bc5b7u + 0x5c54d2b7u;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x98dbaa25u; else y ^= 0xbf36998du;
    y -= x >> 6;
    y *= 0x9d168743u;
    return y ^ (y >> 16);
}
unsigned f4140(unsigned x)
{
    unsigned y = x * 0xd7b819bdu + 0x94a26d45u;
    y ^= y >> 15;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xced1bc9bu; else y ^= 0xefe069cbu;
    y -= x >> 6;
    y *= 0xe0cb15a9u;
    return y ^ (y >> 16);
}
unsigned f4141(unsigned x)
{
    unsigned y = x * 0x806344f3u + 0xae724743u;
    y ^= y >> 3;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x3930f1c1u; else y ^= 0xfdff9ef9u;
    y -= x >> 1;
    y *= 0x35dcbe3fu;
    return y ^ (y >> 16);
}
unsigned f4142(unsigned x)
{
    unsigned y = x * 0xc1c338d9u + 0xca813431u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x65d05717u; else y ^= 0xc541f897u;
    y -= x >> 5;
    y *= 0xb29f0a85u;
    return y ^ (y >> 16);
}
unsigned f4143(unsigned x)
{
    unsigned y = x * 0x60d332efu + 0x6585638fu;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x2dbb261du; else y ^= 0x13f3f225u;
    y -= x >> 7;
    y *= 0x80438ffbu;
    return y ^ (y >> 16);
}
unsigned f4144(unsigned x)
{
    unsigned y = x * 0x429c1cb5u + 0xd46f40ddu;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xa1102453u; else y ^= 0x685ca323u;
    y -= x >> 3;
    y *= 0xb9385021u;
    return y ^ (y >> 16);
}
unsigned f4145(unsigned x)
{
    unsigned y = x * 0x489febabu + 0x1561539bu;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xc6cc0339u; else y ^= 0x83289f11u;
    y -= x >> 4;
    y *= 0x90e91877u;
    return y ^ (y >> 16);
}
unsigned f4146(unsigned x)
{
    unsigned y = x * 0x33900151u + 0x28971f49u;
    y ^= y >> 12;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x0f56c04fu; else y ^= 0x80dbd56fu;
    y -= x >> 4;
    y *= 0x1b7be27du;
    return y ^ (y >> 16);
}
unsigned f4147(unsigned x)
{
    unsigned y = x * 0x6e268b27u + 0xea330367u;
    y ^= y >> 12;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x0b6c0515u; else y ^= 0xc80271bdu;
    y -= x >> 4;
    y *= 0xdce033b3u;
    return y ^ (y >> 16);
}
unsigned f4148(unsigned x)
{
    unsigned y = x * 0xecbae2adu + 0xb9ab1b75u;
    y ^= y >> 4;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x21b6870bu; else y ^= 0xf398bb7bu;
    y -= x >> 1;
    y *= 0x7d497d99u;
    return y ^ (y >> 16);
}
unsigned f4149(unsigned x)
{
    unsigned y = x * 0xcee8ed63u + 0x8d4d1ef3u;
    y ^= y >> 7;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x4c3667b1u; else y ^= 0xe8e1f629u;
    y -= x >> 7;
    y *= 0xcdec7dafu;
    return y ^ (y >> 16);
}
unsigned f4150(unsigned x)
{
    unsigned y = x * 0xd7637cc9u + 0x50114161u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x8b4a9487u; else y ^= 0xeda64147u;
    y -= x >> 7;
    y *= 0x5b979d75u;
    return y ^ (y >> 16);
}
unsigned f4151(unsigned x)
{
    unsigned y = x * 0x4ac9ae5fu + 0x05b4123fu;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x66f5270du; else y ^= 0xc78f7855u;
    y -= x >> 5;
    y *= 0x557e526bu;
    return y ^ (y >> 16);
}
unsigned f4152(unsigned x)
{
    unsigned y = x * 0x09174ba5u + 0x1ccf5d0du;
    y ^= y >> 5;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xb7b2c4c3u; else y ^= 0x1f1d12d3u;
    y -= x >> 7;
    y *= 0x3d4f7e11u;
    return y ^ (y >> 16);
}
unsigned f4153(unsigned x)
{
    unsigned y = x * 0xee082a1bu + 0x006a094bu;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xb6fcff29u; else y ^= 0x80670441u;
    y -= x >> 5;
    y *= 0xda6ecde7u;
    return y ^ (y >> 16);
}
unsigned f4154(unsigned x)
{
    unsigned y = x * 0x63868b41u + 0x5236fa79u;
    y ^= y >> 15;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x344fb3bfu; else y ^= 0xd1a79c1fu;
    y -= x >> 4;
    y *= 0xf4e91b6du;
    return y ^ (y >> 16);
}
unsigned f4155(unsigned x)
{
    unsigned y = x * 0xc5fc7c97u + 0xac7af017u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x6e496c05u; else y ^= 0xe34465edu;
    y -= x >> 7;
    y *= 0x9d7bcc23u;
    return y ^ (y >> 16);
}
unsigned f4156(unsigned x)
{
    unsigned y = x * 0x7520379du + 0x4e5165a5u;
    y ^= y >> 9;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xa83ebd7bu; else y ^= 0x46ce092bu;
    y -= x >> 1;
    y *= 0xeec73189u;
    return y ^ (y >> 16);
}
unsigned f4157(unsigned x)
{
    unsigned y = x * 0x5c9381d3u + 0x16c872a3u;
    y ^= y >> 8;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xd358a9a1u; else y ^= 0xd22f2959u;
    y -= x >> 6;
    y *= 0x7083e91fu;
    return y ^ (y >> 16);
}
unsigned f4158(unsigned x)
{
    unsigned y = x * 0x166e0cb9u + 0xa30baa91u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xb715fdf7u; else y ^= 0x8a0245f7u;
    y -= x >> 7;
    y *= 0x48533c65u;
    return y ^ (y >> 16);
}
unsigned f4159(unsigned x)
{
    unsigned y = x * 0xb68ad5cfu + 0xb195fcefu;
    y ^= y >> 8;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x9fc7b3fdu; else y ^= 0x11c69a85u;
    y -= x >> 3;
    y *= 0x5c8280dbu;
    return y ^ (y >> 16);
}
unsigned f4160(unsigned x)
{
    unsigned y = x * 0x80308695u + 0x0822953du;
    y ^= y >> 4;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xea605133u; else y ^= 0xa26bfe83u;
    y -= x >> 7;
    y *= 0x2bd97801u;
    return y ^ (y >> 16);
}
unsigned f4161(unsigned x)
{
    unsigned y = x * 0x706cd48bu + 0x73d4bafbu;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x7bae4719u; else y ^= 0xd76dc571u;
    y -= x >> 3;
    y *= 0x924baf57u;
    return y ^ (y >> 16);
}
unsigned f4162(unsigned x)
{
    unsigned y = x * 0x563ae131u + 0x02ceb1a9u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x7dd9532fu; else y ^= 0xd0749ecfu;
    y -= x >> 4;
    y *= 0xad24e05du;
    return y ^ (y >> 16);
}
unsigned f4163(unsigned x)
{
    unsigned y = x * 0x564c9a07u + 0xbc2f98c7u;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x51badef5u; else y ^= 0x2137761du;
    y -= x >> 2;
    y *= 0xc2085093u;
    return y ^ (y >> 16);
}
unsigned f4164(unsigned x)
{
    unsigned y = x * 0xe30f188du + 0xcf304bd5u;
    y ^= y >> 12;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xaa695febu; else y ^= 0x431352dbu;
    y -= x >> 1;
    y *= 0x22db3179u;
    return y ^ (y >> 16);
}
unsigned f4165(unsigned x)
{
    unsigned y = x * 0x92420243u + 0xe3d74253u;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xf80eb791u; else y ^= 0xa3923889u;
    y -= x >> 7;
    y *= 0xb572008fu;
    return y ^ (y >> 16);
}
unsigned f4166(unsigned x)
{
    unsigned y = x * 0x8039e8a9u + 0xd77b6fc1u;
    y ^= y >> 5;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xcbe19367u; else y ^= 0x70d906a7u;
    y -= x >> 3;
    y *= 0xb898e755u;
    return y ^ (y >> 16);
}
unsigned f4167(unsigned x)
{
    unsigned y = x * 0x4da5a93fu + 0x2d0e239fu;
    y ^= y >> 11;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x69d9ccedu; else y ^= 0xd8b458b5u;
    y -= x >> 2;
    y *= 0xc8cf1b4bu;
    return y ^ (y >> 16);
}
unsigned f4168(unsigned x)
{
    unsigned y = x * 0xe76ecd85u + 0xc4e3e96du;
    y ^= y >> 13;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x7d77c9a3u; else y ^= 0x00bc6633u;
    y -= x >> 3;
    y *= 0xb5cd3df1u;
    return y ^ (y >> 16);
}
unsigned f4169(unsigned x)
{
    unsigned y = x * 0x610ceafbu + 0x797468abu;
    y ^= y >> 4;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x8db6db09u; else y ^= 0x7dc7e2a1u;
    y -= x >> 5;
    y *= 0x9eaebcc7u;
    return y ^ (y >> 16);
}
unsigned f4170(unsigned x)
{
    unsigned y = x * 0xe8640321u + 0xf64944d9u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x89029e9fu; else y ^= 0xeea5dd7fu;
    y -= x >> 1;
    y *= 0xb556314du;
    return y ^ (y >> 16);
}
unsigned f4171(unsigned x)
{
    unsigned y = x * 0x6f05e377u + 0xf413fd77u;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x44c75de5u; else y ^= 0x89d6a24du;
    y -= x >> 3;
    y *= 0x2a64c103u;
    return y ^ (y >> 16);
}
unsigned f4172(unsigned x)
{
    unsigned y = x * 0xbf6e857du + 0xe8a2ce05u;
    y ^= y >> 6;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x44f56e5bu; else y ^= 0x57bb988bu;
    y -= x >> 7;
    y *= 0xc9dc7d69u;
    return y ^ (y >> 16);
}
unsigned f4173(unsigned x)
{
    unsigned y = x * 0x85936eb3u + 0x9b2c8e03u;
    y ^= y >> 15;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x3e8f9181u; else y ^= 0x6a7623b9u;
    y -= x >> 5;
    y *= 0xed45c3ffu;
    return y ^ (y >> 16);
}
unsigned f4174(unsigned x)
{
    unsigned y = x * 0x08de1099u + 0xdd2b90f1u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xbd1c54d7u; else y ^= 0x1a6d8357u;
    y -= x >> 3;
    y *= 0x4aef9e45u;
    return y ^ (y >> 16);
}
unsigned f4175(unsigned x)
{
    unsigned y = x * 0x226928afu + 0x55bf864fu;
    y ^= y >> 13;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xcd9271ddu; else y ^= 0x1233b2e5u;
    y -= x >> 1;
    y *= 0x02a321bbu;
    return y ^ (y >> 16);
}
unsigned f4176(unsigned x)
{
    unsigned y = x * 0x0d192075u + 0xc94e599du;
    y ^= y >> 4;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xc2182e13u; else y ^= 0x364149e3u;
    y -= x >> 3;
    y *= 0xc6e1cfe1u;
    return y ^ (y >> 16);
}
unsigned f4177(unsigned x)
{
    unsigned y = x * 0x35e76d6bu + 0x00dc125bu;
    y ^= y >> 10;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xb8adbaf9u; else y ^= 0x24c05bd1u;
    y -= x >> 3;
    y *= 0x5686f637u;
    return y ^ (y >> 16);
}
unsigned f4178(unsigned x)
{
    unsigned y = x * 0xe178f111u + 0x5c51b409u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xbb9a960fu; else y ^= 0x975e582fu;
    y -= x >> 1;
    y *= 0x55640e3du;
    return y ^ (y >> 16);
}
unsigned f4179(unsigned x)
{
    unsigned y = x * 0x80d758e7u + 0xa0ab1e27u;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xc535e8d5u; else y ^= 0x4cdcea7du;
    y -= x >> 1;
    y *= 0x23301d73u;
    return y ^ (y >> 16);
}
unsigned f4180(unsigned x)
{
    unsigned y = x * 0x99e57e6du + 0xa6c3ec35u;
    y ^= y >> 13;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xd961e8cbu; else y ^= 0xb9d9da3bu;
    y -= x >> 3;
    y *= 0x46e21559u;
    return y ^ (y >> 16);
}
unsigned f4181(unsigned x)
{
    unsigned y = x * 0x68e6c723u + 0xa13b55b3u;
    y ^= y >> 6;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x75d23771u; else y ^= 0x8805eae9u;
    y -= x >> 3;
    y *= 0x914e336fu;
    return y ^ (y >> 16);
}
unsigned f4182(unsigned x)
{
    unsigned y = x * 0x87318489u + 0xafa70e21u;
    y ^= y >> 13;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xfef54247u; else y ^= 0x50c2bc07u;
    y -= x >> 3;
    y *= 0xec9e6135u;
    return y ^ (y >> 16);
}
unsigned f4183(unsigned x)
{
    unsigned y = x * 0x1fe4541fu + 0xd30d24ffu;
    y ^= y >> 15;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x3a18a2cdu; else y ^= 0xf3dfa915u;
    y -= x >> 7;
    y *= 0x16fd942bu;
    return y ^ (y >> 16);
}
unsigned f4184(unsigned x)
{
    unsigned y = x * 0x3e367f65u + 0x035ce5cdu;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x86207e83u; else y ^= 0xdceda993u;
    y -= x >> 6;
    y *= 0xf58e2dd1u;
    return y ^ (y >> 16);
}
unsigned f4185(unsigned x)
{
    unsigned y = x * 0xb9bb5bdbu + 0x8f5eb80bu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x0ae9e6e9u; else y ^= 0x69623101u;
    y -= x >> 5;
    y *= 0xf1835ba7u;
    return y ^ (y >> 16);
}
unsigned f4186(unsigned x)
{
    unsigned y = x * 0xe3b0ab01u + 0x0852ff39u;
    y ^= y >> 13;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xb430397fu; else y ^= 0xdf810edfu;
    y -= x >> 1;
    y *= 0x9bf5772du;
    return y ^ (y >> 16);
}
unsigned f4187(unsigned x)
{
    unsigned y = x * 0x8d2ffa57u + 0x3037fad7u;
    y ^= y >> 8;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x2f8d7fc5u; else y ^= 0xf1c54eadu;
    y -= x >> 2;
    y *= 0xd5c965e3u;
    return y ^ (y >> 16);
}
unsigned f4188(unsigned x)
{
    unsigned y = x * 0xf8db035du + 0xa56ea665u;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x7dedcf3bu; else y ^= 0x144117ebu;
    y -= x >> 7;
    y *= 0x9fc2f949u;
    return y ^ (y >> 16);
}
unsigned f4189(unsigned x)
{
    unsigned y = x * 0xfb5b0b93u + 0xc8369963u;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xa78da961u; else y ^= 0xe12c8e19u;
    y -= x >> 2;
    y *= 0xb39a4edfu;
    return y ^ (y >> 16);
}
unsigned f4190(unsigned x)
{
    unsigned y = x * 0xa4cb4479u + 0x8638e751u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xf65b5bb7u; else y ^= 0xdf9bb0b7u;
    y -= x >> 2;
    y *= 0xc9ac3025u;
    return y ^ (y >> 16);
}
unsigned f4191(unsigned x)
{
    unsigned y = x * 0x79e62b8fu + 0xc619ffafu;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x75535fbdu; else y ^= 0x23133b45u;
    y -= x >> 4;
    y *= 0x279d729bu;
    return y ^ (y >> 16);
}
unsigned f4192(unsigned x)
{
    unsigned y = x * 0x368dea55u + 0x08ca8dfdu;
    y ^= y >> 15;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x842fbaf3u; else y ^= 0xdc748543u;
    y -= x >> 4;
    y *= 0x730957c1u;
    return y ^ (y >> 16);
}
unsigned f4193(unsigned x)
{
    unsigned y = x * 0x7c07b64bu + 0xf00f59bbu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xc5825ed9u; else y ^= 0x04786231u;
    y -= x >> 2;
    y *= 0xf812ed17u;
    return y ^ (y >> 16);
}
unsigned f4194(unsigned x)
{
    unsigned y = x * 0x5c0230f1u + 0xa1782669u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xba1288efu; else y ^= 0x35b1018fu;
    y -= x >> 3;
    y *= 0x4e716c1du;
    return y ^ (y >> 16);
}
unsigned f4195(unsigned x)
{
    unsigned y = x * 0x963ec7c7u + 0xe2bd9387u;
    y ^= y >> 15;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xaf1522b5u; else y ^= 0x87caceddu;
    y -= x >> 6;
    y *= 0xb84f9a53u;
    return y ^ (y >> 16);
}
unsigned f4196(unsigned x)
{
    unsigned y = x * 0x4976144du + 0x403dfc95u;
    y ^= y >> 4;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x6d9821abu; else y ^= 0x3784519bu;
    y -= x >> 4;
    y *= 0x6d162939u;
    return y ^ (y >> 16);
}
unsigned f4197(unsigned x)
{
    unsigned y = x * 0xf8cf3c03u + 0x00115913u;
    y ^= y >> 12;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x0838e751u; else y ^= 0x0e950d49u;
    y -= x >> 7;
    y *= 0x6ef9164fu;
    return y ^ (y >> 16);
}
unsigned f4198(unsigned x)
{
    unsigned y = x * 0xce025069u + 0x03ec1c81u;
    y ^= y >> 6;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x68fda127u; else y ^= 0x447b6167u;
    y -= x >> 5;
    y *= 0x3ce00b15u;
    return y ^ (y >> 16);
}
unsigned f4199(unsigned x)
{
    unsigned y = x * 0x1cfdaeffu + 0x79c9165fu;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x8be9a8adu; else y ^= 0xe4e96975u;
    y -= x >> 2;
    y *= 0xdb01bd0bu;
    return y ^ (y >> 16);
}
unsigned f4200(unsigned x)
{
    unsigned y = x * 0x10a66145u + 0x4712522du;
    y ^= y >> 8;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xd3a4e363u; else y ^= 0x1a48dcf3u;
    y -= x >> 7;
    y *= 0xfb4a4db1u;
    return y ^ (y >> 16);
}
unsigned f4201(unsigned x)
{
    unsigned y = x * 0x410b7cbbu + 0xe3c0f76bu;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x4c4e22c9u; else y ^= 0xfa8def61u;
    y -= x >> 6;
    y *= 0xb364aa87u;
    return y ^ (y >> 16);
}
unsigned f4202(unsigned x)
{
    unsigned y = x * 0x722482e1u + 0xd2ac2999u;
    y ^= y >> 7;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x2d50845fu; else y ^= 0x1251303fu;
    y -= x >> 6;
    y *= 0xd8feed0du;
    return y ^ (y >> 16);
}
unsigned f4203(unsigned x)
{
    unsigned y = x * 0x0ef2c137u + 0x79fee837u;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x2dd3d1a5u; else y ^= 0xd5e86b0du;
    y -= x >> 1;
    y *= 0xfda1bac3u;
    return y ^ (y >> 16);
}
unsigned f4204(unsigned x)
{
    unsigned y = x * 0xcf9db13du + 0xc28ceec5u;
    y ^= y >> 14;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x781fe01bu; else y ^= 0xc9f6874bu;
    y -= x >> 5;
    y *= 0xca32a529u;
    return y ^ (y >> 16);
}
unsigned f4205(unsigned x)
{
    unsigned y = x * 0x89e25873u + 0x067e94c3u;
    y ^= y >> 11;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xe70af141u; else y ^= 0x8caa6879u;
    y -= x >> 5;
    y *= 0x56f989bfu;
    return y ^ (y >> 16);
}
unsigned f4206(unsigned x)
{
    unsigned y = x * 0x21eda859u + 0x678badb1u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xed4b1297u; else y ^= 0x5ea4ce17u;
    y -= x >> 4;
    y *= 0xbfc0f205u;
    return y ^ (y >> 16);
}
unsigned f4207(unsigned x)
{
    unsigned y = x * 0x1e79de6fu + 0x12bd690fu;
    y ^= y >> 13;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xc1427d9du; else y ^= 0x4e3d33a5u;
    y -= x >> 7;
    y *= 0xcc69737bu;
    return y ^ (y >> 16);
}
unsigned f4208(unsigned x)
{
    unsigned y = x * 0x35c6e435u + 0x336f325du;
    y ^= y >> 4;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x589ef7d3u; else y ^= 0x299db0a3u;
    y -= x >> 7;
    y *= 0xc5080fa1u;
    return y ^ (y >> 16);
}
unsigned f4209(unsigned x)
{
    unsigned y = x * 0x71c5af2bu + 0xd106911bu;
    y ^= y >> 5;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x15e432b9u; else y ^= 0xcbedd891u;
    y -= x >> 6;
    y *= 0x9d6793f7u;
    return y ^ (y >> 16);
}
unsigned f4210(unsigned x)
{
    unsigned y = x * 0xf88ea0d1u + 0x7a9a08c9u;
    y ^= y >> 6;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xf6b92bcfu; else y ^= 0xa7849aefu;
    y -= x >> 1;
    y *= 0x3e84f9fdu;
    return y ^ (y >> 16);
}
unsigned f4211(unsigned x)
{
    unsigned y = x * 0x4afae6a7u + 0xe97ef8e7u;
    y ^= y >> 6;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x44908c95u; else y ^= 0x8ad9233du;
    y -= x >> 5;
    y *= 0x055ec733u;
    return y ^ (y >> 16);
}
unsigned f4212(unsigned x)
{
    unsigned y = x * 0x95f8da2du + 0x97767cf5u;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x72040a8bu; else y ^= 0xf7aab8fbu;
    y -= x >> 5;
    y *= 0x452f6d19u;
    return y ^ (y >> 16);
}
unsigned f4213(unsigned x)
{
    unsigned y = x * 0xb3f360e3u + 0x16f14c73u;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x9dfac731u; else y ^= 0xeb979fa9u;
    y -= x >> 2;
    y *= 0xe7eaa92fu;
    return y ^ (y >> 16);
}
unsigned f4214(unsigned x)
{
    unsigned y = x * 0x62644c49u + 0xbba29ae1u;
    y ^= y >> 3;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x5a72b007u; else y ^= 0x1f1af6c7u;
    y -= x >> 4;
    y *= 0xda95e4f5u;
    return y ^ (y >> 16);
}
unsigned f4215(unsigned x)
{
    unsigned y = x * 0x2c69b9dfu + 0x3f59f7bfu;
    y ^= y >> 10;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x7f84de8du; else y ^= 0x73a999d5u;
    y -= x >> 2;
    y *= 0xfbd395ebu;
    return y ^ (y >> 16);
}
unsigned f4216(unsigned x)
{
    unsigned y = x * 0x4df67325u + 0x7adc2e8du;
    y ^= y >> 6;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x33fcf843u; else y ^= 0xfb660053u;
    y -= x >> 5;
    y *= 0x71b99d91u;
    return y ^ (y >> 16);
}
unsigned f4217(unsigned x)
{
    unsigned y = x * 0x8bf54d9bu + 0x743326cbu;
    y ^= y >> 3;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x9b9b8ea9u; else y ^= 0xa4a31dc1u;
    y -= x >> 3;
    y *= 0xd0caa967u;
    return y ^ (y >> 16);
}
unsigned f4218(unsigned x)
{
    unsigned y = x * 0x5c778ac1u + 0xdbacc3f9u;
    y ^= y >> 10;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xf7db7f3fu; else y ^= 0x912e419fu;
    y -= x >> 7;
    y *= 0x08aa92edu;
    return y ^ (y >> 16);
}
unsigned f4219(unsigned x)
{
    unsigned y = x * 0xeec63817u + 0x0680c597u;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x2ad25385u; else y ^= 0x6d17f76du;
    y -= x >> 4;
    y *= 0xcbe5bfa3u;
    return y ^ (y >> 16);
}
unsigned f4220(unsigned x)
{
    unsigned y = x * 0x5dee8f1du + 0x79d5a725u;
    y ^= y >> 8;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xa483a0fbu; else y ^= 0x2273e6abu;
    y -= x >> 1;
    y *= 0xcee38109u;
    return y ^ (y >> 16);
}
unsigned f4221(unsigned x)
{
    unsigned y = x * 0xc9215553u + 0x9a9c8023u;
    y ^= y >> 7;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x81bf6921u; else y ^= 0xff47b2d9u;
    y -= x >> 3;
    y *= 0xf6db749fu;
    return y ^ (y >> 16);
}
unsigned f4222(unsigned x)
{
    unsigned y = x * 0xe3fd3c39u + 0x067be411u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x38637977u; else y ^= 0x38a0db77u;
    y -= x >> 4;
    y *= 0x1465e3e5u;
    return y ^ (y >> 16);
}
unsigned f4223(unsigned x)
{
    unsigned y = x * 0xfd9c414fu + 0xe7c1c26fu;
    y ^= y >> 14;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x4797cb7du; else y ^= 0x99899c05u;
    y -= x >> 5;
    y *= 0x3dff245bu;
    return y ^ (y >> 16);
}
unsigned f4224(unsigned x)
{
    unsigned y = x * 0x2ffc0e15u + 0x321446bdu;
    y ^= y >> 12;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x335de4b3u; else y ^= 0x8e54cc03u;
    y -= x >> 7;
    y *= 0xfd95f781u;
    return y ^ (y >> 16);
}
unsigned f4225(unsigned x)
{
    unsigned y = x * 0x9219580bu + 0x8f59b87bu;
    y ^= y >> 3;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x498b3699u; else y ^= 0x8c78bef1u;
    y -= x >> 4;
    y *= 0x78fcead7u;
    return y ^ (y >> 16);
}
unsigned f4226(unsigned x)
{
    unsigned y = x * 0x95d640b1u + 0xcc0f5b29u;
    y ^= y >> 11;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x7b067eafu; else y ^= 0x84f1244fu;
    y -= x >> 1;
    y *= 0x37d6b7ddu;
    return y ^ (y >> 16);
}
unsigned f4227(unsigned x)
{
    unsigned y = x * 0x5f83b587u + 0x38074e47u;
    y ^= y >> 10;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xa6e02675u; else y ^= 0x8adfe79du;
    y -= x >> 3;
    y *= 0x5a55a413u;
    return y ^ (y >> 16);
}
unsigned f4228(unsigned x)
{
    unsigned y = x * 0x8fa5d00du + 0xa4456d55u;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x3d9da36bu; else y ^= 0x91e5105bu;
    y -= x >> 7;
    y *= 0xaae5e0f9u;
    return y ^ (y >> 16);
}
unsigned f4229(unsigned x)
{
    unsigned y = x * 0xd84b35c3u + 0xd8732fd3u;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xd1cfd711u; else y ^= 0x0f65a209u;
    y -= x >> 2;
    y *= 0x219aec0fu;
    return y ^ (y >> 16);
}
unsigned f4230(unsigned x)
{
    unsigned y = x * 0x7e0f7829u + 0x7a228941u;
    y ^= y >> 13;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x2fcc6ee7u; else y ^= 0xcfb97c27u;
    y -= x >> 2;
    y *= 0xe2f7eed5u;
    return y ^ (y >> 16);
}
unsigned f4231(unsigned x)
{
    unsigned y = x * 0xc1a074bfu + 0xddd7c91fu;
    y ^= y >> 6;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xa122446du; else y ^= 0x63f83a35u;
    y -= x >> 7;
    y *= 0xac6b1ecbu;
    return y ^ (y >> 16);
}
unsigned f4232(unsigned x)
{
    unsigned y = x * 0xd15eb505u + 0x05927aedu;
    y ^= y >> 3;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x4120bd23u; else y ^= 0x9edd13b3u;
    y -= x >> 1;
    y *= 0xaf941d71u;
    return y ^ (y >> 16);
}
unsigned f4233(unsigned x)
{
    unsigned y = x * 0x7b70ce7bu + 0x9a4d462bu;
    y ^= y >> 11;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x6e8a2a89u; else y ^= 0x96f9bc21u;
    y -= x >> 6;
    y *= 0x422d5847u;
    return y ^ (y >> 16);
}
unsigned f4234(unsigned x)
{
    unsigned y = x * 0x1761c2a1u + 0xe5acce59u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xa3492a1fu; else y ^= 0x023042ffu;
    y -= x >> 6;
    y *= 0x333068cdu;
    return y ^ (y >> 16);
}
unsigned f4235(unsigned x)
{
    unsigned y = x * 0x33225ef7u + 0x26d592f7u;
    y ^= y >> 10;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xfdc10565u; else y ^= 0x6a2bf3cdu;
    y -= x >> 1;
    y *= 0x368d7483u;
    return y ^ (y >> 16);
}
unsigned f4236(unsigned x)
{
    unsigned y = x * 0x2a059cfdu + 0x0120cf85u;
    y ^= y >> 14;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xc01111dbu; else y ^= 0x2351360bu;
    y -= x >> 1;
    y *= 0x5f8d8ce9u;
    return y ^ (y >> 16);
}
unsigned f4237(unsigned x)
{
    unsigned y = x * 0x1d100233u + 0xa5285b83u;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xa8631101u; else y ^= 0x075c6d39u;
    y -= x >> 4;
    y *= 0x3eb80f7fu;
    return y ^ (y >> 16);
}
unsigned f4238(unsigned x)
{
    unsigned y = x * 0x7ab20019u + 0xa4618a71u;
    y ^= y >> 9;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x7a1c9057u; else y ^= 0x2aa7d8d7u;
    y -= x >> 6;
    y *= 0x9ad305c5u;
    return y ^ (y >> 16);
}
unsigned f4239(unsigned x)
{
    unsigned y = x * 0x90c5542fu + 0x8d3f0bcfu;
    y ^= y >> 10;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x0a8b495du; else y ^= 0x06d07465u;
    y -= x >> 7;
    y *= 0x1556853bu;
    return y ^ (y >> 16);
}
unsigned f4240(unsigned x)
{
    unsigned y = x * 0x366567f5u + 0x6991cb1du;
    y ^= y >> 9;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xd4648193u; else y ^= 0x5731d763u;
    y -= x >> 6;
    y *= 0x096b0f61u;
    return y ^ (y >> 16);
}
unsigned f4241(unsigned x)
{
    unsigned y = x * 0xa3fab0ebu + 0x72a0cfdbu;
    y ^= y >> 4;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x2c2f6a79u; else y ^= 0x13711551u;
    y -= x >> 3;
    y *= 0xc94af1b7u;
    return y ^ (y >> 16);
}
unsigned f4242(unsigned x)
{
    unsigned y = x * 0xbe911091u + 0xb6301d89u;
    y ^= y >> 7;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xdc72818fu; else y ^= 0x020e9dafu;
    y -= x >> 1;
    y *= 0xb89ea5bdu;
    return y ^ (y >> 16);
}
unsigned f4243(unsigned x)
{
    unsigned y = x * 0xa0513467u + 0x6d6e93a7u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xe33bf055u; else y ^= 0x38b71bfdu;
    y -= x >> 4;
    y *= 0xd32c30f3u;
    return y ^ (y >> 16);
}
unsigned f4244(unsigned x)
{
    unsigned y = x * 0xb2b4f5edu + 0x5a82cdb5u;
    y ^= y >> 13;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x735cec4bu; else y ^= 0xf9cb57bbu;
    y -= x >> 4;
    y *= 0xa5f184d9u;
    return y ^ (y >> 16);
}
unsigned f4245(unsigned x)
{
    unsigned y = x * 0x6fcebaa3u + 0x132f0333u;
    y ^= y >> 13;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xea7016f1u; else y ^= 0xa6571469u;
    y -= x >> 5;
    y *= 0xcd81deefu;
    return y ^ (y >> 16);
}
unsigned f4246(unsigned x)
{
    unsigned y = x * 0x86bbd409u + 0x9ec3e7a1u;
    y ^= y >> 4;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x5182ddc7u; else y ^= 0x616ef187u;
    y -= x >> 5;
    y *= 0x5f3e28b5u;
    return y ^ (y >> 16);
}
unsigned f4247(unsigned x)
{
    unsigned y = x * 0xdc19df9fu + 0xab5a8a7fu;
    y ^= y >> 13;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xe8f9da4du; else y ^= 0x75ad4a95u;
    y -= x >> 3;
    y *= 0x6bc057abu;
    return y ^ (y >> 16);
}
unsigned f4248(unsigned x)
{
    unsigned y = x * 0x621726e5u + 0xca0d374du;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x61083203u; else y ^= 0xff461713u;
    y -= x >> 3;
    y *= 0xb791cd51u;
    return y ^ (y >> 16);
}
unsigned f4249(unsigned x)
{
    unsigned y = x * 0x3c75ff5bu + 0x0ba7558bu;
    y ^= y >> 13;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x66d1f669u; else y ^= 0xbce9ca81u;
    y -= x >> 3;
    y *= 0x0c04b727u;
    return y ^ (y >> 16);
}
unsigned f4250(unsigned x)
{
    unsigned y = x * 0xc39b2a81u + 0xef0448b9u;
    y ^= y >> 9;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x4b1184ffu; else y ^= 0xa76f345fu;
    y -= x >> 5;
    y *= 0xccc86eadu;
    return y ^ (y >> 16);
}
unsigned f4251(unsigned x)
{
    unsigned y = x * 0xee7f35d7u + 0x48155057u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x69d7e745u; else y ^= 0xfbfc602du;
    y -= x >> 3;
    y *= 0xff90d963u;
    return y ^ (y >> 16);
}
unsigned f4252(unsigned x)
{
    unsigned y = x * 0x261adaddu + 0x8a4667e5u;
    y ^= y >> 7;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xd3c032bbu; else y ^= 0x2e26756bu;
    y -= x >> 7;
    y *= 0x59e8c8c9u;
    return y ^ (y >> 16);
}
unsigned f4253(unsigned x)
{
    unsigned y = x * 0xb5a65f13u + 0x22ba26e3u;
    y ^= y >> 6;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x37ade8e1u; else y ^= 0xaf409799u;
    y -= x >> 5;
    y *= 0x66075a5fu;
    return y ^ (y >> 16);
}
unsigned f4254(unsigned x)
{
    unsigned y = x * 0xa1c3f3f9u + 0x3e94a0d1u;
    y ^= y >> 4;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x60ee5737u; else y ^= 0x0dd1c637u;
    y -= x >> 6;
    y *= 0x124057a5u;
    return y ^ (y >> 16);
}
unsigned f4255(unsigned x)
{
    unsigned y = x * 0xdd6d170fu + 0xe74d452fu;
    y ^= y >> 15;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x7854f73du; else y ^= 0x93e9bcc5u;
    y -= x >> 1;
    y *= 0x3767961bu;
    return y ^ (y >> 16);
}
unsigned f4256(unsigned x)
{
    unsigned y = x * 0x463af1d5u + 0xbabfbf7du;
    y ^= y >> 12;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xc7aace73u; else y ^= 0xacccd2c3u;
    y -= x >> 1;
    y *= 0x813f5741u;
    return y ^ (y >> 16);
}
unsigned f4257(unsigned x)
{
    unsigned y = x * 0xba61b9cbu + 0x1e73d73bu;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xb588ce59u; else y ^= 0xea2edbb1u;
    y -= x >> 1;
    y *= 0xd8c9a897u;
    return y ^ (y >> 16);
}
unsigned f4258(unsigned x)
{
    unsigned y = x * 0xa9771071u + 0x95544fe9u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x3c75346fu; else y ^= 0xeef5070fu;
    y -= x >> 3;
    y *= 0xab14c39du;
    return y ^ (y >> 16);
}
unsigned f4259(unsigned x)
{
    unsigned y = x * 0xe5db6347u + 0x44ccc907u;
    y ^= y >> 12;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xf2dbea35u; else y ^= 0xc136c05du;
    y -= x >> 2;
    y *= 0x57da6dd3u;
    return y ^ (y >> 16);
}
unsigned f4260(unsigned x)
{
    unsigned y = x * 0xe75e4bcdu + 0xaa069e15u;
    y ^= y >> 5;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x0239e52bu; else y ^= 0x7ef58f1bu;
    y -= x >> 6;
    y *= 0x6a0a58b9u;
    return y ^ (y >> 16);
}
unsigned f4261(unsigned x)
{
    unsigned y = x * 0x5075ef83u + 0x71bcc693u;
    y ^= y >> 10;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xda9386d1u; else y ^= 0x18c3f6c9u;
    y -= x >> 5;
    y *= 0x291781cfu;
    return y ^ (y >> 16);
}
unsigned f4262(unsigned x)
{
    unsigned y = x * 0x0e215fe9u + 0x44deb601u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x340dfca7u; else y ^= 0xfb5356e7u;
    y -= x >> 5;
    y *= 0x44a09295u;
    return y ^ (y >> 16);
}
unsigned f4263(unsigned x)
{
    unsigned y = x * 0x074dfa7fu + 0x99fa3bdfu;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xbb43a02du; else y ^= 0x64a0caf5u;
    y -= x >> 7;
    y *= 0x04cb408bu;
    return y ^ (y >> 16);
}
unsigned f4264(unsigned x)
{
    unsigned y = x * 0xb357c8c5u + 0x272463adu;
    y ^= y >> 4;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xc5ab56e3u; else y ^= 0xf3390a73u;
    y -= x >> 6;
    y *= 0x386aad31u;
    return y ^ (y >> 16);
}
unsigned f4265(unsigned x)
{
    unsigned y = x * 0x47fce03bu + 0xd9d954ebu;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x522af249u; else y ^= 0xbdcb48e1u;
    y -= x >> 2;
    y *= 0x3ec8c607u;
    return y ^ (y >> 16);
}
unsigned f4266(unsigned x)
{
    unsigned y = x * 0x2ddbc261u + 0x320b3319u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x96ac8fdfu; else y ^= 0x5f0315bfu;
    y -= x >> 7;
    y *= 0xb5aaa48du;
    return y ^ (y >> 16);
}
unsigned f4267(unsigned x)
{
    unsigned y = x * 0x3f54bcb7u + 0xf357fdb7u;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x1e4ef925u; else y ^= 0xcd613c8du;
    y -= x >> 2;
    y *= 0xb4e7ee43u;
    return y ^ (y >> 16);
}
unsigned f4268(unsigned x)
{
    unsigned y = x * 0xb06648bdu + 0x431e7045u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x3489039bu; else y ^= 0x008ba4cbu;
    y -= x >> 6;
    y *= 0xc7ad34a9u;
    return y ^ (y >> 16);
}
unsigned f4269(unsigned x)
{
    unsigned y = x * 0x8edc6bf3u + 0xebe9e243u;
    y ^= y >> 6;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xb857f0c1u; else y ^= 0x3d4c31f9u;
    y -= x >> 5;
    y *= 0x3041553fu;
    return y ^ (y >> 16);
}
unsigned f4270(unsigned x)
{
    unsigned y = x * 0x40eb17d9u + 0x8e6d2731u;
    y ^= y >> 13;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xa750ce17u; else y ^= 0xd736a397u;
    y -= x >> 7;
    y *= 0x25e5d985u;
    return y ^ (y >> 16);
}
unsigned f4271(unsigned x)
{
    unsigned y = x * 0x750b89efu + 0x76046e8fu;
    y ^= y >> 13;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x6b2cd51du; else y ^= 0x3aad7525u;
    y -= x >> 1;
    y *= 0xd52a56fbu;
    return y ^ (y >> 16);
}
unsigned f4272(unsigned x)
{
    unsigned y = x * 0x48b4abb5u + 0x827623ddu;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x6528cb53u; else y ^= 0x93bdbe23u;
    y -= x >> 4;
    y *= 0xa9cacf21u;
    return y ^ (y >> 16);
}
unsigned f4273(unsigned x)
{
    unsigned y = x * 0x344672abu + 0x926ace9bu;
    y ^= y >> 4;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x094f6239u; else y ^= 0x560a1211u;
    y -= x >> 2;
    y *= 0xfdf10f77u;
    return y ^ (y >> 16);
}
unsigned f4274(unsigned x)
{
    unsigned y = x * 0x39404051u + 0x01d3f249u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x4886974fu; else y ^= 0xb7bc606fu;
    y -= x >> 7;
    y *= 0x6571117du;
    return y ^ (y >> 16);
}
unsigned f4275(unsigned x)
{
    unsigned y = x * 0x149a4227u + 0x9539ee67u;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xbaf81415u; else y ^= 0xcd36d4bdu;
    y -= x >> 1;
    y *= 0x9c585ab3u;
    return y ^ (y >> 16);
}
unsigned f4276(unsigned x)
{
    unsigned y = x * 0x81d9d1adu + 0x7ea8de75u;
    y ^= y >> 14;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x252c8e0bu; else y ^= 0xccfbb67bu;
    y -= x >> 5;
    y *= 0x56e85c99u;
    return y ^ (y >> 16);
}
unsigned f4277(unsigned x)
{
    unsigned y = x * 0x1c38d463u + 0x7ab479f3u;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x40f226b1u; else y ^= 0x0b044929u;
    y -= x >> 1;
    y *= 0xfdd3d4afu;
    return y ^ (y >> 16);
}
unsigned f4278(unsigned x)
{
    unsigned y = x * 0xd1f81bc9u + 0x43caf461u;
    y ^= y >> 13;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x57e5cb87u; else y ^= 0xe07eac47u;
    y -= x >> 5;
    y *= 0x74572c75u;
    return y ^ (y >> 16);
}
unsigned f4279(unsigned x)
{
    unsigned y = x * 0x5ab4c55fu + 0x37cedd3fu;
    y ^= y >> 10;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xe837960du; else y ^= 0xe8aabb55u;
    y -= x >> 1;
    y *= 0x8e83d96bu;
    return y ^ (y >> 16);
}
unsigned f4280(unsigned x)
{
    unsigned y = x * 0x64589aa5u + 0xf7b0000du;
    y ^= y >> 4;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x6d022bc3u; else y ^= 0x2d4dedd3u;
    y -= x >> 4;
    y *= 0x8cd6bd11u;
    return y ^ (y >> 16);
}
unsigned f4281(unsigned x)
{
    unsigned y = x * 0x62fd711bu + 0x727b444bu;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x2a4d1e29u; else y ^= 0xfcf63741u;
    y -= x >> 7;
    y *= 0xf6f184e7u;
    return y ^ (y >> 16);
}
unsigned f4282(unsigned x)
{
    unsigned y = x * 0xcedb8a41u + 0x25198d79u;
    y ^= y >> 5;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xb9924abfu; else y ^= 0xa303e71fu;
    y -= x >> 3;
    y *= 0x3a0f0a6du;
    return y ^ (y >> 16);
}
unsigned f4283(unsigned x)
{
    unsigned y = x * 0x501af397u + 0xcdb59b17u;
    y ^= y >> 7;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xb65e3b05u; else y ^= 0x053288edu;
    y -= x >> 1;
    y *= 0xb08ab323u;
    return y ^ (y >> 16);
}
unsigned f4284(unsigned x)
{
    unsigned y = x * 0x931fe69du + 0x5580e8a5u;
    y ^= y >> 3;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x8363847bu; else y ^= 0xb418c42bu;
    y -= x >> 2;
    y *= 0xde92d089u;
    return y ^ (y >> 16);
}
unsigned f4285(unsigned x)
{
    unsigned y = x * 0x70aa28d3u + 0xb54f8da3u;
    y ^= y >> 3;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x5f1928a1u; else y ^= 0x33d73c59u;
    y -= x >> 3;
    y *= 0xecde001fu;
    return y ^ (y >> 16);
}
unsigned f4286(unsigned x)
{
    unsigned y = x * 0x6bdf6bb9u + 0x09431d91u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x13bbf4f7u; else y ^= 0x97ee70f7u;
    y -= x >> 6;
    y *= 0x6cfb8b65u;
    return y ^ (y >> 16);
}
unsigned f4287(unsigned x)
{
    unsigned y = x * 0x7518accfu + 0x557c87efu;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x294ae2fdu; else y ^= 0xf0f39d85u;
    y -= x >> 2;
    y *= 0x6b96c7dbu;
    return y ^ (y >> 16);
}
unsigned f4288(unsigned x)
{
    unsigned y = x * 0x130a9595u + 0x998cf83du;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xd0d67833u; else y ^= 0xec9c9983u;
    y -= x >> 6;
    y *= 0x73c57701u;
    return y ^ (y >> 16);
}
unsigned f4289(unsigned x)
{
    unsigned y = x * 0xbca0db8bu + 0x2a1db5fbu;
    y ^= y >> 5;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x773b2619u; else y ^= 0x585ab871u;
    y -= x >> 5;
    y *= 0x9b392657u;
    return y ^ (y >> 16);
}
unsigned f4290(unsigned x)
{
    unsigned y = x * 0xfca4a031u + 0xd00704a9u;
    y ^= y >> 8;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x3a1eaa2fu; else y ^= 0x647ca9cfu;
    y -= x >> 4;
    y *= 0xa9eb8f5du;
    return y ^ (y >> 16);
}
unsigned f4291(unsigned x)
{
    unsigned y = x * 0x1d05d107u + 0x51ce03c7u;
    y ^= y >> 10;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x0cc86df5u; else y ^= 0x818f591du;
    y -= x >> 5;
    y *= 0x209df793u;
    return y ^ (y >> 16);
}
unsigned f4292(unsigned x)
{
    unsigned y = x * 0x425f878du + 0xc0418ed5u;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x632ce6ebu; else y ^= 0xeb75cddbu;
    y -= x >> 7;
    y *= 0xf8439079u;
    return y ^ (y >> 16);
}
unsigned f4293(unsigned x)
{
    unsigned y = x * 0x410f6943u + 0x90ae1d53u;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x6843f691u; else y ^= 0x5d700b89u;
    y -= x >> 6;
    y *= 0xa12ed78fu;
    return y ^ (y >> 16);
}
unsigned f4294(unsigned x)
{
    unsigned y = x * 0xbbf807a9u + 0x2ee0a2c1u;
    y ^= y >> 14;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x49824a67u; else y ^= 0x7008f1a7u;
    y -= x >> 7;
    y *= 0xbb99f655u;
    return y ^ (y >> 16);
}
unsigned f4295(unsigned x)
{
    unsigned y = x * 0x79c6403fu + 0xaef06e9fu;
    y ^= y >> 3;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xac0dbbedu; else y ^= 0xb5a31bb5u;
    y -= x >> 5;
    y *= 0x6be2224bu;
    return y ^ (y >> 16);
}
unsigned f4296(unsigned x)
{
    unsigned y = x * 0x00519c85u + 0x92880c6du;
    y ^= y >> 13;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x2104b0a3u; else y ^= 0x3c1cc133u;
    y -= x >> 1;
    y *= 0xbb8dfcf1u;
    return y ^ (y >> 16);
}
unsigned f4297(unsigned x)
{
    unsigned y = x * 0x9e6fb1fbu + 0x9f2523abu;
    y ^= y >> 15;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x14f07a09u; else y ^= 0x99c295a1u;
    y -= x >> 5;
    y *= 0x5cf6f3c7u;
    return y ^ (y >> 16);
}
unsigned f4298(unsigned x)
{
    unsigned y = x * 0xcb528221u + 0x7a8757d9u;
    y ^= y >> 10;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x733ab59fu; else y ^= 0x8989a87fu;
    y -= x >> 3;
    y *= 0x122da04du;
    return y ^ (y >> 16);
}
unsigned f4299(unsigned x)
{
    unsigned y = x * 0x5749da77u + 0x98462877u;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xb93dace5u; else y ^= 0x4648454du;
    y -= x >> 7;
    y *= 0x18712803u;
    return y ^ (y >> 16);
}
unsigned f4300(unsigned x)
{
    unsigned y = x * 0x047fb47du + 0xe745d105u;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xad47b55bu; else y ^= 0xbe65d38bu;
    y -= x >> 2;
    y *= 0x00519c69u;
    return y ^ (y >> 16);
}
unsigned f4301(unsigned x)
{
    unsigned y = x * 0xef0795b3u + 0x0f832903u;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x0ca99081u; else y ^= 0x5139b6b9u;
    y -= x >> 2;
    y *= 0x77555affu;
    return y ^ (y >> 16);
}
unsigned f4302(unsigned x)
{
    unsigned y = x * 0x6258ef99u + 0xe06e83f1u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x78a7cbd7u; else y ^= 0x7d112e57u;
    y -= x >> 7;
    y *= 0x6ab96d45u;
    return y ^ (y >> 16);
}
unsigned f4303(unsigned x)
{
    unsigned y = x * 0x870c7fafu + 0x3dcd914fu;
    y ^= y >> 10;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x64e720ddu; else y ^= 0xa89435e5u;
    y -= x >> 4;
    y *= 0xc3a4e8bbu;
    return y ^ (y >> 16);
}
unsigned f4304(unsigned x)
{
    unsigned y = x * 0x6674af75u + 0x54dc3c9du;
    y ^= y >> 14;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xfaabd513u; else y ^= 0x740164e3u;
    y -= x >> 1;
    y *= 0x7be74ee1u;
    return y ^ (y >> 16);
}
unsigned f4305(unsigned x)
{
    unsigned y = x * 0x4a68f46bu + 0x9d248d5bu;
    y ^= y >> 12;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x7b0419f9u; else y ^= 0xae78ced1u;
    y -= x >> 2;
    y *= 0x1f19ed37u;
    return y ^ (y >> 16);
}
unsigned f4306(unsigned x)
{
    unsigned y = x * 0x2e5c3011u + 0x10458709u;
    y ^= y >> 12;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xd6b56d0fu; else y ^= 0x994de32fu;
    y -= x >> 4;
    y *= 0xa6bc3d3du;
    return y ^ (y >> 16);
}
unsigned f4307(unsigned x)
{
    unsigned y = x * 0xfb960fe7u + 0x89a10927u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xa584f7d5u; else y ^= 0x7f184d7du;
    y -= x >> 3;
    y *= 0x30a34473u;
    return y ^ (y >> 16);
}
unsigned f4308(unsigned x)
{
    unsigned y = x * 0x55276d6du + 0x52a8af35u;
    y ^= y >> 6;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x8f32efcbu; else y ^= 0x3dfbd53bu;
    y -= x >> 5;
    y *= 0x05d3f459u;
    return y ^ (y >> 16);
}
unsigned f4309(unsigned x)
{
    unsigned y = x * 0xf8f1ae23u + 0xf241b0b3u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x4740f671u; else y ^= 0x2c5f3de9u;
    y -= x >> 6;
    y *= 0xf4a08a6fu;
    return y ^ (y >> 16);
}
unsigned f4310(unsigned x)
{
    unsigned y = x * 0xe1d92389u + 0x5577c121u;
    y ^= y >> 10;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xa15b7947u; else y ^= 0x250a2707u;
    y -= x >> 4;
    y *= 0xd3a0f035u;
    return y ^ (y >> 16);
}
unsigned f4311(unsigned x)
{
    unsigned y = x * 0x93fa6b1fu + 0xc576efffu;
    y ^= y >> 14;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xaefe11cdu; else y ^= 0x7b61ec15u;
    y -= x >> 4;
    y *= 0x4bde1b2bu;
    return y ^ (y >> 16);
}
unsigned f4312(unsigned x)
{
    unsigned y = x * 0xfe7ace65u + 0xca8488cdu;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x77aae583u; else y ^= 0x8a3d8493u;
    y -= x >> 6;
    y *= 0x77486cd1u;
    return y ^ (y >> 16);
}
unsigned f4313(unsigned x)
{
    unsigned y = x * 0x574ba2dbu + 0x856ef30bu;
    y ^= y >> 6;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x63cd05e9u; else y ^= 0x6f886401u;
    y -= x >> 6;
    y *= 0xa55112a7u;
    return y ^ (y >> 16);
}
unsigned f4314(unsigned x)
{
    unsigned y = x * 0xf3f8aa01u + 0x20ac9239u;
    y ^= y >> 7;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x0f1dd07fu; else y ^= 0xc4ac59dfu;
    y -= x >> 3;
    y *= 0x623e662du;
    return y ^ (y >> 16);
}
unsigned f4315(unsigned x)
{
    unsigned y = x * 0x97597157u + 0x3021a5d7u;
    y ^= y >> 8;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x9a254ec5u; else y ^= 0xaf7a71adu;
    y -= x >> 1;
    y *= 0xde934ce3u;
    return y ^ (y >> 16);
}
unsigned f4316(unsigned x)
{
    unsigned y = x * 0xa6bdb25du + 0x1a452965u;
    y ^= y >> 15;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xeb2d963bu; else y ^= 0xf10ad2ebu;
    y -= x >> 1;
    y *= 0xbaa19849u;
    return y ^ (y >> 16);
}
unsigned f4317(unsigned x)
{
    unsigned y = x * 0x69ecb293u + 0x671cb463u;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x4dc12861u; else y ^= 0x8fcba119u;
    y -= x >> 2;
    y *= 0x371f65dfu;
    return y ^ (y >> 16);
}
unsigned f4318(unsigned x)
{
    unsigned y = x * 0x900fa379u + 0x01475a51u;
    y ^= y >> 3;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xb48c52b7u; else y ^= 0xcfb6dbb7u;
    y -= x >> 6;
    y *= 0x8e577f25u;
    return y ^ (y >> 16);
}
unsigned f4319(unsigned x)
{
    unsigned y = x * 0xe05f028fu + 0x830f8aafu;
    y ^= y >> 8;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x3c398ebdu; else y ^= 0x4f673e45u;
    y -= x >> 5;
    y *= 0xf24cb99bu;
    return y ^ (y >> 16);
}
unsigned f4320(unsigned x)
{
    unsigned y = x * 0xf02af955u + 0x853bf0fdu;
    y ^= y >> 6;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x9ea0e1f3u; else y ^= 0xc2842043u;
    y -= x >> 2;
    y *= 0x0ae856c1u;
    return y ^ (y >> 16);
}
unsigned f4321(unsigned x)
{
    unsigned y = x * 0x2096bd4bu + 0xff1754bbu;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xbc623dd9u; else y ^= 0xd1bc5531u;
    y -= x >> 3;
    y *= 0x040b6417u;
    return y ^ (y >> 16);
}
unsigned f4322(unsigned x)
{
    unsigned y = x * 0xb51eeff1u + 0x0ee77969u;
    y ^= y >> 11;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x6fc2dfefu; else y ^= 0x96480c8fu;
    y -= x >> 6;
    y *= 0xf61b1b1du;
    return y ^ (y >> 16);
}
unsigned f4323(unsigned x)
{
    unsigned y = x * 0xb8c2fec7u + 0x67cafe87u;
    y ^= y >> 3;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x2e65b1b5u; else y ^= 0xe2a9b1ddu;
    y -= x >> 2;
    y *= 0xe4604153u;
    return y ^ (y >> 16);
}
unsigned f4324(unsigned x)
{
    unsigned y = x * 0x5269834du + 0x15b63f95u;
    y ^= y >> 14;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xc836a8abu; else y ^= 0x8425cc9bu;
    y -= x >> 7;
    y *= 0x63518839u;
    return y ^ (y >> 16);
}
unsigned f4325(unsigned x)
{
    unsigned y = x * 0x49d7a303u + 0xba073413u;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x80a12651u; else y ^= 0xd029e049u;
    y -= x >> 5;
    y *= 0x65a0ed4fu;
    return y ^ (y >> 16);
}
unsigned f4326(unsigned x)
{
    unsigned y = x * 0x85536f69u + 0xc2e84f81u;
    y ^= y >> 8;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x03e95827u; else y ^= 0x969a4c67u;
    y -= x >> 6;
    y *= 0x61a41a15u;
    return y ^ (y >> 16);
}
unsigned f4327(unsigned x)
{
    unsigned y = x * 0x64c945ffu + 0xdd7a615fu;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x054097adu; else y ^= 0xe5bf2c75u;
    y -= x >> 3;
    y *= 0x296fc40bu;
    return y ^ (y >> 16);
}
unsigned f4328(unsigned x)
{
    unsigned y = x * 0xc20c3045u + 0xee7d752du;
    y ^= y >> 12;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xd2ecca63u; else y ^= 0x5e4837f3u;
    y -= x >> 4;
    y *= 0x1ebe0cb1u;
    return y ^ (y >> 16);
}
unsigned f4329(unsigned x)
{
    unsigned y = x * 0x368943bbu + 0xa6f0b26bu;
    y ^= y >> 8;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x949ac1c9u; else y ^= 0x159fa261u;
    y -= x >> 1;
    y *= 0x1077e187u;
    return y ^ (y >> 16);
}
unsigned f4330(unsigned x)
{
    unsigned y = x * 0xc58601e1u + 0x41e13c99u;
    y ^= y >> 14;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x64b39b5fu; else y ^= 0xa283fb3fu;
    y -= x >> 6;
    y *= 0xba795c0du;
    return y ^ (y >> 16);
}
unsigned f4331(unsigned x)
{
    unsigned y = x * 0x5ec1b837u + 0x8e601337u;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xb84d20a5u; else y ^= 0xdba10e0du;
    y -= x >> 6;
    y *= 0xc0e921c3u;
    return y ^ (y >> 16);
}
unsigned f4332(unsigned x)
{
    unsigned y = x * 0x8811e03du + 0x0c56f1c5u;
    y ^= y >> 4;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xc20d271bu; else y ^= 0x799fc24bu;
    y -= x >> 1;
    y *= 0xc73ac429u;
    return y ^ (y >> 16);
}
unsigned f4333(unsigned x)
{
    unsigned y = x * 0x0d517f73u + 0x04b42fc3u;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x5b17f041u; else y ^= 0x25e4fb79u;
    y -= x >> 4;
    y *= 0x1fb420bfu;
    return y ^ (y >> 16);
}
unsigned f4334(unsigned x)
{
    unsigned y = x * 0x8cbb8759u + 0x1525a0b1u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xb1e18997u; else y ^= 0xf4f77917u;
    y -= x >> 1;
    y *= 0x330dc105u;
    return y ^ (y >> 16);
}
unsigned f4335(unsigned x)
{
    unsigned y = x * 0x4288356fu + 0x155a740fu;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x397a2c9du; else y ^= 0xcf44b6a5u;
    y -= x >> 7;
    y *= 0x58863a7bu;
    return y ^ (y >> 16);
}
unsigned f4336(unsigned x)
{
    unsigned y = x * 0x49657335u + 0x7784155du;
    y ^= y >> 6;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x44ad9ed3u; else y ^= 0x4cbccba3u;
    y -= x >> 2;
    y *= 0x15808ea1u;
    return y ^ (y >> 16);
}
unsigned f4337(unsigned x)
{
    unsigned y = x * 0xce22362bu + 0xbf8e0c1bu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x0f0d91b9u; else y ^= 0xf77d4b91u;
    y -= x >> 5;
    y *= 0xd0858af7u;
    return y ^ (y >> 16);
}
unsigned f4338(unsigned x)
{
    unsigned y = x * 0x23a4dfd1u + 0x5444dbc9u;
    y ^= y >> 7;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xe2bf02cfu; else y ^= 0x378325efu;
    y -= x >> 7;
    y *= 0x9e4028fdu;
    return y ^ (y >> 16);
}
unsigned f4339(unsigned x)
{
    unsigned y = x * 0x69049da7u + 0x3363e3e7u;
    y ^= y >> 6;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x3ca29b95u; else y ^= 0x451b863du;
    y -= x >> 5;
    y *= 0x1fccee33u;
    return y ^ (y >> 16);
}
unsigned f4340(unsigned x)
{
    unsigned y = x * 0x3e5dc92du + 0xe5423ff5u;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x7930118bu; else y ^= 0xd98bb3fbu;
    y -= x >> 6;
    y *= 0x20744c19u;
    return y ^ (y >> 16);
}
unsigned f4341(unsigned x)
{
    unsigned y = x * 0x05b947e3u + 0xde96a773u;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x631c8631u; else y ^= 0xdd27f2a9u;
    y -= x >> 1;
    y *= 0xeda8002fu;
    return y ^ (y >> 16);
}
unsigned f4342(unsigned x)
{
    unsigned y = x * 0x141eeb49u + 0x3e8a4de1u;
    y ^= y >> 12;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x21a3e707u; else y ^= 0x77d161c7u;
    y -= x >> 2;
    y *= 0xf6db73f5u;
    return y ^ (y >> 16);
}
unsigned f4343(unsigned x)
{
    unsigned y = x * 0x33aad0dfu + 0xf512c2bfu;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x2f0d4d8du; else y ^= 0x9c92dcd5u;
    y -= x >> 4;
    y *= 0x4b8f1cebu;
    return y ^ (y >> 16);
}
unsigned f4344(unsigned x)
{
    unsigned y = x * 0x9a3dc225u + 0xc94ad18du;
    y ^= y >> 14;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x60c25f43u; else y ^= 0xdad4db53u;
    y -= x >> 4;
    y *= 0xbca6dc91u;
    return y ^ (y >> 16);
}
unsigned f4345(unsigned x)
{
    unsigned y = x * 0x3120949bu + 0xe14261cbu;
    y ^= y >> 11;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x5111ada9u; else y ^= 0xdf6050c1u;
    y -= x >> 1;
    y *= 0xeae36067u;
    return y ^ (y >> 16);
}
unsigned f4346(unsigned x)
{
    unsigned y = x * 0x68b289c1u + 0x447d56f9u;
    y ^= y >> 13;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xd774163fu; else y ^= 0x0d288c9fu;
    y -= x >> 4;
    y *= 0x171681edu;
    return y ^ (y >> 16);
}
unsigned f4347(unsigned x)
{
    unsigned y = x * 0x07faaf17u + 0xc8197097u;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x5eed2285u; else y ^= 0xe1941a6du;
    y -= x >> 3;
    y *= 0x496aa6a3u;
    return y ^ (y >> 16);
}
unsigned f4348(unsigned x)
{
    unsigned y = x * 0x22b43e1du + 0xd7532a25u;
    y ^= y >> 15;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x02de67fbu; else y ^= 0xe1bca1abu;
    y -= x >> 7;
    y *= 0x0bd52009u;
    return y ^ (y >> 16);
}
unsigned f4349(unsigned x)
{
    unsigned y = x * 0xd12dfc53u + 0x0ce19b23u;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x1965e821u; else y ^= 0x85ddc5d9u;
    y -= x >> 2;
    y *= 0xb08b8b9fu;
    return y ^ (y >> 16);
}
unsigned f4350(unsigned x)
{
    unsigned y = x * 0x1c149b39u + 0x81615711u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x671f7077u; else y ^= 0x6deb0677u;
    y -= x >> 3;
    y *= 0xa01432e5u;
    return y ^ (y >> 16);
}
unsigned f4351(unsigned x)
{
    unsigned y = x * 0xfb00184fu + 0x80c64d6fu;
    y ^= y >> 5;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x52e0fa7du; else y ^= 0x0e049f05u;
    y -= x >> 1;
    y *= 0xa3496b5bu;
    return y ^ (y >> 16);
}
unsigned f4352(unsigned x)
{
    unsigned y = x * 0xf75c1d15u + 0xf48ca9bdu;
    y ^= y >> 14;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x40ca0bb3u; else y ^= 0x63436703u;
    y -= x >> 3;
    y *= 0x3c67f681u;
    return y ^ (y >> 16);
}
unsigned f4353(unsigned x)
{
    unsigned y = x * 0x2e035f0bu + 0xaa20b37bu;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x72be1599u; else y ^= 0x1113b1f1u;
    y -= x >> 5;
    y *= 0x170061d7u;
    return y ^ (y >> 16);
}
unsigned f4354(unsigned x)
{
    unsigned y = x * 0xb8a5ffb1u + 0xa4b5ae29u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x9921d5afu; else y ^= 0xf5172f4fu;
    y -= x >> 2;
    y *= 0x116366ddu;
    return y ^ (y >> 16);
}
unsigned f4355(unsigned x)
{
    unsigned y = x * 0x2cd2ec87u + 0x4f83b947u;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x5173b575u; else y ^= 0xbb45ca9du;
    y -= x >> 4;
    y *= 0x92e14b13u;
    return y ^ (y >> 16);
}
unsigned f4356(unsigned x)
{
    unsigned y = x * 0x893c3f0du + 0x9924b055u;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x59172a6bu; else y ^= 0xb5c58b5bu;
    y -= x >> 4;
    y *= 0x78f43ff9u;
    return y ^ (y >> 16);
}
unsigned f4357(unsigned x)
{
    unsigned y = x * 0xca8e9cc3u + 0x32880ad3u;
    y ^= y >> 12;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xe96b1611u; else y ^= 0x23b17509u;
    y -= x >> 5;
    y *= 0x122dc30fu;
    return y ^ (y >> 16);
}
unsigned f4358(unsigned x)
{
    unsigned y = x * 0x27f39729u + 0x4bb5bc41u;
    y ^= y >> 8;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xb70325e7u; else y ^= 0x97c76727u;
    y -= x >> 3;
    y *= 0x107efdd5u;
    return y ^ (y >> 16);
}
unsigned f4359(unsigned x)
{
    unsigned y = x * 0xd4170bbfu + 0xa658141fu;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x189c336du; else y ^= 0x43b4fd35u;
    y -= x >> 2;
    y *= 0x453425cbu;
    return y ^ (y >> 16);
}
unsigned f4360(unsigned x)
{
    unsigned y = x * 0xc2478405u + 0xa1c49dedu;
    y ^= y >> 10;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x1b23a423u; else y ^= 0xfe7b6eb3u;
    y -= x >> 3;
    y *= 0x07badc71u;
    return y ^ (y >> 16);
}
unsigned f4361(unsigned x)
{
    unsigned y = x * 0x8809957bu + 0x6dfc012bu;
    y ^= y >> 3;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x6ee9c989u; else y ^= 0xdc226f21u;
    y -= x >> 6;
    y *= 0x8d0b8f47u;
    return y ^ (y >> 16);
}
unsigned f4362(unsigned x)
{
    unsigned y = x * 0xb23641a1u + 0xcad8e159u;
    y ^= y >> 14;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x56d7411fu; else y ^= 0x8ab20dffu;
    y -= x >> 4;
    y *= 0xe04dd7cdu;
    return y ^ (y >> 16);
}
unsigned f4363(unsigned x)
{
    unsigned y = x * 0xf97c55f7u + 0x0e65bdf7u;
    y ^= y >> 10;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xc53d5465u; else y ^= 0x542b96cdu;
    y -= x >> 1;
    y *= 0xce0fdb83u;
    return y ^ (y >> 16);
}
unsigned f4364(unsigned x)
{
    unsigned y = x * 0x5cdccbfdu + 0x9111d285u;
    y ^= y >> 3;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xca9958dbu; else y ^= 0x0ef9710bu;
    y -= x >> 2;
    y *= 0x9a28abe9u;
    return y ^ (y >> 16);
}
unsigned f4365(unsigned x)
{
    unsigned y = x * 0x797a2933u + 0x803cf683u;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x19631001u; else y ^= 0x5e0e0039u;
    y -= x >> 2;
    y *= 0xf51da67fu;
    return y ^ (y >> 16);
}
unsigned f4366(unsigned x)
{
    unsigned y = x * 0x2dd2df19u + 0x67527d71u;
    y ^= y >> 11;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xd6be0757u; else y ^= 0xd7a983d7u;
    y -= x >> 2;
    y *= 0x08a2d4c5u;
    return y ^ (y >> 16);
}
unsigned f4367(unsigned x)
{
    unsigned y = x * 0xe33eab2fu + 0xed6b16cfu;
    y ^= y >> 4;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xeaa5f85du; else y ^= 0xed7ef765u;
    y -= x >> 3;
    y *= 0xcb8e4c3bu;
    return y ^ (y >> 16);
}
unsigned f4368(unsigned x)
{
    unsigned y = x * 0x6b46f6f5u + 0x412dae1du;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xb2ee2893u; else y ^= 0x32aff263u;
    y -= x >> 3;
    y *= 0xcc568e61u;
    return y ^ (y >> 16);
}
unsigned f4369(unsigned x)
{
    unsigned y = x * 0x673237ebu + 0xe6674adbu;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x132bc979u; else y ^= 0xcbd78851u;
    y -= x >> 1;
    y *= 0x75f3e8b7u;
    return y ^ (y >> 16);
}
unsigned f4370(unsigned x)
{
    unsigned y = x * 0x5eda4f91u + 0x0091f089u;
    y ^= y >> 3;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x8863588fu; else y ^= 0xe31c28afu;
    y -= x >> 6;
    y *= 0x2dbcd4bdu;
    return y ^ (y >> 16);
}
unsigned f4371(unsigned x)
{
    unsigned y = x * 0x30a5eb67u + 0x3b427ea7u;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xda10ff55u; else y ^= 0xd6007efdu;
    y -= x >> 1;
    y *= 0xb99557f3u;
    return y ^ (y >> 16);
}
unsigned f4372(unsigned x)
{
    unsigned y = x * 0x0f3ce4edu + 0x053590b5u;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x6ae3f34bu; else y ^= 0xec6b52bbu;
    y -= x >> 3;
    y *= 0xd48963d9u;
    return y ^ (y >> 16);
}
unsigned f4373(unsigned x)
{
    unsigned y = x * 0x024fa1a3u + 0x64735e33u;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xba44d5f1u; else y ^= 0xb01e6769u;
    y -= x >> 7;
    y *= 0xe4aa35efu;
    return y ^ (y >> 16);
}
unsigned f4374(unsigned x)
{
    unsigned y = x * 0x86897309u + 0x29c29aa1u;
    y ^= y >> 14;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x8c7f14c7u; else y ^= 0xe1945c87u;
    y -= x >> 5;
    y *= 0x17c6b7b5u;
    return y ^ (y >> 16);
}
unsigned f4375(unsigned x)
{
    unsigned y = x * 0xa585f69fu + 0x2762557fu;
    y ^= y >> 7;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x1a25494du; else y ^= 0x7afd8d95u;
    y -= x >> 1;
    y *= 0xf556deabu;
    return y ^ (y >> 16);
}
unsigned f4376(unsigned x)
{
    unsigned y = x * 0x616175e5u + 0x3ac2da4du;
    y ^= y >> 15;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xc8089903u; else y ^= 0xa3d3f213u;
    y -= x >> 1;
    y *= 0x62b20c51u;
    return y ^ (y >> 16);
}
unsigned f4377(unsigned x)
{
    unsigned y = x * 0xc83c465bu + 0xe2b5908bu;
    y ^= y >> 9;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xefdb1569u; else y ^= 0xd73dfd81u;
    y -= x >> 3;
    y *= 0x5b686e27u;
    return y ^ (y >> 16);
}
unsigned f4378(unsigned x)
{
    unsigned y = x * 0x22c92981u + 0xb34bdbb9u;
    y ^= y >> 4;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x5e551bffu; else y ^= 0x3d387f5fu;
    y -= x >> 3;
    y *= 0xea575dadu;
    return y ^ (y >> 16);
}
unsigned f4379(unsigned x)
{
    unsigned y = x * 0xa5beacd7u + 0xae5cfb57u;
    y ^= y >> 14;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x0e75b645u; else y ^= 0x423f832du;
    y -= x >> 1;
    y *= 0x70d0c063u;
    return y ^ (y >> 16);
}
unsigned f4380(unsigned x)
{
    unsigned y = x * 0x88c389ddu + 0x4b6aeae5u;
    y ^= y >> 11;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x8235f9bbu; else y ^= 0x42ee306bu;
    y -= x >> 2;
    y *= 0xafed67c9u;
    return y ^ (y >> 16);
}
unsigned f4381(unsigned x)
{
    unsigned y = x * 0x962e0613u + 0x3b5e41e3u;
    y ^= y >> 10;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x97c767e1u; else y ^= 0x98cdaa99u;
    y -= x >> 2;
    y *= 0x84e2715fu;
    return y ^ (y >> 16);
}
unsigned f4382(unsigned x)
{
    unsigned y = x * 0xddae52f9u + 0xa45113d1u;
    y ^= y >> 15;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x0f354e37u; else y ^= 0xeb4af137u;
    y -= x >> 3;
    y *= 0x8bf1a6a5u;
    return y ^ (y >> 16);
}
unsigned f4383(unsigned x)
{
    unsigned y = x * 0x60bbee0fu + 0x1f60d02fu;
    y ^= y >> 8;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xcf01263du; else y ^= 0x4b8bbfc5u;
    y -= x >> 6;
    y *= 0x164cdd1bu;
    return y ^ (y >> 16);
}
unsigned f4384(unsigned x)
{
    unsigned y = x * 0x025e00d5u + 0x1e3f227du;
    y ^= y >> 10;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x8711f573u; else y ^= 0xc39a6dc3u;
    y -= x >> 5;
    y *= 0xbe045641u;
    return y ^ (y >> 16);
}
unsigned f4385(unsigned x)
{
    unsigned y = x * 0xeca6c0cbu + 0xf7f9d23bu;
    y ^= y >> 7;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x480ead59u; else y ^= 0x9120ceb1u;
    y -= x >> 6;
    y *= 0x97d81f97u;
    return y ^ (y >> 16);
}
unsigned f4386(unsigned x)
{
    unsigned y = x * 0xacf9cf71u + 0xa431a2e9u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x31fb8b6fu; else y ^= 0xb1aa120fu;
    y -= x >> 4;
    y *= 0x3d84729du;
    return y ^ (y >> 16);
}
unsigned f4387(unsigned x)
{
    unsigned y = x * 0xacf59a47u + 0x91b83407u;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x2fb27935u; else y ^= 0xa223a35du;
    y -= x >> 6;
    y *= 0xdbe114d3u;
    return y ^ (y >> 16);
}
unsigned f4388(unsigned x)
{
    unsigned y = x * 0x1897bacdu + 0xf94ce115u;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xfd8e6c2bu; else y ^= 0xad150a1bu;
    y -= x >> 1;
    y *= 0xc6ebb7b9u;
    return y ^ (y >> 16);
}
unsigned f4389(unsigned x)
{
    unsigned y = x * 0xe2f45683u + 0xfef0a193u;
    y ^= y >> 9;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x2861c5d1u; else y ^= 0xcac6c9c9u;
    y -= x >> 1;
    y *= 0x029558cfu;
    return y ^ (y >> 16);
}
unsigned f4390(unsigned x)
{
    unsigned y = x * 0x21987ee9u + 0xd408e901u;
    y ^= y >> 8;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x768fb3a7u; else y ^= 0x5c5041e7u;
    y -= x >> 5;
    y *= 0x61eaa195u;
    return y ^ (y >> 16);
}
unsigned f4391(unsigned x)
{
    unsigned y = x * 0x936f917fu + 0x4a4986dfu;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0xf7e08f2du; else y ^= 0xde448df5u;
    y -= x >> 2;
    y *= 0x86ef478bu;
    return y ^ (y >> 16);
}
unsigned f4392(unsigned x)
{
    unsigned y = x * 0x8ac397c5u + 0xd31d86adu;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xf9693de3u; else y ^= 0x81766573u;
    y -= x >> 1;
    y *= 0xdc446c31u;
    return y ^ (y >> 16);
}
unsigned f4393(unsigned x)
{
    unsigned y = x * 0xcab0a73bu + 0x31070febu;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x019d9149u; else y ^= 0x580afbe1u;
    y -= x >> 7;
    y *= 0xc671fd07u;
    return y ^ (y >> 16);
}
unsigned f4394(unsigned x)
{
    unsigned y = x * 0xe7234161u + 0x182e4619u;
    y ^= y >> 15;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xf565a6dfu; else y ^= 0xe2d3e0bfu;
    y -= x >> 4;
    y *= 0x756b138du;
    return y ^ (y >> 16);
}
unsigned f4395(unsigned x)
{
    unsigned y = x * 0x8b39b3b7u + 0x111728b7u;
    y ^= y >> 13;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x49ce4825u; else y ^= 0x36a7df8du;
    y -= x >> 4;
    y *= 0x1fa55543u;
    return y ^ (y >> 16);
}
unsigned f4396(unsigned x)
{
    unsigned y = x * 0x64a077bdu + 0x14367345u;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xdeac4a9bu; else y ^= 0x1b32dfcbu;
    y -= x >> 4;
    y *= 0xb6db53a9u;
    return y ^ (y >> 16);
}
unsigned f4397(unsigned x)
{
    unsigned y = x * 0x834192f3u + 0xf6dd7d43u;
    y ^= y >> 9;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x7d4aefc1u; else y ^= 0x5c74c4f9u;
    y -= x >> 7;
    y *= 0x8351ec3fu;
    return y ^ (y >> 16);
}
unsigned f4398(unsigned x)
{
    unsigned y = x * 0x735ef6d9u + 0xd1b51a31u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x2afd4517u; else y ^= 0x7de74e97u;
    y -= x >> 7;
    y *= 0x3538a885u;
    return y ^ (y >> 16);
}
unsigned f4399(unsigned x)
{
    unsigned y = x * 0x64efe0efu + 0x76bf798fu;
    y ^= y >> 13;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x3a2a841du; else y ^= 0x0202f825u;
    y -= x >> 1;
    y *= 0x147d1dfbu;
    return y ^ (y >> 16);
}
unsigned f4400(unsigned x)
{
    unsigned y = x * 0x05d93ab5u + 0xc89906ddu;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x752d7253u; else y ^= 0xfa9ad923u;
    y -= x >> 3;
    y *= 0xb6294e21u;
    return y ^ (y >> 16);
}
unsigned f4401(unsigned x)
{
    unsigned y = x * 0x7d58f9abu + 0xbe70499bu;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x951ec139u; else y ^= 0x86478511u;
    y -= x >> 5;
    y *= 0x33250677u;
    return y ^ (y >> 16);
}
unsigned f4402(unsigned x)
{
    unsigned y = x * 0xe5bc7f51u + 0x07ecc549u;
    y ^= y >> 7;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xa3626e4fu; else y ^= 0xacd8eb6fu;
    y -= x >> 4;
    y *= 0xf6f2407du;
    return y ^ (y >> 16);
}
unsigned f4403(unsigned x)
{
    unsigned y = x * 0xe639f927u + 0x09fcd967u;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x97902315u; else y ^= 0xa88737bdu;
    y -= x >> 6;
    y *= 0x0dbc81b3u;
    return y ^ (y >> 16);
}
unsigned f4404(unsigned x)
{
    unsigned y = x * 0x5984c0adu + 0x4142a175u;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xac0e950bu; else y ^= 0x835ab17bu;
    y -= x >> 1;
    y *= 0x0fd33b99u;
    return y ^ (y >> 16);
}
unsigned f4405(unsigned x)
{
    unsigned y = x * 0x6e74bb63u + 0x6897d4f3u;
    y ^= y >> 5;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x3279e5b1u; else y ^= 0xf8029c29u;
    y -= x >> 6;
    y *= 0x95672bafu;
    return y ^ (y >> 16);
}
unsigned f4406(unsigned x)
{
    unsigned y = x * 0x16d8bac9u + 0x01e0a761u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x55ad0287u; else y ^= 0x2b131747u;
    y -= x >> 4;
    y *= 0x3022bb75u;
    return y ^ (y >> 16);
}
unsigned f4407(unsigned x)
{
    unsigned y = x * 0x154bdc5fu + 0x7d25a83fu;
    y ^= y >> 15;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xe206050du; else y ^= 0x0561fe55u;
    y -= x >> 3;
    y *= 0x70f5606bu;
    return y ^ (y >> 16);
}
unsigned f4408(unsigned x)
{
    unsigned y = x * 0x3da5e9a5u + 0x25aca30du;
    y ^= y >> 13;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x0d3d92c3u; else y ^= 0x29fac8d3u;
    y -= x >> 5;
    y *= 0x2f29fc11u;
    return y ^ (y >> 16);
}
unsigned f4409(unsigned x)
{
    unsigned y = x * 0xb45eb81bu + 0xa6887f4bu;
    y ^= y >> 5;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xfde93d29u; else y ^= 0xa1e16a41u;
    y -= x >> 7;
    y *= 0x4aa03be7u;
    return y ^ (y >> 16);
}
unsigned f4410(unsigned x)
{
    unsigned y = x * 0xd7fc8941u + 0x4fd82079u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xaf80e1bfu; else y ^= 0xd59c321fu;
    y -= x >> 4;
    y *= 0x2dc0f96du;
    return y ^ (y >> 16);
}
unsigned f4411(unsigned x)
{
    unsigned y = x * 0x34656a97u + 0xbbac4617u;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x727f0a05u; else y ^= 0x383cabedu;
    y -= x >> 4;
    y *= 0x94859a23u;
    return y ^ (y >> 16);
}
unsigned f4412(unsigned x)
{
    unsigned y = x * 0x1aab959du + 0xf54c6ba5u;
    y ^= y >> 4;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xe0f44b7bu; else y ^= 0x915f7f2bu;
    y -= x >> 1;
    y *= 0x44aa6f89u;
    return y ^ (y >> 16);
}
unsigned f4413(unsigned x)
{
    unsigned y = x * 0x68accfd3u + 0x4752a8a3u;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x5ea5a7a1u; else y ^= 0x0b5b4f59u;
    y -= x >> 5;
    y *= 0x9fe4171fu;
    return y ^ (y >> 16);
}
unsigned f4414(unsigned x)
{
    unsigned y = x * 0x629ccab9u + 0x44d69091u;
    y ^= y >> 15;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x508debf7u; else y ^= 0x80969bf7u;
    y -= x >> 2;
    y *= 0xfbafda65u;
    return y ^ (y >> 16);
}
unsigned f4415(unsigned x)
{
    unsigned y = x * 0x6d5283cfu + 0xef9f12efu;
    y ^= y >> 7;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xd25a11fdu; else y ^= 0xe6bca085u;
    y -= x >> 2;
    y *= 0xa3170edbu;
    return y ^ (y >> 16);
}
unsigned f4416(unsigned x)
{
    unsigned y = x * 0xaaf0a495u + 0xf9135b3du;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x01389f33u; else y ^= 0x98493483u;
    y -= x >> 3;
    y *= 0x057d7601u;
    return y ^ (y >> 16);
}
unsigned f4417(unsigned x)
{
    unsigned y = x * 0x2440e28bu + 0x7562b0fbu;
    y ^= y >> 11;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xaa140519u; else y ^= 0x8ca3ab71u;
    y -= x >> 1;
    y *= 0x0a529d57u;
    return y ^ (y >> 16);
}
unsigned f4418(unsigned x)
{
    unsigned y = x * 0xf7da5f31u + 0xe01b57a9u;
    y ^= y >> 14;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x7610012fu; else y ^= 0xbcc0b4cfu;
    y -= x >> 6;
    y *= 0x7c3e3e5du;
    return y ^ (y >> 16);
}
unsigned f4419(unsigned x)
{
    unsigned y = x * 0x2ceb0807u + 0x77286ec7u;
    y ^= y >> 6;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x42e1fcf5u; else y ^= 0xee033c1du;
    y -= x >> 6;
    y *= 0x2f1f9e93u;
    return y ^ (y >> 16);
}
unsigned f4420(unsigned x)
{
    unsigned y = x * 0xf23bf68du + 0xa4eed1d5u;
    y ^= y >> 8;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x5d5c6debu; else y ^= 0x56d448dbu;
    y -= x >> 7;
    y *= 0x9af7ef79u;
    return y ^ (y >> 16);
}
unsigned f4421(unsigned x)
{
    unsigned y = x * 0x72c8d043u + 0xe400f853u;
    y ^= y >> 7;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x83453591u; else y ^= 0xf829de89u;
    y -= x >> 4;
    y *= 0x5297ae8fu;
    return y ^ (y >> 16);
}
unsigned f4422(unsigned x)
{
    unsigned y = x * 0xb00226a9u + 0x26a1d5c1u;
    y ^= y >> 3;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x164f0167u; else y ^= 0x8cf4dca7u;
    y -= x >> 2;
    y *= 0xafa70555u;
    return y ^ (y >> 16);
}
unsigned f4423(unsigned x)
{
    unsigned y = x * 0x2e92d73fu + 0xca0eb99fu;
    y ^= y >> 3;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x74cdaaedu; else y ^= 0x842ddeb5u;
    y -= x >> 3;
    y *= 0x7661294bu;
    return y ^ (y >> 16);
}
unsigned f4424(unsigned x)
{
    unsigned y = x * 0x65406b85u + 0x69482f6du;
    y ^= y >> 10;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x2d7d97a3u; else y ^= 0x0bf91c33u;
    y -= x >> 4;
    y *= 0xc21abbf1u;
    return y ^ (y >> 16);
}
unsigned f4425(unsigned x)
{
    unsigned y = x * 0xf63e78fbu + 0xecd1deabu;
    y ^= y >> 11;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x6a761909u; else y ^= 0xb41948a1u;
    y -= x >> 5;
    y *= 0x706b2ac7u;
    return y ^ (y >> 16);
}
unsigned f4426(unsigned x)
{
    unsigned y = x * 0x7a0d0121u + 0xeca16ad9u;
    y ^= y >> 7;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xac1ecc9fu; else y ^= 0x0ba9737fu;
    y -= x >> 7;
    y *= 0x2b910f4du;
    return y ^ (y >> 16);
}
unsigned f4427(unsigned x)
{
    unsigned y = x * 0x37b9d177u + 0x4f345377u;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x6fbffbe5u; else y ^= 0xc9d5e84du;
    y -= x >> 5;
    y *= 0x55698f03u;
    return y ^ (y >> 16);
}
unsigned f4428(unsigned x)
{
    unsigned y = x * 0x411ce37du + 0xf484d405u;
    y ^= y >> 4;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xd605fc5bu; else y ^= 0xfb0c0e8bu;
    y -= x >> 3;
    y *= 0x1b12bb69u;
    return y ^ (y >> 16);
}
unsigned f4429(unsigned x)
{
    unsigned y = x * 0x3a67bcb3u + 0x9d55c403u;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x7c8f8f81u; else y ^= 0x43d949b9u;
    y -= x >> 2;
    y *= 0x1610f1ffu;
    return y ^ (y >> 16);
}
unsigned f4430(unsigned x)
{
    unsigned y = x * 0x4b1fce99u + 0x0f0d76f1u;
    y ^= y >> 9;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xb25f42d7u; else y ^= 0x0070d957u;
    y -= x >> 6;
    y *= 0xc28f3c45u;
    return y ^ (y >> 16);
}
unsigned f4431(unsigned x)
{
    unsigned y = x * 0x835bd6afu + 0x22179c4fu;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xa9c7cfddu; else y ^= 0xcb90b8e5u;
    y -= x >> 7;
    y *= 0xeb12afbbu;
    return y ^ (y >> 16);
}
unsigned f4432(unsigned x)
{
    unsigned y = x * 0x12dc3e75u + 0xe4861f9du;
    y ^= y >> 10;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x7b2b7c13u; else y ^= 0x393d7fe3u;
    y -= x >> 7;
    y *= 0xa8b8cde1u;
    return y ^ (y >> 16);
}
unsigned f4433(unsigned x)
{
    unsigned y = x * 0x38567b6bu + 0xb469085bu;
    y ^= y >> 13;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x62a678f9u; else y ^= 0x418d41d1u;
    y -= x >> 2;
    y *= 0xebd8e437u;
    return y ^ (y >> 16);
}
unsigned f4434(unsigned x)
{
    unsigned y = x * 0x7e0b6f11u + 0x1d155a09u;
    y ^= y >> 14;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xcf7c440fu; else y ^= 0x65796e2fu;
    y -= x >> 7;
    y *= 0x5ba06c3du;
    return y ^ (y >> 16);
}
unsigned f4435(unsigned x)
{
    unsigned y = x * 0xdd80c6e7u + 0xc852f427u;
    y ^= y >> 4;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x4ee006d5u; else y ^= 0xf36fb07du;
    y -= x >> 1;
    y *= 0xec026b73u;
    return y ^ (y >> 16);
}
unsigned f4436(unsigned x)
{
    unsigned y = x * 0x6ef55c6du + 0xe8297235u;
    y ^= y >> 12;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x446ff6cbu; else y ^= 0x6b19d03bu;
    y -= x >> 7;
    y *= 0x8011d359u;
    return y ^ (y >> 16);
}
unsigned f4437(unsigned x)
{
    unsigned y = x * 0x89e89523u + 0x8fc40bb3u;
    y ^= y >> 12;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x717bb571u; else y ^= 0xc79490e9u;
    y -= x >> 4;
    y *= 0x7b9ee16fu;
    return y ^ (y >> 16);
}
unsigned f4438(unsigned x)
{
    unsigned y = x * 0x62ccc289u + 0x71a47421u;
    y ^= y >> 11;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xb0edb047u; else y ^= 0xdd0d9207u;
    y -= x >> 7;
    y *= 0xf9af7f35u;
    return y ^ (y >> 16);
}
unsigned f4439(unsigned x)
{
    unsigned y = x * 0x6ebc821fu + 0xd71cbaffu;
    y ^= y >> 12;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xb86f80cdu; else y ^= 0xea802f15u;
    y -= x >> 7;
    y *= 0xa62aa22bu;
    return y ^ (y >> 16);
}
unsigned f4440(unsigned x)
{
    unsigned y = x * 0xd8cb1d65u + 0x50c82bcdu;
    y ^= y >> 8;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x50214c83u; else y ^= 0x72095f93u;
    y -= x >> 6;
    y *= 0xa7ceabd1u;
    return y ^ (y >> 16);
}
unsigned f4441(unsigned x)
{
    unsigned y = x * 0x4d47e9dbu + 0x097b2e0bu;
    y ^= y >> 14;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xf8fc24e9u; else y ^= 0x4a0a9701u;
    y -= x >> 1;
    y *= 0xcc4ac9a7u;
    return y ^ (y >> 16);
}
unsigned f4442(unsigned x)
{
    unsigned y = x * 0xfe0ca901u + 0xbce22539u;
    y ^= y >> 9;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x96b7677fu; else y ^= 0x1713a4dfu;
    y -= x >> 6;
    y *= 0xf313552du;
    return y ^ (y >> 16);
}
unsigned f4443(unsigned x)
{
    unsigned y = x * 0x37aee857u + 0x88c750d7u;
    y ^= y >> 4;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x14c91dc5u; else y ^= 0xea4b94adu;
    y -= x >> 4;
    y *= 0xb44933e3u;
    return y ^ (y >> 16);
}
unsigned f4444(unsigned x)
{
    unsigned y = x * 0xda2c615du + 0x13b7ac65u;
    y ^= y >> 12;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x56d95d3bu; else y ^= 0x09d08debu;
    y -= x >> 2;
    y *= 0x27cc3749u;
    return y ^ (y >> 16);
}
unsigned f4445(unsigned x)
{
    unsigned y = x * 0xb86a5993u + 0x457ecf63u;
    y ^= y >> 11;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xc3c0a761u; else y ^= 0xe046b419u;
    y -= x >> 5;
    y *= 0xad507cdfu;
    return y ^ (y >> 16);
}
unsigned f4446(unsigned x)
{
    unsigned y = x * 0xf8a00279u + 0xfdb1cd51u;
    y ^= y >> 7;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x8ee949b7u; else y ^= 0x268e06b7u;
    y -= x >> 4;
    y *= 0x590ece25u;
    return y ^ (y >> 16);
}
unsigned f4447(unsigned x)
{
    unsigned y = x * 0x3c83d98fu + 0x424115afu;
    y ^= y >> 6;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x3eabbdbdu; else y ^= 0x7e574145u;
    y -= x >> 7;
    y *= 0x6168009bu;
    return y ^ (y >> 16);
}
unsigned f4448(unsigned x)
{
    unsigned y = x * 0x4ad40855u + 0x3bc953fdu;
    y ^= y >> 3;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xfefe08f3u; else y ^= 0x560fbb43u;
    y -= x >> 5;
    y *= 0x489355c1u;
    return y ^ (y >> 16);
}
unsigned f4449(unsigned x)
{
    unsigned y = x * 0x5c91c44bu + 0x6f1b4fbbu;
    y ^= y >> 5;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xc68e1cd9u; else y ^= 0xfe5c4831u;
    y -= x >> 5;
    y *= 0xb22fdb17u;
    return y ^ (y >> 16);
}
unsigned f4450(unsigned x)
{
    unsigned y = x * 0xbf07aef1u + 0xeb32cc69u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x611f36efu; else y ^= 0xc71b178fu;
    y -= x >> 7;
    y *= 0x8f50ca1du;
    return y ^ (y >> 16);
}
unsigned f4451(unsigned x)
{
    unsigned y = x * 0x607335c7u + 0x08946987u;
    y ^= y >> 4;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xc4c240b5u; else y ^= 0xb5a494ddu;
    y -= x >> 2;
    y *= 0xbc5ce853u;
    return y ^ (y >> 16);
}
unsigned f4452(unsigned x)
{
    unsigned y = x * 0xc7e8f24du + 0xcaca8295u;
    y ^= y >> 14;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xe0412fabu; else y ^= 0x5fc3479bu;
    y -= x >> 6;
    y *= 0x02d8e739u;
    return y ^ (y >> 16);
}
unsigned f4453(unsigned x)
{
    unsigned y = x * 0x19cc0a03u + 0x66790f13u;
    y ^= y >> 9;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xffd56551u; else y ^= 0x9e9ab349u;
    y -= x >> 7;
    y *= 0xddf4c44fu;
    return y ^ (y >> 16);
}
unsigned f4454(unsigned x)
{
    unsigned y = x * 0xd0f08e69u + 0xce408281u;
    y ^= y >> 7;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x2a010f27u; else y ^= 0x92753767u;
    y -= x >> 2;
    y *= 0x13742915u;
    return y ^ (y >> 16);
}
unsigned f4455(unsigned x)
{
    unsigned y = x * 0xf140dcffu + 0xe667ac5fu;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x212386adu; else y ^= 0xc430ef75u;
    y -= x >> 3;
    y *= 0x5b49cb0bu;
    return y ^ (y >> 16);
}
unsigned f4456(unsigned x)
{
    unsigned y = x * 0x5b7dff45u + 0x0b04982du;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x3720b163u; else y ^= 0x82c392f3u;
    y -= x >> 7;
    y *= 0x9efdcbb1u;
    return y ^ (y >> 16);
}
unsigned f4457(unsigned x)
{
    unsigned y = x * 0xc2730abbu + 0x5e1c6d6bu;
    y ^= y >> 5;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x873360c9u; else y ^= 0xdb0d5561u;
    y -= x >> 6;
    y *= 0xfeb71887u;
    return y ^ (y >> 16);
}
unsigned f4458(unsigned x)
{
    unsigned y = x * 0x40b380e1u + 0xcaf24f99u;
    y ^= y >> 10;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xa6c2b25fu; else y ^= 0x25f2c63fu;
    y -= x >> 3;
    y *= 0x747fcb0du;
    return y ^ (y >> 16);
}
unsigned f4459(unsigned x)
{
    unsigned y = x * 0xe2bcaf37u + 0x417d3e37u;
    y ^= y >> 14;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x20d26fa5u; else y ^= 0x1475b10du;
    y -= x >> 4;
    y *= 0xcf1c88c3u;
    return y ^ (y >> 16);
}
unsigned f4460(unsigned x)
{
    unsigned y = x * 0x54120f3du + 0x50bcf4c5u;
    y ^= y >> 5;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x48666e1bu; else y ^= 0xcb44fd4bu;
    y -= x >> 2;
    y *= 0x848ee329u;
    return y ^ (y >> 16);
}
unsigned f4461(unsigned x)
{
    unsigned y = x * 0x6eaca673u + 0x6865cac3u;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xccf0ef41u; else y ^= 0xf6fb8e79u;
    y -= x >> 3;
    y *= 0xb91ab7bfu;
    return y ^ (y >> 16);
}
unsigned f4462(unsigned x)
{
    unsigned y = x * 0x62d56659u + 0x9a1b93b1u;
    y ^= y >> 6;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x30a40097u; else y ^= 0x38062417u;
    y -= x >> 5;
    y *= 0x7a669005u;
    return y ^ (y >> 16);
}
unsigned f4463(unsigned x)
{
    unsigned y = x * 0xba428c6fu + 0x20337f0fu;
    y ^= y >> 13;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x7b3ddb9du; else y ^= 0xc8e839a5u;
    y -= x >> 4;
    y *= 0xc70f017bu;
    return y ^ (y >> 16);
}
unsigned f4464(unsigned x)
{
    unsigned y = x * 0x4c100235u + 0x2bb4f85du;
    y ^= y >> 12;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x74a845d3u; else y ^= 0x4357e6a3u;
    y -= x >> 2;
    y *= 0x39c50da1u;
    return y ^ (y >> 16);
}
unsigned f4465(unsigned x)
{
    unsigned y = x * 0x7feabd2bu + 0xf511871bu;
    y ^= y >> 15;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x0982f0b9u; else y ^= 0xd868be91u;
    y -= x >> 4;
    y *= 0x43cf81f7u;
    return y ^ (y >> 16);
}
unsigned f4466(unsigned x)
{
    unsigned y = x * 0xad871ed1u + 0xb2cbaec9u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x6870d9cfu; else y ^= 0x9dbdb0efu;
    y -= x >> 5;
    y *= 0x7d8757fdu;
    return y ^ (y >> 16);
}
unsigned f4467(unsigned x)
{
    unsigned y = x * 0x2a3a54a7u + 0x5f04cee7u;
    y ^= y >> 5;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x99c0aa95u; else y ^= 0xad79e93du;
    y -= x >> 3;
    y *= 0xe4271533u;
    return y ^ (y >> 16);
}
unsigned f4468(unsigned x)
{
    unsigned y = x * 0x614eb82du + 0x08aa02f5u;
    y ^= y >> 6;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xfbc8188bu; else y ^= 0x3068aefbu;
    y -= x >> 2;
    y *= 0x93052b19u;
    return y ^ (y >> 16);
}
unsigned f4469(unsigned x)
{
    unsigned y = x * 0x546b2ee3u + 0x3eb80273u;
    y ^= y >> 12;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xdd0a4531u; else y ^= 0xf19445a9u;
    y -= x >> 6;
    y *= 0xd311572fu;
    return y ^ (y >> 16);
}
unsigned f4470(unsigned x)
{
    unsigned y = x * 0xc8258a49u + 0xe3ce00e1u;
    y ^= y >> 7;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x92011e07u; else y ^= 0x4043ccc7u;
    y -= x >> 3;
    y *= 0xee2d02f5u;
    return y ^ (y >> 16);
}
unsigned f4471(unsigned x)
{
    unsigned y = x * 0x5d97e7dfu + 0xd6078dbfu;
    y ^= y >> 12;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x8f21bc8du; else y ^= 0x99181fd5u;
    y -= x >> 6;
    y *= 0x3cb6a3ebu;
    return y ^ (y >> 16);
}
unsigned f4472(unsigned x)
{
    unsigned y = x * 0x9c911125u + 0x42d5748du;
    y ^= y >> 3;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x7073c643u; else y ^= 0x40bfb653u;
    y -= x >> 3;
    y *= 0x12601b91u;
    return y ^ (y >> 16);
}
unsigned f4473(unsigned x)
{
    unsigned y = x * 0xaab7db9bu + 0xa84d9ccbu;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x1ed3cca9u; else y ^= 0x9a7983c1u;
    y -= x >> 3;
    y *= 0xb4281767u;
    return y ^ (y >> 16);
}
unsigned f4474(unsigned x)
{
    unsigned y = x * 0xcab988c1u + 0x5d29e9f9u;
    y ^= y >> 4;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x9fb8ad3fu; else y ^= 0x025ed79fu;
    y -= x >> 1;
    y *= 0x0c0e70edu;
    return y ^ (y >> 16);
}
unsigned f4475(unsigned x)
{
    unsigned y = x * 0xf35b2617u + 0x6e6e1b97u;
    y ^= y >> 15;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x3f13f185u; else y ^= 0x3f2c3d6du;
    y -= x >> 5;
    y *= 0x8fdb8da3u;
    return y ^ (y >> 16);
}
unsigned f4476(unsigned x)
{
    unsigned y = x * 0x8905ed1du + 0xa56cad25u;
    y ^= y >> 8;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xdba52efbu; else y ^= 0xa9015cabu;
    y -= x >> 5;
    y *= 0x7712bf09u;
    return y ^ (y >> 16);
}
unsigned f4477(unsigned x)
{
    unsigned y = x * 0xb526a353u + 0x0aa2b623u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xdcd86721u; else y ^= 0xda4fd8d9u;
    y -= x >> 5;
    y *= 0x18e7a29fu;
    return y ^ (y >> 16);
}
unsigned f4478(unsigned x)
{
    unsigned y = x * 0xad77fa39u + 0x29a2ca11u;
    y ^= y >> 13;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xee076777u; else y ^= 0x95f13177u;
    y -= x >> 7;
    y *= 0xcdce81e5u;
    return y ^ (y >> 16);
}
unsigned f4479(unsigned x)
{
    unsigned y = x * 0xaa0fef4fu + 0x2806d86fu;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xb5b6297du; else y ^= 0x711ba205u;
    y -= x >> 2;
    y *= 0x28ffb25bu;
    return y ^ (y >> 16);
}
unsigned f4480(unsigned x)
{
    unsigned y = x * 0xfbc82c15u + 0x5d210cbdu;
    y ^= y >> 5;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x902232b3u; else y ^= 0x31ae0203u;
    y -= x >> 1;
    y *= 0x7d05f581u;
    return y ^ (y >> 16);
}
unsigned f4481(unsigned x)
{
    unsigned y = x * 0xdd59660bu + 0xf1e3ae7bu;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x8b3cf499u; else y ^= 0xa10aa4f1u;
    y -= x >> 6;
    y *= 0x932fd8d7u;
    return y ^ (y >> 16);
}
unsigned f4482(unsigned x)
{
    unsigned y = x * 0xe841beb1u + 0x18380129u;
    y ^= y >> 3;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xaee92cafu; else y ^= 0x41793a4fu;
    y -= x >> 4;
    y *= 0xf87c15ddu;
    return y ^ (y >> 16);
}
unsigned f4483(unsigned x)
{
    unsigned y = x * 0xbb4e2387u + 0x0ebc2447u;
    y ^= y >> 13;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xaf134475u; else y ^= 0xcfc7ad9du;
    y -= x >> 4;
    y *= 0x7358f213u;
    return y ^ (y >> 16);
}
unsigned f4484(unsigned x)
{
    unsigned y = x * 0x0b5eae0du + 0x599ff355u;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xadfcb16bu; else y ^= 0x34a2065bu;
    y -= x >> 6;
    y *= 0xcc4e9ef9u;
    return y ^ (y >> 16);
}
unsigned f4485(unsigned x)
{
    unsigned y = x * 0x37be03c3u + 0xcb18e5d3u;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x63d25511u; else y ^= 0x70d94809u;
    y -= x >> 3;
    y *= 0x406c9a0fu;
    return y ^ (y >> 16);
}
unsigned f4486(unsigned x)
{
    unsigned y = x * 0x4223b629u + 0x15a4ef41u;
    y ^= y >> 8;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x0565dce7u; else y ^= 0x95915227u;
    y -= x >> 3;
    y *= 0x67120cd5u;
    return y ^ (y >> 16);
}
unsigned f4487(unsigned x)
{
    unsigned y = x * 0xe739a2bfu + 0x20145f1fu;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x4ea2226du; else y ^= 0xed0dc035u;
    y -= x >> 7;
    y *= 0x3d692ccbu;
    return y ^ (y >> 16);
}
unsigned f4488(unsigned x)
{
    unsigned y = x * 0x373c5305u + 0x1f12c0edu;
    y ^= y >> 11;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x56128b23u; else y ^= 0x8a95c9b3u;
    y -= x >> 7;
    y *= 0x18ad9b71u;
    return y ^ (y >> 16);
}
unsigned f4489(unsigned x)
{
    unsigned y = x * 0xa70e5c7bu + 0x01a6bc2bu;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xf5956889u; else y ^= 0x77a72221u;
    y -= x >> 5;
    y *= 0xa515c647u;
    return y ^ (y >> 16);
}
unsigned f4490(unsigned x)
{
    unsigned y = x * 0xd0d6c0a1u + 0xf5e0f459u;
    y ^= y >> 7;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xd111581fu; else y ^= 0x126fd8ffu;
    y -= x >> 2;
    y *= 0x81f746cdu;
    return y ^ (y >> 16);
}
unsigned f4491(unsigned x)
{
    unsigned y = x * 0x30024cf7u + 0x20b1e8f7u;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x06c5a365u; else y ^= 0xdd4739cdu;
    y -= x >> 3;
    y *= 0xac7e4283u;
    return y ^ (y >> 16);
}
unsigned f4492(unsigned x)
{
    unsigned y = x * 0xbf3ffafdu + 0x079ed585u;
    y ^= y >> 10;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x8d8d9fdbu; else y ^= 0x689dac0bu;
    y -= x >> 2;
    y *= 0x710fcae9u;
    return y ^ (y >> 16);
}
unsigned f4493(unsigned x)
{
    unsigned y = x * 0xafd05033u + 0x0ccd9183u;
    y ^= y >> 7;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xe42f0f01u; else y ^= 0x189b9339u;
    y -= x >> 5;
    y *= 0x382f3d7fu;
    return y ^ (y >> 16);
}
unsigned f4494(unsigned x)
{
    unsigned y = x * 0x283fbe19u + 0xad9f7071u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x298b7e57u; else y ^= 0xbd672ed7u;
    y -= x >> 5;
    y *= 0xe67ea3c5u;
    return y ^ (y >> 16);
}
unsigned f4495(unsigned x)
{
    unsigned y = x * 0x4564022fu + 0x61d321cfu;
    y ^= y >> 5;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xb04ca75du; else y ^= 0x38c97a65u;
    y -= x >> 6;
    y *= 0xe032133bu;
    return y ^ (y >> 16);
}
unsigned f4496(unsigned x)
{
    unsigned y = x * 0x2b3485f5u + 0xf4e5911du;
    y ^= y >> 10;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xd163cf93u; else y ^= 0x2daa0d63u;
    y -= x >> 4;
    y *= 0xbf0e0d61u;
    return y ^ (y >> 16);
}
unsigned f4497(unsigned x)
{
    unsigned y = x * 0xfbd5beebu + 0x6d29c5dbu;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xd7742879u; else y ^= 0xe599fb51u;
    y -= x >> 6;
    y *= 0x9ec8dfb7u;
    return y ^ (y >> 16);
}
unsigned f4498(unsigned x)
{
    unsigned y = x * 0xb9ef8e91u + 0xfbcfc389u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x8a002f8fu; else y ^= 0xa665b3afu;
    y -= x >> 6;
    y *= 0x3e6703bdu;
    return y ^ (y >> 16);
}
unsigned f4499(unsigned x)
{
    unsigned y = x * 0xa026a267u + 0x76d269a7u;
    y ^= y >> 3;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0xd1f20e55u; else y ^= 0x8d65e1fdu;
    y -= x >> 6;
    y *= 0x45ea7ef3u;
    return y ^ (y >> 16);
}
