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
unsigned f3500(unsigned x)
{
    unsigned y = x * 0x29852ebdu + 0x235a5e45u;
    y ^= y >> 3;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x0491599bu; else y ^= 0xa24c42cbu;
    y -= x >> 7;
    y *= 0x8ad47aa9u;
    return y ^ (y >> 16);
}
unsigned f3501(unsigned x)
{
    unsigned y = x * 0xe0d981f3u + 0xf5604043u;
    y ^= y >> 4;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x8461f6c1u; else y ^= 0xcf64bff9u;
    y -= x >> 1;
    y *= 0xb3f9cb3fu;
    return y ^ (y >> 16);
}
unsigned f3502(unsigned x)
{
    unsigned y = x * 0x776fddd9u + 0x5d497531u;
    y ^= y >> 15;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x2ee20417u; else y ^= 0x927ea197u;
    y -= x >> 1;
    y *= 0x46f0ff85u;
    return y ^ (y >> 16);
}
unsigned f3503(unsigned x)
{
    unsigned y = x * 0x0acd7fefu + 0x968e2c8fu;
    y ^= y >> 14;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x31b6bb1du; else y ^= 0xab786325u;
    y -= x >> 5;
    y *= 0xc415acfbu;
    return y ^ (y >> 16);
}
unsigned f3504(unsigned x)
{
    unsigned y = x * 0x8dd551b5u + 0x47f0d1ddu;
    y ^= y >> 5;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x6f68e153u; else y ^= 0x7bbb1c23u;
    y -= x >> 6;
    y *= 0x574fd521u;
    return y ^ (y >> 16);
}
unsigned f3505(unsigned x)
{
    unsigned y = x * 0x57b348abu + 0x54f5ec9bu;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x75af2839u; else y ^= 0xcd256011u;
    y -= x >> 3;
    y *= 0x5a554577u;
    return y ^ (y >> 16);
}
unsigned f3506(unsigned x)
{
    unsigned y = x * 0x8d12c651u + 0x7b4b0049u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x1a7b8d4fu; else y ^= 0x03fd1e6fu;
    y -= x >> 2;
    y *= 0x8ae5f77du;
    return y ^ (y >> 16);
}
unsigned f3507(unsigned x)
{
    unsigned y = x * 0xe577f827u + 0xd5146c67u;
    y ^= y >> 3;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xf163ba15u; else y ^= 0x29a082bdu;
    y -= x >> 3;
    y *= 0xbc5b70b3u;
    return y ^ (y >> 16);
}
unsigned f3508(unsigned x)
{
    unsigned y = x * 0x995437adu + 0xacda4c75u;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xf3bc640bu; else y ^= 0x176dd47bu;
    y -= x >> 3;
    y *= 0x02a32299u;
    return y ^ (y >> 16);
}
unsigned f3509(unsigned x)
{
    unsigned y = x * 0xc62d6a63u + 0x618c57f3u;
    y ^= y >> 3;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x047facb1u; else y ^= 0x111a5729u;
    y -= x >> 7;
    y *= 0x217bcaafu;
    return y ^ (y >> 16);
}
unsigned f3510(unsigned x)
{
    unsigned y = x * 0xfcf061c9u + 0x58d4c261u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x9dd68187u; else y ^= 0xc3702a47u;
    y -= x >> 3;
    y *= 0x1d8dd275u;
    return y ^ (y >> 16);
}
unsigned f3511(unsigned x)
{
    unsigned y = x * 0x2b463b5fu + 0x9bb21b3fu;
    y ^= y >> 13;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xa0dcfc0du; else y ^= 0xd02b2955u;
    y -= x >> 2;
    y *= 0x55b6af6bu;
    return y ^ (y >> 16);
}
unsigned f3512(unsigned x)
{
    unsigned y = x * 0x5384c0a5u + 0xa5102e0du;
    y ^= y >> 3;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x20f9c1c3u; else y ^= 0x416ccbd3u;
    y -= x >> 7;
    y *= 0x399f4311u;
    return y ^ (y >> 16);
}
unsigned f3513(unsigned x)
{
    unsigned y = x * 0xbf91c71bu + 0x93d7e24bu;
    y ^= y >> 11;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xcae06429u; else y ^= 0x5eff0541u;
    y -= x >> 6;
    y *= 0xb7753ae7u;
    return y ^ (y >> 16);
}
unsigned f3514(unsigned x)
{
    unsigned y = x * 0x39d19041u + 0x49ae1b79u;
    y ^= y >> 13;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x6416c0bfu; else y ^= 0xdd5e251fu;
    y -= x >> 4;
    y *= 0x855f706du;
    return y ^ (y >> 16);
}
unsigned f3515(unsigned x)
{
    unsigned y = x * 0x8bf82997u + 0x75599917u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x82956105u; else y ^= 0x2a41b6edu;
    y -= x >> 7;
    y *= 0xac054923u;
    return y ^ (y >> 16);
}
unsigned f3516(unsigned x)
{
    unsigned y = x * 0xbe55cc9du + 0x0b87d6a5u;
    y ^= y >> 13;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x34dada7bu; else y ^= 0x241c622bu;
    y -= x >> 4;
    y *= 0xde411689u;
    return y ^ (y >> 16);
}
unsigned f3517(unsigned x)
{
    unsigned y = x * 0x82f63ed3u + 0xb268eba3u;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x918a2ea1u; else y ^= 0xc1caca59u;
    y -= x >> 6;
    y *= 0x66d5761fu;
    return y ^ (y >> 16);
}
unsigned f3518(unsigned x)
{
    unsigned y = x * 0x8eab31b9u + 0x145a6b91u;
    y ^= y >> 4;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x3a6c2af7u; else y ^= 0x85696ef7u;
    y -= x >> 5;
    y *= 0x77bdb165u;
    return y ^ (y >> 16);
}
unsigned f3519(unsigned x)
{
    unsigned y = x * 0x8ed9a2cfu + 0x5b9945efu;
    y ^= y >> 8;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x796bc8fdu; else y ^= 0xf9098b85u;
    y -= x >> 2;
    y *= 0x9f711ddbu;
    return y ^ (y >> 16);
}
unsigned f3520(unsigned x)
{
    unsigned y = x * 0x9da23b95u + 0x34b2a63du;
    y ^= y >> 10;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xeee58e33u; else y ^= 0x55bcf783u;
    y -= x >> 6;
    y *= 0xc7317d01u;
    return y ^ (y >> 16);
}
unsigned f3521(unsigned x)
{
    unsigned y = x * 0xbebcb18bu + 0x0f2bd3fbu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x7f61ec19u; else y ^= 0xc5310671u;
    y -= x >> 7;
    y *= 0x923c5c57u;
    return y ^ (y >> 16);
}
unsigned f3522(unsigned x)
{
    unsigned y = x * 0xbe1e2631u + 0xdb9912a9u;
    y ^= y >> 14;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x7b92a02fu; else y ^= 0xdbd067cfu;
    y -= x >> 7;
    y *= 0xf077755du;
    return y ^ (y >> 16);
}
unsigned f3523(unsigned x)
{
    unsigned y = x * 0xee428707u + 0xac1b81c7u;
    y ^= y >> 14;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x902b13f5u; else y ^= 0xe524071du;
    y -= x >> 5;
    y *= 0x67f00d93u;
    return y ^ (y >> 16);
}
unsigned f3524(unsigned x)
{
    unsigned y = x * 0x6eb0ed8du + 0x4ffdfcd5u;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x13ebbcebu; else y ^= 0xd5eaebdbu;
    y -= x >> 6;
    y *= 0xaf455679u;
    return y ^ (y >> 16);
}
unsigned f3525(unsigned x)
{
    unsigned y = x * 0x0412ff43u + 0xb4e8fb53u;
    y ^= y >> 6;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x78f87c91u; else y ^= 0x1f211989u;
    y -= x >> 1;
    y *= 0xdfd5cd8fu;
    return y ^ (y >> 16);
}
unsigned f3526(unsigned x)
{
    unsigned y = x * 0xd1f74da9u + 0x77e570c1u;
    y ^= y >> 12;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x2b520067u; else y ^= 0xa2ed6fa7u;
    y -= x >> 3;
    y *= 0x79479c55u;
    return y ^ (y >> 16);
}
unsigned f3527(unsigned x)
{
    unsigned y = x * 0xa316b63fu + 0x0e26ac9fu;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0xb10a21edu; else y ^= 0xa02e89b5u;
    y -= x >> 7;
    y *= 0xd8c3f84bu;
    return y ^ (y >> 16);
}
unsigned f3528(unsigned x)
{
    unsigned y = x * 0x8fb4c285u + 0x39533a6du;
    y ^= y >> 15;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xa18b46a3u; else y ^= 0xfb1e9f33u;
    y -= x >> 1;
    y *= 0x54fd82f1u;
    return y ^ (y >> 16);
}
unsigned f3529(unsigned x)
{
    unsigned y = x * 0xea7307fbu + 0x84c4c1abu;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xb00ac009u; else y ^= 0xc94663a1u;
    y -= x >> 3;
    y *= 0x14d9a9c7u;
    return y ^ (y >> 16);
}
unsigned f3530(unsigned x)
{
    unsigned y = x * 0x1aaf8821u + 0x40f6e5d9u;
    y ^= y >> 15;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xc1fe2b9fu; else y ^= 0xe4b6e67fu;
    y -= x >> 3;
    y *= 0xa155064du;
    return y ^ (y >> 16);
}
unsigned f3531(unsigned x)
{
    unsigned y = x * 0xa0461077u + 0x481d2677u;
    y ^= y >> 8;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x8d2bd2e5u; else y ^= 0x7642734du;
    y -= x >> 3;
    y *= 0x53fabe03u;
    return y ^ (y >> 16);
}
unsigned f3532(unsigned x)
{
    unsigned y = x * 0x974c9a7du + 0xba97bf05u;
    y ^= y >> 11;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xb1ae0b5bu; else y ^= 0x502c718bu;
    y -= x >> 3;
    y *= 0xca06e269u;
    return y ^ (y >> 16);
}
unsigned f3533(unsigned x)
{
    unsigned y = x * 0xe322abb3u + 0x43bf8703u;
    y ^= y >> 9;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x63019681u; else y ^= 0x8a8844b9u;
    y -= x >> 1;
    y *= 0xa10bd0ffu;
    return y ^ (y >> 16);
}
unsigned f3534(unsigned x)
{
    unsigned y = x * 0x5eebb599u + 0x4740d1f1u;
    y ^= y >> 10;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xa7f701d7u; else y ^= 0x883f2c57u;
    y -= x >> 2;
    y *= 0xa4b29345u;
    return y ^ (y >> 16);
}
unsigned f3535(unsigned x)
{
    unsigned y = x * 0x3e4c75afu + 0x04fd4f4fu;
    y ^= y >> 10;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xb41f06ddu; else y ^= 0x4f7523e5u;
    y -= x >> 1;
    y *= 0x6dee3ebbu;
    return y ^ (y >> 16);
}
unsigned f3536(unsigned x)
{
    unsigned y = x * 0xdc035575u + 0x3d2cea9du;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x0e09eb13u; else y ^= 0x61c4c2e3u;
    y -= x >> 2;
    y *= 0xf2ba54e1u;
    return y ^ (y >> 16);
}
unsigned f3537(unsigned x)
{
    unsigned y = x * 0xbcb3ca6bu + 0x9835ab5bu;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xcc71dff9u; else y ^= 0xf08a1cd1u;
    y -= x >> 7;
    y *= 0xda3c2337u;
    return y ^ (y >> 16);
}
unsigned f3538(unsigned x)
{
    unsigned y = x * 0x3afcb611u + 0xfd729509u;
    y ^= y >> 7;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x6128630fu; else y ^= 0xd734a12fu;
    y -= x >> 1;
    y *= 0x43df233du;
    return y ^ (y >> 16);
}
unsigned f3539(unsigned x)
{
    unsigned y = x * 0x56b1c5e7u + 0x89e18727u;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xdb5e9dd5u; else y ^= 0x2157fb7du;
    y -= x >> 6;
    y *= 0x40c45a73u;
    return y ^ (y >> 16);
}
unsigned f3540(unsigned x)
{
    unsigned y = x * 0x2bcfd36du + 0xeb701d35u;
    y ^= y >> 9;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x73a0c5cbu; else y ^= 0x7bf3f33bu;
    y -= x >> 6;
    y *= 0x359cba59u;
    return y ^ (y >> 16);
}
unsigned f3541(unsigned x)
{
    unsigned y = x * 0xd6844423u + 0xf75f8eb3u;
    y ^= y >> 3;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x429c7c71u; else y ^= 0xb92b4be9u;
    y -= x >> 7;
    y *= 0xe7c6806fu;
    return y ^ (y >> 16);
}
unsigned f3542(unsigned x)
{
    unsigned y = x * 0xb05f6989u + 0x51f78f21u;
    y ^= y >> 4;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x688a2f47u; else y ^= 0xf361a507u;
    y -= x >> 3;
    y *= 0xcb459635u;
    return y ^ (y >> 16);
}
unsigned f3543(unsigned x)
{
    unsigned y = x * 0x0f89e11fu + 0x5b802dffu;
    y ^= y >> 10;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x55d177cdu; else y ^= 0xd0785a15u;
    y -= x >> 2;
    y *= 0x6feef12bu;
    return y ^ (y >> 16);
}
unsigned f3544(unsigned x)
{
    unsigned y = x * 0xb394f465u + 0x423ab6cdu;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x86407b83u; else y ^= 0x57a26293u;
    y -= x >> 6;
    y *= 0x5adef2d1u;
    return y ^ (y >> 16);
}
unsigned f3545(unsigned x)
{
    unsigned y = x * 0x043df8dbu + 0x82d1910bu;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x86ee4be9u; else y ^= 0xac073201u;
    y -= x >> 1;
    y *= 0x5e12c8a7u;
    return y ^ (y >> 16);
}
unsigned f3546(unsigned x)
{
    unsigned y = x * 0xe53cb001u + 0x38772039u;
    y ^= y >> 3;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xbba0467fu; else y ^= 0x3c2c97dfu;
    y -= x >> 7;
    y *= 0x4abccc2du;
    return y ^ (y >> 16);
}
unsigned f3547(unsigned x)
{
    unsigned y = x * 0x56f4a757u + 0xd3aba3d7u;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xbb4a74c5u; else y ^= 0x81df9fadu;
    y -= x >> 2;
    y *= 0xdbabe2e3u;
    return y ^ (y >> 16);
}
unsigned f3548(unsigned x)
{
    unsigned y = x * 0x16a1985du + 0x12621765u;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x7402ec3bu; else y ^= 0xb81470ebu;
    y -= x >> 5;
    y *= 0x9bddde49u;
    return y ^ (y >> 16);
}
unsigned f3549(unsigned x)
{
    unsigned y = x * 0x2156c893u + 0xd5fc1263u;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x45802e61u; else y ^= 0xe3f52f19u;
    y -= x >> 2;
    y *= 0x8a14dbdfu;
    return y ^ (y >> 16);
}
unsigned f3550(unsigned x)
{
    unsigned y = x * 0x13e96979u + 0xa354a851u;
    y ^= y >> 12;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x15fa88b7u; else y ^= 0xa417d9b7u;
    y -= x >> 2;
    y *= 0xfd07a525u;
    return y ^ (y >> 16);
}
unsigned f3551(unsigned x)
{
    unsigned y = x * 0x0e9df88fu + 0xa6d248afu;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xc00874bdu; else y ^= 0x5c932c45u;
    y -= x >> 3;
    y *= 0x04850f9bu;
    return y ^ (y >> 16);
}
unsigned f3552(unsigned x)
{
    unsigned y = x * 0xb6309f55u + 0xf2379efdu;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x48cdf7f3u; else y ^= 0xf86a7e43u;
    y -= x >> 3;
    y *= 0xe2a25cc1u;
    return y ^ (y >> 16);
}
unsigned f3553(unsigned x)
{
    unsigned y = x * 0x5490934bu + 0xc3ab72bbu;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xc49703d9u; else y ^= 0x8888a331u;
    y -= x >> 6;
    y *= 0x6ccc9a17u;
    return y ^ (y >> 16);
}
unsigned f3554(unsigned x)
{
    unsigned y = x * 0xaa6675f1u + 0xed2f8769u;
    y ^= y >> 12;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xdcb4d5efu; else y ^= 0xf641ca8fu;
    y -= x >> 6;
    y *= 0xdf55011du;
    return y ^ (y >> 16);
}
unsigned f3555(unsigned x)
{
    unsigned y = x * 0xe73db4c7u + 0x597e7c87u;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x3c3657b5u; else y ^= 0xbb145fddu;
    y -= x >> 5;
    y *= 0x1ed05753u;
    return y ^ (y >> 16);
}
unsigned f3556(unsigned x)
{
    unsigned y = x * 0x28e8e94du + 0x1f08ad95u;
    y ^= y >> 5;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xf1d37eabu; else y ^= 0x8920ea9bu;
    y -= x >> 4;
    y *= 0x39614e39u;
    return y ^ (y >> 16);
}
unsigned f3557(unsigned x)
{
    unsigned y = x * 0x03793903u + 0x03881213u;
    y ^= y >> 7;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xc423ac51u; else y ^= 0xf790ee49u;
    y -= x >> 2;
    y *= 0x66c5e34fu;
    return y ^ (y >> 16);
}
unsigned f3558(unsigned x)
{
    unsigned y = x * 0x99e0b569u + 0xb2631d81u;
    y ^= y >> 10;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xb9f70e27u; else y ^= 0x0be4ca67u;
    y -= x >> 4;
    y *= 0x78bfc015u;
    return y ^ (y >> 16);
}
unsigned f3559(unsigned x)
{
    unsigned y = x * 0xec17bbffu + 0xa5d69f5fu;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x636afdadu; else y ^= 0xcce09a75u;
    y -= x >> 4;
    y *= 0xd62f9a0bu;
    return y ^ (y >> 16);
}
unsigned f3560(unsigned x)
{
    unsigned y = x * 0xe25d5645u + 0xce9ea32du;
    y ^= y >> 4;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xf1116063u; else y ^= 0x5d9015f3u;
    y -= x >> 6;
    y *= 0x69fb92b1u;
    return y ^ (y >> 16);
}
unsigned f3561(unsigned x)
{
    unsigned y = x * 0x75ea99bbu + 0xcf96506bu;
    y ^= y >> 8;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x8d4307c9u; else y ^= 0x5e997061u;
    y -= x >> 5;
    y *= 0x93989787u;
    return y ^ (y >> 16);
}
unsigned f3562(unsigned x)
{
    unsigned y = x * 0xd63107e1u + 0x1a86ca99u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xe875115fu; else y ^= 0xf1d7393fu;
    y -= x >> 2;
    y *= 0xd1cec20du;
    return y ^ (y >> 16);
}
unsigned f3563(unsigned x)
{
    unsigned y = x * 0xbe7bee37u + 0xd11d1137u;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x2c2946a5u; else y ^= 0xa7f13c0du;
    y -= x >> 2;
    y *= 0xc110b7c3u;
    return y ^ (y >> 16);
}
unsigned f3564(unsigned x)
{
    unsigned y = x * 0x0a8cc63du + 0xf0bedfc5u;
    y ^= y >> 14;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xc0d17d1bu; else y ^= 0x496c604bu;
    y -= x >> 5;
    y *= 0xcd7e0a29u;
    return y ^ (y >> 16);
}
unsigned f3565(unsigned x)
{
    unsigned y = x * 0x298a9573u + 0x71b68dc3u;
    y ^= y >> 7;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x31bdf641u; else y ^= 0xc4698979u;
    y -= x >> 2;
    y *= 0xd56896bfu;
    return y ^ (y >> 16);
}
unsigned f3566(unsigned x)
{
    unsigned y = x * 0x055c4d59u + 0x91edeeb1u;
    y ^= y >> 9;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x2eeebf97u; else y ^= 0xfe0b7717u;
    y -= x >> 4;
    y *= 0x9bf4e705u;
    return y ^ (y >> 16);
}
unsigned f3567(unsigned x)
{
    unsigned y = x * 0x81462b6fu + 0xf130320fu;
    y ^= y >> 11;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xe760129du; else y ^= 0xca3ba4a5u;
    y -= x >> 6;
    y *= 0x842d907bu;
    return y ^ (y >> 16);
}
unsigned f3568(unsigned x)
{
    unsigned y = x * 0x85621935u + 0x60aac35du;
    y ^= y >> 15;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xe729b4d3u; else y ^= 0x4e4629a3u;
    y -= x >> 1;
    y *= 0x4ba194a1u;
    return y ^ (y >> 16);
}
unsigned f3569(unsigned x)
{
    unsigned y = x * 0xd54b0c2bu + 0xc1252a1bu;
    y ^= y >> 15;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xfb8957b9u; else y ^= 0x82849991u;
    y -= x >> 6;
    y *= 0x9065c0f7u;
    return y ^ (y >> 16);
}
unsigned f3570(unsigned x)
{
    unsigned y = x * 0x5f1365d1u + 0xf327e9c9u;
    y ^= y >> 13;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x8baff8cfu; else y ^= 0xd50fe3efu;
    y -= x >> 7;
    y *= 0x89110efdu;
    return y ^ (y >> 16);
}
unsigned f3571(unsigned x)
{
    unsigned y = x * 0x745e53a7u + 0x220a61e7u;
    y ^= y >> 11;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x07ea4195u; else y ^= 0x0b31343du;
    y -= x >> 4;
    y *= 0xa60c0433u;
    return y ^ (y >> 16);
}
unsigned f3572(unsigned x)
{
    unsigned y = x * 0x2a342f2du + 0x869fadf5u;
    y ^= y >> 11;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xb97be78bu; else y ^= 0xd909d1fbu;
    y -= x >> 1;
    y *= 0x8a4b1219u;
    return y ^ (y >> 16);
}
unsigned f3573(unsigned x)
{
    unsigned y = x * 0x1ce9dde3u + 0x8ffa8573u;
    y ^= y >> 9;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x0c460c31u; else y ^= 0x2eaa00a9u;
    y -= x >> 5;
    y *= 0x164bf62fu;
    return y ^ (y >> 16);
}
unsigned f3574(unsigned x)
{
    unsigned y = x * 0xbc333149u + 0x20801be1u;
    y ^= y >> 5;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x90109d07u; else y ^= 0x5f8edfc7u;
    y -= x >> 6;
    y *= 0xd2ee19f5u;
    return y ^ (y >> 16);
}
unsigned f3575(unsigned x)
{
    unsigned y = x * 0x403846dfu + 0xab4200bfu;
    y ^= y >> 9;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x1a0eb38du; else y ^= 0xfd3f4ad5u;
    y -= x >> 1;
    y *= 0x127df2ebu;
    return y ^ (y >> 16);
}
unsigned f3576(unsigned x)
{
    unsigned y = x * 0x2b45e825u + 0x6956ff8du;
    y ^= y >> 12;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xcff5f543u; else y ^= 0xef7fb953u;
    y -= x >> 5;
    y *= 0x4d0b6291u;
    return y ^ (y >> 16);
}
unsigned f3577(unsigned x)
{
    unsigned y = x * 0xf470ea9bu + 0x08aaffcbu;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x2cc0f3a9u; else y ^= 0xf4551ec1u;
    y -= x >> 7;
    y *= 0xc1e31667u;
    return y ^ (y >> 16);
}
unsigned f3578(unsigned x)
{
    unsigned y = x * 0xd6448fc1u + 0x0d7de4f9u;
    y ^= y >> 7;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x6bf48c3fu; else y ^= 0xafceca9fu;
    y -= x >> 7;
    y *= 0xf2c2e7edu;
    return y ^ (y >> 16);
}
unsigned f3579(unsigned x)
{
    unsigned y = x * 0xf153e517u + 0x15896e97u;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xeb004885u; else y ^= 0xbf4f486du;
    y -= x >> 7;
    y *= 0x4e213ca3u;
    return y ^ (y >> 16);
}
unsigned f3580(unsigned x)
{
    unsigned y = x * 0xad46241du + 0x2f861825u;
    y ^= y >> 5;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x2911bdfbu; else y ^= 0x4dcc3fabu;
    y -= x >> 2;
    y *= 0x049f6609u;
    return y ^ (y >> 16);
}
unsigned f3581(unsigned x)
{
    unsigned y = x * 0xb3b61253u + 0xfb86f923u;
    y ^= y >> 9;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xcc72ee21u; else y ^= 0x5e3d53d9u;
    y -= x >> 2;
    y *= 0xc27f019fu;
    return y ^ (y >> 16);
}
unsigned f3582(unsigned x)
{
    unsigned y = x * 0xb6fc6139u + 0x3864a511u;
    y ^= y >> 7;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xa94ba677u; else y ^= 0xd7320477u;
    y -= x >> 1;
    y *= 0x88b258e5u;
    return y ^ (y >> 16);
}
unsigned f3583(unsigned x)
{
    unsigned y = x * 0xa3bd0e4fu + 0x302f0b6fu;
    y ^= y >> 6;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xe05de07du; else y ^= 0x3e468d05u;
    y -= x >> 7;
    y *= 0x59dfc15bu;
    return y ^ (y >> 16);
}
unsigned f3584(unsigned x)
{
    unsigned y = x * 0x8ecfc315u + 0x115e57bdu;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xfd1521b3u; else y ^= 0x73efc503u;
    y -= x >> 4;
    y *= 0x8e6ffc81u;
    return y ^ (y >> 16);
}
unsigned f3585(unsigned x)
{
    unsigned y = x * 0xd9db350bu + 0x1c3ad17bu;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x3100db99u; else y ^= 0x8fd5fff1u;
    y -= x >> 1;
    y *= 0x977f97d7u;
    return y ^ (y >> 16);
}
unsigned f3586(unsigned x)
{
    unsigned y = x * 0x57bb85b1u + 0x93b3bc29u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x9791cbafu; else y ^= 0xabb6ed4fu;
    y -= x >> 3;
    y *= 0x734b4cddu;
    return y ^ (y >> 16);
}
unsigned f3587(unsigned x)
{
    unsigned y = x * 0xde8ba287u + 0x069d3747u;
    y ^= y >> 5;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x7fb25b75u; else y ^= 0xe686789du;
    y -= x >> 5;
    y *= 0x466f6113u;
    return y ^ (y >> 16);
}
unsigned f3588(unsigned x)
{
    unsigned y = x * 0x5fe9a50du + 0xba0d1e55u;
    y ^= y >> 14;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x4192006bu; else y ^= 0xa346a95bu;
    y -= x >> 3;
    y *= 0x241205f9u;
    return y ^ (y >> 16);
}
unsigned f3589(unsigned x)
{
    unsigned y = x * 0x80ce32c3u + 0x2f4ee8d3u;
    y ^= y >> 13;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0xd5bb9c11u; else y ^= 0xeece8309u;
    y -= x >> 2;
    y *= 0x3bd0b90fu;
    return y ^ (y >> 16);
}
unsigned f3590(unsigned x)
{
    unsigned y = x * 0x710edd29u + 0xdfa68a41u;
    y ^= y >> 15;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x674edbe7u; else y ^= 0x7d77e527u;
    y -= x >> 4;
    y *= 0x1708a3d5u;
    return y ^ (y >> 16);
}
unsigned f3591(unsigned x)
{
    unsigned y = x * 0x9f6381bfu + 0xc5da521fu;
    y ^= y >> 15;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x25f4996du; else y ^= 0xc56c6b35u;
    y -= x >> 3;
    y *= 0x77d1fbcbu;
    return y ^ (y >> 16);
}
unsigned f3592(unsigned x)
{
    unsigned y = x * 0x8986aa05u + 0x193bcbedu;
    y ^= y >> 6;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xdce63a23u; else y ^= 0xcc094cb3u;
    y -= x >> 3;
    y *= 0x7ac66271u;
    return y ^ (y >> 16);
}
unsigned f3593(unsigned x)
{
    unsigned y = x * 0x80c8eb7bu + 0x27a79f2bu;
    y ^= y >> 9;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xfb200f89u; else y ^= 0x3c923d21u;
    y -= x >> 6;
    y *= 0x016a4547u;
    return y ^ (y >> 16);
}
unsigned f3594(unsigned x)
{
    unsigned y = x * 0x7a2f47a1u + 0x73b46f59u;
    y ^= y >> 13;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0xf596b71fu; else y ^= 0xbc2b4bffu;
    y -= x >> 4;
    y *= 0xd5d13dcdu;
    return y ^ (y >> 16);
}
unsigned f3595(unsigned x)
{
    unsigned y = x * 0x15f48bf7u + 0x9208bbf7u;
    y ^= y >> 3;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xef077a65u; else y ^= 0x1ad1c4cdu;
    y -= x >> 4;
    y *= 0x98d57183u;
    return y ^ (y >> 16);
}
unsigned f3596(unsigned x)
{
    unsigned y = x * 0xa505b1fdu + 0xa48fc085u;
    y ^= y >> 4;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x89bbaedbu; else y ^= 0x6acc0f0bu;
    y -= x >> 4;
    y *= 0x12f9f1e9u;
    return y ^ (y >> 16);
}
unsigned f3597(unsigned x)
{
    unsigned y = x * 0x43d13f33u + 0x34055483u;
    y ^= y >> 5;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x66571601u; else y ^= 0x1fc88e39u;
    y -= x >> 3;
    y *= 0x1cd01c7fu;
    return y ^ (y >> 16);
}
unsigned f3598(unsigned x)
{
    unsigned y = x * 0xd881a519u + 0x7810cb71u;
    y ^= y >> 15;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x47893d57u; else y ^= 0x8ca381d7u;
    y -= x >> 4;
    y *= 0xb677fac5u;
    return y ^ (y >> 16);
}
unsigned f3599(unsigned x)
{
    unsigned y = x * 0x0f7aa12fu + 0x4be6d4cfu;
    y ^= y >> 11;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xcd39de5du; else y ^= 0x5a8be565u;
    y -= x >> 4;
    y *= 0x3e93a23bu;
    return y ^ (y >> 16);
}
unsigned f3600(unsigned x)
{
    unsigned y = x * 0x03b19cf5u + 0x092a5c1du;
    y ^= y >> 8;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x6a883e93u; else y ^= 0x55ff5063u;
    y -= x >> 5;
    y *= 0xb7c59461u;
    return y ^ (y >> 16);
}
unsigned f3601(unsigned x)
{
    unsigned y = x * 0x49390debu + 0xbc8468dbu;
    y ^= y >> 11;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x50b58f79u; else y ^= 0x1dd4d651u;
    y -= x >> 1;
    y *= 0xe0921eb7u;
    return y ^ (y >> 16);
}
unsigned f3602(unsigned x)
{
    unsigned y = x * 0x3f16d591u + 0x8f2afe89u;
    y ^= y >> 11;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xb5d24e8fu; else y ^= 0x4e4ee6afu;
    y -= x >> 4;
    y *= 0x3c3bbabdu;
    return y ^ (y >> 16);
}
unsigned f3603(unsigned x)
{
    unsigned y = x * 0x123da167u + 0x464efca7u;
    y ^= y >> 3;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xd0c6a555u; else y ^= 0x9dec2cfdu;
    y -= x >> 2;
    y *= 0x3bf26df3u;
    return y ^ (y >> 16);
}
unsigned f3604(unsigned x)
{
    unsigned y = x * 0x66414aedu + 0x4d28feb5u;
    y ^= y >> 7;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x4d0dc94bu; else y ^= 0x7b6f70bbu;
    y -= x >> 3;
    y *= 0x2e6e29d9u;
    return y ^ (y >> 16);
}
unsigned f3605(unsigned x)
{
    unsigned y = x * 0x591e37a3u + 0x501d3c33u;
    y ^= y >> 14;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x873c5bf1u; else y ^= 0x04567569u;
    y -= x >> 2;
    y *= 0xa8cc2befu;
    return y ^ (y >> 16);
}
unsigned f3606(unsigned x)
{
    unsigned y = x * 0x3e2bb909u + 0xef2e68a1u;
    y ^= y >> 7;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xc829cac7u; else y ^= 0x10b7da87u;
    y -= x >> 4;
    y *= 0x6e475db5u;
    return y ^ (y >> 16);
}
unsigned f3607(unsigned x)
{
    unsigned y = x * 0x29116c9fu + 0xebb7937fu;
    y ^= y >> 8;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x9f54af4du; else y ^= 0x853ffb95u;
    y -= x >> 1;
    y *= 0xa523b4abu;
    return y ^ (y >> 16);
}
unsigned f3608(unsigned x)
{
    unsigned y = x * 0xe4579be5u + 0x6125084du;
    y ^= y >> 6;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x9dda2f03u; else y ^= 0x8dc4d013u;
    y -= x >> 6;
    y *= 0x15e49251u;
    return y ^ (y >> 16);
}
unsigned f3609(unsigned x)
{
    unsigned y = x * 0x67ea9c5bu + 0x82242e8bu;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xba185b69u; else y ^= 0xc2a8cb81u;
    y -= x >> 6;
    y *= 0x76a62427u;
    return y ^ (y >> 16);
}
unsigned f3610(unsigned x)
{
    unsigned y = x * 0x02a92f81u + 0xeb8269b9u;
    y ^= y >> 11;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xc0d391ffu; else y ^= 0xf904bd5fu;
    y -= x >> 1;
    y *= 0x0f31c3adu;
    return y ^ (y >> 16);
}
unsigned f3611(unsigned x)
{
    unsigned y = x * 0x5ed5e2d7u + 0x53b2f957u;
    y ^= y >> 8;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x1b76dc45u; else y ^= 0x8950b12du;
    y -= x >> 4;
    y *= 0x83255663u;
    return y ^ (y >> 16);
}
unsigned f3612(unsigned x)
{
    unsigned y = x * 0x04036fddu + 0x21b3d8e5u;
    y ^= y >> 12;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x0bc74fbbu; else y ^= 0xa203ce6bu;
    y -= x >> 5;
    y *= 0xf645adc9u;
    return y ^ (y >> 16);
}
unsigned f3613(unsigned x)
{
    unsigned y = x * 0x29d41c13u + 0xb7c99fe3u;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xfc226de1u; else y ^= 0xb3633899u;
    y -= x >> 6;
    y *= 0x3bd3e75fu;
    return y ^ (y >> 16);
}
unsigned f3614(unsigned x)
{
    unsigned y = x * 0x45a418f9u + 0xee4a61d1u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xd81f8437u; else y ^= 0x9777ef37u;
    y -= x >> 6;
    y *= 0x047dcca5u;
    return y ^ (y >> 16);
}
unsigned f3615(unsigned x)
{
    unsigned y = x * 0xe9f6e40fu + 0xc86f8e2fu;
    y ^= y >> 9;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x3c2c0c3du; else y ^= 0xbce3adc5u;
    y -= x >> 2;
    y *= 0x3741331bu;
    return y ^ (y >> 16);
}
unsigned f3616(unsigned x)
{
    unsigned y = x * 0x013fa6d5u + 0xc8e6d07du;
    y ^= y >> 7;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xdb7b0b73u; else y ^= 0xbd0ccbc3u;
    y -= x >> 4;
    y *= 0x805a5c41u;
    return y ^ (y >> 16);
}
unsigned f3617(unsigned x)
{
    unsigned y = x * 0x565c96cbu + 0xe599f03bu;
    y ^= y >> 8;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x725f7359u; else y ^= 0x55d91cb1u;
    y -= x >> 1;
    y *= 0xd6155597u;
    return y ^ (y >> 16);
}
unsigned f3618(unsigned x)
{
    unsigned y = x * 0x6bdd5571u + 0xe1e5b0e9u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x27e9816fu; else y ^= 0x2cefd00fu;
    y -= x >> 1;
    y *= 0xee1a589du;
    return y ^ (y >> 16);
}
unsigned f3619(unsigned x)
{
    unsigned y = x * 0x07ec5047u + 0x3c37b207u;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x145f1f35u; else y ^= 0xfe3a515du;
    y -= x >> 7;
    y *= 0x8e8d2ad3u;
    return y ^ (y >> 16);
}
unsigned f3620(unsigned x)
{
    unsigned y = x * 0x457320cdu + 0xcfcb4f15u;
    y ^= y >> 10;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xeae7422bu; else y ^= 0x511c281bu;
    y -= x >> 6;
    y *= 0xfd177db9u;
    return y ^ (y >> 16);
}
unsigned f3621(unsigned x)
{
    unsigned y = x * 0x9bd1ec83u + 0x3cfd7f93u;
    y ^= y >> 7;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x33804bd1u; else y ^= 0x7799d7c9u;
    y -= x >> 6;
    y *= 0xbab64ecfu;
    return y ^ (y >> 16);
}
unsigned f3622(unsigned x)
{
    unsigned y = x * 0xd541c4e9u + 0x0a6fb701u;
    y ^= y >> 3;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x471969a7u; else y ^= 0xe066bfe7u;
    y -= x >> 6;
    y *= 0xede24795u;
    return y ^ (y >> 16);
}
unsigned f3623(unsigned x)
{
    unsigned y = x * 0x88ba077fu + 0xaef1c4dfu;
    y ^= y >> 5;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x0a66f52du; else y ^= 0x9891fbf5u;
    y -= x >> 1;
    y *= 0x856b1d8bu;
    return y ^ (y >> 16);
}
unsigned f3624(unsigned x)
{
    unsigned y = x * 0x0ef0bdc5u + 0x3feab4adu;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x64c9d3e3u; else y ^= 0xab4a4373u;
    y -= x >> 6;
    y *= 0xed1df231u;
    return y ^ (y >> 16);
}
unsigned f3625(unsigned x)
{
    unsigned y = x * 0x42cdfd3bu + 0xc9b8adebu;
    y ^= y >> 13;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x5761d749u; else y ^= 0xcdf0c9e1u;
    y -= x >> 4;
    y *= 0x520eb307u;
    return y ^ (y >> 16);
}
unsigned f3626(unsigned x)
{
    unsigned y = x * 0x5c6a4761u + 0x4f3fd419u;
    y ^= y >> 12;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x95231cdfu; else y ^= 0xe4731ebfu;
    y -= x >> 3;
    y *= 0x9f1c798du;
    return y ^ (y >> 16);
}
unsigned f3627(unsigned x)
{
    unsigned y = x * 0x0a6fe9b7u + 0x83a026b7u;
    y ^= y >> 3;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x3f866e25u; else y ^= 0x55a40d8du;
    y -= x >> 4;
    y *= 0xbb08eb43u;
    return y ^ (y >> 16);
}
unsigned f3628(unsigned x)
{
    unsigned y = x * 0x48775dbdu + 0x74ca6145u;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x242ca09bu; else y ^= 0x510b7dcbu;
    y -= x >> 7;
    y *= 0xd83a99a9u;
    return y ^ (y >> 16);
}
unsigned f3629(unsigned x)
{
    unsigned y = x * 0x81b6a8f3u + 0xff6bdb43u;
    y ^= y >> 7;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x368cf5c1u; else y ^= 0xff6552f9u;
    y -= x >> 7;
    y *= 0x0302623fu;
    return y ^ (y >> 16);
}
unsigned f3630(unsigned x)
{
    unsigned y = x * 0x061bbcd9u + 0xf4696831u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x35867b17u; else y ^= 0x8cc74c97u;
    y -= x >> 7;
    y *= 0x3dfbce85u;
    return y ^ (y >> 16);
}
unsigned f3631(unsigned x)
{
    unsigned y = x * 0xe4a9d6efu + 0xc5e1378fu;
    y ^= y >> 6;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x276c6a1du; else y ^= 0xff25e625u;
    y -= x >> 3;
    y *= 0x94e073fbu;
    return y ^ (y >> 16);
}
unsigned f3632(unsigned x)
{
    unsigned y = x * 0x90b1e0b5u + 0x4d6bb4ddu;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xc7e58853u; else y ^= 0x4db03723u;
    y -= x >> 7;
    y *= 0x4ce65421u;
    return y ^ (y >> 16);
}
unsigned f3633(unsigned x)
{
    unsigned y = x * 0x803dcfabu + 0x3713679bu;
    y ^= y >> 8;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xd9b68739u; else y ^= 0x1d3ad311u;
    y -= x >> 3;
    y *= 0xee813c77u;
    return y ^ (y >> 16);
}
unsigned f3634(unsigned x)
{
    unsigned y = x * 0xe0c70551u + 0xc43bd349u;
    y ^= y >> 8;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xbb4f644fu; else y ^= 0x53b1a96fu;
    y -= x >> 1;
    y *= 0xff1f267du;
    return y ^ (y >> 16);
}
unsigned f3635(unsigned x)
{
    unsigned y = x * 0xc40faf27u + 0x5f6f5767u;
    y ^= y >> 13;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x4fb3c915u; else y ^= 0x5048e5bdu;
    y -= x >> 7;
    y *= 0x123797b3u;
    return y ^ (y >> 16);
}
unsigned f3636(unsigned x)
{
    unsigned y = x * 0x71b726adu + 0xcdcc0f75u;
    y ^= y >> 14;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x76166b0bu; else y ^= 0x6fe4cf7bu;
    y -= x >> 7;
    y *= 0x0fc60199u;
    return y ^ (y >> 16);
}
unsigned f3637(unsigned x)
{
    unsigned y = x * 0x0ae15163u + 0x1c87b2f3u;
    y ^= y >> 4;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x993f6bb1u; else y ^= 0x8cf0aa29u;
    y -= x >> 1;
    y *= 0x5b0721afu;
    return y ^ (y >> 16);
}
unsigned f3638(unsigned x)
{
    unsigned y = x * 0x140900c9u + 0xa8c27561u;
    y ^= y >> 15;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x8495b887u; else y ^= 0xcf9c9547u;
    y -= x >> 6;
    y *= 0x97116175u;
    return y ^ (y >> 16);
}
unsigned f3639(unsigned x)
{
    unsigned y = x * 0xf5d5525fu + 0x3da0e63fu;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x57636b0du; else y ^= 0x573a6c55u;
    y -= x >> 7;
    y *= 0x4fa0366bu;
    return y ^ (y >> 16);
}
unsigned f3640(unsigned x)
{
    unsigned y = x * 0xc88a0fa5u + 0x3064d10du;
    y ^= y >> 15;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x4fad28c3u; else y ^= 0x7731a6d3u;
    y -= x >> 7;
    y *= 0x7b2a8211u;
    return y ^ (y >> 16);
}
unsigned f3641(unsigned x)
{
    unsigned y = x * 0xf66b0e1bu + 0x0bfd1d4bu;
    y ^= y >> 10;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xecb48329u; else y ^= 0x61c23841u;
    y -= x >> 1;
    y *= 0xd01bf1e7u;
    return y ^ (y >> 16);
}
unsigned f3642(unsigned x)
{
    unsigned y = x * 0x202a8f41u + 0xb544ae79u;
    y ^= y >> 14;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xc5fd57bfu; else y ^= 0x988e701fu;
    y -= x >> 4;
    y *= 0xf1c95f6du;
    return y ^ (y >> 16);
}
unsigned f3643(unsigned x)
{
    unsigned y = x * 0x633aa097u + 0x66e84417u;
    y ^= y >> 3;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x166e3005u; else y ^= 0x46a3d9edu;
    y -= x >> 7;
    y *= 0xba783023u;
    return y ^ (y >> 16);
}
unsigned f3644(unsigned x)
{
    unsigned y = x * 0x5c997b9du + 0x67ab59a5u;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x93e3a17bu; else y ^= 0x317b1d2bu;
    y -= x >> 4;
    y *= 0x0e90b589u;
    return y ^ (y >> 16);
}
unsigned f3645(unsigned x)
{
    unsigned y = x * 0x3370e5d3u + 0x5f8406a3u;
    y ^= y >> 13;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x6a4eada1u; else y ^= 0x2626dd59u;
    y -= x >> 2;
    y *= 0xe1d38d1fu;
    return y ^ (y >> 16);
}
unsigned f3646(unsigned x)
{
    unsigned y = x * 0x4da090b9u + 0x9fc5de91u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x463621f7u; else y ^= 0x1da999f7u;
    y -= x >> 1;
    y *= 0x1a2a0065u;
    return y ^ (y >> 16);
}
unsigned f3647(unsigned x)
{
    unsigned y = x * 0x3d0b79cfu + 0x0053d0efu;
    y ^= y >> 8;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xf532f7fdu; else y ^= 0xb72a8e85u;
    y -= x >> 2;
    y *= 0xf46964dbu;
    return y ^ (y >> 16);
}
unsigned f3648(unsigned x)
{
    unsigned y = x * 0xa7404a95u + 0x0f91093du;
    y ^= y >> 12;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x73bfb533u; else y ^= 0x88819283u;
    y -= x >> 5;
    y *= 0x2e217c01u;
    return y ^ (y >> 16);
}
unsigned f3649(unsigned x)
{
    unsigned y = x * 0x91d4b88bu + 0xac88cefbu;
    y ^= y >> 4;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xf672cb19u; else y ^= 0x1551f971u;
    y -= x >> 5;
    y *= 0xac4dd357u;
    return y ^ (y >> 16);
}
unsigned f3650(unsigned x)
{
    unsigned y = x * 0x4c8be531u + 0xaa8565a9u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xc97bf72fu; else y ^= 0x6aac72cfu;
    y -= x >> 3;
    y *= 0x5182245du;
    return y ^ (y >> 16);
}
unsigned f3651(unsigned x)
{
    unsigned y = x * 0x571fbe07u + 0x430decc7u;
    y ^= y >> 4;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x73fca2f5u; else y ^= 0x58efea1du;
    y -= x >> 6;
    y *= 0x66e9b493u;
    return y ^ (y >> 16);
}
unsigned f3652(unsigned x)
{
    unsigned y = x * 0xcb455c8du + 0xcf033fd5u;
    y ^= y >> 3;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x959343ebu; else y ^= 0x7f6166dbu;
    y -= x >> 2;
    y *= 0x1231b579u;
    return y ^ (y >> 16);
}
unsigned f3653(unsigned x)
{
    unsigned y = x * 0x34446643u + 0xf153d653u;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x2331bb91u; else y ^= 0xc4b2ec89u;
    y -= x >> 2;
    y *= 0xff36a48fu;
    return y ^ (y >> 16);
}
unsigned f3654(unsigned x)
{
    unsigned y = x * 0x04396ca9u + 0xfd7ea3c1u;
    y ^= y >> 9;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x2d16b767u; else y ^= 0xdd715aa7u;
    y -= x >> 3;
    y *= 0x570cab55u;
    return y ^ (y >> 16);
}
unsigned f3655(unsigned x)
{
    unsigned y = x * 0x33db4d3fu + 0x61dcf79fu;
    y ^= y >> 10;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xe28210edu; else y ^= 0x15114cb5u;
    y -= x >> 4;
    y *= 0x86baff4bu;
    return y ^ (y >> 16);
}
unsigned f3656(unsigned x)
{
    unsigned y = x * 0xbc5b9185u + 0x296b5d6du;
    y ^= y >> 5;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x487c2da3u; else y ^= 0x2012fa33u;
    y -= x >> 7;
    y *= 0xe6c241f1u;
    return y ^ (y >> 16);
}
unsigned f3657(unsigned x)
{
    unsigned y = x * 0xb3b9cefbu + 0xb2897cabu;
    y ^= y >> 6;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xbfc85f09u; else y ^= 0x3d7516a1u;
    y -= x >> 3;
    y *= 0x3945e0c7u;
    return y ^ (y >> 16);
}
unsigned f3658(unsigned x)
{
    unsigned y = x * 0x92a20721u + 0x6fe8f8d9u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x32da429fu; else y ^= 0xcb6eb17fu;
    y -= x >> 5;
    y *= 0xdf70754du;
    return y ^ (y >> 16);
}
unsigned f3659(unsigned x)
{
    unsigned y = x * 0xbfae0777u + 0x5ea35177u;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x476621e5u; else y ^= 0x9f28164du;
    y -= x >> 6;
    y *= 0xc76b2503u;
    return y ^ (y >> 16);
}
unsigned f3660(unsigned x)
{
    unsigned y = x * 0x96a1c97du + 0xc02ec205u;
    y ^= y >> 8;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x67e4525bu; else y ^= 0x58eaac8bu;
    y -= x >> 7;
    y *= 0x1b000169u;
    return y ^ (y >> 16);
}
unsigned f3661(unsigned x)
{
    unsigned y = x * 0xf2fad2b3u + 0x08aa2203u;
    y ^= y >> 5;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x981f9581u; else y ^= 0x85ffd7b9u;
    y -= x >> 1;
    y *= 0xd3bf67ffu;
    return y ^ (y >> 16);
}
unsigned f3662(unsigned x)
{
    unsigned y = x * 0x7bea9499u + 0xc1b7c4f1u;
    y ^= y >> 4;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xfca678d7u; else y ^= 0x1736d757u;
    y -= x >> 6;
    y *= 0x3c406245u;
    return y ^ (y >> 16);
}
unsigned f3663(unsigned x)
{
    unsigned y = x * 0xbc93ccafu + 0xcfdf5a4fu;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x77b7b5ddu; else y ^= 0x76c9a6e5u;
    y -= x >> 6;
    y *= 0x3ed405bbu;
    return y ^ (y >> 16);
}
unsigned f3664(unsigned x)
{
    unsigned y = x * 0x2622e475u + 0x042ecd9du;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xef019213u; else y ^= 0xca18dde3u;
    y -= x >> 3;
    y *= 0xe0c3d3e1u;
    return y ^ (y >> 16);
}
unsigned f3665(unsigned x)
{
    unsigned y = x * 0xa219516bu + 0x9d92265bu;
    y ^= y >> 8;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x644c3ef9u; else y ^= 0x9b768fd1u;
    y -= x >> 7;
    y *= 0x9df31a37u;
    return y ^ (y >> 16);
}
unsigned f3666(unsigned x)
{
    unsigned y = x * 0x09e3f511u + 0x451a6809u;
    y ^= y >> 3;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x37e73a0fu; else y ^= 0xb5f82c2fu;
    y -= x >> 4;
    y *= 0x337b523du;
    return y ^ (y >> 16);
}
unsigned f3667(unsigned x)
{
    unsigned y = x * 0xdd947ce7u + 0x962b7227u;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x5e71acd5u; else y ^= 0x59075e7du;
    y -= x >> 1;
    y *= 0xf89b8173u;
    return y ^ (y >> 16);
}
unsigned f3668(unsigned x)
{
    unsigned y = x * 0x9e55c26du + 0x5748e035u;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x3c55cccbu; else y ^= 0x8329ee3bu;
    y -= x >> 2;
    y *= 0xdc129959u;
    return y ^ (y >> 16);
}
unsigned f3669(unsigned x)
{
    unsigned y = x * 0x71f32b23u + 0x99f9e9b3u;
    y ^= y >> 14;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xe80f3b71u; else y ^= 0xdb389ee9u;
    y -= x >> 7;
    y *= 0xa8bcd76fu;
    return y ^ (y >> 16);
}
unsigned f3670(unsigned x)
{
    unsigned y = x * 0xdb8b0889u + 0xf7fc4221u;
    y ^= y >> 10;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xf9146647u; else y ^= 0x24fd1007u;
    y -= x >> 5;
    y *= 0x070c2535u;
    return y ^ (y >> 16);
}
unsigned f3671(unsigned x)
{
    unsigned y = x * 0x9243f81fu + 0x81bdf8ffu;
    y ^= y >> 9;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x73fae6cdu; else y ^= 0x21ee9d15u;
    y -= x >> 6;
    y *= 0xf9b3782bu;
    return y ^ (y >> 16);
}
unsigned f3672(unsigned x)
{
    unsigned y = x * 0x819d4365u + 0x9dd659cdu;
    y ^= y >> 10;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x052ee283u; else y ^= 0xb0863d93u;
    y -= x >> 2;
    y *= 0x029d31d1u;
    return y ^ (y >> 16);
}
unsigned f3673(unsigned x)
{
    unsigned y = x * 0xf7b23fdbu + 0x82f5cc0bu;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x42556ae9u; else y ^= 0xdc616501u;
    y -= x >> 1;
    y *= 0xe2047fa7u;
    return y ^ (y >> 16);
}
unsigned f3674(unsigned x)
{
    unsigned y = x * 0xa488af01u + 0x0d84b339u;
    y ^= y >> 4;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x4731dd7fu; else y ^= 0xcf2be2dfu;
    y -= x >> 4;
    y *= 0xac49bb2du;
    return y ^ (y >> 16);
}
unsigned f3675(unsigned x)
{
    unsigned y = x * 0x82421e57u + 0xe7e94ed7u;
    y ^= y >> 14;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x65a643c5u; else y ^= 0x1e08c2adu;
    y -= x >> 7;
    y *= 0xf3d9c9e3u;
    return y ^ (y >> 16);
}
unsigned f3676(unsigned x)
{
    unsigned y = x * 0xb8c8475du + 0x402c9a65u;
    y ^= y >> 3;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xf926b33bu; else y ^= 0x38f22bebu;
    y -= x >> 4;
    y *= 0xab407d49u;
    return y ^ (y >> 16);
}
unsigned f3677(unsigned x)
{
    unsigned y = x * 0x404c6f93u + 0x07762d63u;
    y ^= y >> 4;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x6cb7ad61u; else y ^= 0xb9484219u;
    y -= x >> 1;
    y *= 0x603df2dfu;
    return y ^ (y >> 16);
}
unsigned f3678(unsigned x)
{
    unsigned y = x * 0x1cb1c879u + 0xe7971b51u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x574f7fb7u; else y ^= 0x628704b7u;
    y -= x >> 2;
    y *= 0x3376f425u;
    return y ^ (y >> 16);
}
unsigned f3679(unsigned x)
{
    unsigned y = x * 0xb8bacf8fu + 0x289bd3afu;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xed32a3bdu; else y ^= 0xcbdb2f45u;
    y -= x >> 3;
    y *= 0xa918569bu;
    return y ^ (y >> 16);
}
unsigned f3680(unsigned x)
{
    unsigned y = x * 0xda91ae55u + 0x9c1d01fdu;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x15a31ef3u; else y ^= 0x4b0e1943u;
    y -= x >> 5;
    y *= 0xcd855bc1u;
    return y ^ (y >> 16);
}
unsigned f3681(unsigned x)
{
    unsigned y = x * 0x14039a4bu + 0xbdc76dbbu;
    y ^= y >> 8;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xeafae2d9u; else y ^= 0xc9009631u;
    y -= x >> 2;
    y *= 0x5de91117u;
    return y ^ (y >> 16);
}
unsigned f3682(unsigned x)
{
    unsigned y = x * 0x1f8734f1u + 0x8052da69u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x78092cefu; else y ^= 0x15acd58fu;
    y -= x >> 3;
    y *= 0x5f42b01du;
    return y ^ (y >> 16);
}
unsigned f3683(unsigned x)
{
    unsigned y = x * 0x7fe5ebc7u + 0x23dfe787u;
    y ^= y >> 4;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xd84ae6b5u; else y ^= 0x0d6742ddu;
    y -= x >> 6;
    y *= 0xff44fe53u;
    return y ^ (y >> 16);
}
unsigned f3684(unsigned x)
{
    unsigned y = x * 0xa320584du + 0xe674f095u;
    y ^= y >> 9;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xa95605abu; else y ^= 0xdad6659bu;
    y -= x >> 6;
    y *= 0x7120ad39u;
    return y ^ (y >> 16);
}
unsigned f3685(unsigned x)
{
    unsigned y = x * 0xe9e5a003u + 0xd111ed13u;
    y ^= y >> 15;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xaa8feb51u; else y ^= 0xc8d9c149u;
    y -= x >> 3;
    y *= 0xe511ba4fu;
    return y ^ (y >> 16);
}
unsigned f3686(unsigned x)
{
    unsigned y = x * 0xfbb5d469u + 0x43935081u;
    y ^= y >> 11;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xad06c527u; else y ^= 0xdd57b567u;
    y -= x >> 4;
    y *= 0x6c47cf15u;
    return y ^ (y >> 16);
}
unsigned f3687(unsigned x)
{
    unsigned y = x * 0xec8752ffu + 0x9f5bea5fu;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x4005ecadu; else y ^= 0xc9aa5d75u;
    y -= x >> 4;
    y *= 0xc381a10bu;
    return y ^ (y >> 16);
}
unsigned f3688(unsigned x)
{
    unsigned y = x * 0x9b872545u + 0x7c7dc62du;
    y ^= y >> 8;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x07bd4763u; else y ^= 0x0f2370f3u;
    y -= x >> 5;
    y *= 0x4d7351b1u;
    return y ^ (y >> 16);
}
unsigned f3689(unsigned x)
{
    unsigned y = x * 0x8b4c60bbu + 0x9eda0b6bu;
    y ^= y >> 5;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x1213a6c9u; else y ^= 0x75df2361u;
    y -= x >> 2;
    y *= 0x2acfce87u;
    return y ^ (y >> 16);
}
unsigned f3690(unsigned x)
{
    unsigned y = x * 0xf29686e1u + 0x586fdd99u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xfa7c285fu; else y ^= 0x91de043fu;
    y -= x >> 3;
    y *= 0x088d310du;
    return y ^ (y >> 16);
}
unsigned f3691(unsigned x)
{
    unsigned y = x * 0x196ee537u + 0x9bd23c37u;
    y ^= y >> 8;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xf06695a5u; else y ^= 0xfe1ddf0du;
    y -= x >> 2;
    y *= 0x1dbc1ec3u;
    return y ^ (y >> 16);
}
unsigned f3692(unsigned x)
{
    unsigned y = x * 0xf144f53du + 0xa57ce2c5u;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xeca2c41bu; else y ^= 0x9f299b4bu;
    y -= x >> 2;
    y *= 0x990a2929u;
    return y ^ (y >> 16);
}
unsigned f3693(unsigned x)
{
    unsigned y = x * 0x675dbc73u + 0x448028c3u;
    y ^= y >> 14;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x40cef541u; else y ^= 0x96581c79u;
    y -= x >> 1;
    y *= 0x9ac72dbfu;
    return y ^ (y >> 16);
}
unsigned f3694(unsigned x)
{
    unsigned y = x * 0xe7ae2c59u + 0x5abbe1b1u;
    y ^= y >> 3;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x60a93697u; else y ^= 0x04b22217u;
    y -= x >> 4;
    y *= 0x7b05b605u;
    return y ^ (y >> 16);
}
unsigned f3695(unsigned x)
{
    unsigned y = x * 0x12f8826fu + 0x9aa13d0fu;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xffdbc19du; else y ^= 0x403727a5u;
    y -= x >> 3;
    y *= 0xb42e577bu;
    return y ^ (y >> 16);
}
unsigned f3696(unsigned x)
{
    unsigned y = x * 0x7dc4a835u + 0xc433a65du;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x8f9c5bd3u; else y ^= 0x1ff944a3u;
    y -= x >> 7;
    y *= 0x091e13a1u;
    return y ^ (y >> 16);
}
unsigned f3697(unsigned x)
{
    unsigned y = x * 0x968b932bu + 0x1cc0a51bu;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x7e36b6b9u; else y ^= 0x73480c91u;
    y -= x >> 5;
    y *= 0x92a7b7f7u;
    return y ^ (y >> 16);
}
unsigned f3698(unsigned x)
{
    unsigned y = x * 0x402da4d1u + 0x8486bcc9u;
    y ^= y >> 14;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x8759cfcfu; else y ^= 0x05e26eefu;
    y -= x >> 4;
    y *= 0xfb103dfdu;
    return y ^ (y >> 16);
}
unsigned f3699(unsigned x)
{
    unsigned y = x * 0x728c0aa7u + 0xd3434ce7u;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x96c05095u; else y ^= 0xaee7973du;
    y -= x >> 4;
    y *= 0x7ede2b33u;
    return y ^ (y >> 16);
}
unsigned f3700(unsigned x)
{
    unsigned y = x * 0xfddd1e2du + 0xf85f70f5u;
    y ^= y >> 14;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x678bee8bu; else y ^= 0x41feccfbu;
    y -= x >> 2;
    y *= 0x0113f119u;
    return y ^ (y >> 16);
}
unsigned f3701(unsigned x)
{
    unsigned y = x * 0x8e13c4e3u + 0x2d33e073u;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xd96bcb31u; else y ^= 0xc1ee53a9u;
    y -= x >> 5;
    y *= 0xcdad4d2fu;
    return y ^ (y >> 16);
}
unsigned f3702(unsigned x)
{
    unsigned y = x * 0xf271d049u + 0x479bcee1u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x1965d407u; else y ^= 0x59994ac7u;
    y -= x >> 1;
    y *= 0x37f7a8f5u;
    return y ^ (y >> 16);
}
unsigned f3703(unsigned x)
{
    unsigned y = x * 0xaa1d5ddfu + 0x58cecbbfu;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xe6db228du; else y ^= 0x541c8dd5u;
    y -= x >> 5;
    y *= 0x4b1d79ebu;
    return y ^ (y >> 16);
}
unsigned f3704(unsigned x)
{
    unsigned y = x * 0x79513725u + 0x3039a28du;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x9e1f5c43u; else y ^= 0xfe829453u;
    y -= x >> 4;
    y *= 0xf1fca191u;
    return y ^ (y >> 16);
}
unsigned f3705(unsigned x)
{
    unsigned y = x * 0x8380319bu + 0x83ce3acbu;
    y ^= y >> 3;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xf8bb12a9u; else y ^= 0xfd4651c1u;
    y -= x >> 3;
    y *= 0x801fcd67u;
    return y ^ (y >> 16);
}
unsigned f3706(unsigned x)
{
    unsigned y = x * 0xc5838ec1u + 0x570277f9u;
    y ^= y >> 4;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xd031233fu; else y ^= 0x9d9d159fu;
    y -= x >> 7;
    y *= 0x1072d6edu;
    return y ^ (y >> 16);
}
unsigned f3707(unsigned x)
{
    unsigned y = x * 0xffac5c17u + 0x2f761997u;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x52df1785u; else y ^= 0xf63f6b6du;
    y -= x >> 1;
    y *= 0xef0a23a3u;
    return y ^ (y >> 16);
}
unsigned f3708(unsigned x)
{
    unsigned y = x * 0xda4fd31du + 0xa9f79b25u;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x335084fbu; else y ^= 0xb528faabu;
    y -= x >> 5;
    y *= 0xea150509u;
    return y ^ (y >> 16);
}
unsigned f3709(unsigned x)
{
    unsigned y = x * 0x8026b953u + 0x84601423u;
    y ^= y >> 8;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x191d6d21u; else y ^= 0x2f8766d9u;
    y -= x >> 1;
    y *= 0x22d3189fu;
    return y ^ (y >> 16);
}
unsigned f3710(unsigned x)
{
    unsigned y = x * 0xc097c039u + 0x207e1811u;
    y ^= y >> 5;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x2f2b9d77u; else y ^= 0x1ed02f77u;
    y -= x >> 2;
    y *= 0x7a24a7e5u;
    return y ^ (y >> 16);
}
unsigned f3711(unsigned x)
{
    unsigned y = x * 0x38c4e54fu + 0x5207966fu;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xc5eb0f7du; else y ^= 0x59b59005u;
    y -= x >> 4;
    y *= 0x2d0e085bu;
    return y ^ (y >> 16);
}
unsigned f3712(unsigned x)
{
    unsigned y = x * 0xb4f3d215u + 0xe54ababdu;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xd0e548b3u; else y ^= 0x39726003u;
    y -= x >> 4;
    y *= 0x5445fb81u;
    return y ^ (y >> 16);
}
unsigned f3713(unsigned x)
{
    unsigned y = x * 0x24a93c0bu + 0x2615cc7bu;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x3db7ba99u; else y ^= 0x2ba4f2f1u;
    y -= x >> 3;
    y *= 0xeea70ed7u;
    return y ^ (y >> 16);
}
unsigned f3714(unsigned x)
{
    unsigned y = x * 0xca8f44b1u + 0xb60e0f29u;
    y ^= y >> 3;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xef5122afu; else y ^= 0x9eb0f84fu;
    y -= x >> 3;
    y *= 0x991bfbddu;
    return y ^ (y >> 16);
}
unsigned f3715(unsigned x)
{
    unsigned y = x * 0xf5fed987u + 0xa76da247u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x3b09ea75u; else y ^= 0xf2605b9du;
    y -= x >> 4;
    y *= 0x475f0813u;
    return y ^ (y >> 16);
}
unsigned f3716(unsigned x)
{
    unsigned y = x * 0x3ec4140du + 0x04e06155u;
    y ^= y >> 15;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x4def876bu; else y ^= 0xd03b245bu;
    y -= x >> 1;
    y *= 0xe7a464f9u;
    return y ^ (y >> 16);
}
unsigned f3717(unsigned x)
{
    unsigned y = x * 0x1c7599c3u + 0x20f7c3d3u;
    y ^= y >> 9;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x8f5adb11u; else y ^= 0x36ce5609u;
    y -= x >> 5;
    y *= 0x0807900fu;
    return y ^ (y >> 16);
}
unsigned f3718(unsigned x)
{
    unsigned y = x * 0x7976fc29u + 0x276dbd41u;
    y ^= y >> 7;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x1aa992e7u; else y ^= 0x08d9d027u;
    y -= x >> 3;
    y *= 0x0753b2d5u;
    return y ^ (y >> 16);
}
unsigned f3719(unsigned x)
{
    unsigned y = x * 0xbe7e18bfu + 0xe82e9d1fu;
    y ^= y >> 13;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x74b2886du; else y ^= 0x051d2e35u;
    y -= x >> 2;
    y *= 0x437f02cbu;
    return y ^ (y >> 16);
}
unsigned f3720(unsigned x)
{
    unsigned y = x * 0x76337905u + 0x9fe1eeedu;
    y ^= y >> 10;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xe24d2123u; else y ^= 0x1d3ba7b3u;
    y -= x >> 7;
    y *= 0xc6f12171u;
    return y ^ (y >> 16);
}
unsigned f3721(unsigned x)
{
    unsigned y = x * 0x4145b27bu + 0x0b6a5a2bu;
    y ^= y >> 3;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xec03ae89u; else y ^= 0x21eef021u;
    y -= x >> 4;
    y *= 0x5a6c7c47u;
    return y ^ (y >> 16);
}
unsigned f3722(unsigned x)
{
    unsigned y = x * 0x1207c6a1u + 0x4b948259u;
    y ^= y >> 3;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xd7c8ce1fu; else y ^= 0x188116ffu;
    y -= x >> 4;
    y *= 0x4c32accdu;
    return y ^ (y >> 16);
}
unsigned f3723(unsigned x)
{
    unsigned y = x * 0xbb7282f7u + 0x73ece6f7u;
    y ^= y >> 6;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xe447c965u; else y ^= 0x394567cdu;
    y -= x >> 6;
    y *= 0xddbbd883u;
    return y ^ (y >> 16);
}
unsigned f3724(unsigned x)
{
    unsigned y = x * 0x7a20e0fdu + 0x0374c385u;
    y ^= y >> 4;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x0a27f5dbu; else y ^= 0x00884a0bu;
    y -= x >> 4;
    y *= 0xd01910e9u;
    return y ^ (y >> 16);
}
unsigned f3725(unsigned x)
{
    unsigned y = x * 0x6e9f6633u + 0x67adef83u;
    y ^= y >> 11;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xa65b1501u; else y ^= 0xd32e2139u;
    y -= x >> 5;
    y *= 0x23d9b37fu;
    return y ^ (y >> 16);
}
unsigned f3726(unsigned x)
{
    unsigned y = x * 0xb7268419u + 0xfa35be71u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xe54eb457u; else y ^= 0xedf92cd7u;
    y -= x >> 2;
    y *= 0x840bc9c5u;
    return y ^ (y >> 16);
}
unsigned f3727(unsigned x)
{
    unsigned y = x * 0x2397f82fu + 0x16e6dfcfu;
    y ^= y >> 7;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xc1988d5du; else y ^= 0x9a2e6865u;
    y -= x >> 1;
    y *= 0x2caf693bu;
    return y ^ (y >> 16);
}
unsigned f3728(unsigned x)
{
    unsigned y = x * 0x11572bf5u + 0xe43a3f1du;
    y ^= y >> 3;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x1975e593u; else y ^= 0x64116b63u;
    y -= x >> 2;
    y *= 0x1bb51361u;
    return y ^ (y >> 16);
}
unsigned f3729(unsigned x)
{
    unsigned y = x * 0x055494ebu + 0xa15ee3dbu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x7535ee79u; else y ^= 0x3f6f4951u;
    y -= x >> 5;
    y *= 0x305f15b7u;
    return y ^ (y >> 16);
}
unsigned f3730(unsigned x)
{
    unsigned y = x * 0xc9641491u + 0xb540d189u;
    y ^= y >> 3;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xc567258fu; else y ^= 0x943071afu;
    y -= x >> 1;
    y *= 0x379de9bdu;
    return y ^ (y >> 16);
}
unsigned f3731(unsigned x)
{
    unsigned y = x * 0x56b65867u + 0xbf76e7a7u;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x525fb455u; else y ^= 0x08a98ffdu;
    y -= x >> 6;
    y *= 0xf4bf94f3u;
    return y ^ (y >> 16);
}
unsigned f3732(unsigned x)
{
    unsigned y = x * 0x620d39edu + 0x7fcfc1b5u;
    y ^= y >> 11;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x7f78d04bu; else y ^= 0xf9236bbbu;
    y -= x >> 1;
    y *= 0xac8a08d9u;
    return y ^ (y >> 16);
}
unsigned f3733(unsigned x)
{
    unsigned y = x * 0x1f031ea3u + 0xfaf59733u;
    y ^= y >> 15;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x93151af1u; else y ^= 0xd3d1c869u;
    y -= x >> 6;
    y *= 0xc59882efu;
    return y ^ (y >> 16);
}
unsigned f3734(unsigned x)
{
    unsigned y = x * 0x767d5809u + 0xc2611ba1u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x994a01c7u; else y ^= 0x76314587u;
    y -= x >> 4;
    y *= 0x6393ecb5u;
    return y ^ (y >> 16);
}
unsigned f3735(unsigned x)
{
    unsigned y = x * 0xa921839fu + 0x23935e7fu;
    y ^= y >> 6;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x61c41e4du; else y ^= 0x1c843e95u;
    y -= x >> 2;
    y *= 0xab9e3babu;
    return y ^ (y >> 16);
}
unsigned f3736(unsigned x)
{
    unsigned y = x * 0xd965eae5u + 0x2e4eab4du;
    y ^= y >> 5;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xba3e9603u; else y ^= 0xe5e6ab13u;
    y -= x >> 1;
    y *= 0x4f08d151u;
    return y ^ (y >> 16);
}
unsigned f3737(unsigned x)
{
    unsigned y = x * 0x7194e35bu + 0x6b46698bu;
    y ^= y >> 7;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x0da57a69u; else y ^= 0x4f30fe81u;
    y -= x >> 3;
    y *= 0x3e2ddb27u;
    return y ^ (y >> 16);
}
unsigned f3738(unsigned x)
{
    unsigned y = x * 0x78db2e81u + 0xb47dfcb9u;
    y ^= y >> 13;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xacbb28ffu; else y ^= 0xc4a2085fu;
    y -= x >> 7;
    y *= 0xb004b2adu;
    return y ^ (y >> 16);
}
unsigned f3739(unsigned x)
{
    unsigned y = x * 0xdf3959d7u + 0x564ea457u;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xe7d8ab45u; else y ^= 0x7607d42du;
    y -= x >> 4;
    y *= 0x2bc93d63u;
    return y ^ (y >> 16);
}
unsigned f3740(unsigned x)
{
    unsigned y = x * 0x42f01eddu + 0x63cc5be5u;
    y ^= y >> 3;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xfa2116bbu; else y ^= 0x62df896bu;
    y -= x >> 2;
    y *= 0xa8ce4cc9u;
    return y ^ (y >> 16);
}
unsigned f3741(unsigned x)
{
    unsigned y = x * 0xe2bfc313u + 0x6b01bae3u;
    y ^= y >> 13;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x453fece1u; else y ^= 0x0ba44b99u;
    y -= x >> 4;
    y *= 0x5552fe5fu;
    return y ^ (y >> 16);
}
unsigned f3742(unsigned x)
{
    unsigned y = x * 0x071277f9u + 0x653ad4d1u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xb18a7b37u; else y ^= 0xcb451a37u;
    y -= x >> 5;
    y *= 0xd7f31ba5u;
    return y ^ (y >> 16);
}
unsigned f3743(unsigned x)
{
    unsigned y = x * 0x58e9bb0fu + 0x4d57192fu;
    y ^= y >> 15;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xe11c3b3du; else y ^= 0x7f79b0c5u;
    y -= x >> 6;
    y *= 0x180a7a1bu;
    return y ^ (y >> 16);
}
unsigned f3744(unsigned x)
{
    unsigned y = x * 0x1026b5d5u + 0x21da337du;
    y ^= y >> 11;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x75463273u; else y ^= 0x486e66c3u;
    y -= x >> 2;
    y *= 0x78235b41u;
    return y ^ (y >> 16);
}
unsigned f3745(unsigned x)
{
    unsigned y = x * 0xcb859dcbu + 0xb233eb3bu;
    y ^= y >> 13;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x9c695259u; else y ^= 0xb7ff0fb1u;
    y -= x >> 3;
    y *= 0x2247cc97u;
    return y ^ (y >> 16);
}
unsigned f3746(unsigned x)
{
    unsigned y = x * 0xf3641471u + 0x5e7703e9u;
    y ^= y >> 7;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xab13d86fu; else y ^= 0x3678db0fu;
    y -= x >> 5;
    y *= 0x40ce079du;
    return y ^ (y >> 16);
}
unsigned f3747(unsigned x)
{
    unsigned y = x * 0xed2a8747u + 0x56771d07u;
    y ^= y >> 11;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x55f9ae35u; else y ^= 0x9e9b345du;
    y -= x >> 2;
    y *= 0xeef7d1d3u;
    return y ^ (y >> 16);
}
unsigned f3748(unsigned x)
{
    unsigned y = x * 0xcff08fcdu + 0xd9059215u;
    y ^= y >> 4;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x6b1fc92bu; else y ^= 0x8c4fa31bu;
    y -= x >> 4;
    y *= 0x037cdcb9u;
    return y ^ (y >> 16);
}
unsigned f3749(unsigned x)
{
    unsigned y = x * 0xebb45383u + 0xe5c55a93u;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x57528ad1u; else y ^= 0x8150aac9u;
    y -= x >> 3;
    y *= 0xc3d825cfu;
    return y ^ (y >> 16);
}
unsigned f3750(unsigned x)
{
    unsigned y = x * 0xfb3ce3e9u + 0xb3cdea01u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x89bf20a7u; else y ^= 0x48b7aae7u;
    y -= x >> 4;
    y *= 0xc1f05695u;
    return y ^ (y >> 16);
}
unsigned f3751(unsigned x)
{
    unsigned y = x * 0x757f9e7fu + 0x7d150fdfu;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x9247e42du; else y ^= 0xd629bef5u;
    y -= x >> 2;
    y *= 0xce73248bu;
    return y ^ (y >> 16);
}
unsigned f3752(unsigned x)
{
    unsigned y = x * 0xd6208cc5u + 0xba57d7adu;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xd7ebbae3u; else y ^= 0xaf1b9e73u;
    y -= x >> 3;
    y *= 0xb8fbb131u;
    return y ^ (y >> 16);
}
unsigned f3753(unsigned x)
{
    unsigned y = x * 0x0d65c43bu + 0x34fa68ebu;
    y ^= y >> 15;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xab587649u; else y ^= 0xac647ce1u;
    y -= x >> 6;
    y *= 0xbbdbea07u;
    return y ^ (y >> 16);
}
unsigned f3754(unsigned x)
{
    unsigned y = x * 0x46b5c661u + 0x4c16e719u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x768033dfu; else y ^= 0x0017e9bfu;
    y -= x >> 3;
    y *= 0x9c20e88du;
    return y ^ (y >> 16);
}
unsigned f3755(unsigned x)
{
    unsigned y = x * 0x0978e0b7u + 0xdfb351b7u;
    y ^= y >> 10;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x8cc9bd25u; else y ^= 0xd75eb08du;
    y -= x >> 1;
    y *= 0xe72a5243u;
    return y ^ (y >> 16);
}
unsigned f3756(unsigned x)
{
    unsigned y = x * 0x12f58cbdu + 0x78d66445u;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xd833e79bu; else y ^= 0x19c6b8cbu;
    y -= x >> 3;
    y *= 0xfdecb8a9u;
    return y ^ (y >> 16);
}
unsigned f3757(unsigned x)
{
    unsigned y = x * 0x587fcff3u + 0xe6f37643u;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xfe83f4c1u; else y ^= 0x9f41e5f9u;
    y -= x >> 7;
    y *= 0xfab6f93fu;
    return y ^ (y >> 16);
}
unsigned f3758(unsigned x)
{
    unsigned y = x * 0x18139bd9u + 0x9ae55b31u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xce56f217u; else y ^= 0x2bcbf797u;
    y -= x >> 5;
    y *= 0xa1129d85u;
    return y ^ (y >> 16);
}
unsigned f3759(unsigned x)
{
    unsigned y = x * 0xea322defu + 0xf570428fu;
    y ^= y >> 12;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x7eae191du; else y ^= 0x836f6925u;
    y -= x >> 3;
    y *= 0xa0173afbu;
    return y ^ (y >> 16);
}
unsigned f3760(unsigned x)
{
    unsigned y = x * 0x1a9a6fb5u + 0x7b0297ddu;
    y ^= y >> 9;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xbc4e2f53u; else y ^= 0x6b215223u;
    y -= x >> 7;
    y *= 0x2e48d321u;
    return y ^ (y >> 16);
}
unsigned f3761(unsigned x)
{
    unsigned y = x * 0x563456abu + 0xd82ce29bu;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x5709e639u; else y ^= 0x5aac4611u;
    y -= x >> 7;
    y *= 0x9ad93377u;
    return y ^ (y >> 16);
}
unsigned f3762(unsigned x)
{
    unsigned y = x * 0xab474451u + 0xca08a649u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xcdcf3b4fu; else y ^= 0x71a2346fu;
    y -= x >> 2;
    y *= 0x8ae4557du;
    return y ^ (y >> 16);
}
unsigned f3763(unsigned x)
{
    unsigned y = x * 0x1dd36627u + 0xc3864267u;
    y ^= y >> 8;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xab0fd815u; else y ^= 0xdd0d48bdu;
    y -= x >> 1;
    y *= 0x69ffbeb3u;
    return y ^ (y >> 16);
}
unsigned f3764(unsigned x)
{
    unsigned y = x * 0x5ca615adu + 0x7c59d275u;
    y ^= y >> 13;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xcbdc720bu; else y ^= 0xb557ca7bu;
    y -= x >> 7;
    y *= 0xcc34e099u;
    return y ^ (y >> 16);
}
unsigned f3765(unsigned x)
{
    unsigned y = x * 0xa4813863u + 0xe7ff0df3u;
    y ^= y >> 3;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xfacb2ab1u; else y ^= 0x63a2fd29u;
    y -= x >> 5;
    y *= 0x4c3e78afu;
    return y ^ (y >> 16);
}
unsigned f3766(unsigned x)
{
    unsigned y = x * 0x456d9fc9u + 0x530c2861u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xec80ef87u; else y ^= 0x43850047u;
    y -= x >> 1;
    y *= 0x83a0f075u;
    return y ^ (y >> 16);
}
unsigned f3767(unsigned x)
{
    unsigned y = x * 0xbb10695fu + 0x02cbb13fu;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x5675da0du; else y ^= 0x69e5af55u;
    y -= x >> 3;
    y *= 0x42f5bd6bu;
    return y ^ (y >> 16);
}
unsigned f3768(unsigned x)
{
    unsigned y = x * 0x8b9b5ea5u + 0x9ed5740du;
    y ^= y >> 12;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xb94c8fc3u; else y ^= 0xab7281d3u;
    y -= x >> 5;
    y *= 0xdf81c111u;
    return y ^ (y >> 16);
}
unsigned f3769(unsigned x)
{
    unsigned y = x * 0x59b0551bu + 0x561e584bu;
    y ^= y >> 3;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x3ed4a229u; else y ^= 0x1ce16b41u;
    y -= x >> 1;
    y *= 0x6feea8e7u;
    return y ^ (y >> 16);
}
unsigned f3770(unsigned x)
{
    unsigned y = x * 0x744f8e41u + 0x08b74179u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xe88feebfu; else y ^= 0xc4fabb1fu;
    y -= x >> 7;
    y *= 0xdcbf4e6du;
    return y ^ (y >> 16);
}
unsigned f3771(unsigned x)
{
    unsigned y = x * 0xe4a91797u + 0x3532ef17u;
    y ^= y >> 11;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xee52ff05u; else y ^= 0x0421fcedu;
    y -= x >> 1;
    y *= 0xe9d71723u;
    return y ^ (y >> 16);
}
unsigned f3772(unsigned x)
{
    unsigned y = x * 0x34692a9du + 0xec6adca5u;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xc558687bu; else y ^= 0xbed5d82bu;
    y -= x >> 4;
    y *= 0x852c5489u;
    return y ^ (y >> 16);
}
unsigned f3773(unsigned x)
{
    unsigned y = x * 0x17d78cd3u + 0x101b21a3u;
    y ^= y >> 13;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x86df2ca1u; else y ^= 0x905ef059u;
    y -= x >> 2;
    y *= 0xe37da41fu;
    return y ^ (y >> 16);
}
unsigned f3774(unsigned x)
{
    unsigned y = x * 0x7de1efb9u + 0x908d5191u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x822c18f7u; else y ^= 0xa0a5c4f7u;
    y -= x >> 5;
    y *= 0xf6a24f65u;
    return y ^ (y >> 16);
}
unsigned f3775(unsigned x)
{
    unsigned y = x * 0x74e950cfu + 0xab4a5befu;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x608626fdu; else y ^= 0x1be79185u;
    y -= x >> 6;
    y *= 0xc1cdabdbu;
    return y ^ (y >> 16);
}
unsigned f3776(unsigned x)
{
    unsigned y = x * 0x85ea5995u + 0x488b6c3du;
    y ^= y >> 11;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x9285dc33u; else y ^= 0x2cc22d83u;
    y -= x >> 3;
    y *= 0xaedd7b01u;
    return y ^ (y >> 16);
}
unsigned f3777(unsigned x)
{
    unsigned y = x * 0xd058bf8bu + 0xeee1c9fbu;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x74cfaa19u; else y ^= 0xa8ceec71u;
    y -= x >> 7;
    y *= 0x7c8b4a57u;
    return y ^ (y >> 16);
}
unsigned f3778(unsigned x)
{
    unsigned y = x * 0xffc5a431u + 0x4c4db8a9u;
    y ^= y >> 8;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xe7114e2fu; else y ^= 0xcdc47dcfu;
    y -= x >> 6;
    y *= 0x5818d35du;
    return y ^ (y >> 16);
}
unsigned f3779(unsigned x)
{
    unsigned y = x * 0x5928f507u + 0x79bc57c7u;
    y ^= y >> 8;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0xa2da31f5u; else y ^= 0x68d7cd1du;
    y -= x >> 5;
    y *= 0x65cf5b93u;
    return y ^ (y >> 16);
}
unsigned f3780(unsigned x)
{
    unsigned y = x * 0x4865cb8du + 0xd1a482d5u;
    y ^= y >> 8;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xa8a6caebu; else y ^= 0xfbd3e1dbu;
    y -= x >> 4;
    y *= 0x126a1479u;
    return y ^ (y >> 16);
}
unsigned f3781(unsigned x)
{
    unsigned y = x * 0x3761cd43u + 0xe43ab153u;
    y ^= y >> 10;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x4836fa91u; else y ^= 0xdb20bf89u;
    y -= x >> 5;
    y *= 0x34437b8fu;
    return y ^ (y >> 16);
}
unsigned f3782(unsigned x)
{
    unsigned y = x * 0xbec78ba9u + 0xb373d6c1u;
    y ^= y >> 13;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xce076e67u; else y ^= 0x45b145a7u;
    y -= x >> 6;
    y *= 0xf5ddba55u;
    return y ^ (y >> 16);
}
unsigned f3783(unsigned x)
{
    unsigned y = x * 0x9d4be43fu + 0x5ecf429fu;
    y ^= y >> 13;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x6a85ffedu; else y ^= 0x0b900fb5u;
    y -= x >> 6;
    y *= 0xec1e064bu;
    return y ^ (y >> 16);
}
unsigned f3784(unsigned x)
{
    unsigned y = x * 0x050e6085u + 0xb29f806du;
    y ^= y >> 6;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xa85914a3u; else y ^= 0xe9835533u;
    y -= x >> 2;
    y *= 0x495300f1u;
    return y ^ (y >> 16);
}
unsigned f3785(unsigned x)
{
    unsigned y = x * 0xe76c95fbu + 0x184a37abu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x6dd1fe09u; else y ^= 0x3fffc9a1u;
    y -= x >> 2;
    y *= 0x02de17c7u;
    return y ^ (y >> 16);
}
unsigned f3786(unsigned x)
{
    unsigned y = x * 0xa6608621u + 0x1cb70bd9u;
    y ^= y >> 14;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x4262599fu; else y ^= 0xa9627c7fu;
    y -= x >> 6;
    y *= 0xaa17e44du;
    return y ^ (y >> 16);
}
unsigned f3787(unsigned x)
{
    unsigned y = x * 0x2741fe77u + 0x97e57c77u;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x13ac70e5u; else y ^= 0x1f29b94du;
    y -= x >> 2;
    y *= 0xd9c78c03u;
    return y ^ (y >> 16);
}
unsigned f3788(unsigned x)
{
    unsigned y = x * 0x5d82f87du + 0x6461c505u;
    y ^= y >> 5;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x2e86995bu; else y ^= 0x47a4e78bu;
    y -= x >> 5;
    y *= 0x20452069u;
    return y ^ (y >> 16);
}
unsigned f3789(unsigned x)
{
    unsigned y = x * 0x34bef9b3u + 0xf710bd03u;
    y ^= y >> 3;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x3f099481u; else y ^= 0x1d536ab9u;
    y -= x >> 3;
    y *= 0x6b1efeffu;
    return y ^ (y >> 16);
}
unsigned f3790(unsigned x)
{
    unsigned y = x * 0xf8357399u + 0xf78ab7f1u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x1f81efd7u; else y ^= 0xd6ea8257u;
    y -= x >> 6;
    y *= 0xdbda3145u;
    return y ^ (y >> 16);
}
unsigned f3791(unsigned x)
{
    unsigned y = x * 0x228723afu + 0xa6fd654fu;
    y ^= y >> 11;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xb8dc64ddu; else y ^= 0xbaba29e5u;
    y -= x >> 3;
    y *= 0xc625ccbbu;
    return y ^ (y >> 16);
}
unsigned f3792(unsigned x)
{
    unsigned y = x * 0x934e7375u + 0x5f4cb09du;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x67e53913u; else y ^= 0xc9e8f8e3u;
    y -= x >> 7;
    y *= 0x169952e1u;
    return y ^ (y >> 16);
}
unsigned f3793(unsigned x)
{
    unsigned y = x * 0xb0ead86bu + 0x2deaa15bu;
    y ^= y >> 4;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xf1729df9u; else y ^= 0xdfbf02d1u;
    y -= x >> 7;
    y *= 0xb5d61137u;
    return y ^ (y >> 16);
}
unsigned f3794(unsigned x)
{
    unsigned y = x * 0xab973411u + 0x759e3b09u;
    y ^= y >> 10;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x3c52110fu; else y ^= 0x6ef7b72fu;
    y -= x >> 5;
    y *= 0x56a3813du;
    return y ^ (y >> 16);
}
unsigned f3795(unsigned x)
{
    unsigned y = x * 0x1ba333e7u + 0x08315d27u;
    y ^= y >> 12;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x7a90bbd5u; else y ^= 0x62d2c17du;
    y -= x >> 2;
    y *= 0xae5ea873u;
    return y ^ (y >> 16);
}
unsigned f3796(unsigned x)
{
    unsigned y = x * 0x3f67b16du + 0x3cbda335u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x5476d3cbu; else y ^= 0x435be93bu;
    y -= x >> 7;
    y *= 0x0dd47859u;
    return y ^ (y >> 16);
}
unsigned f3797(unsigned x)
{
    unsigned y = x * 0x5e4e1223u + 0x991044b3u;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xb64dfa71u; else y ^= 0x8421f1e9u;
    y -= x >> 5;
    y *= 0xdd5f2e6fu;
    return y ^ (y >> 16);
}
unsigned f3798(unsigned x)
{
    unsigned y = x * 0xfd02a789u + 0xa45cf521u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x46ca9d47u; else y ^= 0x4a547b07u;
    y -= x >> 3;
    y *= 0x51deb435u;
    return y ^ (y >> 16);
}
unsigned f3799(unsigned x)
{
    unsigned y = x * 0xcbaa0f1fu + 0xd737c3ffu;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xf6b055cdu; else y ^= 0xeb00e015u;
    y -= x >> 5;
    y *= 0xf8e3ff2bu;
    return y ^ (y >> 16);
}
unsigned f3800(unsigned x)
{
    unsigned y = x * 0x39b19265u + 0x488dfccdu;
    y ^= y >> 15;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xbb094983u; else y ^= 0x53e61893u;
    y -= x >> 6;
    y *= 0x292770d1u;
    return y ^ (y >> 16);
}
unsigned f3801(unsigned x)
{
    unsigned y = x * 0x939286dbu + 0x2116070bu;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x0a0889e9u; else y ^= 0x71179801u;
    y -= x >> 5;
    y *= 0x292236a7u;
    return y ^ (y >> 16);
}
unsigned f3802(unsigned x)
{
    unsigned y = x * 0x2da0ae01u + 0xf66e4639u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x4f6f747fu; else y ^= 0xdf672ddfu;
    y -= x >> 7;
    y *= 0xa862aa2du;
    return y ^ (y >> 16);
}
unsigned f3803(unsigned x)
{
    unsigned y = x * 0x93bb9557u + 0x64e2f9d7u;
    y ^= y >> 7;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xf00e12c5u; else y ^= 0xc74de5adu;
    y -= x >> 1;
    y *= 0x28f3b0e3u;
    return y ^ (y >> 16);
}
unsigned f3804(unsigned x)
{
    unsigned y = x * 0xb07af65du + 0x82931d65u;
    y ^= y >> 11;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xccb67a3bu; else y ^= 0x05cbe6ebu;
    y -= x >> 5;
    y *= 0xdcef1c49u;
    return y ^ (y >> 16);
}
unsigned f3805(unsigned x)
{
    unsigned y = x * 0x8f2e1693u + 0x886c4863u;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x33bb2c61u; else y ^= 0xc0775519u;
    y -= x >> 7;
    y *= 0x791309dfu;
    return y ^ (y >> 16);
}
unsigned f3806(unsigned x)
{
    unsigned y = x * 0x72c62779u + 0x3d358e51u;
    y ^= y >> 4;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x04d076b7u; else y ^= 0x97b22fb7u;
    y -= x >> 4;
    y *= 0x3ff24325u;
    return y ^ (y >> 16);
}
unsigned f3807(unsigned x)
{
    unsigned y = x * 0xa883a68fu + 0xbca15eafu;
    y ^= y >> 8;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x25e8d2bdu; else y ^= 0xcdbf3245u;
    y -= x >> 4;
    y *= 0x42179d9bu;
    return y ^ (y >> 16);
}
unsigned f3808(unsigned x)
{
    unsigned y = x * 0x6ffebd55u + 0x101e64fdu;
    y ^= y >> 13;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x786445f3u; else y ^= 0x5b2db443u;
    y -= x >> 6;
    y *= 0x2e345ac1u;
    return y ^ (y >> 16);
}
unsigned f3809(unsigned x)
{
    unsigned y = x * 0xbae2a14bu + 0x28df68bbu;
    y ^= y >> 4;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xf4aac1d9u; else y ^= 0xf8d48931u;
    y -= x >> 5;
    y *= 0x41318817u;
    return y ^ (y >> 16);
}
unsigned f3810(unsigned x)
{
    unsigned y = x * 0x1573f3f1u + 0x12522d69u;
    y ^= y >> 8;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x9f0983efu; else y ^= 0x1553e08fu;
    y -= x >> 6;
    y *= 0xa0bc5f1du;
    return y ^ (y >> 16);
}
unsigned f3811(unsigned x)
{
    unsigned y = x * 0xedba22c7u + 0x19fd5287u;
    y ^= y >> 11;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x5b6b75b5u; else y ^= 0x67d625ddu;
    y -= x >> 4;
    y *= 0xdba5a553u;
    return y ^ (y >> 16);
}
unsigned f3812(unsigned x)
{
    unsigned y = x * 0x59e3c74du + 0x1d7d3395u;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x6e448cabu; else y ^= 0xcb87e09bu;
    y -= x >> 5;
    y *= 0x222c0c39u;
    return y ^ (y >> 16);
}
unsigned f3813(unsigned x)
{
    unsigned y = x * 0x9f3e0703u + 0xa117c813u;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x67c82a51u; else y ^= 0x36fe9449u;
    y -= x >> 7;
    y *= 0x3509914fu;
    return y ^ (y >> 16);
}
unsigned f3814(unsigned x)
{
    unsigned y = x * 0xc1d6f369u + 0xb11f8381u;
    y ^= y >> 10;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x7b427c27u; else y ^= 0x6886a067u;
    y -= x >> 4;
    y *= 0xbcdbde15u;
    return y ^ (y >> 16);
}
unsigned f3815(unsigned x)
{
    unsigned y = x * 0x81a2e9ffu + 0x4e1d355fu;
    y ^= y >> 12;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x8f2cdbadu; else y ^= 0x34102075u;
    y -= x >> 3;
    y *= 0xe43fa80bu;
    return y ^ (y >> 16);
}
unsigned f3816(unsigned x)
{
    unsigned y = x * 0x0cbcf445u + 0x2f78e92du;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xd3552e63u; else y ^= 0xb132cbf3u;
    y -= x >> 7;
    y *= 0x5db710b1u;
    return y ^ (y >> 16);
}
unsigned f3817(unsigned x)
{
    unsigned y = x * 0x871a27bbu + 0x7219c66bu;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x113045c9u; else y ^= 0xc780d661u;
    y -= x >> 5;
    y *= 0xa3330587u;
    return y ^ (y >> 16);
}
unsigned f3818(unsigned x)
{
    unsigned y = x * 0x06c805e1u + 0x4034f099u;
    y ^= y >> 13;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x672f3f5fu; else y ^= 0x3520cf3fu;
    y -= x >> 5;
    y *= 0xe7d7a00du;
    return y ^ (y >> 16);
}
unsigned f3819(unsigned x)
{
    unsigned y = x * 0xf88ddc37u + 0x15436737u;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x62afe4a5u; else y ^= 0x1766820du;
    y -= x >> 5;
    y *= 0x155385c3u;
    return y ^ (y >> 16);
}
unsigned f3820(unsigned x)
{
    unsigned y = x * 0xbb89243du + 0xe4d6e5c5u;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xa4e00b1bu; else y ^= 0xa6e2d64bu;
    y -= x >> 5;
    y *= 0xf4e24829u;
    return y ^ (y >> 16);
}
unsigned f3821(unsigned x)
{
    unsigned y = x * 0xd31ce373u + 0x8cc5c3c3u;
    y ^= y >> 9;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x1dabf441u; else y ^= 0x3022af79u;
    y -= x >> 3;
    y *= 0x80d1c4bfu;
    return y ^ (y >> 16);
}
unsigned f3822(unsigned x)
{
    unsigned y = x * 0x054c0b59u + 0x8ae5d4b1u;
    y ^= y >> 6;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x9c8fad97u; else y ^= 0xc814cd17u;
    y -= x >> 1;
    y *= 0xfe228505u;
    return y ^ (y >> 16);
}
unsigned f3823(unsigned x)
{
    unsigned y = x * 0x4856d96fu + 0x5c4e480fu;
    y ^= y >> 6;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xb1e3709du; else y ^= 0xbeceaaa5u;
    y -= x >> 6;
    y *= 0x169b1e7bu;
    return y ^ (y >> 16);
}
unsigned f3824(unsigned x)
{
    unsigned y = x * 0x35333735u + 0x27d8895du;
    y ^= y >> 6;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xcbfb02d3u; else y ^= 0xd5285fa3u;
    y -= x >> 5;
    y *= 0x6a6692a1u;
    return y ^ (y >> 16);
}
unsigned f3825(unsigned x)
{
    unsigned y = x * 0xfd381a2bu + 0xcf58201bu;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xd23015b9u; else y ^= 0xa9677f91u;
    y -= x >> 7;
    y *= 0x2515aef7u;
    return y ^ (y >> 16);
}
unsigned f3826(unsigned x)
{
    unsigned y = x * 0x5013e3d1u + 0x2ac18fc9u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x6cafa6cfu; else y ^= 0x1cf0f9efu;
    y -= x >> 1;
    y *= 0xbc9b6cfdu;
    return y ^ (y >> 16);
}
unsigned f3827(unsigned x)
{
    unsigned y = x * 0x63e5c1a7u + 0x763837e7u;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x5aa25f95u; else y ^= 0x90b9fa3du;
    y -= x >> 1;
    y *= 0x519c5233u;
    return y ^ (y >> 16);
}
unsigned f3828(unsigned x)
{
    unsigned y = x * 0x1c120d2du + 0xcfbb33f5u;
    y ^= y >> 12;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xe107f58bu; else y ^= 0x2fefc7fbu;
    y -= x >> 6;
    y *= 0xdf28d019u;
    return y ^ (y >> 16);
}
unsigned f3829(unsigned x)
{
    unsigned y = x * 0x4c29abe3u + 0x72e93b73u;
    y ^= y >> 6;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x2b5d8a31u; else y ^= 0x080ea6a9u;
    y -= x >> 4;
    y *= 0xb4baa42fu;
    return y ^ (y >> 16);
}
unsigned f3830(unsigned x)
{
    unsigned y = x * 0xfafc6f49u + 0x211381e1u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x9be70b07u; else y ^= 0xd35fb5c7u;
    y -= x >> 7;
    y *= 0x480d37f5u;
    return y ^ (y >> 16);
}
unsigned f3831(unsigned x)
{
    unsigned y = x * 0x86ae74dfu + 0x419796bfu;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x3433918du; else y ^= 0x0e95d0d5u;
    y -= x >> 4;
    y *= 0x752900ebu;
    return y ^ (y >> 16);
}
unsigned f3832(unsigned x)
{
    unsigned y = x * 0x4d688625u + 0xb238458du;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x9f34c343u; else y ^= 0xa4016f53u;
    y -= x >> 4;
    y *= 0x71b9e091u;
    return y ^ (y >> 16);
}
unsigned f3833(unsigned x)
{
    unsigned y = x * 0x36fb789bu + 0x68ed75cbu;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xad0131a9u; else y ^= 0x169384c1u;
    y -= x >> 6;
    y *= 0x3d888467u;
    return y ^ (y >> 16);
}
unsigned f3834(unsigned x)
{
    unsigned y = x * 0xda8e8dc1u + 0xe0630af9u;
    y ^= y >> 7;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x6d19ba3fu; else y ^= 0x14a7609fu;
    y -= x >> 5;
    y *= 0xe4aec5edu;
    return y ^ (y >> 16);
}
unsigned f3835(unsigned x)
{
    unsigned y = x * 0x3030d317u + 0x3e1ec497u;
    y ^= y >> 4;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x36c9e685u; else y ^= 0xa64b8e6du;
    y -= x >> 1;
    y *= 0xa8df0aa3u;
    return y ^ (y >> 16);
}
unsigned f3836(unsigned x)
{
    unsigned y = x * 0x78e5821du + 0x25051e25u;
    y ^= y >> 3;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x07fb4bfbu; else y ^= 0x3481b5abu;
    y -= x >> 4;
    y *= 0xcdd6a409u;
    return y ^ (y >> 16);
}
unsigned f3837(unsigned x)
{
    unsigned y = x * 0x78836053u + 0xa8b52f23u;
    y ^= y >> 12;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x6193ec21u; else y ^= 0x5ead79d9u;
    y -= x >> 4;
    y *= 0x81d32f9fu;
    return y ^ (y >> 16);
}
unsigned f3838(unsigned x)
{
    unsigned y = x * 0xf37f1f39u + 0xc5f38b11u;
    y ^= y >> 3;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x5d379477u; else y ^= 0x692a5a77u;
    y -= x >> 6;
    y *= 0xdda2f6e5u;
    return y ^ (y >> 16);
}
unsigned f3839(unsigned x)
{
    unsigned y = x * 0xcf78bc4fu + 0x921c216fu;
    y ^= y >> 9;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xd3043e7du; else y ^= 0xf3c09305u;
    y -= x >> 5;
    y *= 0x70a84f5bu;
    return y ^ (y >> 16);
}
unsigned f3840(unsigned x)
{
    unsigned y = x * 0xe823e115u + 0xef531dbdu;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x36a16fb3u; else y ^= 0x0870fb03u;
    y -= x >> 7;
    y *= 0xebe7fa81u;
    return y ^ (y >> 16);
}
unsigned f3841(unsigned x)
{
    unsigned y = x * 0xd2e3430bu + 0x6cecc77bu;
    y ^= y >> 15;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x09ba9999u; else y ^= 0x62cfe5f1u;
    y -= x >> 1;
    y *= 0x73fa85d7u;
    return y ^ (y >> 16);
}
unsigned f3842(unsigned x)
{
    unsigned y = x * 0x1a2f03b1u + 0x03446229u;
    y ^= y >> 6;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x8ebc79afu; else y ^= 0x7de7034fu;
    y -= x >> 1;
    y *= 0x9c78aaddu;
    return y ^ (y >> 16);
}
unsigned f3843(unsigned x)
{
    unsigned y = x * 0x1e9e1087u + 0xfffa0d47u;
    y ^= y >> 11;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x796d7975u; else y ^= 0x72563e9du;
    y -= x >> 5;
    y *= 0x403aaf13u;
    return y ^ (y >> 16);
}
unsigned f3844(unsigned x)
{
    unsigned y = x * 0x762a830du + 0xab4fa455u;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xe3b90e6bu; else y ^= 0x682b9f5bu;
    y -= x >> 5;
    y *= 0x0082c3f9u;
    return y ^ (y >> 16);
}
unsigned f3845(unsigned x)
{
    unsigned y = x * 0x830900c3u + 0x611c9ed3u;
    y ^= y >> 11;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x7bc61a11u; else y ^= 0x47aa2909u;
    y -= x >> 2;
    y *= 0x61ea670fu;
    return y ^ (y >> 16);
}
unsigned f3846(unsigned x)
{
    unsigned y = x * 0xc22b1b29u + 0xf790f041u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xe53049e7u; else y ^= 0xd9f7bb27u;
    y -= x >> 3;
    y *= 0xf0aac1d5u;
    return y ^ (y >> 16);
}
unsigned f3847(unsigned x)
{
    unsigned y = x * 0x2e44afbfu + 0xcbbee81fu;
    y ^= y >> 4;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x51fc776du; else y ^= 0x9e69f135u;
    y -= x >> 4;
    y *= 0xbe9809cbu;
    return y ^ (y >> 16);
}
unsigned f3848(unsigned x)
{
    unsigned y = x * 0xb6ec4805u + 0x97a411edu;
    y ^= y >> 13;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x98a00823u; else y ^= 0xaaea02b3u;
    y -= x >> 7;
    y *= 0x9be7e071u;
    return y ^ (y >> 16);
}
unsigned f3849(unsigned x)
{
    unsigned y = x * 0x642e797bu + 0xbf29152bu;
    y ^= y >> 9;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x33334d89u; else y ^= 0xeda7a321u;
    y -= x >> 7;
    y *= 0xd09ab347u;
    return y ^ (y >> 16);
}
unsigned f3850(unsigned x)
{
    unsigned y = x * 0xfdac45a1u + 0xf9509559u;
    y ^= y >> 15;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xd0a6e51fu; else y ^= 0x8412e1ffu;
    y -= x >> 1;
    y *= 0x87201bcdu;
    return y ^ (y >> 16);
}
unsigned f3851(unsigned x)
{
    unsigned y = x * 0x211c79f7u + 0x908d11f7u;
    y ^= y >> 3;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x23941865u; else y ^= 0x86d50acdu;
    y -= x >> 2;
    y *= 0xb98e3f83u;
    return y ^ (y >> 16);
}
unsigned f3852(unsigned x)
{
    unsigned y = x * 0x4ec80ffdu + 0xd8f5c685u;
    y ^= y >> 10;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x93003cdbu; else y ^= 0x1440850bu;
    y -= x >> 5;
    y *= 0xf9842fe9u;
    return y ^ (y >> 16);
}
unsigned f3853(unsigned x)
{
    unsigned y = x * 0xc3598d33u + 0x5cd28a83u;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x102b1401u; else y ^= 0x7a6fb439u;
    y -= x >> 1;
    y *= 0x078f4a7fu;
    return y ^ (y >> 16);
}
unsigned f3854(unsigned x)
{
    unsigned y = x * 0xad176319u + 0x8fb6b171u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xc9402b57u; else y ^= 0x980ad7d7u;
    y -= x >> 5;
    y *= 0x91ab98c5u;
    return y ^ (y >> 16);
}
unsigned f3855(unsigned x)
{
    unsigned y = x * 0x97614f2fu + 0x0622eacfu;
    y ^= y >> 9;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x6b833c5du; else y ^= 0xce6ceb65u;
    y -= x >> 5;
    y *= 0xc937303bu;
    return y ^ (y >> 16);
}
unsigned f3856(unsigned x)
{
    unsigned y = x * 0x7a08baf5u + 0x2b66221du;
    y ^= y >> 12;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x584f8c93u; else y ^= 0xa19f8663u;
    y -= x >> 2;
    y *= 0x7f709261u;
    return y ^ (y >> 16);
}
unsigned f3857(unsigned x)
{
    unsigned y = x * 0xe2dc1bebu + 0xa9355edbu;
    y ^= y >> 4;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x47024d79u; else y ^= 0x5265bc51u;
    y -= x >> 4;
    y *= 0x4c580cb7u;
    return y ^ (y >> 16);
}
unsigned f3858(unsigned x)
{
    unsigned y = x * 0xde7d5391u + 0x1c32a489u;
    y ^= y >> 9;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x7aa7fc8fu; else y ^= 0xcc4dfcafu;
    y -= x >> 1;
    y *= 0x9e8c18bdu;
    return y ^ (y >> 16);
}
unsigned f3859(unsigned x)
{
    unsigned y = x * 0xca5b0f67u + 0xb65ad2a7u;
    y ^= y >> 5;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0xa504c355u; else y ^= 0x1d82f2fdu;
    y -= x >> 3;
    y *= 0xa378bbf3u;
    return y ^ (y >> 16);
}
unsigned f3860(unsigned x)
{
    unsigned y = x * 0xc46528edu + 0x041284b5u;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xf94fd74bu; else y ^= 0xc7d366bbu;
    y -= x >> 7;
    y *= 0x6df1e7d9u;
    return y ^ (y >> 16);
}
unsigned f3861(unsigned x)
{
    unsigned y = x * 0x2dd405a3u + 0x9a49f233u;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x7fb9d9f1u; else y ^= 0x82291b69u;
    y -= x >> 6;
    y *= 0xce10d9efu;
    return y ^ (y >> 16);
}
unsigned f3862(unsigned x)
{
    unsigned y = x * 0x5d1af709u + 0xf3efcea1u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x9f9638c7u; else y ^= 0xe766b087u;
    y -= x >> 1;
    y *= 0x9fec7bb5u;
    return y ^ (y >> 16);
}
unsigned f3863(unsigned x)
{
    unsigned y = x * 0x57dd9a9fu + 0xa2ab297fu;
    y ^= y >> 6;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xc0bf8d4du; else y ^= 0x03648195u;
    y -= x >> 6;
    y *= 0x1f84c2abu;
    return y ^ (y >> 16);
}
unsigned f3864(unsigned x)
{
    unsigned y = x * 0xf08039e5u + 0x22944e4du;
    y ^= y >> 12;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x058efd03u; else y ^= 0x20848613u;
    y -= x >> 4;
    y *= 0xbef91051u;
    return y ^ (y >> 16);
}
unsigned f3865(unsigned x)
{
    unsigned y = x * 0x1bab2a5bu + 0x8a64a48bu;
    y ^= y >> 6;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x257e9969u; else y ^= 0x98153181u;
    y -= x >> 7;
    y *= 0x40e19227u;
    return y ^ (y >> 16);
}
unsigned f3866(unsigned x)
{
    unsigned y = x * 0x70d92d81u + 0xe9558fb9u;
    y ^= y >> 14;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x8d4ebfffu; else y ^= 0x257b535fu;
    y -= x >> 2;
    y *= 0x2363a1adu;
    return y ^ (y >> 16);
}
unsigned f3867(unsigned x)
{
    unsigned y = x * 0xbdc8d0d7u + 0xd9a64f57u;
    y ^= y >> 9;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xcc467a45u; else y ^= 0x47daf72du;
    y -= x >> 5;
    y *= 0xe9592463u;
    return y ^ (y >> 16);
}
unsigned f3868(unsigned x)
{
    unsigned y = x * 0x0f68cdddu + 0x9280dee5u;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x2ee6ddbbu; else y ^= 0x07b7446bu;
    y -= x >> 1;
    y *= 0x35a2ebc9u;
    return y ^ (y >> 16);
}
unsigned f3869(unsigned x)
{
    unsigned y = x * 0xc3976a13u + 0x05b5d5e3u;
    y ^= y >> 4;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xe6296be1u; else y ^= 0xedc15e99u;
    y -= x >> 4;
    y *= 0x297e155fu;
    return y ^ (y >> 16);
}
unsigned f3870(unsigned x)
{
    unsigned y = x * 0xcdccd6f9u + 0x458747d1u;
    y ^= y >> 14;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x6f217237u; else y ^= 0x8dce4537u;
    y -= x >> 4;
    y *= 0xb9746aa5u;
    return y ^ (y >> 16);
}
unsigned f3871(unsigned x)
{
    unsigned y = x * 0x8588920fu + 0xfc7aa42fu;
    y ^= y >> 12;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xc9986a3du; else y ^= 0xacabb3c5u;
    y -= x >> 4;
    y *= 0xe53fc11bu;
    return y ^ (y >> 16);
}
unsigned f3872(unsigned x)
{
    unsigned y = x * 0xc819c4d5u + 0x1ce9967du;
    y ^= y >> 14;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x9cfd5973u; else y ^= 0x294c01c3u;
    y -= x >> 2;
    y *= 0x9db85a41u;
    return y ^ (y >> 16);
}
unsigned f3873(unsigned x)
{
    unsigned y = x * 0x201aa4cbu + 0x87c9e63bu;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x61bf3159u; else y ^= 0x618102b1u;
    y -= x >> 7;
    y *= 0xd8a64397u;
    return y ^ (y >> 16);
}
unsigned f3874(unsigned x)
{
    unsigned y = x * 0xb3b6d371u + 0x31e456e9u;
    y ^= y >> 6;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x31ea2f6fu; else y ^= 0x383de60fu;
    y -= x >> 6;
    y *= 0x8d0db69du;
    return y ^ (y >> 16);
}
unsigned f3875(unsigned x)
{
    unsigned y = x * 0x1f94be47u + 0xb4728807u;
    y ^= y >> 14;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xb6a03d35u; else y ^= 0x1f18175du;
    y -= x >> 1;
    y *= 0x434e78d3u;
    return y ^ (y >> 16);
}
unsigned f3876(unsigned x)
{
    unsigned y = x * 0xcef9fecdu + 0x29dbd515u;
    y ^= y >> 3;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xf0c4502bu; else y ^= 0xfe7f1e1bu;
    y -= x >> 6;
    y *= 0x3b2e3bb9u;
    return y ^ (y >> 16);
}
unsigned f3877(unsigned x)
{
    unsigned y = x * 0x0282ba83u + 0x29093593u;
    y ^= y >> 10;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x09f0c9d1u; else y ^= 0x7fe37dc9u;
    y -= x >> 2;
    y *= 0x16a5fccfu;
    return y ^ (y >> 16);
}
unsigned f3878(unsigned x)
{
    unsigned y = x * 0x3d8402e9u + 0x91881d01u;
    y ^= y >> 5;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x1f90d7a7u; else y ^= 0x82c495e7u;
    y -= x >> 7;
    y *= 0x2b0a6595u;
    return y ^ (y >> 16);
}
unsigned f3879(unsigned x)
{
    unsigned y = x * 0x6ef1357fu + 0x18745adfu;
    y ^= y >> 7;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xc4b4d32du; else y ^= 0x595d81f5u;
    y -= x >> 2;
    y *= 0x42e72b8bu;
    return y ^ (y >> 16);
}
unsigned f3880(unsigned x)
{
    unsigned y = x * 0x8d5c5bc5u + 0x11e0faadu;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xf7f9a1e3u; else y ^= 0x3b68f973u;
    y -= x >> 6;
    y *= 0x69a57031u;
    return y ^ (y >> 16);
}
unsigned f3881(unsigned x)
{
    unsigned y = x * 0xb6698b3bu + 0x3c3823ebu;
    y ^= y >> 4;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x319b1549u; else y ^= 0x1d342fe1u;
    y -= x >> 2;
    y *= 0x7ed52107u;
    return y ^ (y >> 16);
}
unsigned f3882(unsigned x)
{
    unsigned y = x * 0xe0cd4561u + 0x4ac9fa19u;
    y ^= y >> 12;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x2a894adfu; else y ^= 0x36f8b4bfu;
    y -= x >> 3;
    y *= 0x79b1578du;
    return y ^ (y >> 16);
}
unsigned f3883(unsigned x)
{
    unsigned y = x * 0x04add7b7u + 0x02827cb7u;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xc0190c25u; else y ^= 0xf435538du;
    y -= x >> 5;
    y *= 0xa637b943u;
    return y ^ (y >> 16);
}
unsigned f3884(unsigned x)
{
    unsigned y = x * 0xf8ffbbbdu + 0xdf7e6745u;
    y ^= y >> 14;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x10a72e9bu; else y ^= 0x2c7df3cbu;
    y -= x >> 1;
    y *= 0x6bead7a9u;
    return y ^ (y >> 16);
}
unsigned f3885(unsigned x)
{
    unsigned y = x * 0x5534f6f3u + 0xdbf71143u;
    y ^= y >> 9;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x4c46f3c1u; else y ^= 0x5efa78f9u;
    y -= x >> 2;
    y *= 0x8b17903fu;
    return y ^ (y >> 16);
}
unsigned f3886(unsigned x)
{
    unsigned y = x * 0x1d577ad9u + 0x00bd4e31u;
    y ^= y >> 7;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xe9536917u; else y ^= 0x9f8ca297u;
    y -= x >> 2;
    y *= 0xe0356c85u;
    return y ^ (y >> 16);
}
unsigned f3887(unsigned x)
{
    unsigned y = x * 0x0b6684efu + 0x553b4d8fu;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xa77bc81du; else y ^= 0xe854ec25u;
    y -= x >> 6;
    y *= 0xd5ba01fbu;
    return y ^ (y >> 16);
}
unsigned f3888(unsigned x)
{
    unsigned y = x * 0x9b8efeb5u + 0x80b57addu;
    y ^= y >> 8;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x3ca2d653u; else y ^= 0x040e6d23u;
    y -= x >> 6;
    y *= 0x6b775221u;
    return y ^ (y >> 16);
}
unsigned f3889(unsigned x)
{
    unsigned y = x * 0xc996ddabu + 0x68425d9bu;
    y ^= y >> 11;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x5da94539u; else y ^= 0x3579b911u;
    y -= x >> 6;
    y *= 0x4f5d2a77u;
    return y ^ (y >> 16);
}
unsigned f3890(unsigned x)
{
    unsigned y = x * 0x5c938351u + 0x3cb17949u;
    y ^= y >> 6;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x41fb124fu; else y ^= 0x8dcebf6fu;
    y -= x >> 1;
    y *= 0x9e35847du;
    return y ^ (y >> 16);
}
unsigned f3891(unsigned x)
{
    unsigned y = x * 0xe2c31d27u + 0x31592d67u;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x7377e715u; else y ^= 0x7fedabbdu;
    y -= x >> 4;
    y *= 0xb3b3e5b3u;
    return y ^ (y >> 16);
}
unsigned f3892(unsigned x)
{
    unsigned y = x * 0xca2104adu + 0x68839575u;
    y ^= y >> 8;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xe50e790bu; else y ^= 0x17c6c57bu;
    y -= x >> 7;
    y *= 0xa7efbf99u;
    return y ^ (y >> 16);
}
unsigned f3893(unsigned x)
{
    unsigned y = x * 0x830d1f63u + 0xf3f268f3u;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x9922e9b1u; else y ^= 0x45315029u;
    y -= x >> 7;
    y *= 0xe521cfafu;
    return y ^ (y >> 16);
}
unsigned f3894(unsigned x)
{
    unsigned y = x * 0x011e3ec9u + 0x07b1db61u;
    y ^= y >> 7;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xc5982687u; else y ^= 0x4f296b47u;
    y -= x >> 1;
    y *= 0x533c7f75u;
    return y ^ (y >> 16);
}
unsigned f3895(unsigned x)
{
    unsigned y = x * 0x6af7805fu + 0x1b327c3fu;
    y ^= y >> 13;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x0e14490du; else y ^= 0xb82cf255u;
    y -= x >> 2;
    y *= 0x1fb7446bu;
    return y ^ (y >> 16);
}
unsigned f3896(unsigned x)
{
    unsigned y = x * 0x0cb8ada5u + 0xa062170du;
    y ^= y >> 5;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x4dd7f6c3u; else y ^= 0x0e2f5cd3u;
    y -= x >> 4;
    y *= 0xd6a50011u;
    return y ^ (y >> 16);
}
unsigned f3897(unsigned x)
{
    unsigned y = x * 0xd9619c1bu + 0xa23b934bu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x3140c129u; else y ^= 0x405c9e41u;
    y -= x >> 7;
    y *= 0x86ed5fe7u;
    return y ^ (y >> 16);
}
unsigned f3898(unsigned x)
{
    unsigned y = x * 0xa6408d41u + 0xf405d479u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xbbce85bfu; else y ^= 0x92a3061fu;
    y -= x >> 2;
    y *= 0xb6413d6du;
    return y ^ (y >> 16);
}
unsigned f3899(unsigned x)
{
    unsigned y = x * 0x00438e97u + 0x10399a17u;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x7a43ce05u; else y ^= 0x12bc1fedu;
    y -= x >> 5;
    y *= 0x2a21fe23u;
    return y ^ (y >> 16);
}
unsigned f3900(unsigned x)
{
    unsigned y = x * 0xb5c4d99du + 0x49c65fa5u;
    y ^= y >> 6;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xb9392f7bu; else y ^= 0xfc2c932bu;
    y -= x >> 4;
    y *= 0xb213f389u;
    return y ^ (y >> 16);
}
unsigned f3901(unsigned x)
{
    unsigned y = x * 0x202a33d3u + 0xf42e3ca3u;
    y ^= y >> 7;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x573baba1u; else y ^= 0xb0730359u;
    y -= x >> 2;
    y *= 0x5bd3bb1fu;
    return y ^ (y >> 16);
}
unsigned f3902(unsigned x)
{
    unsigned y = x * 0x8f6f4eb9u + 0x96b0c491u;
    y ^= y >> 14;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xde4e0ff7u; else y ^= 0x3e5deff7u;
    y -= x >> 3;
    y *= 0x7d269e65u;
    return y ^ (y >> 16);
}
unsigned f3903(unsigned x)
{
    unsigned y = x * 0x267327cfu + 0x8c7ce6efu;
    y ^= y >> 15;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x2b6555fdu; else y ^= 0xd7409485u;
    y -= x >> 1;
    y *= 0xf79df2dbu;
    return y ^ (y >> 16);
}
unsigned f3904(unsigned x)
{
    unsigned y = x * 0xa9a06895u + 0x8fa1cf3du;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x3b380333u; else y ^= 0x727ec883u;
    y -= x >> 7;
    y *= 0xb9657a01u;
    return y ^ (y >> 16);
}
unsigned f3905(unsigned x)
{
    unsigned y = x * 0x6a48c68bu + 0x0636c4fbu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x6a788919u; else y ^= 0x2fa7df71u;
    y -= x >> 4;
    y *= 0xf2f4c157u;
    return y ^ (y >> 16);
}
unsigned f3906(unsigned x)
{
    unsigned y = x * 0x47cb6331u + 0x70f20ba9u;
    y ^= y >> 5;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xc452a52fu; else y ^= 0x351888cfu;
    y -= x >> 5;
    y *= 0x743b825du;
    return y ^ (y >> 16);
}
unsigned f3907(unsigned x)
{
    unsigned y = x * 0xe45e2c07u + 0x8026c2c7u;
    y ^= y >> 9;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x8cc3c0f5u; else y ^= 0xc4dbb01du;
    y -= x >> 7;
    y *= 0x54a10293u;
    return y ^ (y >> 16);
}
unsigned f3908(unsigned x)
{
    unsigned y = x * 0x56123a8du + 0x07e1c5d5u;
    y ^= y >> 8;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x3d2651ebu; else y ^= 0x7b425cdbu;
    y -= x >> 1;
    y *= 0x1fee7379u;
    return y ^ (y >> 16);
}
unsigned f3909(unsigned x)
{
    unsigned y = x * 0xfd6b3443u + 0xbd9d8c53u;
    y ^= y >> 7;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x58083991u; else y ^= 0x126a9289u;
    y -= x >> 1;
    y *= 0x6efc528fu;
    return y ^ (y >> 16);
}
unsigned f3910(unsigned x)
{
    unsigned y = x * 0x71a1aaa9u + 0x49c509c1u;
    y ^= y >> 9;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xfe242567u; else y ^= 0x0bad30a7u;
    y -= x >> 4;
    y *= 0xc5bac955u;
    return y ^ (y >> 16);
}
unsigned f3911(unsigned x)
{
    unsigned y = x * 0xcf687b3fu + 0x34fd8d9fu;
    y ^= y >> 14;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xb915eeedu; else y ^= 0x33aad2b5u;
    y -= x >> 4;
    y *= 0xf8ed0d4bu;
    return y ^ (y >> 16);
}
unsigned f3912(unsigned x)
{
    unsigned y = x * 0xd9cd2f85u + 0x84efa36du;
    y ^= y >> 12;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xb121fba3u; else y ^= 0x876fb033u;
    y -= x >> 7;
    y *= 0xecafbff1u;
    return y ^ (y >> 16);
}
unsigned f3913(unsigned x)
{
    unsigned y = x * 0x758b5cfbu + 0xe606f2abu;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x2a279d09u; else y ^= 0x80e67ca1u;
    y -= x >> 5;
    y *= 0x61a24ec7u;
    return y ^ (y >> 16);
}
unsigned f3914(unsigned x)
{
    unsigned y = x * 0xc5eb0521u + 0xf7611ed9u;
    y ^= y >> 7;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xe096709fu; else y ^= 0xae92477fu;
    y -= x >> 2;
    y *= 0x714b534du;
    return y ^ (y >> 16);
}
unsigned f3915(unsigned x)
{
    unsigned y = x * 0xc701f577u + 0x23e3a777u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x61febfe5u; else y ^= 0xa6475c4du;
    y -= x >> 4;
    y *= 0x7b0ff303u;
    return y ^ (y >> 16);
}
unsigned f3916(unsigned x)
{
    unsigned y = x * 0x5bf0277du + 0x5730c805u;
    y ^= y >> 5;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xf594e05bu; else y ^= 0x4c5b228bu;
    y -= x >> 3;
    y *= 0x49d63f69u;
    return y ^ (y >> 16);
}
unsigned f3917(unsigned x)
{
    unsigned y = x * 0x986f20b3u + 0x3ef35803u;
    y ^= y >> 3;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xc7bf9381u; else y ^= 0x0082fdb9u;
    y -= x >> 5;
    y *= 0x572a95ffu;
    return y ^ (y >> 16);
}
unsigned f3918(unsigned x)
{
    unsigned y = x * 0x43cc5299u + 0x98b9aaf1u;
    y ^= y >> 6;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x008966d7u; else y ^= 0xf75a2d57u;
    y -= x >> 6;
    y *= 0xf3800045u;
    return y ^ (y >> 16);
}
unsigned f3919(unsigned x)
{
    unsigned y = x * 0x60267aafu + 0xba57704fu;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xe78d13ddu; else y ^= 0xcb46ace5u;
    y -= x >> 7;
    y *= 0xf3e393bbu;
    return y ^ (y >> 16);
}
unsigned f3920(unsigned x)
{
    unsigned y = x * 0x93860275u + 0xfe86939du;
    y ^= y >> 6;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x68b4e013u; else y ^= 0x913513e3u;
    y -= x >> 6;
    y *= 0x043ad1e1u;
    return y ^ (y >> 16);
}
unsigned f3921(unsigned x)
{
    unsigned y = x * 0xd9285f6bu + 0x793f1c5bu;
    y ^= y >> 15;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xe3e4fcf9u; else y ^= 0x6d6375d1u;
    y -= x >> 5;
    y *= 0x11e50837u;
    return y ^ (y >> 16);
}
unsigned f3922(unsigned x)
{
    unsigned y = x * 0x90167311u + 0x3efe0e09u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x5e68e80fu; else y ^= 0x3233422fu;
    y -= x >> 3;
    y *= 0x1d57b03du;
    return y ^ (y >> 16);
}
unsigned f3923(unsigned x)
{
    unsigned y = x * 0x00ddeae7u + 0x0ff34827u;
    y ^= y >> 8;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x9fbbcad5u; else y ^= 0xeeba247du;
    y -= x >> 4;
    y *= 0x520dcf73u;
    return y ^ (y >> 16);
}
unsigned f3924(unsigned x)
{
    unsigned y = x * 0x7f05a06du + 0x4bce6635u;
    y ^= y >> 3;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xac03dacbu; else y ^= 0xec89e43bu;
    y -= x >> 6;
    y *= 0x3ae25759u;
    return y ^ (y >> 16);
}
unsigned f3925(unsigned x)
{
    unsigned y = x * 0x8b94f923u + 0x24a29fb3u;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x1d58b971u; else y ^= 0x63e744e9u;
    y -= x >> 2;
    y *= 0x75ad856fu;
    return y ^ (y >> 16);
}
unsigned f3926(unsigned x)
{
    unsigned y = x * 0x84c64689u + 0x0719a821u;
    y ^= y >> 12;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x41acd447u; else y ^= 0x9367e607u;
    y -= x >> 4;
    y *= 0x1bbd4335u;
    return y ^ (y >> 16);
}
unsigned f3927(unsigned x)
{
    unsigned y = x * 0xabbc261fu + 0x8bed8effu;
    y ^= y >> 9;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x4df1c4cdu; else y ^= 0xdbaf2315u;
    y -= x >> 4;
    y *= 0x5d80862bu;
    return y ^ (y >> 16);
}
unsigned f3928(unsigned x)
{
    unsigned y = x * 0x4bd1e165u + 0xf2619fcdu;
    y ^= y >> 12;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x97cfb083u; else y ^= 0x71c1f393u;
    y -= x >> 1;
    y *= 0x3e7dafd1u;
    return y ^ (y >> 16);
}
unsigned f3929(unsigned x)
{
    unsigned y = x * 0xc7decddbu + 0x8d32420bu;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x4e07a8e9u; else y ^= 0x1a29cb01u;
    y -= x >> 1;
    y *= 0x236beda7u;
    return y ^ (y >> 16);
}
unsigned f3930(unsigned x)
{
    unsigned y = x * 0xf084ad01u + 0xa333d939u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xc4590b7fu; else y ^= 0x9cde78dfu;
    y -= x >> 1;
    y *= 0xaf07992du;
    return y ^ (y >> 16);
}
unsigned f3931(unsigned x)
{
    unsigned y = x * 0x7b610c57u + 0x7a98a4d7u;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xca81e1c5u; else y ^= 0x2daf08adu;
    y -= x >> 7;
    y *= 0x6af997e3u;
    return y ^ (y >> 16);
}
unsigned f3932(unsigned x)
{
    unsigned y = x * 0x6db9a55du + 0x8995a065u;
    y ^= y >> 15;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xdeb2413bu; else y ^= 0x4ea1a1ebu;
    y -= x >> 7;
    y *= 0xa0e9bb49u;
    return y ^ (y >> 16);
}
unsigned f3933(unsigned x)
{
    unsigned y = x * 0xfdfbbd93u + 0x88de6363u;
    y ^= y >> 11;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x0a8aab61u; else y ^= 0xa9826819u;
    y -= x >> 6;
    y *= 0xc49420dfu;
    return y ^ (y >> 16);
}
unsigned f3934(unsigned x)
{
    unsigned y = x * 0x86268679u + 0x54300151u;
    y ^= y >> 6;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x0e7d6db7u; else y ^= 0x73995ab7u;
    y -= x >> 1;
    y *= 0x92799225u;
    return y ^ (y >> 16);
}
unsigned f3935(unsigned x)
{
    unsigned y = x * 0xcdf87d8fu + 0x92e2e9afu;
    y ^= y >> 9;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xda2b01bdu; else y ^= 0x123f3545u;
    y -= x >> 3;
    y *= 0xbf82e49bu;
    return y ^ (y >> 16);
}
unsigned f3936(unsigned x)
{
    unsigned y = x * 0xe677cc55u + 0xfe3bc7fdu;
    y ^= y >> 10;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x61116cf3u; else y ^= 0x58c94f43u;
    y -= x >> 2;
    y *= 0x74af59c1u;
    return y ^ (y >> 16);
}
unsigned f3937(unsigned x)
{
    unsigned y = x * 0x392da84bu + 0x34f363bbu;
    y ^= y >> 7;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x51a6a0d9u; else y ^= 0xc8047c31u;
    y -= x >> 6;
    y *= 0x06a5ff17u;
    return y ^ (y >> 16);
}
unsigned f3938(unsigned x)
{
    unsigned y = x * 0xfc2cb2f1u + 0x532d8069u;
    y ^= y >> 13;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x41b5daefu; else y ^= 0x2536eb8fu;
    y -= x >> 1;
    y *= 0x13c20e1du;
    return y ^ (y >> 16);
}
unsigned f3939(unsigned x)
{
    unsigned y = x * 0x20ba59c7u + 0x6bd6bd87u;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x359804b5u; else y ^= 0x7a6108ddu;
    y -= x >> 7;
    y *= 0xa3f24c53u;
    return y ^ (y >> 16);
}
unsigned f3940(unsigned x)
{
    unsigned y = x * 0xbd33364du + 0x74217695u;
    y ^= y >> 6;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x309f13abu; else y ^= 0x8b355b9bu;
    y -= x >> 1;
    y *= 0xbc836b39u;
    return y ^ (y >> 16);
}
unsigned f3941(unsigned x)
{
    unsigned y = x * 0x13826e03u + 0xa399a313u;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x6bcc6951u; else y ^= 0xf1ff6749u;
    y -= x >> 6;
    y *= 0x46ad684fu;
    return y ^ (y >> 16);
}
unsigned f3942(unsigned x)
{
    unsigned y = x * 0x5c441269u + 0xab07b681u;
    y ^= y >> 5;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x14aa3327u; else y ^= 0xdd718b67u;
    y -= x >> 4;
    y *= 0xda7bed15u;
    return y ^ (y >> 16);
}
unsigned f3943(unsigned x)
{
    unsigned y = x * 0x9b6a80ffu + 0xe21a805fu;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xc0dfcaadu; else y ^= 0xbc11e375u;
    y -= x >> 5;
    y *= 0x2869af0bu;
    return y ^ (y >> 16);
}
unsigned f3944(unsigned x)
{
    unsigned y = x * 0xa5fec345u + 0x97900c2du;
    y ^= y >> 14;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x43d91563u; else y ^= 0x73be26f3u;
    y -= x >> 1;
    y *= 0x0ac6cfb1u;
    return y ^ (y >> 16);
}
unsigned f3945(unsigned x)
{
    unsigned y = x * 0x5953eebbu + 0x7955816bu;
    y ^= y >> 15;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xfa98e4c9u; else y ^= 0x037e8961u;
    y -= x >> 1;
    y *= 0xecc23c87u;
    return y ^ (y >> 16);
}
unsigned f3946(unsigned x)
{
    unsigned y = x * 0x82c584e1u + 0x81d60399u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x1e8e565fu; else y ^= 0x0b9f9a3fu;
    y -= x >> 2;
    y *= 0xdfae0f0du;
    return y ^ (y >> 16);
}
unsigned f3947(unsigned x)
{
    unsigned y = x * 0x4bd8d337u + 0x6d709237u;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xf30533a5u; else y ^= 0xa3cb250du;
    y -= x >> 2;
    y *= 0x97d6ecc3u;
    return y ^ (y >> 16);
}
unsigned f3948(unsigned x)
{
    unsigned y = x * 0xd959533du + 0x5ecce8c5u;
    y ^= y >> 14;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xd989521bu; else y ^= 0x9098114bu;
    y -= x >> 7;
    y *= 0x51066729u;
    return y ^ (y >> 16);
}
unsigned f3949(unsigned x)
{
    unsigned y = x * 0x5cc80a73u + 0x7a875ec3u;
    y ^= y >> 14;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x3854f341u; else y ^= 0x41c94279u;
    y -= x >> 6;
    y *= 0x77885bbfu;
    return y ^ (y >> 16);
}
unsigned f3950(unsigned x)
{
    unsigned y = x * 0xce35ea59u + 0xd26bc7b1u;
    y ^= y >> 12;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xd2a22497u; else y ^= 0x78337817u;
    y -= x >> 2;
    y *= 0x954b5405u;
    return y ^ (y >> 16);
}
unsigned f3951(unsigned x)
{
    unsigned y = x * 0x1161306fu + 0x6637530fu;
    y ^= y >> 15;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x6d771f9du; else y ^= 0xf6022da5u;
    y -= x >> 6;
    y *= 0x9b73e57bu;
    return y ^ (y >> 16);
}
unsigned f3952(unsigned x)
{
    unsigned y = x * 0x1badc635u + 0x3b996c5du;
    y ^= y >> 11;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x8c45a9d3u; else y ^= 0x9dd37aa3u;
    y -= x >> 5;
    y *= 0xdf7b11a1u;
    return y ^ (y >> 16);
}
unsigned f3953(unsigned x)
{
    unsigned y = x * 0xf950a12bu + 0x08eb9b1bu;
    y ^= y >> 7;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x677574b9u; else y ^= 0xd4e2f291u;
    y -= x >> 3;
    y *= 0x37afa5f7u;
    return y ^ (y >> 16);
}
unsigned f3954(unsigned x)
{
    unsigned y = x * 0xfec622d1u + 0x95d862c9u;
    y ^= y >> 12;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x2bb17dcfu; else y ^= 0x4a3b84efu;
    y -= x >> 5;
    y *= 0x3db29bfdu;
    return y ^ (y >> 16);
}
unsigned f3955(unsigned x)
{
    unsigned y = x * 0x386b78a7u + 0x3ae922e7u;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xc3906e95u; else y ^= 0x60a85d3du;
    y -= x >> 1;
    y *= 0x0e467933u;
    return y ^ (y >> 16);
}
unsigned f3956(unsigned x)
{
    unsigned y = x * 0xf4d2fc2du + 0xbcb2f6f5u;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x15effc8bu; else y ^= 0xd2dcc2fbu;
    y -= x >> 3;
    y *= 0x9489af19u;
    return y ^ (y >> 16);
}
unsigned f3957(unsigned x)
{
    unsigned y = x * 0x472b92e3u + 0x911a9673u;
    y ^= y >> 7;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x721b4931u; else y ^= 0xb10af9a9u;
    y -= x >> 7;
    y *= 0xbb73fb2fu;
    return y ^ (y >> 16);
}
unsigned f3958(unsigned x)
{
    unsigned y = x * 0x45d30e49u + 0x5ce734e1u;
    y ^= y >> 11;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x07944207u; else y ^= 0xfce220c7u;
    y -= x >> 6;
    y *= 0x732ec6f5u;
    return y ^ (y >> 16);
}
unsigned f3959(unsigned x)
{
    unsigned y = x * 0xc5eb8bdfu + 0x959c61bfu;
    y ^= y >> 8;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x7218008du; else y ^= 0xdcab13d5u;
    y -= x >> 7;
    y *= 0x80a087ebu;
    return y ^ (y >> 16);
}
unsigned f3960(unsigned x)
{
    unsigned y = x * 0x178bd525u + 0x9f52e88du;
    y ^= y >> 9;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xc3362a43u; else y ^= 0x0ffc4a53u;
    y -= x >> 5;
    y *= 0x3c431f91u;
    return y ^ (y >> 16);
}
unsigned f3961(unsigned x)
{
    unsigned y = x * 0xfee2bf9bu + 0xe808b0cbu;
    y ^= y >> 5;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xb99350a9u; else y ^= 0xf03cb7c1u;
    y -= x >> 7;
    y *= 0xea1d3b67u;
    return y ^ (y >> 16);
}
unsigned f3962(unsigned x)
{
    unsigned y = x * 0x85658cc1u + 0x599f9df9u;
    y ^= y >> 5;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x32ae513fu; else y ^= 0x44edab9fu;
    y -= x >> 7;
    y *= 0xdf76b4edu;
    return y ^ (y >> 16);
}
unsigned f3963(unsigned x)
{
    unsigned y = x * 0x72e14a17u + 0x71836f97u;
    y ^= y >> 11;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x06c0b585u; else y ^= 0x7f73b16du;
    y -= x >> 1;
    y *= 0x6b9ff1a3u;
    return y ^ (y >> 16);
}
unsigned f3964(unsigned x)
{
    unsigned y = x * 0xf907311du + 0x50aea125u;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x971212fbu; else y ^= 0xfbd670abu;
    y -= x >> 6;
    y *= 0x1fe44309u;
    return y ^ (y >> 16);
}
unsigned f3965(unsigned x)
{
    unsigned y = x * 0x8ccc0753u + 0x98864a23u;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x15d66b21u; else y ^= 0x9baf8cd9u;
    y -= x >> 2;
    y *= 0xcf7f469fu;
    return y ^ (y >> 16);
}
unsigned f3966(unsigned x)
{
    unsigned y = x * 0xbfb27e39u + 0xd8c4fe11u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x236f8b77u; else y ^= 0xe6408577u;
    y -= x >> 2;
    y *= 0x232d45e5u;
    return y ^ (y >> 16);
}
unsigned f3967(unsigned x)
{
    unsigned y = x * 0x57d8934fu + 0x206cac6fu;
    y ^= y >> 12;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x77a96d7du; else y ^= 0xbc679605u;
    y -= x >> 5;
    y *= 0x14ae965bu;
    return y ^ (y >> 16);
}
unsigned f3968(unsigned x)
{
    unsigned y = x * 0x985ff015u + 0xdf7780bdu;
    y ^= y >> 13;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x1e4996b3u; else y ^= 0x10eb9603u;
    y -= x >> 5;
    y *= 0xc555f981u;
    return y ^ (y >> 16);
}
unsigned f3969(unsigned x)
{
    unsigned y = x * 0xd4894a0bu + 0x20bfc27bu;
    y ^= y >> 8;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x05097899u; else y ^= 0xe556d8f1u;
    y -= x >> 7;
    y *= 0x1779fcd7u;
    return y ^ (y >> 16);
}
unsigned f3970(unsigned x)
{
    unsigned y = x * 0xb69ac2b1u + 0x2b56b529u;
    y ^= y >> 3;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x65d3d0afu; else y ^= 0x79590e4fu;
    y -= x >> 7;
    y *= 0xed6159ddu;
    return y ^ (y >> 16);
}
unsigned f3971(unsigned x)
{
    unsigned y = x * 0x48694787u + 0x40427847u;
    y ^= y >> 12;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xaadd0875u; else y ^= 0x1668219du;
    y -= x >> 7;
    y *= 0x21025613u;
    return y ^ (y >> 16);
}
unsigned f3972(unsigned x)
{
    unsigned y = x * 0x761cf20du + 0x5d5ae755u;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xf2ee956bu; else y ^= 0x9b181a5bu;
    y -= x >> 4;
    y *= 0xdead22f9u;
    return y ^ (y >> 16);
}
unsigned f3973(unsigned x)
{
    unsigned y = x * 0xa48867c3u + 0x1fbd79d3u;
    y ^= y >> 11;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x0afd5911u; else y ^= 0xd161fc09u;
    y -= x >> 2;
    y *= 0x39793e0fu;
    return y ^ (y >> 16);
}
unsigned f3974(unsigned x)
{
    unsigned y = x * 0xbb2b3a29u + 0x00102341u;
    y ^= y >> 3;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xb6e300e7u; else y ^= 0x20d1a627u;
    y -= x >> 7;
    y *= 0x430dd0d5u;
    return y ^ (y >> 16);
}
unsigned f3975(unsigned x)
{
    unsigned y = x * 0xdeb746bfu + 0xa08b331fu;
    y ^= y >> 15;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x2dd2666du; else y ^= 0x4152b435u;
    y -= x >> 6;
    y *= 0xd91d10cbu;
    return y ^ (y >> 16);
}
unsigned f3976(unsigned x)
{
    unsigned y = x * 0xbbb11705u + 0xb08234edu;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xefdeef23u; else y ^= 0xa5145db3u;
    y -= x >> 6;
    y *= 0x69aa9f71u;
    return y ^ (y >> 16);
}
unsigned f3977(unsigned x)
{
    unsigned y = x * 0xd983407bu + 0x72e3d02bu;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x40aeec89u; else y ^= 0x4fbc5621u;
    y -= x >> 6;
    y *= 0x53f4ea47u;
    return y ^ (y >> 16);
}
unsigned f3978(unsigned x)
{
    unsigned y = x * 0xad1cc4a1u + 0x2ce8a859u;
    y ^= y >> 8;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xd030fc1fu; else y ^= 0x2ee0acffu;
    y -= x >> 6;
    y *= 0xf6998acdu;
    return y ^ (y >> 16);
}
unsigned f3979(unsigned x)
{
    unsigned y = x * 0x36f270f7u + 0x17e93cf7u;
    y ^= y >> 11;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x1cec6765u; else y ^= 0xb380adcdu;
    y -= x >> 5;
    y *= 0x1c4ca683u;
    return y ^ (y >> 16);
}
unsigned f3980(unsigned x)
{
    unsigned y = x * 0x92fb3efdu + 0xd512c985u;
    y ^= y >> 7;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x144483dbu; else y ^= 0xd5f4c00bu;
    y -= x >> 6;
    y *= 0xff3b4ee9u;
    return y ^ (y >> 16);
}
unsigned f3981(unsigned x)
{
    unsigned y = x * 0x31ffb433u + 0x43732583u;
    y ^= y >> 10;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x13c71301u; else y ^= 0xc58d4739u;
    y -= x >> 7;
    y *= 0xb7f0e17fu;
    return y ^ (y >> 16);
}
unsigned f3982(unsigned x)
{
    unsigned y = x * 0x2a544219u + 0xe893a471u;
    y ^= y >> 6;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xe35da257u; else y ^= 0xbad882d7u;
    y -= x >> 2;
    y *= 0x4f5767c5u;
    return y ^ (y >> 16);
}
unsigned f3983(unsigned x)
{
    unsigned y = x * 0x5ad6a62fu + 0x499af5cfu;
    y ^= y >> 13;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x3af9eb5du; else y ^= 0xa7476e65u;
    y -= x >> 6;
    y *= 0x042af73bu;
    return y ^ (y >> 16);
}
unsigned f3984(unsigned x)
{
    unsigned y = x * 0xadc649f5u + 0x8eae051du;
    y ^= y >> 3;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x17153393u; else y ^= 0x3ea9a163u;
    y -= x >> 7;
    y *= 0x52f81161u;
    return y ^ (y >> 16);
}
unsigned f3985(unsigned x)
{
    unsigned y = x * 0xd1cfa2ebu + 0x0407d9dbu;
    y ^= y >> 5;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x361aac79u; else y ^= 0x06b82f51u;
    y -= x >> 1;
    y *= 0x247d03b7u;
    return y ^ (y >> 16);
}
unsigned f3986(unsigned x)
{
    unsigned y = x * 0xee629291u + 0x74007789u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xc594d38fu; else y ^= 0x26a787afu;
    y -= x >> 7;
    y *= 0xe10647bdu;
    return y ^ (y >> 16);
}
unsigned f3987(unsigned x)
{
    unsigned y = x * 0x5d2bc667u + 0x5afabda7u;
    y ^= y >> 9;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x38b5d255u; else y ^= 0x8c7855fdu;
    y -= x >> 1;
    y *= 0x381de2f3u;
    return y ^ (y >> 16);
}
unsigned f3988(unsigned x)
{
    unsigned y = x * 0xfd4917edu + 0x89f147b5u;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xaa92de4bu; else y ^= 0x177f61bbu;
    y -= x >> 4;
    y *= 0xe2a5c6d9u;
    return y ^ (y >> 16);
}
unsigned f3989(unsigned x)
{
    unsigned y = x * 0x7590eca3u + 0x5e1a4d33u;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xbd2a98f1u; else y ^= 0xbf5c6e69u;
    y -= x >> 1;
    y *= 0xb23530efu;
    return y ^ (y >> 16);
}
unsigned f3990(unsigned x)
{
    unsigned y = x * 0x62049609u + 0x33da81a1u;
    y ^= y >> 13;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xcb0e6fc7u; else y ^= 0x94581b87u;
    y -= x >> 3;
    y *= 0x93510ab5u;
    return y ^ (y >> 16);
}
unsigned f3991(unsigned x)
{
    unsigned y = x * 0x2545b19fu + 0x98fef47fu;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x2c46fc4du; else y ^= 0xe9e0c495u;
    y -= x >> 7;
    y *= 0xf0d749abu;
    return y ^ (y >> 16);
}
unsigned f3992(unsigned x)
{
    unsigned y = x * 0x99a688e5u + 0xedf5f14du;
    y ^= y >> 4;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x6fcb6403u; else y ^= 0x6d9e6113u;
    y -= x >> 4;
    y *= 0xd5b54f51u;
    return y ^ (y >> 16);
}
unsigned f3993(unsigned x)
{
    unsigned y = x * 0x562d715bu + 0x0f7edf8bu;
    y ^= y >> 3;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x71a3b869u; else y ^= 0x4d556481u;
    y -= x >> 1;
    y *= 0x6ec14927u;
    return y ^ (y >> 16);
}
unsigned f3994(unsigned x)
{
    unsigned y = x * 0x5aa32c81u + 0x3a0922b9u;
    y ^= y >> 12;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x528e56ffu; else y ^= 0x4b909e5fu;
    y -= x >> 1;
    y *= 0xd94e90adu;
    return y ^ (y >> 16);
}
unsigned f3995(unsigned x)
{
    unsigned y = x * 0xea8447d7u + 0x0db9fa57u;
    y ^= y >> 15;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x38c04945u; else y ^= 0xaeca1a2du;
    y -= x >> 1;
    y *= 0xabd50b63u;
    return y ^ (y >> 16);
}
unsigned f3996(unsigned x)
{
    unsigned y = x * 0xd96d7cddu + 0x5dd161e5u;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x9a18a4bbu; else y ^= 0xc08aff6bu;
    y -= x >> 1;
    y *= 0x0cc38ac9u;
    return y ^ (y >> 16);
}
unsigned f3997(unsigned x)
{
    unsigned y = x * 0xbc5b1113u + 0xb7e5f0e3u;
    y ^= y >> 12;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x4edeeae1u; else y ^= 0x09ba7199u;
    y -= x >> 4;
    y *= 0xa8552c5fu;
    return y ^ (y >> 16);
}
unsigned f3998(unsigned x)
{
    unsigned y = x * 0x09d335f9u + 0x3f2fbad1u;
    y ^= y >> 8;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x00e46937u; else y ^= 0x0f137037u;
    y -= x >> 6;
    y *= 0x1901b9a5u;
    return y ^ (y >> 16);
}
unsigned f3999(unsigned x)
{
    unsigned y = x * 0x5fd3690fu + 0x05da2f2fu;
    y ^= y >> 4;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x65a0993du; else y ^= 0xf479b6c5u;
    y -= x >> 5;
    y *= 0x8ee1081bu;
    return y ^ (y >> 16);
}
