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
unsigned f7000(unsigned x)
{
    unsigned y = x * 0x04e94965u + 0x5308e7cdu;
    y ^= y >> 11;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x66f95883u; else y ^= 0x47ae7b93u;
    y -= x >> 1;
    y *= 0x95a397d1u;
    return y ^ (y >> 16);
}
unsigned f7001(unsigned x)
{
    unsigned y = x * 0xcd9575dbu + 0x9327ca0bu;
    y ^= y >> 10;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xd70290e9u; else y ^= 0x4fae9301u;
    y -= x >> 3;
    y *= 0x11e515a7u;
    return y ^ (y >> 16);
}
unsigned f7002(unsigned x)
{
    unsigned y = x * 0x70f49501u + 0xdb89a139u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x93cf337fu; else y ^= 0xe25d80dfu;
    y -= x >> 3;
    y *= 0x2a8e012du;
    return y ^ (y >> 16);
}
unsigned f7003(unsigned x)
{
    unsigned y = x * 0xae743457u + 0xfff0acd7u;
    y ^= y >> 5;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x936d49c5u; else y ^= 0xe39a50adu;
    y -= x >> 3;
    y *= 0x40173fe3u;
    return y ^ (y >> 16);
}
unsigned f7004(unsigned x)
{
    unsigned y = x * 0x2baa0d5du + 0x18a1e865u;
    y ^= y >> 10;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x34dce93bu; else y ^= 0xedfb29ebu;
    y -= x >> 2;
    y *= 0xf178a349u;
    return y ^ (y >> 16);
}
unsigned f7005(unsigned x)
{
    unsigned y = x * 0x49d36593u + 0x78e0eb63u;
    y ^= y >> 10;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x310e9361u; else y ^= 0xb05c3019u;
    y -= x >> 6;
    y *= 0xba3e48dfu;
    return y ^ (y >> 16);
}
unsigned f7006(unsigned x)
{
    unsigned y = x * 0xac3f6e79u + 0x937ac951u;
    y ^= y >> 12;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x7a4495b7u; else y ^= 0xf59562b7u;
    y -= x >> 4;
    y *= 0xe538fa25u;
    return y ^ (y >> 16);
}
unsigned f7007(unsigned x)
{
    unsigned y = x * 0xb67ca58fu + 0xc757f1afu;
    y ^= y >> 14;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x086f69bdu; else y ^= 0x0d0f7d45u;
    y -= x >> 2;
    y *= 0xb0218c9bu;
    return y ^ (y >> 16);
}
unsigned f7008(unsigned x)
{
    unsigned y = x * 0x3be13455u + 0xe9cd0ffdu;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xa1dd14f3u; else y ^= 0xecafd743u;
    y -= x >> 1;
    y *= 0xdb4741c1u;
    return y ^ (y >> 16);
}
unsigned f7009(unsigned x)
{
    unsigned y = x * 0x02c6504bu + 0x7e22ebbbu;
    y ^= y >> 4;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x265388d9u; else y ^= 0x74534431u;
    y -= x >> 1;
    y *= 0x15212717u;
    return y ^ (y >> 16);
}
unsigned f7010(unsigned x)
{
    unsigned y = x * 0x4c8e9af1u + 0xd18d4869u;
    y ^= y >> 13;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xef6e02efu; else y ^= 0x28cff38fu;
    y -= x >> 7;
    y *= 0x6c5a761du;
    return y ^ (y >> 16);
}
unsigned f7011(unsigned x)
{
    unsigned y = x * 0x784f81c7u + 0x1888c587u;
    y ^= y >> 7;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x2bd56cb5u; else y ^= 0x783650ddu;
    y -= x >> 6;
    y *= 0x63b1f453u;
    return y ^ (y >> 16);
}
unsigned f7012(unsigned x)
{
    unsigned y = x * 0xc0b59e4du + 0x1e57be95u;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xe3abbbabu; else y ^= 0x92c8e39bu;
    y -= x >> 2;
    y *= 0x19c45339u;
    return y ^ (y >> 16);
}
unsigned f7013(unsigned x)
{
    unsigned y = x * 0x367c1603u + 0x89162b13u;
    y ^= y >> 11;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x43425151u; else y ^= 0x0be32f49u;
    y -= x >> 4;
    y *= 0x6399904fu;
    return y ^ (y >> 16);
}
unsigned f7014(unsigned x)
{
    unsigned y = x * 0x1f8efa69u + 0x149c7e81u;
    y ^= y >> 13;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x0df35b27u; else y ^= 0x3bc79367u;
    y -= x >> 6;
    y *= 0x6b8d5515u;
    return y ^ (y >> 16);
}
unsigned f7015(unsigned x)
{
    unsigned y = x * 0xffb0a8ffu + 0xe429885fu;
    y ^= y >> 8;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x65b632adu; else y ^= 0xaf0c2b75u;
    y -= x >> 1;
    y *= 0x8eea570bu;
    return y ^ (y >> 16);
}
unsigned f7016(unsigned x)
{
    unsigned y = x * 0x723a2b45u + 0x168b542du;
    y ^= y >> 12;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x94c6bd63u; else y ^= 0x421eaef3u;
    y -= x >> 4;
    y *= 0x8350b7b1u;
    return y ^ (y >> 16);
}
unsigned f7017(unsigned x)
{
    unsigned y = x * 0xd54e96bbu + 0x923f096bu;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xed77ccc9u; else y ^= 0xc7175161u;
    y -= x >> 2;
    y *= 0x71bf6487u;
    return y ^ (y >> 16);
}
unsigned f7018(unsigned x)
{
    unsigned y = x * 0x45996ce1u + 0x76bfcb99u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x51087e5fu; else y ^= 0xb1d2a23fu;
    y -= x >> 7;
    y *= 0x5fd8770du;
    return y ^ (y >> 16);
}
unsigned f7019(unsigned x)
{
    unsigned y = x * 0xbe6ffb37u + 0x35fc9a37u;
    y ^= y >> 11;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x31149ba5u; else y ^= 0x320a6d0du;
    y -= x >> 1;
    y *= 0x20b894c3u;
    return y ^ (y >> 16);
}
unsigned f7020(unsigned x)
{
    unsigned y = x * 0x0cedbb3du + 0xfcad30c5u;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x17f7fa1bu; else y ^= 0xcce5994bu;
    y -= x >> 3;
    y *= 0xcd794f29u;
    return y ^ (y >> 16);
}
unsigned f7021(unsigned x)
{
    unsigned y = x * 0xd563b273u + 0x31fde6c3u;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xa33cdb41u; else y ^= 0xdf370a79u;
    y -= x >> 5;
    y *= 0xa23683bfu;
    return y ^ (y >> 16);
}
unsigned f7022(unsigned x)
{
    unsigned y = x * 0xe132d259u + 0x66ca8fb1u;
    y ^= y >> 4;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x8fed4c97u; else y ^= 0xe7638017u;
    y -= x >> 4;
    y *= 0xbf2ebc05u;
    return y ^ (y >> 16);
}
unsigned f7023(unsigned x)
{
    unsigned y = x * 0x77e9586fu + 0x7a605b0fu;
    y ^= y >> 10;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xb35f879du; else y ^= 0xf9a675a5u;
    y -= x >> 3;
    y *= 0xe6568d7bu;
    return y ^ (y >> 16);
}
unsigned f7024(unsigned x)
{
    unsigned y = x * 0x593b2e35u + 0xf67eb45du;
    y ^= y >> 10;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xabd551d3u; else y ^= 0xc32e02a3u;
    y -= x >> 1;
    y *= 0x8c76f9a1u;
    return y ^ (y >> 16);
}
unsigned f7025(unsigned x)
{
    unsigned y = x * 0x362d492bu + 0x1e0f231bu;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x6b065cb9u; else y ^= 0xf045ba91u;
    y -= x >> 7;
    y *= 0xa9aecdf7u;
    return y ^ (y >> 16);
}
unsigned f7026(unsigned x)
{
    unsigned y = x * 0xf68c0ad1u + 0xd1cc2ac9u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xa96da5cfu; else y ^= 0x17888cefu;
    y -= x >> 1;
    y *= 0x4fef03fdu;
    return y ^ (y >> 16);
}
unsigned f7027(unsigned x)
{
    unsigned y = x * 0xdc84a0a7u + 0xb3cf2ae7u;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x83f1d695u; else y ^= 0x67d1a53du;
    y -= x >> 1;
    y *= 0x5eca2133u;
    return y ^ (y >> 16);
}
unsigned f7028(unsigned x)
{
    unsigned y = x * 0x62f9642du + 0xc6bd3ef5u;
    y ^= y >> 10;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x2e40a48bu; else y ^= 0xb0644afbu;
    y -= x >> 3;
    y *= 0x62ae9719u;
    return y ^ (y >> 16);
}
unsigned f7029(unsigned x)
{
    unsigned y = x * 0xb3e93ae3u + 0x970b1e73u;
    y ^= y >> 4;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x72f53131u; else y ^= 0xe282c1a9u;
    y -= x >> 7;
    y *= 0xfa64232fu;
    return y ^ (y >> 16);
}
unsigned f7030(unsigned x)
{
    unsigned y = x * 0x7b01f649u + 0xbc8ffce1u;
    y ^= y >> 13;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xdf616a07u; else y ^= 0x516c28c7u;
    y -= x >> 2;
    y *= 0xb0642ef5u;
    return y ^ (y >> 16);
}
unsigned f7031(unsigned x)
{
    unsigned y = x * 0xd535b3dfu + 0xa05f69bfu;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xa392688du; else y ^= 0xa9795bd5u;
    y -= x >> 6;
    y *= 0x3e652febu;
    return y ^ (y >> 16);
}
unsigned f7032(unsigned x)
{
    unsigned y = x * 0xe0eb3d25u + 0xdea2308du;
    y ^= y >> 5;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x8fe7d243u; else y ^= 0x48d0d253u;
    y -= x >> 4;
    y *= 0x60310791u;
    return y ^ (y >> 16);
}
unsigned f7033(unsigned x)
{
    unsigned y = x * 0x2b21679bu + 0xc5e638cbu;
    y ^= y >> 13;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xe05638a9u; else y ^= 0x43e97fc1u;
    y -= x >> 7;
    y *= 0xdf9e6367u;
    return y ^ (y >> 16);
}
unsigned f7034(unsigned x)
{
    unsigned y = x * 0x949d74c1u + 0x4d1d65f9u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xe22c793fu; else y ^= 0x5dd4b39fu;
    y -= x >> 1;
    y *= 0x0e451cedu;
    return y ^ (y >> 16);
}
unsigned f7035(unsigned x)
{
    unsigned y = x * 0x7efc7217u + 0xcf437797u;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xa3f41d85u; else y ^= 0x8806f96du;
    y -= x >> 6;
    y *= 0xa24599a3u;
    return y ^ (y >> 16);
}
unsigned f7036(unsigned x)
{
    unsigned y = x * 0xcc3f991du + 0xdf62e925u;
    y ^= y >> 11;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xf7c4bafbu; else y ^= 0x8717f8abu;
    y -= x >> 4;
    y *= 0x923b2b09u;
    return y ^ (y >> 16);
}
unsigned f7037(unsigned x)
{
    unsigned y = x * 0xac2baf53u + 0x0970d223u;
    y ^= y >> 5;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xcf225321u; else y ^= 0x11b154d9u;
    y -= x >> 7;
    y *= 0x49316e9fu;
    return y ^ (y >> 16);
}
unsigned f7038(unsigned x)
{
    unsigned y = x * 0x09936639u + 0x4437c611u;
    y ^= y >> 5;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x8c3eb377u; else y ^= 0x94a48d77u;
    y -= x >> 1;
    y *= 0x0e34ade5u;
    return y ^ (y >> 16);
}
unsigned f7039(unsigned x)
{
    unsigned y = x * 0xd664bb4fu + 0xa649b46fu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xff35d57du; else y ^= 0xaadfde05u;
    y -= x >> 1;
    y *= 0xf3d53e5bu;
    return y ^ (y >> 16);
}
unsigned f7040(unsigned x)
{
    unsigned y = x * 0x28115815u + 0x8bb0c8bdu;
    y ^= y >> 14;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x969d3eb3u; else y ^= 0xb9ba1e03u;
    y -= x >> 7;
    y *= 0xc2b5e181u;
    return y ^ (y >> 16);
}
unsigned f7041(unsigned x)
{
    unsigned y = x * 0x3ea9f20bu + 0x33d74a7bu;
    y ^= y >> 7;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x817e6099u; else y ^= 0xf1cda0f1u;
    y -= x >> 7;
    y *= 0x46fd24d7u;
    return y ^ (y >> 16);
}
unsigned f7042(unsigned x)
{
    unsigned y = x * 0xdfc4aab1u + 0xe6de7d29u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x4d93f8afu; else y ^= 0xa25a164fu;
    y -= x >> 6;
    y *= 0xe341c1ddu;
    return y ^ (y >> 16);
}
unsigned f7043(unsigned x)
{
    unsigned y = x * 0x13066f87u + 0x575c8047u;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x9f627075u; else y ^= 0x48e5699du;
    y -= x >> 5;
    y *= 0x7c49fe13u;
    return y ^ (y >> 16);
}
unsigned f7044(unsigned x)
{
    unsigned y = x * 0xf8e75a0du + 0x29392f55u;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x2a833d6bu; else y ^= 0x8093a25bu;
    y -= x >> 2;
    y *= 0x67b60af9u;
    return y ^ (y >> 16);
}
unsigned f7045(unsigned x)
{
    unsigned y = x * 0x550a0fc3u + 0xb82201d3u;
    y ^= y >> 10;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xbf3b4111u; else y ^= 0xdc6dc409u;
    y -= x >> 6;
    y *= 0x346d660fu;
    return y ^ (y >> 16);
}
unsigned f7046(unsigned x)
{
    unsigned y = x * 0x2c3e2229u + 0x57cceb41u;
    y ^= y >> 11;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x473428e7u; else y ^= 0x3d8fae27u;
    y -= x >> 7;
    y *= 0x966738d5u;
    return y ^ (y >> 16);
}
unsigned f7047(unsigned x)
{
    unsigned y = x * 0xb3056ebfu + 0xc6023b1fu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x95f0ce6du; else y ^= 0x49f4fc35u;
    y -= x >> 7;
    y *= 0xa825b8cbu;
    return y ^ (y >> 16);
}
unsigned f7048(unsigned x)
{
    unsigned y = x * 0x6c347f05u + 0x52257cedu;
    y ^= y >> 6;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x32549723u; else y ^= 0xba5ce5b3u;
    y -= x >> 1;
    y *= 0xc2fc8771u;
    return y ^ (y >> 16);
}
unsigned f7049(unsigned x)
{
    unsigned y = x * 0xf005e87bu + 0xc7b5582bu;
    y ^= y >> 4;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x6555d489u; else y ^= 0x357d1e21u;
    y -= x >> 7;
    y *= 0x93fa1247u;
    return y ^ (y >> 16);
}
unsigned f7050(unsigned x)
{
    unsigned y = x * 0x12b8aca1u + 0x60fa7059u;
    y ^= y >> 4;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x16b3241fu; else y ^= 0xcc7bb4ffu;
    y -= x >> 7;
    y *= 0x7e0bf2cdu;
    return y ^ (y >> 16);
}
unsigned f7051(unsigned x)
{
    unsigned y = x * 0x369198f7u + 0x5cdd44f7u;
    y ^= y >> 10;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x0343cf65u; else y ^= 0xd867f5cdu;
    y -= x >> 2;
    y *= 0xfab64e83u;
    return y ^ (y >> 16);
}
unsigned f7052(unsigned x)
{
    unsigned y = x * 0x2fd7a6fdu + 0x369b1185u;
    y ^= y >> 9;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xd13b2bdbu; else y ^= 0x622a480bu;
    y -= x >> 3;
    y *= 0x317636e9u;
    return y ^ (y >> 16);
}
unsigned f7053(unsigned x)
{
    unsigned y = x * 0x72235c33u + 0x5fd1ad83u;
    y ^= y >> 9;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x2576fb01u; else y ^= 0x56230f39u;
    y -= x >> 7;
    y *= 0x9aa7097fu;
    return y ^ (y >> 16);
}
unsigned f7054(unsigned x)
{
    unsigned y = x * 0xf5192a19u + 0xad1a6c71u;
    y ^= y >> 5;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x51b0ca57u; else y ^= 0xfa708ad7u;
    y -= x >> 2;
    y *= 0xe582cfc5u;
    return y ^ (y >> 16);
}
unsigned f7055(unsigned x)
{
    unsigned y = x * 0x8b66ce2fu + 0xd32bfdcfu;
    y ^= y >> 14;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x2e2a535du; else y ^= 0x6293b665u;
    y -= x >> 1;
    y *= 0xb1959f3bu;
    return y ^ (y >> 16);
}
unsigned f7056(unsigned x)
{
    unsigned y = x * 0xf99bb1f5u + 0x4e3b4d1du;
    y ^= y >> 7;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x622cdb93u; else y ^= 0x5cec2963u;
    y -= x >> 3;
    y *= 0xaabbf961u;
    return y ^ (y >> 16);
}
unsigned f7057(unsigned x)
{
    unsigned y = x * 0x23344aebu + 0x471361dbu;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x75739479u; else y ^= 0x8642f751u;
    y -= x >> 5;
    y *= 0x6b842bb7u;
    return y ^ (y >> 16);
}
unsigned f7058(unsigned x)
{
    unsigned y = x * 0xd2f07a91u + 0x711c3f89u;
    y ^= y >> 10;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xb158fb8fu; else y ^= 0x3d5c8fafu;
    y -= x >> 4;
    y *= 0xe48aafbdu;
    return y ^ (y >> 16);
}
unsigned f7059(unsigned x)
{
    unsigned y = x * 0x284cee67u + 0xe248c5a7u;
    y ^= y >> 4;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xcb5f3a55u; else y ^= 0x0c499dfdu;
    y -= x >> 6;
    y *= 0x18298af3u;
    return y ^ (y >> 16);
}
unsigned f7060(unsigned x)
{
    unsigned y = x * 0x3eb77fedu + 0x79a38fb5u;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xbb6b864bu; else y ^= 0x36eee9bbu;
    y -= x >> 3;
    y *= 0x7092aed9u;
    return y ^ (y >> 16);
}
unsigned f7061(unsigned x)
{
    unsigned y = x * 0x63d694a3u + 0xfaf2d533u;
    y ^= y >> 6;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0xaecc80f1u; else y ^= 0x65fc3669u;
    y -= x >> 7;
    y *= 0x032d58efu;
    return y ^ (y >> 16);
}
unsigned f7062(unsigned x)
{
    unsigned y = x * 0xd8fb7e09u + 0x85ab49a1u;
    y ^= y >> 9;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xede397c7u; else y ^= 0x4b4a2387u;
    y -= x >> 6;
    y *= 0x66ce72b5u;
    return y ^ (y >> 16);
}
unsigned f7063(unsigned x)
{
    unsigned y = x * 0xd897d99fu + 0xeb29fc7fu;
    y ^= y >> 12;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x7509644du; else y ^= 0x90570c95u;
    y -= x >> 2;
    y *= 0x8b23f1abu;
    return y ^ (y >> 16);
}
unsigned f7064(unsigned x)
{
    unsigned y = x * 0x1b4df0e5u + 0x93ed394du;
    y ^= y >> 9;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x22050c03u; else y ^= 0xd15ae913u;
    y -= x >> 2;
    y *= 0xee6b3751u;
    return y ^ (y >> 16);
}
unsigned f7065(unsigned x)
{
    unsigned y = x * 0x90f4195bu + 0x8d44678bu;
    y ^= y >> 11;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x5e2ea069u; else y ^= 0xc72a2c81u;
    y -= x >> 3;
    y *= 0xd34a7127u;
    return y ^ (y >> 16);
}
unsigned f7066(unsigned x)
{
    unsigned y = x * 0x20a31481u + 0xf0aeeab9u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x4a147effu; else y ^= 0x7fdfa65fu;
    y -= x >> 2;
    y *= 0x6364f8adu;
    return y ^ (y >> 16);
}
unsigned f7067(unsigned x)
{
    unsigned y = x * 0x37a76fd7u + 0x8be20257u;
    y ^= y >> 11;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x523bb145u; else y ^= 0x9205622du;
    y -= x >> 7;
    y *= 0x2c02b363u;
    return y ^ (y >> 16);
}
unsigned f7068(unsigned x)
{
    unsigned y = x * 0x69ede4ddu + 0x742da9e5u;
    y ^= y >> 4;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xed534cbbu; else y ^= 0xffb4876bu;
    y -= x >> 1;
    y *= 0xc8e272c9u;
    return y ^ (y >> 16);
}
unsigned f7069(unsigned x)
{
    unsigned y = x * 0x9742b913u + 0x71b878e3u;
    y ^= y >> 5;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xc2f2d2e1u; else y ^= 0xf6e43999u;
    y -= x >> 7;
    y *= 0x0e0f545fu;
    return y ^ (y >> 16);
}
unsigned f7070(unsigned x)
{
    unsigned y = x * 0x9f7c1df9u + 0xdeca82d1u;
    y ^= y >> 15;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xcebb9137u; else y ^= 0x31df7837u;
    y -= x >> 2;
    y *= 0x445121a5u;
    return y ^ (y >> 16);
}
unsigned f7071(unsigned x)
{
    unsigned y = x * 0xdc67910fu + 0x251f372fu;
    y ^= y >> 13;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xee75013du; else y ^= 0x5e99fec5u;
    y -= x >> 7;
    y *= 0x448fb01bu;
    return y ^ (y >> 16);
}
unsigned f7072(unsigned x)
{
    unsigned y = x * 0x0b123bd5u + 0x5ef6417du;
    y ^= y >> 5;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0xda7c2873u; else y ^= 0x155c24c3u;
    y -= x >> 6;
    y *= 0x1d414141u;
    return y ^ (y >> 16);
}
unsigned f7073(unsigned x)
{
    unsigned y = x * 0x36c453cbu + 0x3b5b693bu;
    y ^= y >> 11;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x7e9df859u; else y ^= 0x76fdbdb1u;
    y -= x >> 3;
    y *= 0xa1bbe297u;
    return y ^ (y >> 16);
}
unsigned f7074(unsigned x)
{
    unsigned y = x * 0x46c77a71u + 0x0cdd71e9u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x3634ae6fu; else y ^= 0xf8a7f90fu;
    y -= x >> 1;
    y *= 0x7e01cd9du;
    return y ^ (y >> 16);
}
unsigned f7075(unsigned x)
{
    unsigned y = x * 0x34d01d47u + 0x4fabfb07u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x41203435u; else y ^= 0x1ed6425du;
    y -= x >> 6;
    y *= 0x5a60c7d3u;
    return y ^ (y >> 16);
}
unsigned f7076(unsigned x)
{
    unsigned y = x * 0x5ca1d5cdu + 0xe7d46015u;
    y ^= y >> 9;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x0ff17f2bu; else y ^= 0x630e211bu;
    y -= x >> 7;
    y *= 0xf0fc82b9u;
    return y ^ (y >> 16);
}
unsigned f7077(unsigned x)
{
    unsigned y = x * 0xf646c983u + 0x4a159893u;
    y ^= y >> 8;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x7460f0d1u; else y ^= 0x278618c9u;
    y -= x >> 1;
    y *= 0xe41bfbcfu;
    return y ^ (y >> 16);
}
unsigned f7078(unsigned x)
{
    unsigned y = x * 0x52f209e9u + 0xa1831801u;
    y ^= y >> 11;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x87e7b6a7u; else y ^= 0xe1b388e7u;
    y -= x >> 3;
    y *= 0x56d1dc95u;
    return y ^ (y >> 16);
}
unsigned f7079(unsigned x)
{
    unsigned y = x * 0x1164f47fu + 0x41eeaddfu;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xe5142a2du; else y ^= 0x78778cf5u;
    y -= x >> 5;
    y *= 0xf257da8bu;
    return y ^ (y >> 16);
}
unsigned f7080(unsigned x)
{
    unsigned y = x * 0xe16f92c5u + 0x42d165adu;
    y ^= y >> 7;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xd0f130e3u; else y ^= 0xa462dc73u;
    y -= x >> 2;
    y *= 0xd1351731u;
    return y ^ (y >> 16);
}
unsigned f7081(unsigned x)
{
    unsigned y = x * 0xc6e3fa3bu + 0x682b66ebu;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xd8989c49u; else y ^= 0xe048aae1u;
    y -= x >> 6;
    y *= 0xee078007u;
    return y ^ (y >> 16);
}
unsigned f7082(unsigned x)
{
    unsigned y = x * 0xcb14ac61u + 0x7692d519u;
    y ^= y >> 6;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x63c889dfu; else y ^= 0x961887bfu;
    y -= x >> 1;
    y *= 0xde882e8du;
    return y ^ (y >> 16);
}
unsigned f7083(unsigned x)
{
    unsigned y = x * 0xe0b5f6b7u + 0x2569afb7u;
    y ^= y >> 10;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x8013c325u; else y ^= 0x9fb73e8du;
    y -= x >> 1;
    y *= 0x0422c843u;
    return y ^ (y >> 16);
}
unsigned f7084(unsigned x)
{
    unsigned y = x * 0x18ba52bdu + 0x05f2b245u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xe1051d9bu; else y ^= 0x5d4eb6cbu;
    y -= x >> 2;
    y *= 0xa237dea9u;
    return y ^ (y >> 16);
}
unsigned f7085(unsigned x)
{
    unsigned y = x * 0x5781c5f3u + 0x57bd3443u;
    y ^= y >> 9;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x704ddac1u; else y ^= 0x7a4cd3f9u;
    y -= x >> 3;
    y *= 0xa6e24f3fu;
    return y ^ (y >> 16);
}
unsigned f7086(unsigned x)
{
    unsigned y = x * 0x307441d9u + 0xd2a00931u;
    y ^= y >> 13;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xfdd70817u; else y ^= 0x70095597u;
    y -= x >> 4;
    y *= 0x15d7a385u;
    return y ^ (y >> 16);
}
unsigned f7087(unsigned x)
{
    unsigned y = x * 0x9adf03efu + 0x5c3b608fu;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x5a4ddf1du; else y ^= 0xd8cab725u;
    y -= x >> 2;
    y *= 0x1dbb70fbu;
    return y ^ (y >> 16);
}
unsigned f7088(unsigned x)
{
    unsigned y = x * 0x85acf5b5u + 0x5ab9a5ddu;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x97832553u; else y ^= 0x27a21023u;
    y -= x >> 2;
    y *= 0x9efdb921u;
    return y ^ (y >> 16);
}
unsigned f7089(unsigned x)
{
    unsigned y = x * 0x18520cabu + 0x5047609bu;
    y ^= y >> 11;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x00b58c39u; else y ^= 0x4955f411u;
    y -= x >> 7;
    y *= 0x801c4977u;
    return y ^ (y >> 16);
}
unsigned f7090(unsigned x)
{
    unsigned y = x * 0x5e01aa51u + 0x927a1449u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xc99f114fu; else y ^= 0x8054526fu;
    y -= x >> 4;
    y *= 0x45df1b7du;
    return y ^ (y >> 16);
}
unsigned f7091(unsigned x)
{
    unsigned y = x * 0x5d07fc27u + 0xb69e2067u;
    y ^= y >> 13;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x25dd5e15u; else y ^= 0x696356bdu;
    y -= x >> 2;
    y *= 0x36e7b4b3u;
    return y ^ (y >> 16);
}
unsigned f7092(unsigned x)
{
    unsigned y = x * 0xe6de5badu + 0x9fa3a075u;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xa30d280bu; else y ^= 0xf089487bu;
    y -= x >> 7;
    y *= 0x88ab8699u;
    return y ^ (y >> 16);
}
unsigned f7093(unsigned x)
{
    unsigned y = x * 0xee52ae63u + 0x6c224bf3u;
    y ^= y >> 10;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xeeb090b1u; else y ^= 0x05636b29u;
    y -= x >> 3;
    y *= 0xe0b14eafu;
    return y ^ (y >> 16);
}
unsigned f7094(unsigned x)
{
    unsigned y = x * 0x97d9c5c9u + 0xc2ac5661u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xd5b88587u; else y ^= 0x83e3de47u;
    y -= x >> 1;
    y *= 0x87a97675u;
    return y ^ (y >> 16);
}
unsigned f7095(unsigned x)
{
    unsigned y = x * 0xb4e4bf5fu + 0x98684f3fu;
    y ^= y >> 14;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xf649200du; else y ^= 0xfa2e7d55u;
    y -= x >> 6;
    y *= 0x34b9736bu;
    return y ^ (y >> 16);
}
unsigned f7096(unsigned x)
{
    unsigned y = x * 0x9dd164a5u + 0x79aa020du;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x7d1105c3u; else y ^= 0x260cbfd3u;
    y -= x >> 3;
    y *= 0x06122711u;
    return y ^ (y >> 16);
}
unsigned f7097(unsigned x)
{
    unsigned y = x * 0x96cd8b1bu + 0x0602564bu;
    y ^= y >> 4;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x0e4bc829u; else y ^= 0x24309941u;
    y -= x >> 7;
    y *= 0x40a93ee7u;
    return y ^ (y >> 16);
}
unsigned f7098(unsigned x)
{
    unsigned y = x * 0xcac57441u + 0xa8fe2f79u;
    y ^= y >> 7;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xd74744bfu; else y ^= 0xc93e591fu;
    y -= x >> 6;
    y *= 0x7bad946du;
    return y ^ (y >> 16);
}
unsigned f7099(unsigned x)
{
    unsigned y = x * 0x9c352d97u + 0x0e8c4d17u;
    y ^= y >> 8;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x68040505u; else y ^= 0x68558aedu;
    y -= x >> 2;
    y *= 0x1d0e8d23u;
    return y ^ (y >> 16);
}
unsigned f7100(unsigned x)
{
    unsigned y = x * 0x4674f09du + 0x55c22aa5u;
    y ^= y >> 3;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x8d489e7bu; else y ^= 0xd490d62bu;
    y -= x >> 2;
    y *= 0x332e7a89u;
    return y ^ (y >> 16);
}
unsigned f7101(unsigned x)
{
    unsigned y = x * 0xbad882d3u + 0x0677dfa3u;
    y ^= y >> 4;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xa24012a1u; else y ^= 0xa2b4de59u;
    y -= x >> 1;
    y *= 0xf497fa1fu;
    return y ^ (y >> 16);
}
unsigned f7102(unsigned x)
{
    unsigned y = x * 0xfbb995b9u + 0x3df2ff91u;
    y ^= y >> 14;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xe57b2ef7u; else y ^= 0x060622f7u;
    y -= x >> 6;
    y *= 0x314e5565u;
    return y ^ (y >> 16);
}
unsigned f7103(unsigned x)
{
    unsigned y = x * 0x244526cfu + 0xd49879efu;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xf7ececfdu; else y ^= 0x06fddf85u;
    y -= x >> 3;
    y *= 0xfa10e1dbu;
    return y ^ (y >> 16);
}
unsigned f7104(unsigned x)
{
    unsigned y = x * 0x7ea3df95u + 0x5a5d7a3du;
    y ^= y >> 4;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xfd39d233u; else y ^= 0xb455eb83u;
    y -= x >> 7;
    y *= 0x60a96101u;
    return y ^ (y >> 16);
}
unsigned f7105(unsigned x)
{
    unsigned y = x * 0xb2d5758bu + 0x216f47fbu;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x8b725019u; else y ^= 0x3ea39a71u;
    y -= x >> 2;
    y *= 0xa91d6057u;
    return y ^ (y >> 16);
}
unsigned f7106(unsigned x)
{
    unsigned y = x * 0xe7570a31u + 0x164a26a9u;
    y ^= y >> 11;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0xe510242fu; else y ^= 0x1c799bcfu;
    y -= x >> 6;
    y *= 0x3e5a995du;
    return y ^ (y >> 16);
}
unsigned f7107(unsigned x)
{
    unsigned y = x * 0xd16c8b07u + 0x4a3735c7u;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x8aceb7f5u; else y ^= 0x50c8db1du;
    y -= x >> 3;
    y *= 0x6db65193u;
    return y ^ (y >> 16);
}
unsigned f7108(unsigned x)
{
    unsigned y = x * 0xdda5118du + 0xc8e950d5u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x3bb680ebu; else y ^= 0x26f85fdbu;
    y -= x >> 6;
    y *= 0x0357ba79u;
    return y ^ (y >> 16);
}
unsigned f7109(unsigned x)
{
    unsigned y = x * 0xf9f24343u + 0x03b0ef53u;
    y ^= y >> 6;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xa8736091u; else y ^= 0x1fec2d89u;
    y -= x >> 5;
    y *= 0x8e65518fu;
    return y ^ (y >> 16);
}
unsigned f7110(unsigned x)
{
    unsigned y = x * 0xd16ab1a9u + 0xbc7f04c1u;
    y ^= y >> 4;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xa3ce0467u; else y ^= 0xd0f323a7u;
    y -= x >> 4;
    y *= 0x068d4055u;
    return y ^ (y >> 16);
}
unsigned f7111(unsigned x)
{
    unsigned y = x * 0xa68f3a3fu + 0x58aee09fu;
    y ^= y >> 5;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x24e045edu; else y ^= 0x0953ddb5u;
    y -= x >> 1;
    y *= 0xf540bc4bu;
    return y ^ (y >> 16);
}
unsigned f7112(unsigned x)
{
    unsigned y = x * 0x1bab6685u + 0xcf4f0e6du;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x305c8aa3u; else y ^= 0x24f09333u;
    y -= x >> 3;
    y *= 0xd3ba66f1u;
    return y ^ (y >> 16);
}
unsigned f7113(unsigned x)
{
    unsigned y = x * 0x51a8cbfbu + 0x706135abu;
    y ^= y >> 3;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x65002409u; else y ^= 0xf239f7a1u;
    y -= x >> 2;
    y *= 0x33a7adc7u;
    return y ^ (y >> 16);
}
unsigned f7114(unsigned x)
{
    unsigned y = x * 0x846d6c21u + 0x7a48f9d9u;
    y ^= y >> 14;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xa408af9fu; else y ^= 0x6f691a7fu;
    y -= x >> 1;
    y *= 0x330d2a4du;
    return y ^ (y >> 16);
}
unsigned f7115(unsigned x)
{
    unsigned y = x * 0xe09d1477u + 0x4861da77u;
    y ^= y >> 4;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xd14476e5u; else y ^= 0xceb8474du;
    y -= x >> 6;
    y *= 0xdcbe0203u;
    return y ^ (y >> 16);
}
unsigned f7116(unsigned x)
{
    unsigned y = x * 0x6955be7du + 0xc9741305u;
    y ^= y >> 15;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x1f15cf5bu; else y ^= 0x1b12e58bu;
    y -= x >> 3;
    y *= 0x1d7e4669u;
    return y ^ (y >> 16);
}
unsigned f7117(unsigned x)
{
    unsigned y = x * 0x953eefb3u + 0x4e807b03u;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x79817a81u; else y ^= 0x6e7458b9u;
    y -= x >> 3;
    y *= 0x12a854ffu;
    return y ^ (y >> 16);
}
unsigned f7118(unsigned x)
{
    unsigned y = x * 0x81041999u + 0x921b65f1u;
    y ^= y >> 15;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x982005d7u; else y ^= 0x60ede057u;
    y -= x >> 5;
    y *= 0x59ed3745u;
    return y ^ (y >> 16);
}
unsigned f7119(unsigned x)
{
    unsigned y = x * 0x6211f9afu + 0x864e834fu;
    y ^= y >> 12;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xb98a2addu; else y ^= 0x1b0b77e5u;
    y -= x >> 7;
    y *= 0xe28802bbu;
    return y ^ (y >> 16);
}
unsigned f7120(unsigned x)
{
    unsigned y = x * 0xf72ef975u + 0xf2b9be9du;
    y ^= y >> 3;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x3b982f13u; else y ^= 0xb80fb6e3u;
    y -= x >> 5;
    y *= 0x3efc38e1u;
    return y ^ (y >> 16);
}
unsigned f7121(unsigned x)
{
    unsigned y = x * 0x3d468e6bu + 0xa66b1f5bu;
    y ^= y >> 10;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xda8c43f9u; else y ^= 0x543eb0d1u;
    y -= x >> 2;
    y *= 0xcb372737u;
    return y ^ (y >> 16);
}
unsigned f7122(unsigned x)
{
    unsigned y = x * 0x5d7f9a11u + 0xe8a5a909u;
    y ^= y >> 7;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x8dffe70fu; else y ^= 0xb12fd52fu;
    y -= x >> 1;
    y *= 0xd5ac473du;
    return y ^ (y >> 16);
}
unsigned f7123(unsigned x)
{
    unsigned y = x * 0xce75c9e7u + 0x598f3b27u;
    y ^= y >> 4;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x6d2c41d5u; else y ^= 0xb5decf7du;
    y -= x >> 6;
    y *= 0x8ac49e73u;
    return y ^ (y >> 16);
}
unsigned f7124(unsigned x)
{
    unsigned y = x * 0xad2df76du + 0x877d7135u;
    y ^= y >> 6;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xece589cbu; else y ^= 0xa9f3673bu;
    y -= x >> 5;
    y *= 0x58b91e59u;
    return y ^ (y >> 16);
}
unsigned f7125(unsigned x)
{
    unsigned y = x * 0x931d8823u + 0x8f5982b3u;
    y ^= y >> 7;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xd8616071u; else y ^= 0xd3785fe9u;
    y -= x >> 5;
    y *= 0x0eb0046fu;
    return y ^ (y >> 16);
}
unsigned f7126(unsigned x)
{
    unsigned y = x * 0x555ccd89u + 0x1e532321u;
    y ^= y >> 11;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xcaa03347u; else y ^= 0x83f95907u;
    y -= x >> 1;
    y *= 0xccb53a35u;
    return y ^ (y >> 16);
}
unsigned f7127(unsigned x)
{
    unsigned y = x * 0x55dc651fu + 0x88da61ffu;
    y ^= y >> 13;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x59119bcdu; else y ^= 0x95bfae15u;
    y -= x >> 1;
    y *= 0x22e5b52bu;
    return y ^ (y >> 16);
}
unsigned f7128(unsigned x)
{
    unsigned y = x * 0x12359865u + 0x56988acdu;
    y ^= y >> 12;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xc0cbbf83u; else y ^= 0x4ba65693u;
    y -= x >> 1;
    y *= 0x2ce5d6d1u;
    return y ^ (y >> 16);
}
unsigned f7129(unsigned x)
{
    unsigned y = x * 0x946dbcdbu + 0x0ce0050bu;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x6e6dafe9u; else y ^= 0x65bcc601u;
    y -= x >> 4;
    y *= 0x3b7acca7u;
    return y ^ (y >> 16);
}
unsigned f7130(unsigned x)
{
    unsigned y = x * 0x08c49401u + 0x18cb3439u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x5584ca7fu; else y ^= 0x7ab0cbdfu;
    y -= x >> 6;
    y *= 0x68def02du;
    return y ^ (y >> 16);
}
unsigned f7131(unsigned x)
{
    unsigned y = x * 0x3065ab57u + 0xf00257d7u;
    y ^= y >> 9;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x6f0d18c5u; else y ^= 0x31b773adu;
    y -= x >> 6;
    y *= 0x752926e3u;
    return y ^ (y >> 16);
}
unsigned f7132(unsigned x)
{
    unsigned y = x * 0x6394bc5du + 0xc2e06b65u;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x0f64b03bu; else y ^= 0x426ce4ebu;
    y -= x >> 7;
    y *= 0x2edf4249u;
    return y ^ (y >> 16);
}
unsigned f7133(unsigned x)
{
    unsigned y = x * 0x86ad0c93u + 0xdc6f0663u;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xc2ca1261u; else y ^= 0x17e34319u;
    y -= x >> 5;
    y *= 0xa88b5fdfu;
    return y ^ (y >> 16);
}
unsigned f7134(unsigned x)
{
    unsigned y = x * 0x6c0bcd79u + 0xfc713c51u;
    y ^= y >> 10;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x343d8cb7u; else y ^= 0x09d88db7u;
    y -= x >> 7;
    y *= 0x3eec4925u;
    return y ^ (y >> 16);
}
unsigned f7135(unsigned x)
{
    unsigned y = x * 0xc9bd7c8fu + 0x05757cafu;
    y ^= y >> 11;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xfd5d98bdu; else y ^= 0x42cb8045u;
    y -= x >> 6;
    y *= 0x2c18d39bu;
    return y ^ (y >> 16);
}
unsigned f7136(unsigned x)
{
    unsigned y = x * 0xdc864355u + 0x34a672fdu;
    y ^= y >> 4;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x4e963bf3u; else y ^= 0x0b677243u;
    y -= x >> 7;
    y *= 0xc2ae40c1u;
    return y ^ (y >> 16);
}
unsigned f7137(unsigned x)
{
    unsigned y = x * 0x3a9d574bu + 0x32d2e6bbu;
    y ^= y >> 8;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xd5bb67d9u; else y ^= 0x437f3731u;
    y -= x >> 4;
    y *= 0xa0e19e17u;
    return y ^ (y >> 16);
}
unsigned f7138(unsigned x)
{
    unsigned y = x * 0xe73359f1u + 0x95e49b69u;
    y ^= y >> 14;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x55e659efu; else y ^= 0xbe8efe8fu;
    y -= x >> 1;
    y *= 0xe60c251du;
    return y ^ (y >> 16);
}
unsigned f7139(unsigned x)
{
    unsigned y = x * 0x9c9bb8c7u + 0x4fbe3087u;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xb62dfbb5u; else y ^= 0xf57d33ddu;
    y -= x >> 1;
    y *= 0xe60a9b53u;
    return y ^ (y >> 16);
}
unsigned f7140(unsigned x)
{
    unsigned y = x * 0x2db10d4du + 0xfb380195u;
    y ^= y >> 15;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x159242abu; else y ^= 0x79125e9bu;
    y -= x >> 7;
    y *= 0xac87b239u;
    return y ^ (y >> 16);
}
unsigned f7141(unsigned x)
{
    unsigned y = x * 0xffcc7d03u + 0x69b40613u;
    y ^= y >> 7;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x61329051u; else y ^= 0xb8600249u;
    y -= x >> 7;
    y *= 0x0f09674fu;
    return y ^ (y >> 16);
}
unsigned f7142(unsigned x)
{
    unsigned y = x * 0xa5681969u + 0x3380b181u;
    y ^= y >> 7;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x2ea71227u; else y ^= 0x740e7e67u;
    y -= x >> 1;
    y *= 0xbf596415u;
    return y ^ (y >> 16);
}
unsigned f7143(unsigned x)
{
    unsigned y = x * 0xbe443fffu + 0xcb02d35fu;
    y ^= y >> 15;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0xe71521adu; else y ^= 0x8b49ee75u;
    y -= x >> 1;
    y *= 0xf8a05e0bu;
    return y ^ (y >> 16);
}
unsigned f7144(unsigned x)
{
    unsigned y = x * 0x24a7fa45u + 0x9e5e772du;
    y ^= y >> 6;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xd056a463u; else y ^= 0x20c609f3u;
    y -= x >> 5;
    y *= 0xb04c76b1u;
    return y ^ (y >> 16);
}
unsigned f7145(unsigned x)
{
    unsigned y = x * 0x48145dbbu + 0x9d16c46bu;
    y ^= y >> 5;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xe84c6bc9u; else y ^= 0x56110461u;
    y -= x >> 2;
    y *= 0xd89a9b87u;
    return y ^ (y >> 16);
}
unsigned f7146(unsigned x)
{
    unsigned y = x * 0x1482ebe1u + 0xeedcde99u;
    y ^= y >> 14;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x0333955fu; else y ^= 0x792d6d3fu;
    y -= x >> 4;
    y *= 0xed5ae60du;
    return y ^ (y >> 16);
}
unsigned f7147(unsigned x)
{
    unsigned y = x * 0x1a06f237u + 0x3e85c537u;
    y ^= y >> 11;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xe095eaa5u; else y ^= 0x6c2b100du;
    y -= x >> 6;
    y *= 0xe447fbc3u;
    return y ^ (y >> 16);
}
unsigned f7148(unsigned x)
{
    unsigned y = x * 0x8369ea3du + 0x9fdf33c5u;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x232d411bu; else y ^= 0xb836d44bu;
    y -= x >> 1;
    y *= 0x61096e29u;
    return y ^ (y >> 16);
}
unsigned f7149(unsigned x)
{
    unsigned y = x * 0xfb1ad973u + 0x38db81c3u;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xf6d1da41u; else y ^= 0x15599d79u;
    y -= x >> 6;
    y *= 0xe9b91abfu;
    return y ^ (y >> 16);
}
unsigned f7150(unsigned x)
{
    unsigned y = x * 0x9488b159u + 0x664c82b1u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xe44bc397u; else y ^= 0xa5de2b17u;
    y -= x >> 2;
    y *= 0x7b838b05u;
    return y ^ (y >> 16);
}
unsigned f7151(unsigned x)
{
    unsigned y = x * 0x5cbfaf6fu + 0x8225660fu;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x8d9f369du; else y ^= 0xa815f8a5u;
    y -= x >> 7;
    y *= 0x77bb547bu;
    return y ^ (y >> 16);
}
unsigned f7152(unsigned x)
{
    unsigned y = x * 0x07e1bd35u + 0xacfb975du;
    y ^= y >> 6;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xfe2bf8d3u; else y ^= 0x62f51da3u;
    y -= x >> 7;
    y *= 0x207778a1u;
    return y ^ (y >> 16);
}
unsigned f7153(unsigned x)
{
    unsigned y = x * 0x79d1d02bu + 0x763e9e1bu;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x90b7bbb9u; else y ^= 0x81bd2d91u;
    y -= x >> 6;
    y *= 0xf094c4f7u;
    return y ^ (y >> 16);
}
unsigned f7154(unsigned x)
{
    unsigned y = x * 0x572a49d1u + 0xe65efdc9u;
    y ^= y >> 15;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x5a3b7ccfu; else y ^= 0x60af17efu;
    y -= x >> 2;
    y *= 0xb5b232fdu;
    return y ^ (y >> 16);
}
unsigned f7155(unsigned x)
{
    unsigned y = x * 0x905657a7u + 0xb3dc15e7u;
    y ^= y >> 5;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x3b0be595u; else y ^= 0xe87c083du;
    y -= x >> 6;
    y *= 0xa3804833u;
    return y ^ (y >> 16);
}
unsigned f7156(unsigned x)
{
    unsigned y = x * 0xa366532du + 0x3ff101f5u;
    y ^= y >> 13;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x60b4ab8bu; else y ^= 0xefed45fbu;
    y -= x >> 7;
    y *= 0x4e7b7619u;
    return y ^ (y >> 16);
}
unsigned f7157(unsigned x)
{
    unsigned y = x * 0x51f721e3u + 0xc9587973u;
    y ^= y >> 3;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xd19ef031u; else y ^= 0xa2fb14a9u;
    y -= x >> 7;
    y *= 0xc8e97a2fu;
    return y ^ (y >> 16);
}
unsigned f7158(unsigned x)
{
    unsigned y = x * 0x6f449549u + 0x035fafe1u;
    y ^= y >> 9;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xc05aa107u; else y ^= 0x944a93c7u;
    y -= x >> 7;
    y *= 0xafb1bdf5u;
    return y ^ (y >> 16);
}
unsigned f7159(unsigned x)
{
    unsigned y = x * 0x673ecadfu + 0x5d4034bfu;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x8f22d78du; else y ^= 0xd1ca9ed5u;
    y -= x >> 1;
    y *= 0xfd68b6ebu;
    return y ^ (y >> 16);
}
unsigned f7160(unsigned x)
{
    unsigned y = x * 0xe23a8c25u + 0xb178d38du;
    y ^= y >> 14;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xccf53943u; else y ^= 0x06e7ad53u;
    y -= x >> 2;
    y *= 0xa8a64691u;
    return y ^ (y >> 16);
}
unsigned f7161(unsigned x)
{
    unsigned y = x * 0xa194ae9bu + 0x3e9d73cbu;
    y ^= y >> 15;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xbc5457a9u; else y ^= 0x568eb2c1u;
    y -= x >> 1;
    y *= 0x977f1a67u;
    return y ^ (y >> 16);
}
unsigned f7162(unsigned x)
{
    unsigned y = x * 0x106073c1u + 0xa2d5f8f9u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x508d103fu; else y ^= 0x94f6fe9fu;
    y -= x >> 6;
    y *= 0xfcb90bedu;
    return y ^ (y >> 16);
}
unsigned f7163(unsigned x)
{
    unsigned y = x * 0x37f8e917u + 0x89042297u;
    y ^= y >> 6;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xb116ec85u; else y ^= 0xd4eb1c6du;
    y -= x >> 4;
    y *= 0xf41280a3u;
    return y ^ (y >> 16);
}
unsigned f7164(unsigned x)
{
    unsigned y = x * 0x830d481du + 0xba486c25u;
    y ^= y >> 8;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x6b6781fbu; else y ^= 0x4608b3abu;
    y -= x >> 6;
    y *= 0xd9b4ca09u;
    return y ^ (y >> 16);
}
unsigned f7165(unsigned x)
{
    unsigned y = x * 0x2a805653u + 0xc85ded23u;
    y ^= y >> 10;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x3a50d221u; else y ^= 0x192f67d9u;
    y -= x >> 1;
    y *= 0x95a9859fu;
    return y ^ (y >> 16);
}
unsigned f7166(unsigned x)
{
    unsigned y = x * 0xfe32c539u + 0x75053911u;
    y ^= y >> 3;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xdec2aa77u; else y ^= 0xf616b877u;
    y -= x >> 6;
    y *= 0x96eafce5u;
    return y ^ (y >> 16);
}
unsigned f7167(unsigned x)
{
    unsigned y = x * 0xa890924fu + 0xc8763f6fu;
    y ^= y >> 11;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xa087047du; else y ^= 0x70c2e105u;
    y -= x >> 5;
    y *= 0xb267855bu;
    return y ^ (y >> 16);
}
unsigned f7168(unsigned x)
{
    unsigned y = x * 0x3e796715u + 0x64912bbdu;
    y ^= y >> 4;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xde5165b3u; else y ^= 0x4f50b903u;
    y -= x >> 7;
    y *= 0x390fe081u;
    return y ^ (y >> 16);
}
unsigned f7169(unsigned x)
{
    unsigned y = x * 0x15dbf90bu + 0x7c46457bu;
    y ^= y >> 13;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x4b393f99u; else y ^= 0x405093f1u;
    y -= x >> 2;
    y *= 0x8cc89bd7u;
    return y ^ (y >> 16);
}
unsigned f7170(unsigned x)
{
    unsigned y = x * 0x2c1c69b1u + 0xde6cd029u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x44774fafu; else y ^= 0x4fa8214fu;
    y -= x >> 6;
    y *= 0xf6d670ddu;
    return y ^ (y >> 16);
}
unsigned f7171(unsigned x)
{
    unsigned y = x * 0x0a1da687u + 0x2900eb47u;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xbcfdff75u; else y ^= 0xe3b34c9du;
    y -= x >> 3;
    y *= 0xb31da513u;
    return y ^ (y >> 16);
}
unsigned f7172(unsigned x)
{
    unsigned y = x * 0xbe85c90du + 0x6d807255u;
    y ^= y >> 11;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xc544c46bu; else y ^= 0xc61c1d5bu;
    y -= x >> 3;
    y *= 0xba4c69f9u;
    return y ^ (y >> 16);
}
unsigned f7173(unsigned x)
{
    unsigned y = x * 0x679576c3u + 0xc0dedcd3u;
    y ^= y >> 10;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x645e8011u; else y ^= 0xa3a19709u;
    y -= x >> 3;
    y *= 0x01c83d0fu;
    return y ^ (y >> 16);
}
unsigned f7174(unsigned x)
{
    unsigned y = x * 0x8caa4129u + 0x51481e41u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x7c32dfe7u; else y ^= 0xf3c59927u;
    y -= x >> 6;
    y *= 0x5af647d5u;
    return y ^ (y >> 16);
}
unsigned f7175(unsigned x)
{
    unsigned y = x * 0x644405bfu + 0x19aa861fu;
    y ^= y >> 7;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x7d72bd6du; else y ^= 0x4d19bf35u;
    y -= x >> 6;
    y *= 0x0436bfcbu;
    return y ^ (y >> 16);
}
unsigned f7176(unsigned x)
{
    unsigned y = x * 0xc6254e05u + 0x16bf9fedu;
    y ^= y >> 12;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xf09f7e23u; else y ^= 0x3ca340b3u;
    y -= x >> 2;
    y *= 0x0cab4671u;
    return y ^ (y >> 16);
}
unsigned f7177(unsigned x)
{
    unsigned y = x * 0x21e6af7bu + 0x6b0c132bu;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x003d7389u; else y ^= 0xb68dd121u;
    y -= x >> 5;
    y *= 0x10a04947u;
    return y ^ (y >> 16);
}
unsigned f7178(unsigned x)
{
    unsigned y = x * 0x11152ba1u + 0x170e8359u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x6d093b1fu; else y ^= 0x94257fffu;
    y -= x >> 3;
    y *= 0x3f3161cdu;
    return y ^ (y >> 16);
}
unsigned f7179(unsigned x)
{
    unsigned y = x * 0x30b38ff7u + 0x40956ff7u;
    y ^= y >> 14;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x57c81e65u; else y ^= 0x3ecf98cdu;
    y -= x >> 3;
    y *= 0x3a80b583u;
    return y ^ (y >> 16);
}
unsigned f7180(unsigned x)
{
    unsigned y = x * 0x88b6d5fdu + 0x67f41485u;
    y ^= y >> 6;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x450b72dbu; else y ^= 0x117a830bu;
    y -= x >> 4;
    y *= 0xea9955e9u;
    return y ^ (y >> 16);
}
unsigned f7181(unsigned x)
{
    unsigned y = x * 0x18d58333u + 0xcb8e4883u;
    y ^= y >> 3;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x5dfefa01u; else y ^= 0x11bca239u;
    y -= x >> 7;
    y *= 0xf7d4a07fu;
    return y ^ (y >> 16);
}
unsigned f7182(unsigned x)
{
    unsigned y = x * 0xd8c20919u + 0x89f35f71u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x661a4157u; else y ^= 0xd79a35d7u;
    y -= x >> 3;
    y *= 0x045a9ec5u;
    return y ^ (y >> 16);
}
unsigned f7183(unsigned x)
{
    unsigned y = x * 0xc6a8252fu + 0x408008cfu;
    y ^= y >> 10;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xd84d025du; else y ^= 0xbeaa3965u;
    y -= x >> 2;
    y *= 0x1515663bu;
    return y ^ (y >> 16);
}
unsigned f7184(unsigned x)
{
    unsigned y = x * 0x318540f5u + 0xe03f301du;
    y ^= y >> 13;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x4efe8293u; else y ^= 0x3d124463u;
    y -= x >> 6;
    y *= 0x992f7861u;
    return y ^ (y >> 16);
}
unsigned f7185(unsigned x)
{
    unsigned y = x * 0x75b3d1ebu + 0xac81dcdbu;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x70f7f379u; else y ^= 0x6c916a51u;
    y -= x >> 2;
    y *= 0x53f522b7u;
    return y ^ (y >> 16);
}
unsigned f7186(unsigned x)
{
    unsigned y = x * 0x90c1b991u + 0xbe661289u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x4a11d28fu; else y ^= 0xdf921aafu;
    y -= x >> 1;
    y *= 0xc7b0debdu;
    return y ^ (y >> 16);
}
unsigned f7187(unsigned x)
{
    unsigned y = x * 0x7669a567u + 0x6e44b0a7u;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xe93c4955u; else y ^= 0xb7fb00fdu;
    y -= x >> 3;
    y *= 0xd0dab1f3u;
    return y ^ (y >> 16);
}
unsigned f7188(unsigned x)
{
    unsigned y = x * 0x9b476eedu + 0x97be52b5u;
    y ^= y >> 8;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x863a8d4bu; else y ^= 0x0f36e4bbu;
    y -= x >> 4;
    y *= 0x97b28dd9u;
    return y ^ (y >> 16);
}
unsigned f7189(unsigned x)
{
    unsigned y = x * 0xea9f7ba3u + 0x3edf3033u;
    y ^= y >> 8;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x00293ff1u; else y ^= 0x06ab8969u;
    y -= x >> 6;
    y *= 0x0b1dafefu;
    return y ^ (y >> 16);
}
unsigned f7190(unsigned x)
{
    unsigned y = x * 0x03511d09u + 0x9c91fca1u;
    y ^= y >> 13;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x6aa7cec7u; else y ^= 0xbd978e87u;
    y -= x >> 6;
    y *= 0x6a5f01b5u;
    return y ^ (y >> 16);
}
unsigned f7191(unsigned x)
{
    unsigned y = x * 0x54cbf09fu + 0x7659c77fu;
    y ^= y >> 12;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x4a3cd34du; else y ^= 0xdd0f4f95u;
    y -= x >> 5;
    y *= 0x2c0278abu;
    return y ^ (y >> 16);
}
unsigned f7192(unsigned x)
{
    unsigned y = x * 0x37a03fe5u + 0xd10adc4du;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x414d7303u; else y ^= 0xdc90c413u;
    y -= x >> 5;
    y *= 0x7f137651u;
    return y ^ (y >> 16);
}
unsigned f7193(unsigned x)
{
    unsigned y = x * 0x9602605bu + 0xf7faa28bu;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0xf5bfbf69u; else y ^= 0x81665f81u;
    y -= x >> 2;
    y *= 0xe8762827u;
    return y ^ (y >> 16);
}
unsigned f7194(unsigned x)
{
    unsigned y = x * 0xd7591381u + 0x69de7db9u;
    y ^= y >> 13;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x142015ffu; else y ^= 0xd8d0f15fu;
    y -= x >> 5;
    y *= 0xc8fbe7adu;
    return y ^ (y >> 16);
}
unsigned f7195(unsigned x)
{
    unsigned y = x * 0xb6aee6d7u + 0xf251ad57u;
    y ^= y >> 6;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x37e18045u; else y ^= 0xf8b0852du;
    y -= x >> 5;
    y *= 0x198a9a63u;
    return y ^ (y >> 16);
}
unsigned f7196(unsigned x)
{
    unsigned y = x * 0x269e93ddu + 0xfaba2ce5u;
    y ^= y >> 12;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x591113bbu; else y ^= 0x9c24426bu;
    y -= x >> 5;
    y *= 0x116f11c9u;
    return y ^ (y >> 16);
}
unsigned f7197(unsigned x)
{
    unsigned y = x * 0x96126013u + 0x5f0493e3u;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xde9451e1u; else y ^= 0x29594c99u;
    y -= x >> 6;
    y *= 0xe7b26b5fu;
    return y ^ (y >> 16);
}
unsigned f7198(unsigned x)
{
    unsigned y = x * 0x7fee7cf9u + 0xc26ef5d1u;
    y ^= y >> 12;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xc8ca8837u; else y ^= 0x4380a337u;
    y -= x >> 6;
    y *= 0x230a70a5u;
    return y ^ (y >> 16);
}
unsigned f7199(unsigned x)
{
    unsigned y = x * 0x5c7e680fu + 0xee5ac22fu;
    y ^= y >> 9;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x4329303du; else y ^= 0xafa401c5u;
    y -= x >> 4;
    y *= 0x24bcf71bu;
    return y ^ (y >> 16);
}
unsigned f7200(unsigned x)
{
    unsigned y = x * 0x7e3d4ad5u + 0x20dda47du;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x7c2b4f73u; else y ^= 0x74d1bfc3u;
    y -= x >> 2;
    y *= 0x798e4041u;
    return y ^ (y >> 16);
}
unsigned f7201(unsigned x)
{
    unsigned y = x * 0x4c515acbu + 0xca89643bu;
    y ^= y >> 11;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x99abd759u; else y ^= 0xafd7b0b1u;
    y -= x >> 2;
    y *= 0x30925997u;
    return y ^ (y >> 16);
}
unsigned f7202(unsigned x)
{
    unsigned y = x * 0x5bd23971u + 0x02a2c4e9u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x2c83056fu; else y ^= 0x0085040fu;
    y -= x >> 1;
    y *= 0xb2797c9du;
    return y ^ (y >> 16);
}
unsigned f7203(unsigned x)
{
    unsigned y = x * 0x4db25447u + 0x5ebf6607u;
    y ^= y >> 15;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x58fec335u; else y ^= 0xb22b255du;
    y -= x >> 5;
    y *= 0x84af6ed3u;
    return y ^ (y >> 16);
}
unsigned f7204(unsigned x)
{
    unsigned y = x * 0xc1e344cdu + 0xce82a315u;
    y ^= y >> 9;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x328e062bu; else y ^= 0x3ad59c1bu;
    y -= x >> 5;
    y *= 0xba65e1b9u;
    return y ^ (y >> 16);
}
unsigned f7205(unsigned x)
{
    unsigned y = x * 0x510d3083u + 0x0df17393u;
    y ^= y >> 3;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x37b72fd1u; else y ^= 0x5470ebc9u;
    y -= x >> 5;
    y *= 0xc261d2cfu;
    return y ^ (y >> 16);
}
unsigned f7206(unsigned x)
{
    unsigned y = x * 0x04f128e9u + 0x20954b01u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xa0316da7u; else y ^= 0x38d873e7u;
    y -= x >> 5;
    y *= 0x7323eb95u;
    return y ^ (y >> 16);
}
unsigned f7207(unsigned x)
{
    unsigned y = x * 0x644e8b7fu + 0x8565f8dfu;
    y ^= y >> 13;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xf9b9192du; else y ^= 0x5d834ff5u;
    y -= x >> 2;
    y *= 0xdfc3e18bu;
    return y ^ (y >> 16);
}
unsigned f7208(unsigned x)
{
    unsigned y = x * 0x89e361c5u + 0x5f3288adu;
    y ^= y >> 11;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x90f717e3u; else y ^= 0xdd483773u;
    y -= x >> 5;
    y *= 0x4e96d631u;
    return y ^ (y >> 16);
}
unsigned f7209(unsigned x)
{
    unsigned y = x * 0x16dfc13bu + 0x170121ebu;
    y ^= y >> 7;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x0a933b49u; else y ^= 0x7e705de1u;
    y -= x >> 5;
    y *= 0xcf78b707u;
    return y ^ (y >> 16);
}
unsigned f7210(unsigned x)
{
    unsigned y = x * 0xcfe42b61u + 0xf59de819u;
    y ^= y >> 13;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x8d49a0dfu; else y ^= 0x611152bfu;
    y -= x >> 7;
    y *= 0x1a509d8du;
    return y ^ (y >> 16);
}
unsigned f7211(unsigned x)
{
    unsigned y = x * 0x8862edb7u + 0x4750dab7u;
    y ^= y >> 13;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xa09b1225u; else y ^= 0xcd65e18du;
    y -= x >> 6;
    y *= 0xbf282f43u;
    return y ^ (y >> 16);
}
unsigned f7212(unsigned x)
{
    unsigned y = x * 0x5afc81bdu + 0xc072b545u;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x9c70649bu; else y ^= 0xc39df1cbu;
    y -= x >> 6;
    y *= 0xf7edfda9u;
    return y ^ (y >> 16);
}
unsigned f7213(unsigned x)
{
    unsigned y = x * 0x3e2eecf3u + 0x7b58cf43u;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xe4c8d9c1u; else y ^= 0xc65d66f9u;
    y -= x >> 3;
    y *= 0xc8bae63fu;
    return y ^ (y >> 16);
}
unsigned f7214(unsigned x)
{
    unsigned y = x * 0x7b7020d9u + 0xf7cffc31u;
    y ^= y >> 8;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x614b7f17u; else y ^= 0x4ee20097u;
    y -= x >> 6;
    y *= 0x3e327285u;
    return y ^ (y >> 16);
}
unsigned f7215(unsigned x)
{
    unsigned y = x * 0x9b8b5aefu + 0x721e6b8fu;
    y ^= y >> 11;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x5b538e1du; else y ^= 0x5d883a25u;
    y -= x >> 5;
    y *= 0xb25637fbu;
    return y ^ (y >> 16);
}
unsigned f7216(unsigned x)
{
    unsigned y = x * 0xadd984b5u + 0xa34488ddu;
    y ^= y >> 5;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x5dcfcc53u; else y ^= 0x1b272b23u;
    y -= x >> 3;
    y *= 0xbee43821u;
    return y ^ (y >> 16);
}
unsigned f7217(unsigned x)
{
    unsigned y = x * 0x98ac93abu + 0xf5f4db9bu;
    y ^= y >> 5;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x890ceb39u; else y ^= 0x6f7b6711u;
    y -= x >> 2;
    y *= 0x19184077u;
    return y ^ (y >> 16);
}
unsigned f7218(unsigned x)
{
    unsigned y = x * 0x1005e951u + 0x637ae749u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x3942e84fu; else y ^= 0x3e98dd6fu;
    y -= x >> 4;
    y *= 0xad684a7du;
    return y ^ (y >> 16);
}
unsigned f7219(unsigned x)
{
    unsigned y = x * 0x146fb327u + 0xf1890b67u;
    y ^= y >> 15;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x917d6d15u; else y ^= 0x9b1bb9bdu;
    y -= x >> 1;
    y *= 0x2293dbb3u;
    return y ^ (y >> 16);
}
unsigned f7220(unsigned x)
{
    unsigned y = x * 0x26914aadu + 0x1da56375u;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xa5372f0bu; else y ^= 0x1490437bu;
    y -= x >> 4;
    y *= 0x221e6599u;
    return y ^ (y >> 16);
}
unsigned f7221(unsigned x)
{
    unsigned y = x * 0xdcd69563u + 0xd4ada6f3u;
    y ^= y >> 13;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x49c04fb1u; else y ^= 0x5149be29u;
    y -= x >> 5;
    y *= 0x910ca5afu;
    return y ^ (y >> 16);
}
unsigned f7222(unsigned x)
{
    unsigned y = x * 0xef4264c9u + 0xd4aa0961u;
    y ^= y >> 3;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x3d47bc87u; else y ^= 0xc8a04947u;
    y -= x >> 4;
    y *= 0xf67d0575u;
    return y ^ (y >> 16);
}
unsigned f7223(unsigned x)
{
    unsigned y = x * 0x4a43d65fu + 0xf4e71a3fu;
    y ^= y >> 5;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xfc1f8f0du; else y ^= 0xa64dc055u;
    y -= x >> 7;
    y *= 0xd672fa6bu;
    return y ^ (y >> 16);
}
unsigned f7224(unsigned x)
{
    unsigned y = x * 0xfc26b3a5u + 0xbc0ea50du;
    y ^= y >> 3;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x7d946cc3u; else y ^= 0x11619ad3u;
    y -= x >> 1;
    y *= 0x75ed6611u;
    return y ^ (y >> 16);
}
unsigned f7225(unsigned x)
{
    unsigned y = x * 0x0976d21bu + 0x55b7914bu;
    y ^= y >> 3;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xd86fe729u; else y ^= 0x3103cc41u;
    y -= x >> 3;
    y *= 0x821ff5e7u;
    return y ^ (y >> 16);
}
unsigned f7226(unsigned x)
{
    unsigned y = x * 0x136e7341u + 0x50a4c279u;
    y ^= y >> 11;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xabfddbbfu; else y ^= 0xc6fea41fu;
    y -= x >> 6;
    y *= 0x1f67836du;
    return y ^ (y >> 16);
}
unsigned f7227(unsigned x)
{
    unsigned y = x * 0x7047a497u + 0x04aaf817u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xcd2cd405u; else y ^= 0x03c7adedu;
    y -= x >> 6;
    y *= 0x25517423u;
    return y ^ (y >> 16);
}
unsigned f7228(unsigned x)
{
    unsigned y = x * 0x90089f9du + 0x02f5ada5u;
    y ^= y >> 8;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x5021657bu; else y ^= 0xc17f912bu;
    y -= x >> 2;
    y *= 0x73ce1989u;
    return y ^ (y >> 16);
}
unsigned f7229(unsigned x)
{
    unsigned y = x * 0x792329d3u + 0xf522faa3u;
    y ^= y >> 7;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x455491a1u; else y ^= 0x8b20f159u;
    y -= x >> 5;
    y *= 0x8a66111fu;
    return y ^ (y >> 16);
}
unsigned f7230(unsigned x)
{
    unsigned y = x * 0x7efef4b9u + 0xbf6e7291u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x961525f7u; else y ^= 0x2ad64df7u;
    y -= x >> 2;
    y *= 0x8d0aa465u;
    return y ^ (y >> 16);
}
unsigned f7231(unsigned x)
{
    unsigned y = x * 0x4146fdcfu + 0x07e304efu;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x07041bfdu; else y ^= 0xde2ee285u;
    y -= x >> 7;
    y *= 0xdad928dbu;
    return y ^ (y >> 16);
}
unsigned f7232(unsigned x)
{
    unsigned y = x * 0x3591ee95u + 0x604bdd3du;
    y ^= y >> 15;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xb7e3f933u; else y ^= 0x30aa8683u;
    y -= x >> 5;
    y *= 0xf9e96001u;
    return y ^ (y >> 16);
}
unsigned f7233(unsigned x)
{
    unsigned y = x * 0xa5bd7c8bu + 0xaa5c42fbu;
    y ^= y >> 11;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x2ed32f19u; else y ^= 0xccd48d71u;
    y -= x >> 2;
    y *= 0x0ffed757u;
    return y ^ (y >> 16);
}
unsigned f7234(unsigned x)
{
    unsigned y = x * 0xdc14c931u + 0xd54679a9u;
    y ^= y >> 3;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x49c97b2fu; else y ^= 0xc1e5a6cfu;
    y -= x >> 1;
    y *= 0x1ab5485du;
    return y ^ (y >> 16);
}
unsigned f7235(unsigned x)
{
    unsigned y = x * 0x5b19c207u + 0x39b9a0c7u;
    y ^= y >> 12;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x03f046f5u; else y ^= 0xb7a4be1du;
    y -= x >> 1;
    y *= 0xca7ff893u;
    return y ^ (y >> 16);
}
unsigned f7236(unsigned x)
{
    unsigned y = x * 0x2989808du + 0x8cfe93d5u;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x052e07ebu; else y ^= 0xc3fedadbu;
    y -= x >> 1;
    y *= 0xfa941979u;
    return y ^ (y >> 16);
}
unsigned f7237(unsigned x)
{
    unsigned y = x * 0x9bf3aa43u + 0x15abca53u;
    y ^= y >> 13;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x20fc9f91u; else y ^= 0xfd8e0089u;
    y -= x >> 7;
    y *= 0x6c96288fu;
    return y ^ (y >> 16);
}
unsigned f7238(unsigned x)
{
    unsigned y = x * 0x4bfcd0a9u + 0x6c2837c1u;
    y ^= y >> 6;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x6e62bb67u; else y ^= 0xec070ea7u;
    y -= x >> 5;
    y *= 0x61a24f55u;
    return y ^ (y >> 16);
}
unsigned f7239(unsigned x)
{
    unsigned y = x * 0x4a23d13fu + 0x0ef52b9fu;
    y ^= y >> 4;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x2da834edu; else y ^= 0x8b46a0b5u;
    y -= x >> 6;
    y *= 0x1307c34bu;
    return y ^ (y >> 16);
}
unsigned f7240(unsigned x)
{
    unsigned y = x * 0xb9a23585u + 0x5e77316du;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x711d71a3u; else y ^= 0x2774ee33u;
    y -= x >> 6;
    y *= 0x9bcf25f1u;
    return y ^ (y >> 16);
}
unsigned f7241(unsigned x)
{
    unsigned y = x * 0x1ebf92fbu + 0x9db5f0abu;
    y ^= y >> 4;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x250dc309u; else y ^= 0xd878aaa1u;
    y -= x >> 6;
    y *= 0xc8e3e4c7u;
    return y ^ (y >> 16);
}
unsigned f7242(unsigned x)
{
    unsigned y = x * 0x66afeb21u + 0x4d4b0cd9u;
    y ^= y >> 7;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xcfb4c69fu; else y ^= 0x40b0e57fu;
    y -= x >> 7;
    y *= 0x3078994du;
    return y ^ (y >> 16);
}
unsigned f7243(unsigned x)
{
    unsigned y = x * 0x44d50b77u + 0x0b780577u;
    y ^= y >> 5;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xe4cec5e5u; else y ^= 0x5eadea4du;
    y -= x >> 1;
    y *= 0x11fe6903u;
    return y ^ (y >> 16);
}
unsigned f7244(unsigned x)
{
    unsigned y = x * 0x9bfaed7du + 0x081b1605u;
    y ^= y >> 3;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x011c165bu; else y ^= 0x2b61208bu;
    y -= x >> 6;
    y *= 0x86c76569u;
    return y ^ (y >> 16);
}
unsigned f7245(unsigned x)
{
    unsigned y = x * 0x7ae716b3u + 0x7cfb1603u;
    y ^= y >> 6;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x80ef7981u; else y ^= 0x55fbebb9u;
    y -= x >> 4;
    y *= 0xa82bebffu;
    return y ^ (y >> 16);
}
unsigned f7246(unsigned x)
{
    unsigned y = x * 0x6a52f899u + 0x6aa258f1u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xd99f7cd7u; else y ^= 0x24758b57u;
    y -= x >> 7;
    y *= 0x32cb0645u;
    return y ^ (y >> 16);
}
unsigned f7247(unsigned x)
{
    unsigned y = x * 0x972950afu + 0x87c08e4fu;
    y ^= y >> 8;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x9872d9ddu; else y ^= 0x436ffae5u;
    y -= x >> 4;
    y *= 0x073dc9bbu;
    return y ^ (y >> 16);
}
unsigned f7248(unsigned x)
{
    unsigned y = x * 0x769e8875u + 0xcccba19du;
    y ^= y >> 3;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x1a5fd613u; else y ^= 0x91f3d1e3u;
    y -= x >> 1;
    y *= 0x6755b7e1u;
    return y ^ (y >> 16);
}
unsigned f7249(unsigned x)
{
    unsigned y = x * 0x0a7c156bu + 0xbf579a5bu;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xa6b6a2f9u; else y ^= 0xa53b23d1u;
    y -= x >> 4;
    y *= 0x23be1e37u;
    return y ^ (y >> 16);
}
unsigned f7250(unsigned x)
{
    unsigned y = x * 0x9ab6d911u + 0x885d7c09u;
    y ^= y >> 9;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xc38ebe0fu; else y ^= 0x4e83602fu;
    y -= x >> 7;
    y *= 0xc898763du;
    return y ^ (y >> 16);
}
unsigned f7251(unsigned x)
{
    unsigned y = x * 0xbe2880e7u + 0x66692627u;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x0d8f50d5u; else y ^= 0xc89e327du;
    y -= x >> 7;
    y *= 0x686bc573u;
    return y ^ (y >> 16);
}
unsigned f7252(unsigned x)
{
    unsigned y = x * 0x9703e66du + 0x20663435u;
    y ^= y >> 15;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xc56a90cbu; else y ^= 0xccb9623bu;
    y -= x >> 7;
    y *= 0x9b7efd59u;
    return y ^ (y >> 16);
}
unsigned f7253(unsigned x)
{
    unsigned y = x * 0x685c6f23u + 0x2f83ddb3u;
    y ^= y >> 4;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x54241f71u; else y ^= 0x9595b2e9u;
    y -= x >> 3;
    y *= 0xd6765b6fu;
    return y ^ (y >> 16);
}
unsigned f7254(unsigned x)
{
    unsigned y = x * 0xd0d86c89u + 0x5667d621u;
    y ^= y >> 11;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x6bfa6a47u; else y ^= 0x3e24c407u;
    y -= x >> 2;
    y *= 0x0dcbc935u;
    return y ^ (y >> 16);
}
unsigned f7255(unsigned x)
{
    unsigned y = x * 0x33667c1fu + 0xb9a82cffu;
    y ^= y >> 11;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xd68b0acdu; else y ^= 0xdc45f115u;
    y -= x >> 1;
    y *= 0xe47a3c2bu;
    return y ^ (y >> 16);
}
unsigned f7256(unsigned x)
{
    unsigned y = x * 0xd98de765u + 0x39442dcdu;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xa18a2683u; else y ^= 0xaa1a3193u;
    y -= x >> 7;
    y *= 0x12f415d1u;
    return y ^ (y >> 16);
}
unsigned f7257(unsigned x)
{
    unsigned y = x * 0x53b203dbu + 0x3494400bu;
    y ^= y >> 3;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xe224cee9u; else y ^= 0x7026f901u;
    y -= x >> 1;
    y *= 0x783c83a7u;
    return y ^ (y >> 16);
}
unsigned f7258(unsigned x)
{
    unsigned y = x * 0x3a609301u + 0xf9e8c739u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xe3e6617fu; else y ^= 0xa04016dfu;
    y -= x >> 1;
    y *= 0x11bbdf2du;
    return y ^ (y >> 16);
}
unsigned f7259(unsigned x)
{
    unsigned y = x * 0xe8832257u + 0x58d002d7u;
    y ^= y >> 6;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xfab8e7c5u; else y ^= 0x1cf096adu;
    y -= x >> 5;
    y *= 0x17270de3u;
    return y ^ (y >> 16);
}
unsigned f7260(unsigned x)
{
    unsigned y = x * 0xc10b6b5du + 0x11baee65u;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x8858773bu; else y ^= 0xf2da9febu;
    y -= x >> 1;
    y *= 0x5e91e149u;
    return y ^ (y >> 16);
}
unsigned f7261(unsigned x)
{
    unsigned y = x * 0x4372b393u + 0x9f792163u;
    y ^= y >> 14;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xc4519161u; else y ^= 0x41465619u;
    y -= x >> 2;
    y *= 0x298476dfu;
    return y ^ (y >> 16);
}
unsigned f7262(unsigned x)
{
    unsigned y = x * 0x49242c79u + 0x06c3af51u;
    y ^= y >> 14;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xaa6283b7u; else y ^= 0xa4d7b8b7u;
    y -= x >> 6;
    y *= 0x3eab9825u;
    return y ^ (y >> 16);
}
unsigned f7263(unsigned x)
{
    unsigned y = x * 0x72aa538fu + 0x65cf07afu;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xcdd7c7bdu; else y ^= 0x9b238345u;
    y -= x >> 7;
    y *= 0xec7c1a9bu;
    return y ^ (y >> 16);
}
unsigned f7264(unsigned x)
{
    unsigned y = x * 0xbe375255u + 0xd99bd5fdu;
    y ^= y >> 3;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xe13b62f3u; else y ^= 0xf79b0d43u;
    y -= x >> 3;
    y *= 0xefe13fc1u;
    return y ^ (y >> 16);
}
unsigned f7265(unsigned x)
{
    unsigned y = x * 0xa9e05e4bu + 0x687ee1bbu;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x386f46d9u; else y ^= 0x92072a31u;
    y -= x >> 6;
    y *= 0x6ece1517u;
    return y ^ (y >> 16);
}
unsigned f7266(unsigned x)
{
    unsigned y = x * 0xd2a418f1u + 0xe917ee69u;
    y ^= y >> 10;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x980ab0efu; else y ^= 0x448a098fu;
    y -= x >> 6;
    y *= 0xf149d41du;
    return y ^ (y >> 16);
}
unsigned f7267(unsigned x)
{
    unsigned y = x * 0xe613efc7u + 0xc2af9b87u;
    y ^= y >> 6;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xf7928ab5u; else y ^= 0x0ae016ddu;
    y -= x >> 3;
    y *= 0xb44f4253u;
    return y ^ (y >> 16);
}
unsigned f7268(unsigned x)
{
    unsigned y = x * 0xa7387c4du + 0xd7b44495u;
    y ^= y >> 10;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xa4e4c9abu; else y ^= 0x0e57d99bu;
    y -= x >> 3;
    y *= 0x88971139u;
    return y ^ (y >> 16);
}
unsigned f7269(unsigned x)
{
    unsigned y = x * 0xe808e403u + 0x5ccde113u;
    y ^= y >> 4;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x25eecf51u; else y ^= 0x91b8d549u;
    y -= x >> 6;
    y *= 0xdc253e4fu;
    return y ^ (y >> 16);
}
unsigned f7270(unsigned x)
{
    unsigned y = x * 0x5f8d3869u + 0xbec0e481u;
    y ^= y >> 13;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x7a86c927u; else y ^= 0x76116967u;
    y -= x >> 4;
    y *= 0x40317315u;
    return y ^ (y >> 16);
}
unsigned f7271(unsigned x)
{
    unsigned y = x * 0x6183d6ffu + 0x77181e5fu;
    y ^= y >> 5;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xab0010adu; else y ^= 0x6523b175u;
    y -= x >> 6;
    y *= 0xe5c2650bu;
    return y ^ (y >> 16);
}
unsigned f7272(unsigned x)
{
    unsigned y = x * 0x5f21c945u + 0xbb4d9a2du;
    y ^= y >> 12;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x10d28b63u; else y ^= 0xffe964f3u;
    y -= x >> 6;
    y *= 0xda1435b1u;
    return y ^ (y >> 16);
}
unsigned f7273(unsigned x)
{
    unsigned y = x * 0xf14624bbu + 0xbbea7f6bu;
    y ^= y >> 11;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x2d6d0ac9u; else y ^= 0xaf66b761u;
    y -= x >> 7;
    y *= 0x70a1d287u;
    return y ^ (y >> 16);
}
unsigned f7274(unsigned x)
{
    unsigned y = x * 0xab386ae1u + 0xa0d5f199u;
    y ^= y >> 13;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x600aac5fu; else y ^= 0x53c4383fu;
    y -= x >> 4;
    y *= 0xf369550du;
    return y ^ (y >> 16);
}
unsigned f7275(unsigned x)
{
    unsigned y = x * 0x49c9e937u + 0x05caf037u;
    y ^= y >> 10;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x0e2339a5u; else y ^= 0xf967b30du;
    y -= x >> 2;
    y *= 0x92c362c3u;
    return y ^ (y >> 16);
}
unsigned f7276(unsigned x)
{
    unsigned y = x * 0xad72193du + 0x5dad36c5u;
    y ^= y >> 4;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x0ace881bu; else y ^= 0x65840f4bu;
    y -= x >> 6;
    y *= 0x54e58d29u;
    return y ^ (y >> 16);
}
unsigned f7277(unsigned x)
{
    unsigned y = x * 0x9ebe0073u + 0xc5351cc3u;
    y ^= y >> 6;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xe832d941u; else y ^= 0xa3583079u;
    y -= x >> 6;
    y *= 0xa1e7b1bfu;
    return y ^ (y >> 16);
}
unsigned f7278(unsigned x)
{
    unsigned y = x * 0x532a9059u + 0x5d2a75b1u;
    y ^= y >> 11;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x92d63a97u; else y ^= 0x3114d617u;
    y -= x >> 2;
    y *= 0xabe45a05u;
    return y ^ (y >> 16);
}
unsigned f7279(unsigned x)
{
    unsigned y = x * 0x3542066fu + 0xb226710fu;
    y ^= y >> 4;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xd16ae59du; else y ^= 0xef217ba5u;
    y -= x >> 3;
    y *= 0x8b8c1b7bu;
    return y ^ (y >> 16);
}
unsigned f7280(unsigned x)
{
    unsigned y = x * 0x45944c35u + 0xf3947a5du;
    y ^= y >> 12;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x346e9fd3u; else y ^= 0xf63838a3u;
    y -= x >> 6;
    y *= 0x2843f7a1u;
    return y ^ (y >> 16);
}
unsigned f7281(unsigned x)
{
    unsigned y = x * 0xb2e2572bu + 0x356a191bu;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x57b51ab9u; else y ^= 0xe890a091u;
    y -= x >> 7;
    y *= 0x17a6bbf7u;
    return y ^ (y >> 16);
}
unsigned f7282(unsigned x)
{
    unsigned y = x * 0xb69488d1u + 0x9fcdd0c9u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x44b553cfu; else y ^= 0xa011a2efu;
    y -= x >> 7;
    y *= 0x3b0161fdu;
    return y ^ (y >> 16);
}
unsigned f7283(unsigned x)
{
    unsigned y = x * 0x87540ea7u + 0xb5a500e7u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xf731f495u; else y ^= 0x37426b3du;
    y -= x >> 1;
    y *= 0x32226f33u;
    return y ^ (y >> 16);
}
unsigned f7284(unsigned x)
{
    unsigned y = x * 0xfe5f422du + 0xaec0c4f5u;
    y ^= y >> 7;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xae94b28bu; else y ^= 0xc47240fbu;
    y -= x >> 5;
    y *= 0x71945519u;
    return y ^ (y >> 16);
}
unsigned f7285(unsigned x)
{
    unsigned y = x * 0x8cf108e3u + 0xb421d473u;
    y ^= y >> 9;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x8514af31u; else y ^= 0xa64f67a9u;
    y -= x >> 5;
    y *= 0x171ad12fu;
    return y ^ (y >> 16);
}
unsigned f7286(unsigned x)
{
    unsigned y = x * 0x05d33449u + 0x8c8b62e1u;
    y ^= y >> 10;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xea7fd807u; else y ^= 0x66e4fec7u;
    y -= x >> 6;
    y *= 0x2a0b4cf5u;
    return y ^ (y >> 16);
}
unsigned f7287(unsigned x)
{
    unsigned y = x * 0xbbf3e1dfu + 0x655cffbfu;
    y ^= y >> 14;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xcb3f468du; else y ^= 0xedb7e1d5u;
    y -= x >> 5;
    y *= 0xfdd83debu;
    return y ^ (y >> 16);
}
unsigned f7288(unsigned x)
{
    unsigned y = x * 0x3995db25u + 0xcf6b768du;
    y ^= y >> 14;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x8ceea043u; else y ^= 0x6b7a8853u;
    y -= x >> 6;
    y *= 0x9be78591u;
    return y ^ (y >> 16);
}
unsigned f7289(unsigned x)
{
    unsigned y = x * 0x8c73f59bu + 0x3150aecbu;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x509e76a9u; else y ^= 0x098fe5c1u;
    y -= x >> 5;
    y *= 0x9e8bd167u;
    return y ^ (y >> 16);
}
unsigned f7290(unsigned x)
{
    unsigned y = x * 0x81ef72c1u + 0xc86a8bf9u;
    y ^= y >> 13;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x4799a73fu; else y ^= 0x6555499fu;
    y -= x >> 3;
    y *= 0x71b8faedu;
    return y ^ (y >> 16);
}
unsigned f7291(unsigned x)
{
    unsigned y = x * 0x63216017u + 0x4780cd97u;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x0a45bb85u; else y ^= 0x2aeb3f6du;
    y -= x >> 3;
    y *= 0xaecb67a3u;
    return y ^ (y >> 16);
}
unsigned f7292(unsigned x)
{
    unsigned y = x * 0x7b66f71du + 0x25c9ef25u;
    y ^= y >> 15;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xf97648fbu; else y ^= 0x2cf56eabu;
    y -= x >> 2;
    y *= 0xef7a6909u;
    return y ^ (y >> 16);
}
unsigned f7293(unsigned x)
{
    unsigned y = x * 0x24c0fd53u + 0x32c70823u;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x714b5121u; else y ^= 0x0e897ad9u;
    y -= x >> 5;
    y *= 0x30cd9c9fu;
    return y ^ (y >> 16);
}
unsigned f7294(unsigned x)
{
    unsigned y = x * 0xec1e2439u + 0xf32eac11u;
    y ^= y >> 11;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x2972a177u; else y ^= 0x6a44e377u;
    y -= x >> 1;
    y *= 0x61ad4be5u;
    return y ^ (y >> 16);
}
unsigned f7295(unsigned x)
{
    unsigned y = x * 0xcc68694fu + 0x18deca6fu;
    y ^= y >> 10;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x3964337du; else y ^= 0x4541e405u;
    y -= x >> 2;
    y *= 0x3165cc5bu;
    return y ^ (y >> 16);
}
unsigned f7296(unsigned x)
{
    unsigned y = x * 0x31ed7615u + 0x038d8ebdu;
    y ^= y >> 15;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x07f18cb3u; else y ^= 0xfe635403u;
    y -= x >> 3;
    y *= 0x5135df81u;
    return y ^ (y >> 16);
}
unsigned f7297(unsigned x)
{
    unsigned y = x * 0xa07a000bu + 0x11b1407bu;
    y ^= y >> 8;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xa4401e99u; else y ^= 0xba2f86f1u;
    y -= x >> 7;
    y *= 0x50c012d7u;
    return y ^ (y >> 16);
}
unsigned f7298(unsigned x)
{
    unsigned y = x * 0x254028b1u + 0x90d72329u;
    y ^= y >> 8;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xd306a6afu; else y ^= 0xf9322c4fu;
    y -= x >> 5;
    y *= 0xb7f71fddu;
    return y ^ (y >> 16);
}
unsigned f7299(unsigned x)
{
    unsigned y = x * 0x6260dd87u + 0xc2615647u;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x2da58e75u; else y ^= 0x829d2f9du;
    y -= x >> 3;
    y *= 0x31dd4c13u;
    return y ^ (y >> 16);
}
unsigned f7300(unsigned x)
{
    unsigned y = x * 0xacb0380du + 0x9d63b555u;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x39724b6bu; else y ^= 0x86a0985bu;
    y -= x >> 1;
    y *= 0x322ec8f9u;
    return y ^ (y >> 16);
}
unsigned f7301(unsigned x)
{
    unsigned y = x * 0x950cddc3u + 0x2817b7d3u;
    y ^= y >> 6;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x0c4dbf11u; else y ^= 0xc3b16a09u;
    y -= x >> 4;
    y *= 0xaccf140fu;
    return y ^ (y >> 16);
}
unsigned f7302(unsigned x)
{
    unsigned y = x * 0xfd626029u + 0x631f5141u;
    y ^= y >> 6;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x185d96e7u; else y ^= 0xffb78427u;
    y -= x >> 3;
    y *= 0xe89156d5u;
    return y ^ (y >> 16);
}
unsigned f7303(unsigned x)
{
    unsigned y = x * 0xb62e9cbfu + 0x3e8ed11fu;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xc380ac6du; else y ^= 0x39da8235u;
    y -= x >> 7;
    y *= 0x5fb3c6cbu;
    return y ^ (y >> 16);
}
unsigned f7304(unsigned x)
{
    unsigned y = x * 0x44221d05u + 0xdc75c2edu;
    y ^= y >> 5;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0xafd66523u; else y ^= 0x0b659bb3u;
    y -= x >> 7;
    y *= 0xaf260571u;
    return y ^ (y >> 16);
}
unsigned f7305(unsigned x)
{
    unsigned y = x * 0x0633767bu + 0xee5ece2bu;
    y ^= y >> 12;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xc1711289u; else y ^= 0xadfa8421u;
    y -= x >> 4;
    y *= 0xfa728047u;
    return y ^ (y >> 16);
}
unsigned f7306(unsigned x)
{
    unsigned y = x * 0x333daaa1u + 0x32fe9659u;
    y ^= y >> 5;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x2a0b521fu; else y ^= 0x7b0b4affu;
    y -= x >> 1;
    y *= 0x94e2d0cdu;
    return y ^ (y >> 16);
}
unsigned f7307(unsigned x)
{
    unsigned y = x * 0x3b0186f7u + 0x6f099af7u;
    y ^= y >> 10;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xc6586d65u; else y ^= 0x64533bcdu;
    y -= x >> 1;
    y *= 0x61371c83u;
    return y ^ (y >> 16);
}
unsigned f7308(unsigned x)
{
    unsigned y = x * 0xb12204fdu + 0x9fe91785u;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x1147b9dbu; else y ^= 0x4ec6be0bu;
    y -= x >> 7;
    y *= 0xe00874e9u;
    return y ^ (y >> 16);
}
unsigned f7309(unsigned x)
{
    unsigned y = x * 0x3973aa33u + 0x08c6e383u;
    y ^= y >> 4;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x9052f901u; else y ^= 0x51323539u;
    y -= x >> 7;
    y *= 0x81ae377fu;
    return y ^ (y >> 16);
}
unsigned f7310(unsigned x)
{
    unsigned y = x * 0xa3b6e819u + 0x0a285271u;
    y ^= y >> 5;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x10afb857u; else y ^= 0x0d7fe0d7u;
    y -= x >> 3;
    y *= 0x333e6dc5u;
    return y ^ (y >> 16);
}
unsigned f7311(unsigned x)
{
    unsigned y = x * 0xb1957c2fu + 0xe21013cfu;
    y ^= y >> 15;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x07fbb15du; else y ^= 0x9f5cbc65u;
    y -= x >> 2;
    y *= 0x77012d3bu;
    return y ^ (y >> 16);
}
unsigned f7312(unsigned x)
{
    unsigned y = x * 0x947acff5u + 0x6e5f131du;
    y ^= y >> 8;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x1bbc2993u; else y ^= 0x5cb45f63u;
    y -= x >> 2;
    y *= 0x576ef761u;
    return y ^ (y >> 16);
}
unsigned f7313(unsigned x)
{
    unsigned y = x * 0x399f58ebu + 0x44ec57dbu;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xe9c85279u; else y ^= 0xd43bdd51u;
    y -= x >> 5;
    y *= 0x589219b7u;
    return y ^ (y >> 16);
}
unsigned f7314(unsigned x)
{
    unsigned y = x * 0xa95ef891u + 0xdc8be589u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xd876a98fu; else y ^= 0x8403a5afu;
    y -= x >> 5;
    y *= 0xe6630dbdu;
    return y ^ (y >> 16);
}
unsigned f7315(unsigned x)
{
    unsigned y = x * 0x43b25c67u + 0x87fc9ba7u;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xa8255855u; else y ^= 0x9dc863fdu;
    y -= x >> 6;
    y *= 0xcf77d8f3u;
    return y ^ (y >> 16);
}
unsigned f7316(unsigned x)
{
    unsigned y = x * 0x2e635dedu + 0x977515b5u;
    y ^= y >> 7;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xe875944bu; else y ^= 0x487adfbbu;
    y -= x >> 4;
    y *= 0xd21e6cd9u;
    return y ^ (y >> 16);
}
unsigned f7317(unsigned x)
{
    unsigned y = x * 0x0a5462a3u + 0x87478b33u;
    y ^= y >> 8;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x0251fef1u; else y ^= 0x1636dc69u;
    y -= x >> 1;
    y *= 0x4eba06efu;
    return y ^ (y >> 16);
}
unsigned f7318(unsigned x)
{
    unsigned y = x * 0xabf2bc09u + 0xa1d4afa1u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x6c9805c7u; else y ^= 0x4ba0f987u;
    y -= x >> 1;
    y *= 0x84fb90b5u;
    return y ^ (y >> 16);
}
unsigned f7319(unsigned x)
{
    unsigned y = x * 0x4fac079fu + 0x58c5927fu;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x8bfc424du; else y ^= 0x09639295u;
    y -= x >> 6;
    y *= 0x8a4cffabu;
    return y ^ (y >> 16);
}
unsigned f7320(unsigned x)
{
    unsigned y = x * 0x45fe8ee5u + 0xc5447f4du;
    y ^= y >> 6;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xdf81da03u; else y ^= 0xda429f13u;
    y -= x >> 7;
    y *= 0x1687b551u;
    return y ^ (y >> 16);
}
unsigned f7321(unsigned x)
{
    unsigned y = x * 0x8b7ca75bu + 0xa8acdd8bu;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x219cde69u; else y ^= 0x87fe9281u;
    y -= x >> 4;
    y *= 0x88cddf27u;
    return y ^ (y >> 16);
}
unsigned f7322(unsigned x)
{
    unsigned y = x * 0xdfdb1281u + 0xdeea10b9u;
    y ^= y >> 13;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x22d7acffu; else y ^= 0xd6fe3c5fu;
    y -= x >> 6;
    y *= 0xd11ed6adu;
    return y ^ (y >> 16);
}
unsigned f7323(unsigned x)
{
    unsigned y = x * 0xe3e25dd7u + 0xe97d5857u;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x05934f45u; else y ^= 0xd477a82du;
    y -= x >> 7;
    y *= 0x6bfe8163u;
    return y ^ (y >> 16);
}
unsigned f7324(unsigned x)
{
    unsigned y = x * 0x40db42ddu + 0xfde2afe5u;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x5b3adabbu; else y ^= 0x2c8ffd6bu;
    y -= x >> 1;
    y *= 0x0447b0c9u;
    return y ^ (y >> 16);
}
unsigned f7325(unsigned x)
{
    unsigned y = x * 0x0cce0713u + 0x43ccaee3u;
    y ^= y >> 12;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x2201d0e1u; else y ^= 0x75aa5f99u;
    y -= x >> 6;
    y *= 0xcc01825fu;
    return y ^ (y >> 16);
}
unsigned f7326(unsigned x)
{
    unsigned y = x * 0x35acdbf9u + 0x9f6f68d1u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xf7057f37u; else y ^= 0xf3ddce37u;
    y -= x >> 1;
    y *= 0xdfcfbfa5u;
    return y ^ (y >> 16);
}
unsigned f7327(unsigned x)
{
    unsigned y = x * 0xea413f0fu + 0xf1d24d2fu;
    y ^= y >> 3;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xab695f3du; else y ^= 0xfb4a04c5u;
    y -= x >> 5;
    y *= 0x41563e1bu;
    return y ^ (y >> 16);
}
unsigned f7328(unsigned x)
{
    unsigned y = x * 0x6a7459d5u + 0x14e1077du;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xfbc67673u; else y ^= 0x39c35ac3u;
    y -= x >> 5;
    y *= 0xd3a73f41u;
    return y ^ (y >> 16);
}
unsigned f7329(unsigned x)
{
    unsigned y = x * 0x914a61cbu + 0x72b35f3bu;
    y ^= y >> 10;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x2005b659u; else y ^= 0xc00da3b1u;
    y -= x >> 3;
    y *= 0x7994d097u;
    return y ^ (y >> 16);
}
unsigned f7330(unsigned x)
{
    unsigned y = x * 0x79a8f871u + 0xdf4417e9u;
    y ^= y >> 10;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x767d5c6fu; else y ^= 0x109e0f0fu;
    y -= x >> 6;
    y *= 0xb07d2b9du;
    return y ^ (y >> 16);
}
unsigned f7331(unsigned x)
{
    unsigned y = x * 0x03c08b47u + 0xc18ed107u;
    y ^= y >> 9;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x5fe95235u; else y ^= 0xb59c085du;
    y -= x >> 1;
    y *= 0xf2ea15d3u;
    return y ^ (y >> 16);
}
unsigned f7332(unsigned x)
{
    unsigned y = x * 0x6bb0b3cdu + 0x8ccce615u;
    y ^= y >> 15;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xaa968d2bu; else y ^= 0x5999171bu;
    y -= x >> 5;
    y *= 0x851b40b9u;
    return y ^ (y >> 16);
}
unsigned f7333(unsigned x)
{
    unsigned y = x * 0xc2bf9783u + 0x7c494e93u;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x59d96ed1u; else y ^= 0x0637bec9u;
    y -= x >> 7;
    y *= 0x3a53a9cfu;
    return y ^ (y >> 16);
}
unsigned f7334(unsigned x)
{
    unsigned y = x * 0xa33c47e9u + 0x64037e01u;
    y ^= y >> 5;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x5ba724a7u; else y ^= 0x71b95ee7u;
    y -= x >> 6;
    y *= 0xf481fa95u;
    return y ^ (y >> 16);
}
unsigned f7335(unsigned x)
{
    unsigned y = x * 0x13e4227fu + 0xa61943dfu;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x88ea082du; else y ^= 0x182b12f5u;
    y -= x >> 5;
    y *= 0x489be88bu;
    return y ^ (y >> 16);
}
unsigned f7336(unsigned x)
{
    unsigned y = x * 0xf26330c5u + 0xe8afabadu;
    y ^= y >> 7;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x4de8fee3u; else y ^= 0xaea99273u;
    y -= x >> 1;
    y *= 0x80c49531u;
    return y ^ (y >> 16);
}
unsigned f7337(unsigned x)
{
    unsigned y = x * 0x9547883bu + 0x71d2dcebu;
    y ^= y >> 9;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x3ed9da49u; else y ^= 0x3ef410e1u;
    y -= x >> 5;
    y *= 0x5a15ee07u;
    return y ^ (y >> 16);
}
unsigned f7338(unsigned x)
{
    unsigned y = x * 0x547faa61u + 0x0684fb19u;
    y ^= y >> 10;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xd976b7dfu; else y ^= 0x57461dbfu;
    y -= x >> 7;
    y *= 0x06a50c8du;
    return y ^ (y >> 16);
}
unsigned f7339(unsigned x)
{
    unsigned y = x * 0x7c3be4b7u + 0x3ff405b7u;
    y ^= y >> 10;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x772e6125u; else y ^= 0x2630848du;
    y -= x >> 3;
    y *= 0x5d199643u;
    return y ^ (y >> 16);
}
unsigned f7340(unsigned x)
{
    unsigned y = x * 0x88cab0bdu + 0x6d8eb845u;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x2c47ab9bu; else y ^= 0x83e92ccbu;
    y -= x >> 3;
    y *= 0x65f01ca9u;
    return y ^ (y >> 16);
}
unsigned f7341(unsigned x)
{
    unsigned y = x * 0x9ac813f3u + 0xbc706a43u;
    y ^= y >> 13;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xaf0fd8c1u; else y ^= 0xc249f9f9u;
    y -= x >> 1;
    y *= 0xd33f7d3fu;
    return y ^ (y >> 16);
}
unsigned f7342(unsigned x)
{
    unsigned y = x * 0x89b7ffd9u + 0x6c5bef31u;
    y ^= y >> 12;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x96ebf617u; else y ^= 0x1276ab97u;
    y -= x >> 1;
    y *= 0x12994185u;
    return y ^ (y >> 16);
}
unsigned f7343(unsigned x)
{
    unsigned y = x * 0x07e3b1efu + 0xc83d768fu;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xfde53d1du; else y ^= 0x52e1bd25u;
    y -= x >> 4;
    y *= 0xc15cfefbu;
    return y ^ (y >> 16);
}
unsigned f7344(unsigned x)
{
    unsigned y = x * 0x9d1213b5u + 0x53eb6bddu;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x00087353u; else y ^= 0x9a284623u;
    y -= x >> 7;
    y *= 0x0a96b721u;
    return y ^ (y >> 16);
}
unsigned f7345(unsigned x)
{
    unsigned y = x * 0x06731aabu + 0x9a9e569bu;
    y ^= y >> 3;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x6ab04a39u; else y ^= 0xc2fcda11u;
    y -= x >> 2;
    y *= 0x0a403777u;
    return y ^ (y >> 16);
}
unsigned f7346(unsigned x)
{
    unsigned y = x * 0x78d62851u + 0x3157ba49u;
    y ^= y >> 3;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x5a92bf4fu; else y ^= 0x0b19686fu;
    y -= x >> 7;
    y *= 0x6c7d797du;
    return y ^ (y >> 16);
}
unsigned f7347(unsigned x)
{
    unsigned y = x * 0x87036a27u + 0x462ff667u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x3a297c15u; else y ^= 0x72f01cbdu;
    y -= x >> 5;
    y *= 0x502c02b3u;
    return y ^ (y >> 16);
}
unsigned f7348(unsigned x)
{
    unsigned y = x * 0xb8d039adu + 0x69432675u;
    y ^= y >> 14;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xbacd360bu; else y ^= 0x65933e7bu;
    y -= x >> 5;
    y *= 0xaadd4499u;
    return y ^ (y >> 16);
}
unsigned f7349(unsigned x)
{
    unsigned y = x * 0x60467c63u + 0x8db501f3u;
    y ^= y >> 8;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xb19c0eb1u; else y ^= 0x380c1129u;
    y -= x >> 4;
    y *= 0x3913fcafu;
    return y ^ (y >> 16);
}
unsigned f7350(unsigned x)
{
    unsigned y = x * 0xa0f703c9u + 0x8103bc61u;
    y ^= y >> 8;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x6602f387u; else y ^= 0xb518b447u;
    y -= x >> 7;
    y *= 0x185c9475u;
    return y ^ (y >> 16);
}
unsigned f7351(unsigned x)
{
    unsigned y = x * 0x1a4eed5fu + 0xb4a1e53fu;
    y ^= y >> 5;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x8a81fe0du; else y ^= 0x1e090355u;
    y -= x >> 7;
    y *= 0xb198816bu;
    return y ^ (y >> 16);
}
unsigned f7352(unsigned x)
{
    unsigned y = x * 0xe88802a5u + 0x218f480du;
    y ^= y >> 6;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xf903d3c3u; else y ^= 0x3b3275d3u;
    y -= x >> 4;
    y *= 0x4894a511u;
    return y ^ (y >> 16);
}
unsigned f7353(unsigned x)
{
    unsigned y = x * 0xe88c191bu + 0xb768cc4bu;
    y ^= y >> 12;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x12e00629u; else y ^= 0x3632ff41u;
    y -= x >> 4;
    y *= 0x8ac2ace7u;
    return y ^ (y >> 16);
}
unsigned f7354(unsigned x)
{
    unsigned y = x * 0x09e37241u + 0x20275579u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x816072bfu; else y ^= 0x75faef1fu;
    y -= x >> 6;
    y *= 0x81ad726du;
    return y ^ (y >> 16);
}
unsigned f7355(unsigned x)
{
    unsigned y = x * 0x2e861b97u + 0x1785a317u;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xb661a305u; else y ^= 0x8055d0edu;
    y -= x >> 6;
    y *= 0x8e805b23u;
    return y ^ (y >> 16);
}
unsigned f7356(unsigned x)
{
    unsigned y = x * 0x53284e9du + 0x18c530a5u;
    y ^= y >> 11;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x25662c7bu; else y ^= 0x6e6a4c2bu;
    y -= x >> 6;
    y *= 0x3ab9b889u;
    return y ^ (y >> 16);
}
unsigned f7357(unsigned x)
{
    unsigned y = x * 0xab59d0d3u + 0x274a15a3u;
    y ^= y >> 11;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x6c3510a1u; else y ^= 0xb9690459u;
    y -= x >> 7;
    y *= 0xe6e0281fu;
    return y ^ (y >> 16);
}
unsigned f7358(unsigned x)
{
    unsigned y = x * 0xb39053b9u + 0xe645e591u;
    y ^= y >> 12;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xb6db1cf7u; else y ^= 0x7a6278f7u;
    y -= x >> 4;
    y *= 0x62d2f365u;
    return y ^ (y >> 16);
}
unsigned f7359(unsigned x)
{
    unsigned y = x * 0x27f4d4cfu + 0x81698fefu;
    y ^= y >> 14;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x45a74afdu; else y ^= 0x9bfbe585u;
    y -= x >> 5;
    y *= 0x740d6fdbu;
    return y ^ (y >> 16);
}
unsigned f7360(unsigned x)
{
    unsigned y = x * 0x018bfd95u + 0x0456403du;
    y ^= y >> 9;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x4c7a2033u; else y ^= 0x5e7b2183u;
    y -= x >> 3;
    y *= 0xecf55f01u;
    return y ^ (y >> 16);
}
unsigned f7361(unsigned x)
{
    unsigned y = x * 0x4411838bu + 0x18453dfbu;
    y ^= y >> 11;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x19800e19u; else y ^= 0xde618071u;
    y -= x >> 4;
    y *= 0x6d0c4e57u;
    return y ^ (y >> 16);
}
unsigned f7362(unsigned x)
{
    unsigned y = x * 0x359e8831u + 0xa71ecca9u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xbe2ed22fu; else y ^= 0x7b8db1cfu;
    y -= x >> 3;
    y *= 0xdc9bf75du;
    return y ^ (y >> 16);
}
unsigned f7363(unsigned x)
{
    unsigned y = x * 0xbdf2f907u + 0x08f80bc7u;
    y ^= y >> 8;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x081dd5f5u; else y ^= 0xfa9ca11du;
    y -= x >> 5;
    y *= 0x67359f93u;
    return y ^ (y >> 16);
}
unsigned f7364(unsigned x)
{
    unsigned y = x * 0xd5f9ef8du + 0x14afd6d5u;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xa0118eebu; else y ^= 0x740155dbu;
    y -= x >> 3;
    y *= 0xcf1c7879u;
    return y ^ (y >> 16);
}
unsigned f7365(unsigned x)
{
    unsigned y = x * 0x50e11143u + 0x1e22a553u;
    y ^= y >> 14;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x5451de91u; else y ^= 0x8c0bd389u;
    y -= x >> 5;
    y *= 0xa072ff8fu;
    return y ^ (y >> 16);
}
unsigned f7366(unsigned x)
{
    unsigned y = x * 0x8edaefa9u + 0x8c2d6ac1u;
    y ^= y >> 14;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x18237267u; else y ^= 0x74d6f9a7u;
    y -= x >> 6;
    y *= 0xbdc35e55u;
    return y ^ (y >> 16);
}
unsigned f7367(unsigned x)
{
    unsigned y = x * 0x0664683fu + 0xae77769fu;
    y ^= y >> 4;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xccfc23edu; else y ^= 0xced563b5u;
    y -= x >> 3;
    y *= 0x283aca4bu;
    return y ^ (y >> 16);
}
unsigned f7368(unsigned x)
{
    unsigned y = x * 0xb3a50485u + 0xc6bb546du;
    y ^= y >> 8;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0xaaca58a3u; else y ^= 0x0e754933u;
    y -= x >> 2;
    y *= 0x74afe4f1u;
    return y ^ (y >> 16);
}
unsigned f7369(unsigned x)
{
    unsigned y = x * 0x964259fbu + 0x4306ababu;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xc3676209u; else y ^= 0x8d135da1u;
    y -= x >> 3;
    y *= 0x434c1bc7u;
    return y ^ (y >> 16);
}
unsigned f7370(unsigned x)
{
    unsigned y = x * 0x24be6a21u + 0xde291fd9u;
    y ^= y >> 9;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xda0cdd9fu; else y ^= 0x4934b07fu;
    y -= x >> 3;
    y *= 0xfa70084du;
    return y ^ (y >> 16);
}
unsigned f7371(unsigned x)
{
    unsigned y = x * 0x31390277u + 0x314a3077u;
    y ^= y >> 7;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x4a6514e5u; else y ^= 0x85bf8d4du;
    y -= x >> 1;
    y *= 0x262ad003u;
    return y ^ (y >> 16);
}
unsigned f7372(unsigned x)
{
    unsigned y = x * 0xd62c1c7du + 0x255e1905u;
    y ^= y >> 3;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x338e5d5bu; else y ^= 0x61ab5b8bu;
    y -= x >> 7;
    y *= 0xe45c8469u;
    return y ^ (y >> 16);
}
unsigned f7373(unsigned x)
{
    unsigned y = x * 0xd27b3db3u + 0x14f1b103u;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x3a297881u; else y ^= 0x195f7eb9u;
    y -= x >> 1;
    y *= 0xe25b82ffu;
    return y ^ (y >> 16);
}
unsigned f7374(unsigned x)
{
    unsigned y = x * 0xf2edd799u + 0x3e854bf1u;
    y ^= y >> 11;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x294af3d7u; else y ^= 0x58b93657u;
    y -= x >> 6;
    y *= 0x53b4d545u;
    return y ^ (y >> 16);
}
unsigned f7375(unsigned x)
{
    unsigned y = x * 0xf3eca7afu + 0xd56e994fu;
    y ^= y >> 9;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x34e788ddu; else y ^= 0xc8707de5u;
    y -= x >> 4;
    y *= 0x225f90bbu;
    return y ^ (y >> 16);
}
unsigned f7376(unsigned x)
{
    unsigned y = x * 0x591a1775u + 0x7af9849du;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xd1137d13u; else y ^= 0x4353ece3u;
    y -= x >> 7;
    y *= 0x177b36e1u;
    return y ^ (y >> 16);
}
unsigned f7377(unsigned x)
{
    unsigned y = x * 0x411d9c6bu + 0xa340155bu;
    y ^= y >> 12;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xa82d01f9u; else y ^= 0xcf9396d1u;
    y -= x >> 4;
    y *= 0x10711537u;
    return y ^ (y >> 16);
}
unsigned f7378(unsigned x)
{
    unsigned y = x * 0xeaba1811u + 0x50f14f09u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x66c9950fu; else y ^= 0x0612eb2fu;
    y -= x >> 5;
    y *= 0x2f10a53du;
    return y ^ (y >> 16);
}
unsigned f7379(unsigned x)
{
    unsigned y = x * 0xa50737e7u + 0x18ff1127u;
    y ^= y >> 8;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x86fe5fd5u; else y ^= 0xed79957du;
    y -= x >> 4;
    y *= 0x83feec73u;
    return y ^ (y >> 16);
}
unsigned f7380(unsigned x)
{
    unsigned y = x * 0xef65d56du + 0x72eaf735u;
    y ^= y >> 15;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x2d5b97cbu; else y ^= 0xe87b5d3bu;
    y -= x >> 4;
    y *= 0xa990dc59u;
    return y ^ (y >> 16);
}
unsigned f7381(unsigned x)
{
    unsigned y = x * 0xce875623u + 0x6c2a38b3u;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x38b2de71u; else y ^= 0x1e8f05e9u;
    y -= x >> 3;
    y *= 0x51e8b26fu;
    return y ^ (y >> 16);
}
unsigned f7382(unsigned x)
{
    unsigned y = x * 0x82a00b89u + 0xd4d88921u;
    y ^= y >> 10;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x0a80a147u; else y ^= 0x2c0c2f07u;
    y -= x >> 3;
    y *= 0x9dee5835u;
    return y ^ (y >> 16);
}
unsigned f7383(unsigned x)
{
    unsigned y = x * 0x079c931fu + 0x59b1f7ffu;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xf89079cdu; else y ^= 0xda683415u;
    y -= x >> 4;
    y *= 0x5b7ac32bu;
    return y ^ (y >> 16);
}
unsigned f7384(unsigned x)
{
    unsigned y = x * 0xcaf23665u + 0xab0bd0cdu;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xf9348d83u; else y ^= 0x930a0c93u;
    y -= x >> 5;
    y *= 0xb7ce54d1u;
    return y ^ (y >> 16);
}
unsigned f7385(unsigned x)
{
    unsigned y = x * 0xfb624adbu + 0x3a447b0bu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xa227ede9u; else y ^= 0x1eed2c01u;
    y -= x >> 7;
    y *= 0xb82a3aa7u;
    return y ^ (y >> 16);
}
unsigned f7386(unsigned x)
{
    unsigned y = x * 0x75c89201u + 0x2ee25a39u;
    y ^= y >> 14;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x2ef3f87fu; else y ^= 0x830b61dfu;
    y -= x >> 3;
    y *= 0x9524ce2du;
    return y ^ (y >> 16);
}
unsigned f7387(unsigned x)
{
    unsigned y = x * 0xc6cc9957u + 0x6a59add7u;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xa670b6c5u; else y ^= 0x5545b9adu;
    y -= x >> 5;
    y *= 0x1610f4e3u;
    return y ^ (y >> 16);
}
unsigned f7388(unsigned x)
{
    unsigned y = x * 0xb40e1a5du + 0xb5317165u;
    y ^= y >> 5;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x8fb83e3bu; else y ^= 0x2f445aebu;
    y -= x >> 4;
    y *= 0xf0908049u;
    return y ^ (y >> 16);
}
unsigned f7389(unsigned x)
{
    unsigned y = x * 0x70245a93u + 0xf1ff3c63u;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xa5a51061u; else y ^= 0xdc856919u;
    y -= x >> 6;
    y *= 0x2d298ddfu;
    return y ^ (y >> 16);
}
unsigned f7390(unsigned x)
{
    unsigned y = x * 0xb3888b79u + 0x62722251u;
    y ^= y >> 13;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0xccb37ab7u; else y ^= 0xf692e3b7u;
    y -= x >> 1;
    y *= 0x5476e725u;
    return y ^ (y >> 16);
}
unsigned f7391(unsigned x)
{
    unsigned y = x * 0xa1432a8fu + 0x186492afu;
    y ^= y >> 8;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xe9ddf6bdu; else y ^= 0xc6178645u;
    y -= x >> 2;
    y *= 0xe14b619bu;
    return y ^ (y >> 16);
}
unsigned f7392(unsigned x)
{
    unsigned y = x * 0x50f46155u + 0x88ad38fdu;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x49cc89f3u; else y ^= 0xe14aa843u;
    y -= x >> 2;
    y *= 0xd2e03ec1u;
    return y ^ (y >> 16);
}
unsigned f7393(unsigned x)
{
    unsigned y = x * 0x408f654bu + 0x4f26dcbbu;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xbe6f25d9u; else y ^= 0x0feb1d31u;
    y -= x >> 2;
    y *= 0x6ee68c17u;
    return y ^ (y >> 16);
}
unsigned f7394(unsigned x)
{
    unsigned y = x * 0x7ee0d7f1u + 0x7b274169u;
    y ^= y >> 8;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xa5db07efu; else y ^= 0xeac1148fu;
    y -= x >> 7;
    y *= 0xfe13831du;
    return y ^ (y >> 16);
}
unsigned f7395(unsigned x)
{
    unsigned y = x * 0x44b826c7u + 0xa15d0687u;
    y ^= y >> 11;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x600319b5u; else y ^= 0x685ef9ddu;
    y -= x >> 2;
    y *= 0xbe7fe953u;
    return y ^ (y >> 16);
}
unsigned f7396(unsigned x)
{
    unsigned y = x * 0x9d4beb4du + 0x63cc8795u;
    y ^= y >> 8;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x81a350abu; else y ^= 0x8299549bu;
    y -= x >> 1;
    y *= 0x1df27039u;
    return y ^ (y >> 16);
}
unsigned f7397(unsigned x)
{
    unsigned y = x * 0xdf314b03u + 0x9263bc13u;
    y ^= y >> 3;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x01770e51u; else y ^= 0x47eda849u;
    y -= x >> 2;
    y *= 0xbaed154fu;
    return y ^ (y >> 16);
}
unsigned f7398(unsigned x)
{
    unsigned y = x * 0xbdfe5769u + 0x665d1781u;
    y ^= y >> 7;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xe1928027u; else y ^= 0x71d05467u;
    y -= x >> 4;
    y *= 0x5e158215u;
    return y ^ (y >> 16);
}
unsigned f7399(unsigned x)
{
    unsigned y = x * 0xd96f6dffu + 0x1869695fu;
    y ^= y >> 9;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x2176ffadu; else y ^= 0xec997475u;
    y -= x >> 7;
    y *= 0x46506c0bu;
    return y ^ (y >> 16);
}
unsigned f7400(unsigned x)
{
    unsigned y = x * 0x91a79845u + 0x1d58bd2du;
    y ^= y >> 7;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x463a7263u; else y ^= 0x0f88bff3u;
    y -= x >> 4;
    y *= 0x70a7f4b1u;
    return y ^ (y >> 16);
}
unsigned f7401(unsigned x)
{
    unsigned y = x * 0xc0e3ebbbu + 0x1eba3a6bu;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x2cd9a9c9u; else y ^= 0x83186a61u;
    y -= x >> 1;
    y *= 0x29d50987u;
    return y ^ (y >> 16);
}
unsigned f7402(unsigned x)
{
    unsigned y = x * 0x79b9e9e1u + 0x3cab0499u;
    y ^= y >> 5;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x578dc35fu; else y ^= 0x7197033fu;
    y -= x >> 3;
    y *= 0xe203c40du;
    return y ^ (y >> 16);
}
unsigned f7403(unsigned x)
{
    unsigned y = x * 0x3db8e037u + 0xbbcc1b37u;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x29bc88a5u; else y ^= 0x89c0560du;
    y -= x >> 2;
    y *= 0x1c2ac9c3u;
    return y ^ (y >> 16);
}
unsigned f7404(unsigned x)
{
    unsigned y = x * 0xfb06483du + 0xe61739c5u;
    y ^= y >> 3;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xbedbcf1bu; else y ^= 0x04cd4a4bu;
    y -= x >> 7;
    y *= 0x190dac29u;
    return y ^ (y >> 16);
}
unsigned f7405(unsigned x)
{
    unsigned y = x * 0xb04d2773u + 0x070ab7c3u;
    y ^= y >> 6;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xe75fd841u; else y ^= 0x3932c379u;
    y -= x >> 7;
    y *= 0xbac248bfu;
    return y ^ (y >> 16);
}
unsigned f7406(unsigned x)
{
    unsigned y = x * 0x8d186f59u + 0xfb6468b1u;
    y ^= y >> 8;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x8b8cb197u; else y ^= 0xb9078117u;
    y -= x >> 7;
    y *= 0xc0512905u;
    return y ^ (y >> 16);
}
unsigned f7407(unsigned x)
{
    unsigned y = x * 0xf1705d6fu + 0x3a637c0fu;
    y ^= y >> 4;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xeec2949du; else y ^= 0x7ec8fea5u;
    y -= x >> 2;
    y *= 0x11c8e27bu;
    return y ^ (y >> 16);
}
unsigned f7408(unsigned x)
{
    unsigned y = x * 0x8252db35u + 0x7a495d5du;
    y ^= y >> 13;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x3e9d46d3u; else y ^= 0xacf753a3u;
    y -= x >> 1;
    y *= 0x13dc76a1u;
    return y ^ (y >> 16);
}
unsigned f7409(unsigned x)
{
    unsigned y = x * 0xd15ede2bu + 0x8b91941bu;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x2ffe79b9u; else y ^= 0xd4c01391u;
    y -= x >> 2;
    y *= 0x0ee4b2f7u;
    return y ^ (y >> 16);
}
unsigned f7410(unsigned x)
{
    unsigned y = x * 0x84cac7d1u + 0xae18a3c9u;
    y ^= y >> 5;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x58db2acfu; else y ^= 0x05b02defu;
    y -= x >> 3;
    y *= 0x4fdc90fdu;
    return y ^ (y >> 16);
}
unsigned f7411(unsigned x)
{
    unsigned y = x * 0xb17dc5a7u + 0xe929ebe7u;
    y ^= y >> 9;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x28640395u; else y ^= 0x0424ce3du;
    y -= x >> 5;
    y *= 0xfab09633u;
    return y ^ (y >> 16);
}
unsigned f7412(unsigned x)
{
    unsigned y = x * 0xe3e4312du + 0xc32c87f5u;
    y ^= y >> 12;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x07e0b98bu; else y ^= 0x5df33bfbu;
    y -= x >> 4;
    y *= 0x3bf93419u;
    return y ^ (y >> 16);
}
unsigned f7413(unsigned x)
{
    unsigned y = x * 0x54d6efe3u + 0x87672f73u;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xfd566e31u; else y ^= 0x9c7fbaa9u;
    y -= x >> 3;
    y *= 0xd4f8282fu;
    return y ^ (y >> 16);
}
unsigned f7414(unsigned x)
{
    unsigned y = x * 0xaeadd349u + 0x081315e1u;
    y ^= y >> 14;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x4dd10f07u; else y ^= 0xf93b69c7u;
    y -= x >> 6;
    y *= 0x8f70dbf5u;
    return y ^ (y >> 16);
}
unsigned f7415(unsigned x)
{
    unsigned y = x * 0xc354f8dfu + 0xe8b5cabfu;
    y ^= y >> 15;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xc7e7b58du; else y ^= 0xad4124d5u;
    y -= x >> 1;
    y *= 0x2fb3c4ebu;
    return y ^ (y >> 16);
}
unsigned f7416(unsigned x)
{
    unsigned y = x * 0x56fd2a25u + 0xe87a198du;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xbfd40743u; else y ^= 0xa6896353u;
    y -= x >> 5;
    y *= 0xa9f4c491u;
    return y ^ (y >> 16);
}
unsigned f7417(unsigned x)
{
    unsigned y = x * 0xdbbf3c9bu + 0xcdffe9cbu;
    y ^= y >> 4;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x0d3495a9u; else y ^= 0x0ced18c1u;
    y -= x >> 3;
    y *= 0xe4c48867u;
    return y ^ (y >> 16);
}
unsigned f7418(unsigned x)
{
    unsigned y = x * 0x594a71c1u + 0x6ddb1ef9u;
    y ^= y >> 4;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xb7523e3fu; else y ^= 0xfeef949fu;
    y -= x >> 2;
    y *= 0xdd44e9edu;
    return y ^ (y >> 16);
}
unsigned f7419(unsigned x)
{
    unsigned y = x * 0xf075d717u + 0x3ab97897u;
    y ^= y >> 3;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x1f808a85u; else y ^= 0x3a07626du;
    y -= x >> 2;
    y *= 0xc2704ea3u;
    return y ^ (y >> 16);
}
unsigned f7420(unsigned x)
{
    unsigned y = x * 0x254ca61du + 0xd1e77225u;
    y ^= y >> 8;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x91f10ffbu; else y ^= 0x6bde29abu;
    y -= x >> 2;
    y *= 0x438c0809u;
    return y ^ (y >> 16);
}
unsigned f7421(unsigned x)
{
    unsigned y = x * 0x8aeda453u + 0x78ac2323u;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xe411d021u; else y ^= 0xa1bf8dd9u;
    y -= x >> 7;
    y *= 0x0a9db39fu;
    return y ^ (y >> 16);
}
unsigned f7422(unsigned x)
{
    unsigned y = x * 0x43558339u + 0x6eb41f11u;
    y ^= y >> 9;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x5c4e9877u; else y ^= 0x212f0e77u;
    y -= x >> 7;
    y *= 0xde7b9ae5u;
    return y ^ (y >> 16);
}
unsigned f7423(unsigned x)
{
    unsigned y = x * 0x31ec404fu + 0xc783556fu;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x39cd627du; else y ^= 0xd85ce705u;
    y -= x >> 5;
    y *= 0x60d0135bu;
    return y ^ (y >> 16);
}
unsigned f7424(unsigned x)
{
    unsigned y = x * 0x726d8515u + 0x18a5f1bdu;
    y ^= y >> 6;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x037db3b3u; else y ^= 0xf6f1ef03u;
    y -= x >> 6;
    y *= 0x7b27de81u;
    return y ^ (y >> 16);
}
unsigned f7425(unsigned x)
{
    unsigned y = x * 0xce84070bu + 0x24183b7bu;
    y ^= y >> 14;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xfc92fd99u; else y ^= 0x0f6a79f1u;
    y -= x >> 5;
    y *= 0x82e389d7u;
    return y ^ (y >> 16);
}
unsigned f7426(unsigned x)
{
    unsigned y = x * 0x3b2fe7b1u + 0xae1d7629u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xe941fdafu; else y ^= 0xcef8374fu;
    y -= x >> 6;
    y *= 0x96a3ceddu;
    return y ^ (y >> 16);
}
unsigned f7427(unsigned x)
{
    unsigned y = x * 0x0bd01487u + 0x537dc147u;
    y ^= y >> 14;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x61591d75u; else y ^= 0xd5a3129du;
    y -= x >> 6;
    y *= 0xe888f313u;
    return y ^ (y >> 16);
}
unsigned f7428(unsigned x)
{
    unsigned y = x * 0x3366a70du + 0x68e2f855u;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x770bd26bu; else y ^= 0xf221135bu;
    y -= x >> 2;
    y *= 0x3f5d27f9u;
    return y ^ (y >> 16);
}
unsigned f7429(unsigned x)
{
    unsigned y = x * 0xcd7044c3u + 0x1dcc92d3u;
    y ^= y >> 7;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x2708fe11u; else y ^= 0xec9d3d09u;
    y -= x >> 7;
    y *= 0x2581eb0fu;
    return y ^ (y >> 16);
}
unsigned f7430(unsigned x)
{
    unsigned y = x * 0xee667f29u + 0x3d528441u;
    y ^= y >> 12;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x0bb44de7u; else y ^= 0x91656f27u;
    y -= x >> 2;
    y *= 0xaf3865d5u;
    return y ^ (y >> 16);
}
unsigned f7431(unsigned x)
{
    unsigned y = x * 0x98c533bfu + 0x64af1c1fu;
    y ^= y >> 3;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xd81a9b6du; else y ^= 0xc0374535u;
    y -= x >> 4;
    y *= 0xaa9ccdcbu;
    return y ^ (y >> 16);
}
unsigned f7432(unsigned x)
{
    unsigned y = x * 0x562aec05u + 0x5347e5edu;
    y ^= y >> 9;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x5ff94c23u; else y ^= 0x56a3f6b3u;
    y -= x >> 5;
    y *= 0x1a6cc471u;
    return y ^ (y >> 16);
}
unsigned f7433(unsigned x)
{
    unsigned y = x * 0x8cec3d7bu + 0x81ad892bu;
    y ^= y >> 15;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x18f0b189u; else y ^= 0xcbc33721u;
    y -= x >> 2;
    y *= 0x4170b747u;
    return y ^ (y >> 16);
}
unsigned f7434(unsigned x)
{
    unsigned y = x * 0xe93229a1u + 0x64caa959u;
    y ^= y >> 3;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x3db9691fu; else y ^= 0xb12d15ffu;
    y -= x >> 4;
    y *= 0xef203fcdu;
    return y ^ (y >> 16);
}
unsigned f7435(unsigned x)
{
    unsigned y = x * 0x457b7df7u + 0x1839c5f7u;
    y ^= y >> 3;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xbef4bc65u; else y ^= 0xf8f2decdu;
    y -= x >> 2;
    y *= 0x5ed98383u;
    return y ^ (y >> 16);
}
unsigned f7436(unsigned x)
{
    unsigned y = x * 0x191933fdu + 0x8e7a1a85u;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x25f000dbu; else y ^= 0x4a0ef90bu;
    y -= x >> 1;
    y *= 0x81c393e9u;
    return y ^ (y >> 16);
}
unsigned f7437(unsigned x)
{
    unsigned y = x * 0xc3fdd133u + 0x477b7e83u;
    y ^= y >> 4;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x2c72f801u; else y ^= 0xc483c839u;
    y -= x >> 2;
    y *= 0x2833ce7fu;
    return y ^ (y >> 16);
}
unsigned f7438(unsigned x)
{
    unsigned y = x * 0xc5f7c719u + 0xddb94571u;
    y ^= y >> 15;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x41712f57u; else y ^= 0xcc218bd7u;
    y -= x >> 2;
    y *= 0xe22e3cc5u;
    return y ^ (y >> 16);
}
unsigned f7439(unsigned x)
{
    unsigned y = x * 0x3c2ed32fu + 0xe7dc1ecfu;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x2d36605du; else y ^= 0xb4ab3f65u;
    y -= x >> 6;
    y *= 0xc758f43bu;
    return y ^ (y >> 16);
}
unsigned f7440(unsigned x)
{
    unsigned y = x * 0x927c5ef5u + 0xa89af61du;
    y ^= y >> 7;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xb865d093u; else y ^= 0xebd27a63u;
    y -= x >> 1;
    y *= 0x557a7661u;
    return y ^ (y >> 16);
}
unsigned f7441(unsigned x)
{
    unsigned y = x * 0x5ef6dfebu + 0x4052d2dbu;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x4fe4b179u; else y ^= 0x6d425051u;
    y -= x >> 5;
    y *= 0x695b10b7u;
    return y ^ (y >> 16);
}
unsigned f7442(unsigned x)
{
    unsigned y = x * 0x8cc83791u + 0x7b8db889u;
    y ^= y >> 9;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x4c87808fu; else y ^= 0x5ab130afu;
    y -= x >> 6;
    y *= 0xb0a13cbdu;
    return y ^ (y >> 16);
}
unsigned f7443(unsigned x)
{
    unsigned y = x * 0x80271367u + 0x5f7086a7u;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x781a6755u; else y ^= 0x6db1c6fdu;
    y -= x >> 3;
    y *= 0x0400fff3u;
    return y ^ (y >> 16);
}
unsigned f7444(unsigned x)
{
    unsigned y = x * 0x680b4cedu + 0x28c7d8b5u;
    y ^= y >> 15;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xd21c9b4bu; else y ^= 0x12badabbu;
    y -= x >> 3;
    y *= 0x8fd64bd9u;
    return y ^ (y >> 16);
}
unsigned f7445(unsigned x)
{
    unsigned y = x * 0xb2f549a3u + 0x042be633u;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x2546bdf1u; else y ^= 0x449e2f69u;
    y -= x >> 7;
    y *= 0xbe025defu;
    return y ^ (y >> 16);
}
unsigned f7446(unsigned x)
{
    unsigned y = x * 0x42e05b09u + 0x457362a1u;
    y ^= y >> 11;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xe3b43cc7u; else y ^= 0x25666487u;
    y -= x >> 2;
    y *= 0x26a41fb5u;
    return y ^ (y >> 16);
}
unsigned f7447(unsigned x)
{
    unsigned y = x * 0xb9381e9fu + 0xc26d5d7fu;
    y ^= y >> 14;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xaa47b14du; else y ^= 0xc553d595u;
    y -= x >> 4;
    y *= 0x960386abu;
    return y ^ (y >> 16);
}
unsigned f7448(unsigned x)
{
    unsigned y = x * 0xb668dde5u + 0x209a224du;
    y ^= y >> 14;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0xeca24103u; else y ^= 0xfa707a13u;
    y -= x >> 4;
    y *= 0x24c7f451u;
    return y ^ (y >> 16);
}
unsigned f7449(unsigned x)
{
    unsigned y = x * 0x6162ee5bu + 0xcf5b188bu;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x51c5fd69u; else y ^= 0x8af2c581u;
    y -= x >> 6;
    y *= 0xa4519627u;
    return y ^ (y >> 16);
}
unsigned f7450(unsigned x)
{
    unsigned y = x * 0xaa291181u + 0xffd1a3b9u;
    y ^= y >> 11;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x663b43ffu; else y ^= 0xaa67875fu;
    y -= x >> 4;
    y *= 0xebcdc5adu;
    return y ^ (y >> 16);
}
unsigned f7451(unsigned x)
{
    unsigned y = x * 0xaf41d4d7u + 0xa1650357u;
    y ^= y >> 11;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x2b511e45u; else y ^= 0xd55acb2du;
    y -= x >> 7;
    y *= 0x135e6863u;
    return y ^ (y >> 16);
}
unsigned f7452(unsigned x)
{
    unsigned y = x * 0x28a3f1ddu + 0x2da732e5u;
    y ^= y >> 11;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xe3d0a1bbu; else y ^= 0xe0f7b86bu;
    y -= x >> 6;
    y *= 0x116c4fc9u;
    return y ^ (y >> 16);
}
unsigned f7453(unsigned x)
{
    unsigned y = x * 0xeb75ae13u + 0x5010c9e3u;
    y ^= y >> 13;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xfd3b4fe1u; else y ^= 0x8bd77299u;
    y -= x >> 5;
    y *= 0xaafc995fu;
    return y ^ (y >> 16);
}
unsigned f7454(unsigned x)
{
    unsigned y = x * 0x30b73af9u + 0x25cbdbd1u;
    y ^= y >> 10;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x496c7637u; else y ^= 0x72f6f937u;
    y -= x >> 7;
    y *= 0xeaa10ea5u;
    return y ^ (y >> 16);
}
unsigned f7455(unsigned x)
{
    unsigned y = x * 0x75b0160fu + 0x5f85d82fu;
    y ^= y >> 4;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x97358e3du; else y ^= 0xf18c07c5u;
    y -= x >> 5;
    y *= 0x8a5b851bu;
    return y ^ (y >> 16);
}
unsigned f7456(unsigned x)
{
    unsigned y = x * 0x3fb768d5u + 0xeb006a7du;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x494d9d73u; else y ^= 0x9430f5c3u;
    y -= x >> 4;
    y *= 0x9b8c3e41u;
    return y ^ (y >> 16);
}
unsigned f7457(unsigned x)
{
    unsigned y = x * 0xf5af68cbu + 0x63d95a3bu;
    y ^= y >> 4;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x81ab9559u; else y ^= 0x579f96b1u;
    y -= x >> 4;
    y *= 0x6cc34797u;
    return y ^ (y >> 16);
}
unsigned f7458(unsigned x)
{
    unsigned y = x * 0x104bb771u + 0x52c16ae9u;
    y ^= y >> 7;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x0423b36fu; else y ^= 0x58f31a0fu;
    y -= x >> 2;
    y *= 0xe80cda9du;
    return y ^ (y >> 16);
}
unsigned f7459(unsigned x)
{
    unsigned y = x * 0x46fac247u + 0xa81a3c07u;
    y ^= y >> 14;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xc5dfe135u; else y ^= 0xd928eb5du;
    y -= x >> 2;
    y *= 0x9510bcd3u;
    return y ^ (y >> 16);
}
unsigned f7460(unsigned x)
{
    unsigned y = x * 0xca0a22cdu + 0xd2b32915u;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x680b142bu; else y ^= 0xef58921bu;
    y -= x >> 6;
    y *= 0xc11c9fb9u;
    return y ^ (y >> 16);
}
unsigned f7461(unsigned x)
{
    unsigned y = x * 0x3b5dfe83u + 0xc51d2993u;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x4ac7add1u; else y ^= 0xecda91c9u;
    y -= x >> 5;
    y *= 0x3bf180cfu;
    return y ^ (y >> 16);
}
unsigned f7462(unsigned x)
{
    unsigned y = x * 0x9dd366e9u + 0x1bcdb101u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xaa48dba7u; else y ^= 0xbc5649e7u;
    y -= x >> 3;
    y *= 0x4aec0995u;
    return y ^ (y >> 16);
}
unsigned f7463(unsigned x)
{
    unsigned y = x * 0x1025b97fu + 0xd4088edfu;
    y ^= y >> 4;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x02a6f72du; else y ^= 0x586ed5f5u;
    y -= x >> 1;
    y *= 0x1cdfef8bu;
    return y ^ (y >> 16);
}
unsigned f7464(unsigned x)
{
    unsigned y = x * 0x8aeeffc5u + 0x8f48ceadu;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xf7c6e5e3u; else y ^= 0x4886ed73u;
    y -= x >> 1;
    y *= 0xd7be5431u;
    return y ^ (y >> 16);
}
unsigned f7465(unsigned x)
{
    unsigned y = x * 0x321b4f3bu + 0xa8a097ebu;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xe56c7949u; else y ^= 0xd1d3c3e1u;
    y -= x >> 3;
    y *= 0x7ddf2507u;
    return y ^ (y >> 16);
}
unsigned f7466(unsigned x)
{
    unsigned y = x * 0xc8e72961u + 0x59480e19u;
    y ^= y >> 12;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x384fcedfu; else y ^= 0xa8b6e8bfu;
    y -= x >> 4;
    y *= 0x13857b8du;
    return y ^ (y >> 16);
}
unsigned f7467(unsigned x)
{
    unsigned y = x * 0xac40dbb7u + 0x3f5330b7u;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x73cdb025u; else y ^= 0x5a17278du;
    y -= x >> 1;
    y *= 0xcdf6fd43u;
    return y ^ (y >> 16);
}
unsigned f7468(unsigned x)
{
    unsigned y = x * 0x1224dfbdu + 0xbd46bb45u;
    y ^= y >> 10;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x808af29bu; else y ^= 0xce3067cbu;
    y -= x >> 3;
    y *= 0x5c3e3ba9u;
    return y ^ (y >> 16);
}
unsigned f7469(unsigned x)
{
    unsigned y = x * 0x5d4d3af3u + 0x4b040543u;
    y ^= y >> 9;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x3f22d7c1u; else y ^= 0x1e128cf9u;
    y -= x >> 2;
    y *= 0xb670143fu;
    return y ^ (y >> 16);
}
unsigned f7470(unsigned x)
{
    unsigned y = x * 0xcb4bded9u + 0xe043e231u;
    y ^= y >> 10;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x8eb86d17u; else y ^= 0xeac75697u;
    y -= x >> 6;
    y *= 0x030c1085u;
    return y ^ (y >> 16);
}
unsigned f7471(unsigned x)
{
    unsigned y = x * 0xcfe808efu + 0x8e98818fu;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xb202ec1du; else y ^= 0x68d74025u;
    y -= x >> 4;
    y *= 0x3acfc5fbu;
    return y ^ (y >> 16);
}
unsigned f7472(unsigned x)
{
    unsigned y = x * 0xc356a2b5u + 0x1cae4eddu;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x6e2d1a53u; else y ^= 0xd4a56123u;
    y -= x >> 4;
    y *= 0xf2153621u;
    return y ^ (y >> 16);
}
unsigned f7473(unsigned x)
{
    unsigned y = x * 0x51a5a1abu + 0x6e43d19bu;
    y ^= y >> 14;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x159fa939u; else y ^= 0xf3da4d11u;
    y -= x >> 2;
    y *= 0x43942e77u;
    return y ^ (y >> 16);
}
unsigned f7474(unsigned x)
{
    unsigned y = x * 0x08726751u + 0xac108d49u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x1d8e964fu; else y ^= 0x15d5f36fu;
    y -= x >> 2;
    y *= 0xf31ea87du;
    return y ^ (y >> 16);
}
unsigned f7475(unsigned x)
{
    unsigned y = x * 0xa4c32127u + 0xe492e167u;
    y ^= y >> 5;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x8fe18b15u; else y ^= 0xa0e07fbdu;
    y -= x >> 1;
    y *= 0xafb029b3u;
    return y ^ (y >> 16);
}
unsigned f7476(unsigned x)
{
    unsigned y = x * 0x0d9b28adu + 0x327ce975u;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xd3cf3d0bu; else y ^= 0x1392397bu;
    y -= x >> 3;
    y *= 0x92e82399u;
    return y ^ (y >> 16);
}
unsigned f7477(unsigned x)
{
    unsigned y = x * 0x68a26363u + 0xc7385cf3u;
    y ^= y >> 9;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x9643cdb1u; else y ^= 0x69aa6429u;
    y -= x >> 2;
    y *= 0xc8c753afu;
    return y ^ (y >> 16);
}
unsigned f7478(unsigned x)
{
    unsigned y = x * 0x1cf7a2c9u + 0x77b96f61u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x3fea2a87u; else y ^= 0x794d1f47u;
    y -= x >> 2;
    y *= 0x5d482375u;
    return y ^ (y >> 16);
}
unsigned f7479(unsigned x)
{
    unsigned y = x * 0x1506045fu + 0x0798b03fu;
    y ^= y >> 11;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x11706d0du; else y ^= 0x11604655u;
    y -= x >> 7;
    y *= 0xb62a086bu;
    return y ^ (y >> 16);
}
unsigned f7480(unsigned x)
{
    unsigned y = x * 0xd2f551a5u + 0x5a2beb0du;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0xdf5f3ac3u; else y ^= 0xd37f50d3u;
    y -= x >> 6;
    y *= 0xee07e411u;
    return y ^ (y >> 16);
}
unsigned f7481(unsigned x)
{
    unsigned y = x * 0x240d601bu + 0x5b16074bu;
    y ^= y >> 10;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x2d9c2529u; else y ^= 0xe3be3241u;
    y -= x >> 5;
    y *= 0x4a9163e7u;
    return y ^ (y >> 16);
}
unsigned f7482(unsigned x)
{
    unsigned y = x * 0x1e247141u + 0xc785e879u;
    y ^= y >> 8;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x476f09bfu; else y ^= 0x06333a1fu;
    y -= x >> 3;
    y *= 0x127f616du;
    return y ^ (y >> 16);
}
unsigned f7483(unsigned x)
{
    unsigned y = x * 0xc6f09297u + 0x771c4e17u;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x93a27205u; else y ^= 0x8dfff3edu;
    y -= x >> 6;
    y *= 0x489b4223u;
    return y ^ (y >> 16);
}
unsigned f7484(unsigned x)
{
    unsigned y = x * 0xffd3fd9du + 0x4730b3a5u;
    y ^= y >> 14;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xfd16f37bu; else y ^= 0x0b51072bu;
    y -= x >> 7;
    y *= 0xf7f15789u;
    return y ^ (y >> 16);
}
unsigned f7485(unsigned x)
{
    unsigned y = x * 0x417c77d3u + 0xcced30a3u;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x86e18fa1u; else y ^= 0xdd8d1759u;
    y -= x >> 3;
    y *= 0xfa063f1fu;
    return y ^ (y >> 16);
}
unsigned f7486(unsigned x)
{
    unsigned y = x * 0x096db2b9u + 0x62795891u;
    y ^= y >> 9;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x37cd13f7u; else y ^= 0x24aaa3f7u;
    y -= x >> 4;
    y *= 0x22a74265u;
    return y ^ (y >> 16);
}
unsigned f7487(unsigned x)
{
    unsigned y = x * 0xc84eabcfu + 0x712c1aefu;
    y ^= y >> 6;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x23d679fdu; else y ^= 0xf064e885u;
    y -= x >> 2;
    y *= 0xb5adb6dbu;
    return y ^ (y >> 16);
}
unsigned f7488(unsigned x)
{
    unsigned y = x * 0x52920c95u + 0xf67ca33du;
    y ^= y >> 15;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xaafc4733u; else y ^= 0x6dc7bc83u;
    y -= x >> 4;
    y *= 0xa9cd5e01u;
    return y ^ (y >> 16);
}
unsigned f7489(unsigned x)
{
    unsigned y = x * 0x7dd18a8bu + 0x9b2a38fbu;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xbb78ed19u; else y ^= 0x234a7371u;
    y -= x >> 5;
    y *= 0xb045c557u;
    return y ^ (y >> 16);
}
unsigned f7490(unsigned x)
{
    unsigned y = x * 0x63f44731u + 0x3bd31fa9u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x3240292fu; else y ^= 0x7971bccfu;
    y -= x >> 6;
    y *= 0xf40ea65du;
    return y ^ (y >> 16);
}
unsigned f7491(unsigned x)
{
    unsigned y = x * 0xe9f83007u + 0xe7f276c7u;
    y ^= y >> 4;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x075764f5u; else y ^= 0xc9b0841du;
    y -= x >> 2;
    y *= 0x33d74693u;
    return y ^ (y >> 16);
}
unsigned f7492(unsigned x)
{
    unsigned y = x * 0x52f65e8du + 0x0ffd19d5u;
    y ^= y >> 12;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xfc6115ebu; else y ^= 0x66ffd0dbu;
    y -= x >> 5;
    y *= 0xf0f0d779u;
    return y ^ (y >> 16);
}
unsigned f7493(unsigned x)
{
    unsigned y = x * 0x08ba7843u + 0x4d158053u;
    y ^= y >> 14;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xb2731d91u; else y ^= 0x7b65a689u;
    y -= x >> 4;
    y *= 0x19fbd68fu;
    return y ^ (y >> 16);
}
unsigned f7494(unsigned x)
{
    unsigned y = x * 0x0a050ea9u + 0xcc8e9dc1u;
    y ^= y >> 13;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x91102967u; else y ^= 0x9b62e4a7u;
    y -= x >> 7;
    y *= 0x8af06d55u;
    return y ^ (y >> 16);
}
unsigned f7495(unsigned x)
{
    unsigned y = x * 0xcb50ff3fu + 0x6735c19fu;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x72dc12edu; else y ^= 0x840026b5u;
    y -= x >> 4;
    y *= 0x24d9d14bu;
    return y ^ (y >> 16);
}
unsigned f7496(unsigned x)
{
    unsigned y = x * 0x79b3d385u + 0xb81b776du;
    y ^= y >> 10;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xcd633fa3u; else y ^= 0x09f1a433u;
    y -= x >> 2;
    y *= 0xce5ca3f1u;
    return y ^ (y >> 16);
}
unsigned f7497(unsigned x)
{
    unsigned y = x * 0xa83120fbu + 0x905366abu;
    y ^= y >> 11;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xb00d0109u; else y ^= 0xc00a10a1u;
    y -= x >> 5;
    y *= 0x92e052c7u;
    return y ^ (y >> 16);
}
unsigned f7498(unsigned x)
{
    unsigned y = x * 0x2e98e921u + 0xdce332d9u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xb310f49fu; else y ^= 0xb8f47b7fu;
    y -= x >> 5;
    y *= 0x00f3774du;
    return y ^ (y >> 16);
}
unsigned f7499(unsigned x)
{
    unsigned y = x * 0x95c8f977u + 0xe9d85b77u;
    y ^= y >> 6;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x720763e5u; else y ^= 0xf3ed304du;
    y -= x >> 1;
    y *= 0x09433703u;
    return y ^ (y >> 16);
}
