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
unsigned f2500(unsigned x)
{
    unsigned y = x * 0x9dbd758du + 0x59c3e4d5u;
    y ^= y >> 13;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xf9df84ebu; else y ^= 0xb5a713dbu;
    y -= x >> 5;
    y *= 0x36925e79u;
    return y ^ (y >> 16);
}
unsigned f2501(unsigned x)
{
    unsigned y = x * 0xabb7c743u + 0xfb022353u;
    y ^= y >> 5;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xebde8491u; else y ^= 0x51828189u;
    y -= x >> 5;
    y *= 0x70ff158fu;
    return y ^ (y >> 16);
}
unsigned f2502(unsigned x)
{
    unsigned y = x * 0xea9655a9u + 0x980bd8c1u;
    y ^= y >> 6;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xff5c4867u; else y ^= 0xbd3e17a7u;
    y -= x >> 4;
    y *= 0x30cf2455u;
    return y ^ (y >> 16);
}
unsigned f2503(unsigned x)
{
    unsigned y = x * 0x1521fe3fu + 0xbce4549fu;
    y ^= y >> 5;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0xd0faa9edu; else y ^= 0xb30871b5u;
    y -= x >> 5;
    y *= 0xb43bc04bu;
    return y ^ (y >> 16);
}
unsigned f2504(unsigned x)
{
    unsigned y = x * 0x9c2e4a85u + 0xc082226du;
    y ^= y >> 15;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xeb340ea3u; else y ^= 0x74ebc733u;
    y -= x >> 1;
    y *= 0xa3878af1u;
    return y ^ (y >> 16);
}
unsigned f2505(unsigned x)
{
    unsigned y = x * 0x176ccffbu + 0x760ee9abu;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xf4cdc809u; else y ^= 0xacc0cba1u;
    y -= x >> 2;
    y *= 0xaba7f1c7u;
    return y ^ (y >> 16);
}
unsigned f2506(unsigned x)
{
    unsigned y = x * 0xc3cb9021u + 0xfc564dd9u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x0b4d739fu; else y ^= 0xf3688e7fu;
    y -= x >> 7;
    y *= 0xf4298e4du;
    return y ^ (y >> 16);
}
unsigned f2507(unsigned x)
{
    unsigned y = x * 0x4b365877u + 0xf65bce77u;
    y ^= y >> 13;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0xc5095ae5u; else y ^= 0xef055b4du;
    y -= x >> 2;
    y *= 0x91a78603u;
    return y ^ (y >> 16);
}
unsigned f2508(unsigned x)
{
    unsigned y = x * 0x2c53227du + 0x5bcfa705u;
    y ^= y >> 12;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xcf2bd35bu; else y ^= 0xe1aa998bu;
    y -= x >> 6;
    y *= 0x1cedea69u;
    return y ^ (y >> 16);
}
unsigned f2509(unsigned x)
{
    unsigned y = x * 0xe99173b3u + 0x71daaf03u;
    y ^= y >> 4;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x3ac19e81u; else y ^= 0x19bbacb9u;
    y -= x >> 1;
    y *= 0xb39f18ffu;
    return y ^ (y >> 16);
}
unsigned f2510(unsigned x)
{
    unsigned y = x * 0x5da4bd99u + 0x4c7939f1u;
    y ^= y >> 8;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x80ab49d7u; else y ^= 0x6af1d457u;
    y -= x >> 3;
    y *= 0x89f41b45u;
    return y ^ (y >> 16);
}
unsigned f2511(unsigned x)
{
    unsigned y = x * 0x6041bdafu + 0xe65cf74fu;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xbf098eddu; else y ^= 0x9ac10be5u;
    y -= x >> 7;
    y *= 0x0df006bbu;
    return y ^ (y >> 16);
}
unsigned f2512(unsigned x)
{
    unsigned y = x * 0xf8b6dd75u + 0x590dd29du;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xe37cb313u; else y ^= 0xec93eae3u;
    y -= x >> 7;
    y *= 0x1b1e5ce1u;
    return y ^ (y >> 16);
}
unsigned f2513(unsigned x)
{
    unsigned y = x * 0xe4b7926bu + 0x78c1d35bu;
    y ^= y >> 8;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x0c4ee7f9u; else y ^= 0xaa1684d1u;
    y -= x >> 4;
    y *= 0x12b46b37u;
    return y ^ (y >> 16);
}
unsigned f2514(unsigned x)
{
    unsigned y = x * 0xe872be11u + 0xff23fd09u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x9761ab0fu; else y ^= 0x1188492fu;
    y -= x >> 1;
    y *= 0x86adab3du;
    return y ^ (y >> 16);
}
unsigned f2515(unsigned x)
{
    unsigned y = x * 0x61cc0de7u + 0xf6022f27u;
    y ^= y >> 14;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xc87625d5u; else y ^= 0x6fcce37du;
    y -= x >> 5;
    y *= 0xb73b2273u;
    return y ^ (y >> 16);
}
unsigned f2516(unsigned x)
{
    unsigned y = x * 0xa3505b6du + 0x269a0535u;
    y ^= y >> 5;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xd9288dcbu; else y ^= 0xc5b41b3bu;
    y -= x >> 6;
    y *= 0x189dc259u;
    return y ^ (y >> 16);
}
unsigned f2517(unsigned x)
{
    unsigned y = x * 0xdc3d0c23u + 0x63fcb6b3u;
    y ^= y >> 15;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x53b68471u; else y ^= 0x1fb0b3e9u;
    y -= x >> 2;
    y *= 0xa443c86fu;
    return y ^ (y >> 16);
}
unsigned f2518(unsigned x)
{
    unsigned y = x * 0x79b27189u + 0x86c1f721u;
    y ^= y >> 10;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xfe687747u; else y ^= 0x2cf64d07u;
    y -= x >> 6;
    y *= 0x8ac11e35u;
    return y ^ (y >> 16);
}
unsigned f2519(unsigned x)
{
    unsigned y = x * 0x29e9291fu + 0x4e01d5ffu;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x0835ffcdu; else y ^= 0x96b64215u;
    y -= x >> 1;
    y *= 0x24fab92bu;
    return y ^ (y >> 16);
}
unsigned f2520(unsigned x)
{
    unsigned y = x * 0xad027c65u + 0x054d9ecdu;
    y ^= y >> 12;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xc7fd4383u; else y ^= 0x89f38a93u;
    y -= x >> 2;
    y *= 0x719cfad1u;
    return y ^ (y >> 16);
}
unsigned f2521(unsigned x)
{
    unsigned y = x * 0x97cbc0dbu + 0x391fb90bu;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xe66553e9u; else y ^= 0xc6259a01u;
    y -= x >> 7;
    y *= 0x30b510a7u;
    return y ^ (y >> 16);
}
unsigned f2522(unsigned x)
{
    unsigned y = x * 0xcb8cb801u + 0xdafa8839u;
    y ^= y >> 10;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x67438e7fu; else y ^= 0xc0a23fdfu;
    y -= x >> 5;
    y *= 0x7a05542du;
    return y ^ (y >> 16);
}
unsigned f2523(unsigned x)
{
    unsigned y = x * 0xdab8ef57u + 0x6c2e4bd7u;
    y ^= y >> 14;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x6a1bfcc5u; else y ^= 0xf88687adu;
    y -= x >> 2;
    y *= 0xab6caae3u;
    return y ^ (y >> 16);
}
unsigned f2524(unsigned x)
{
    unsigned y = x * 0x8d1c205du + 0x09fdff65u;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xd214b43bu; else y ^= 0xe09698ebu;
    y -= x >> 5;
    y *= 0x7378e649u;
    return y ^ (y >> 16);
}
unsigned f2525(unsigned x)
{
    unsigned y = x * 0x66d99093u + 0xf79b3a63u;
    y ^= y >> 3;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x04743661u; else y ^= 0xbc4c9719u;
    y -= x >> 1;
    y *= 0xb8fc23dfu;
    return y ^ (y >> 16);
}
unsigned f2526(unsigned x)
{
    unsigned y = x * 0x2c567179u + 0x72311051u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xc182d0b7u; else y ^= 0xe30e81b7u;
    y -= x >> 5;
    y *= 0xe33d2d25u;
    return y ^ (y >> 16);
}
unsigned f2527(unsigned x)
{
    unsigned y = x * 0x09e7408fu + 0xa8f5f0afu;
    y ^= y >> 10;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x7666fcbdu; else y ^= 0x00431445u;
    y -= x >> 7;
    y *= 0xbf1ad79bu;
    return y ^ (y >> 16);
}
unsigned f2528(unsigned x)
{
    unsigned y = x * 0xf8d82755u + 0x8efc86fdu;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x7754bff3u; else y ^= 0x88bda643u;
    y -= x >> 2;
    y *= 0x9c3a64c1u;
    return y ^ (y >> 16);
}
unsigned f2529(unsigned x)
{
    unsigned y = x * 0x64285b4bu + 0x563b9abbu;
    y ^= y >> 15;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x08280bd9u; else y ^= 0xadb90b31u;
    y -= x >> 6;
    y *= 0x7218e217u;
    return y ^ (y >> 16);
}
unsigned f2530(unsigned x)
{
    unsigned y = x * 0x9e107df1u + 0xab04ef69u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x26421defu; else y ^= 0x0359728fu;
    y -= x >> 2;
    y *= 0x9797891du;
    return y ^ (y >> 16);
}
unsigned f2531(unsigned x)
{
    unsigned y = x * 0x9c2bfcc7u + 0xace32487u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x5941dfb5u; else y ^= 0xcc6d47ddu;
    y -= x >> 1;
    y *= 0x085b1f53u;
    return y ^ (y >> 16);
}
unsigned f2532(unsigned x)
{
    unsigned y = x * 0x5add714du + 0x15969595u;
    y ^= y >> 3;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x98ef46abu; else y ^= 0xd6e5129bu;
    y -= x >> 1;
    y *= 0x0a165639u;
    return y ^ (y >> 16);
}
unsigned f2533(unsigned x)
{
    unsigned y = x * 0x69460103u + 0x70a93a13u;
    y ^= y >> 15;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x4571b451u; else y ^= 0xfc3a5649u;
    y -= x >> 2;
    y *= 0x70972b4fu;
    return y ^ (y >> 16);
}
unsigned f2534(unsigned x)
{
    unsigned y = x * 0x25e7bd69u + 0xa5d18581u;
    y ^= y >> 15;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x73a95627u; else y ^= 0x1ebd7267u;
    y -= x >> 7;
    y *= 0x722f4815u;
    return y ^ (y >> 16);
}
unsigned f2535(unsigned x)
{
    unsigned y = x * 0x50cb03ffu + 0xd61c475fu;
    y ^= y >> 7;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x1a4385adu; else y ^= 0xd0828275u;
    y -= x >> 3;
    y *= 0x26cf620bu;
    return y ^ (y >> 16);
}
unsigned f2536(unsigned x)
{
    unsigned y = x * 0x7abede45u + 0x97958b2du;
    y ^= y >> 10;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x2ce22863u; else y ^= 0x22653df3u;
    y -= x >> 5;
    y *= 0x1aed9ab1u;
    return y ^ (y >> 16);
}
unsigned f2537(unsigned x)
{
    unsigned y = x * 0xb20c61bbu + 0x64e8786bu;
    y ^= y >> 10;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x196e0fc9u; else y ^= 0x595bd861u;
    y -= x >> 4;
    y *= 0x040edf87u;
    return y ^ (y >> 16);
}
unsigned f2538(unsigned x)
{
    unsigned y = x * 0x4bb50fe1u + 0x8e2e3299u;
    y ^= y >> 8;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x986c595fu; else y ^= 0xe610e13fu;
    y -= x >> 3;
    y *= 0x4f8b4a0du;
    return y ^ (y >> 16);
}
unsigned f2539(unsigned x)
{
    unsigned y = x * 0xfd143637u + 0x8de3b937u;
    y ^= y >> 6;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x03eecea5u; else y ^= 0xe67c240du;
    y -= x >> 2;
    y *= 0x24e57fc3u;
    return y ^ (y >> 16);
}
unsigned f2540(unsigned x)
{
    unsigned y = x * 0x547b4e3du + 0x48bec7c5u;
    y ^= y >> 14;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xa177451bu; else y ^= 0x22f2884bu;
    y -= x >> 6;
    y *= 0x3bcd1229u;
    return y ^ (y >> 16);
}
unsigned f2541(unsigned x)
{
    unsigned y = x * 0x30215d73u + 0xe0d9b5c3u;
    y ^= y >> 6;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x29e5fe41u; else y ^= 0xcfe4f179u;
    y -= x >> 2;
    y *= 0xc2a3debfu;
    return y ^ (y >> 16);
}
unsigned f2542(unsigned x)
{
    unsigned y = x * 0xc97d5559u + 0x546e56b1u;
    y ^= y >> 4;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x8f4b0797u; else y ^= 0xd3461f17u;
    y -= x >> 2;
    y *= 0x351e6f05u;
    return y ^ (y >> 16);
}
unsigned f2543(unsigned x)
{
    unsigned y = x * 0x77e3736fu + 0x8e17da0fu;
    y ^= y >> 3;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x3b329a9du; else y ^= 0xd04f8ca5u;
    y -= x >> 2;
    y *= 0x9b57587bu;
    return y ^ (y >> 16);
}
unsigned f2544(unsigned x)
{
    unsigned y = x * 0x1ffda135u + 0xc853ab5du;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xf0c47cd3u; else y ^= 0x3e1d51a3u;
    y -= x >> 6;
    y *= 0xe86d9ca1u;
    return y ^ (y >> 16);
}
unsigned f2545(unsigned x)
{
    unsigned y = x * 0x8e76d42bu + 0x9fb9521bu;
    y ^= y >> 11;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xd4ce5fb9u; else y ^= 0x3d590191u;
    y -= x >> 1;
    y *= 0x448608f7u;
    return y ^ (y >> 16);
}
unsigned f2546(unsigned x)
{
    unsigned y = x * 0x6af16dd1u + 0xd72151c9u;
    y ^= y >> 8;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x0a9140cfu; else y ^= 0x2eeb8befu;
    y -= x >> 4;
    y *= 0xa8c796fdu;
    return y ^ (y >> 16);
}
unsigned f2547(unsigned x)
{
    unsigned y = x * 0x35209ba7u + 0x16b309e7u;
    y ^= y >> 9;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x86e9c995u; else y ^= 0x296e1c3du;
    y -= x >> 1;
    y *= 0x84aacc33u;
    return y ^ (y >> 16);
}
unsigned f2548(unsigned x)
{
    unsigned y = x * 0x889cb72du + 0xc29195f5u;
    y ^= y >> 10;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x642baf8bu; else y ^= 0xc4d1f9fbu;
    y -= x >> 1;
    y *= 0xdab41a19u;
    return y ^ (y >> 16);
}
unsigned f2549(unsigned x)
{
    unsigned y = x * 0xe4caa5e3u + 0xd79fad73u;
    y ^= y >> 5;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xcfc81431u; else y ^= 0x3b7768a9u;
    y -= x >> 2;
    y *= 0x8f713e2fu;
    return y ^ (y >> 16);
}
unsigned f2550(unsigned x)
{
    unsigned y = x * 0x1cee3949u + 0x7c9283e1u;
    y ^= y >> 9;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xcf96e507u; else y ^= 0x05ab87c7u;
    y -= x >> 7;
    y *= 0x3851a1f5u;
    return y ^ (y >> 16);
}
unsigned f2551(unsigned x)
{
    unsigned y = x * 0x913f8edfu + 0x134ba8bfu;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x475b3b8du; else y ^= 0xc84532d5u;
    y -= x >> 1;
    y *= 0xc0b1baebu;
    return y ^ (y >> 16);
}
unsigned f2552(unsigned x)
{
    unsigned y = x * 0x149b7025u + 0x0231e78du;
    y ^= y >> 9;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x07dabd43u; else y ^= 0x20d8e153u;
    y -= x >> 7;
    y *= 0x6a316a91u;
    return y ^ (y >> 16);
}
unsigned f2553(unsigned x)
{
    unsigned y = x * 0x1b26b29bu + 0x970127cbu;
    y ^= y >> 15;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xf79ffba9u; else y ^= 0x79bb86c1u;
    y -= x >> 3;
    y *= 0x322d5e67u;
    return y ^ (y >> 16);
}
unsigned f2554(unsigned x)
{
    unsigned y = x * 0x2cfc97c1u + 0x3c494cf9u;
    y ^= y >> 11;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xc23fd43fu; else y ^= 0x0dcc729fu;
    y -= x >> 3;
    y *= 0x30f36fedu;
    return y ^ (y >> 16);
}
unsigned f2555(unsigned x)
{
    unsigned y = x * 0xccc02d17u + 0x30941697u;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x9db9d085u; else y ^= 0x8fbe306du;
    y -= x >> 6;
    y *= 0x480a04a3u;
    return y ^ (y >> 16);
}
unsigned f2556(unsigned x)
{
    unsigned y = x * 0xbca8ac1du + 0xf1ea0025u;
    y ^= y >> 6;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xce4b85fbu; else y ^= 0xf25667abu;
    y -= x >> 2;
    y *= 0x1ba26e09u;
    return y ^ (y >> 16);
}
unsigned f2557(unsigned x)
{
    unsigned y = x * 0xfd60da53u + 0x122e2123u;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x4fcef621u; else y ^= 0x86dcbbd9u;
    y -= x >> 3;
    y *= 0x100e499fu;
    return y ^ (y >> 16);
}
unsigned f2558(unsigned x)
{
    unsigned y = x * 0xb8d16939u + 0x18890d11u;
    y ^= y >> 15;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xa07bee77u; else y ^= 0x7cb0ac77u;
    y -= x >> 4;
    y *= 0x86cfe0e5u;
    return y ^ (y >> 16);
}
unsigned f2559(unsigned x)
{
    unsigned y = x * 0xb7ae564fu + 0xe1dab36fu;
    y ^= y >> 11;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xc3a4687du; else y ^= 0xb0be7505u;
    y -= x >> 1;
    y *= 0x0f9d895bu;
    return y ^ (y >> 16);
}
unsigned f2560(unsigned x)
{
    unsigned y = x * 0xb35f4b15u + 0x8deb3fbdu;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x63c3e9b3u; else y ^= 0x1d4aed03u;
    y -= x >> 3;
    y *= 0x60700481u;
    return y ^ (y >> 16);
}
unsigned f2561(unsigned x)
{
    unsigned y = x * 0xfe9afd0bu + 0xe0d2f97bu;
    y ^= y >> 7;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x31f9e399u; else y ^= 0x0a4e67f1u;
    y -= x >> 6;
    y *= 0xdc73dfd7u;
    return y ^ (y >> 16);
}
unsigned f2562(unsigned x)
{
    unsigned y = x * 0x4dcd8db1u + 0x07d12429u;
    y ^= y >> 15;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x6dc713afu; else y ^= 0xcc56954fu;
    y -= x >> 4;
    y *= 0xec75d4ddu;
    return y ^ (y >> 16);
}
unsigned f2563(unsigned x)
{
    unsigned y = x * 0x0d21ea87u + 0x5689df47u;
    y ^= y >> 8;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x92a5e375u; else y ^= 0x5ba7609du;
    y -= x >> 7;
    y *= 0x9c222913u;
    return y ^ (y >> 16);
}
unsigned f2564(unsigned x)
{
    unsigned y = x * 0x5cc62d0du + 0xc5630655u;
    y ^= y >> 4;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xb1d5c86bu; else y ^= 0xc712d15bu;
    y -= x >> 2;
    y *= 0x862f0df9u;
    return y ^ (y >> 16);
}
unsigned f2565(unsigned x)
{
    unsigned y = x * 0xacc2fac3u + 0x2b7810d3u;
    y ^= y >> 15;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xad71a411u; else y ^= 0x6dbfeb09u;
    y -= x >> 2;
    y *= 0x464a010fu;
    return y ^ (y >> 16);
}
unsigned f2566(unsigned x)
{
    unsigned y = x * 0xb87de529u + 0x4e5cf241u;
    y ^= y >> 14;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x8ea923e7u; else y ^= 0x70d88d27u;
    y -= x >> 4;
    y *= 0x1a602bd5u;
    return y ^ (y >> 16);
}
unsigned f2567(unsigned x)
{
    unsigned y = x * 0x7ebec9bfu + 0x5fa7fa1fu;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x3bb5216du; else y ^= 0xe1d65335u;
    y -= x >> 2;
    y *= 0x4599c3cbu;
    return y ^ (y >> 16);
}
unsigned f2568(unsigned x)
{
    unsigned y = x * 0x75d03205u + 0x4bfab3edu;
    y ^= y >> 13;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x12df0223u; else y ^= 0x43e674b3u;
    y -= x >> 1;
    y *= 0xd6206a71u;
    return y ^ (y >> 16);
}
unsigned f2569(unsigned x)
{
    unsigned y = x * 0xd412b37bu + 0xc901c72bu;
    y ^= y >> 4;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x16b31789u; else y ^= 0xf69ca521u;
    y -= x >> 6;
    y *= 0xd3888d47u;
    return y ^ (y >> 16);
}
unsigned f2570(unsigned x)
{
    unsigned y = x * 0x041b4fa1u + 0x47a3d759u;
    y ^= y >> 12;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x9435ff1fu; else y ^= 0x7decf3ffu;
    y -= x >> 7;
    y *= 0x4675c5cdu;
    return y ^ (y >> 16);
}
unsigned f2571(unsigned x)
{
    unsigned y = x * 0x7034d3f7u + 0x455763f7u;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x2eb50265u; else y ^= 0x4724accdu;
    y -= x >> 1;
    y *= 0x2ad23983u;
    return y ^ (y >> 16);
}
unsigned f2572(unsigned x)
{
    unsigned y = x * 0x6bdc39fdu + 0xdb57a885u;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x358976dbu; else y ^= 0xf45a370bu;
    y -= x >> 7;
    y *= 0xe4b0f9e9u;
    return y ^ (y >> 16);
}
unsigned f2573(unsigned x)
{
    unsigned y = x * 0x52900733u + 0x4c307c83u;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xc6e71e01u; else y ^= 0x4f8bf639u;
    y -= x >> 3;
    y *= 0x6cb3647fu;
    return y ^ (y >> 16);
}
unsigned f2574(unsigned x)
{
    unsigned y = x * 0xaa0aad19u + 0x9fd93371u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xb78d8557u; else y ^= 0x3c6629d7u;
    y -= x >> 5;
    y *= 0xcb8982c5u;
    return y ^ (y >> 16);
}
unsigned f2575(unsigned x)
{
    unsigned y = x * 0x62bfe92fu + 0x8c567ccfu;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x31f4665du; else y ^= 0x4367cd65u;
    y -= x >> 2;
    y *= 0xd4e56a3bu;
    return y ^ (y >> 16);
}
unsigned f2576(unsigned x)
{
    unsigned y = x * 0xe43524f5u + 0xe49b441du;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xb04b0693u; else y ^= 0x12de7863u;
    y -= x >> 3;
    y *= 0x10f99c61u;
    return y ^ (y >> 16);
}
unsigned f2577(unsigned x)
{
    unsigned y = x * 0x9b8cd5ebu + 0x012090dbu;
    y ^= y >> 11;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x0b629779u; else y ^= 0x81f13e51u;
    y -= x >> 5;
    y *= 0x985a66b7u;
    return y ^ (y >> 16);
}
unsigned f2578(unsigned x)
{
    unsigned y = x * 0xf15cdd91u + 0xfd6c6689u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x055b968fu; else y ^= 0xafb28eafu;
    y -= x >> 6;
    y *= 0x00da42bdu;
    return y ^ (y >> 16);
}
unsigned f2579(unsigned x)
{
    unsigned y = x * 0x10a7e967u + 0xab7fa4a7u;
    y ^= y >> 10;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xa9ae2d55u; else y ^= 0xb3f114fdu;
    y -= x >> 6;
    y *= 0x8ab935f3u;
    return y ^ (y >> 16);
}
unsigned f2580(unsigned x)
{
    unsigned y = x * 0x7391d2edu + 0xb1e2e6b5u;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x44e5914bu; else y ^= 0x713f98bbu;
    y -= x >> 7;
    y *= 0x343f31d9u;
    return y ^ (y >> 16);
}
unsigned f2581(unsigned x)
{
    unsigned y = x * 0xeb26ffa3u + 0xdaca6433u;
    y ^= y >> 5;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x452663f1u; else y ^= 0x5f6bdd69u;
    y -= x >> 5;
    y *= 0x669973efu;
    return y ^ (y >> 16);
}
unsigned f2582(unsigned x)
{
    unsigned y = x * 0x7e4ec109u + 0x1a88d0a1u;
    y ^= y >> 10;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x395812c7u; else y ^= 0x0b5c8287u;
    y -= x >> 5;
    y *= 0x4192e5b5u;
    return y ^ (y >> 16);
}
unsigned f2583(unsigned x)
{
    unsigned y = x * 0x38c0b49fu + 0xb1493b7fu;
    y ^= y >> 6;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x0f89374du; else y ^= 0x7d0de395u;
    y -= x >> 1;
    y *= 0x547f7cabu;
    return y ^ (y >> 16);
}
unsigned f2584(unsigned x)
{
    unsigned y = x * 0x859523e5u + 0xf7c7f04du;
    y ^= y >> 3;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xd3e6f703u; else y ^= 0x2625f813u;
    y -= x >> 7;
    y *= 0x81729a51u;
    return y ^ (y >> 16);
}
unsigned f2585(unsigned x)
{
    unsigned y = x * 0x29c8645bu + 0x5082568bu;
    y ^= y >> 15;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x385f6369u; else y ^= 0x5b573381u;
    y -= x >> 7;
    y *= 0x0c986c27u;
    return y ^ (y >> 16);
}
unsigned f2586(unsigned x)
{
    unsigned y = x * 0x11c93781u + 0x4e95d1b9u;
    y ^= y >> 4;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x49c6d9ffu; else y ^= 0x188a655fu;
    y -= x >> 4;
    y *= 0x244a4badu;
    return y ^ (y >> 16);
}
unsigned f2587(unsigned x)
{
    unsigned y = x * 0x19ea2ad7u + 0xd945a157u;
    y ^= y >> 7;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x9a186445u; else y ^= 0xdb87992du;
    y -= x >> 5;
    y *= 0xaf361e63u;
    return y ^ (y >> 16);
}
unsigned f2588(unsigned x)
{
    unsigned y = x * 0x744df7ddu + 0xd6dfc0e5u;
    y ^= y >> 4;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x002917bbu; else y ^= 0x2a95f66bu;
    y -= x >> 5;
    y *= 0x94b0b5c9u;
    return y ^ (y >> 16);
}
unsigned f2589(unsigned x)
{
    unsigned y = x * 0x7fa6e413u + 0x2b78c7e3u;
    y ^= y >> 8;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x8be675e1u; else y ^= 0xd44aa099u;
    y -= x >> 6;
    y *= 0x300b2f5fu;
    return y ^ (y >> 16);
}
unsigned f2590(unsigned x)
{
    unsigned y = x * 0x78e120f9u + 0x87b6c9d1u;
    y ^= y >> 6;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0xa2f7cc37u; else y ^= 0x8b7e9737u;
    y -= x >> 4;
    y *= 0xe28354a5u;
    return y ^ (y >> 16);
}
unsigned f2591(unsigned x)
{
    unsigned y = x * 0x9e902c0fu + 0x11a3362fu;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x145a943du; else y ^= 0x262395c5u;
    y -= x >> 5;
    y *= 0xf026fb1bu;
    return y ^ (y >> 16);
}
unsigned f2592(unsigned x)
{
    unsigned y = x * 0xcfb72ed5u + 0x4d3bb87du;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x8251d373u; else y ^= 0xe76ff3c3u;
    y -= x >> 3;
    y *= 0xb2c26441u;
    return y ^ (y >> 16);
}
unsigned f2593(unsigned x)
{
    unsigned y = x * 0x98445ecbu + 0x443a183bu;
    y ^= y >> 8;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x78c07b59u; else y ^= 0xcd9984b1u;
    y -= x >> 2;
    y *= 0xe2b19d97u;
    return y ^ (y >> 16);
}
unsigned f2594(unsigned x)
{
    unsigned y = x * 0xac575d71u + 0xb44b18e9u;
    y ^= y >> 3;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x12c6c96fu; else y ^= 0x4917780fu;
    y -= x >> 1;
    y *= 0xf02ce09du;
    return y ^ (y >> 16);
}
unsigned f2595(unsigned x)
{
    unsigned y = x * 0x382a9847u + 0x70ac5a07u;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xe53aa735u; else y ^= 0xff23395du;
    y -= x >> 7;
    y *= 0x5867f2d3u;
    return y ^ (y >> 16);
}
unsigned f2596(unsigned x)
{
    unsigned y = x * 0xd537a8cdu + 0x17e93715u;
    y ^= y >> 8;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x2c530a2bu; else y ^= 0xb2f0501bu;
    y -= x >> 7;
    y *= 0x389c85b9u;
    return y ^ (y >> 16);
}
unsigned f2597(unsigned x)
{
    unsigned y = x * 0x95eeb483u + 0x302ea793u;
    y ^= y >> 5;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xa99e53d1u; else y ^= 0x18d33fc9u;
    y -= x >> 4;
    y *= 0x4dd796cfu;
    return y ^ (y >> 16);
}
unsigned f2598(unsigned x)
{
    unsigned y = x * 0x2018cce9u + 0x9c6e1f01u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x641bb1a7u; else y ^= 0x9c4f67e7u;
    y -= x >> 5;
    y *= 0xc321cf95u;
    return y ^ (y >> 16);
}
unsigned f2599(unsigned x)
{
    unsigned y = x * 0x6abd4f7fu + 0x9a476cdfu;
    y ^= y >> 14;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x470f7d2du; else y ^= 0xf5c3e3f5u;
    y -= x >> 7;
    y *= 0xd85ae58bu;
    return y ^ (y >> 16);
}
unsigned f2600(unsigned x)
{
    unsigned y = x * 0x172245c5u + 0x04719cadu;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x9cea9be3u; else y ^= 0x3e2f6b73u;
    y -= x >> 3;
    y *= 0x3adffa31u;
    return y ^ (y >> 16);
}
unsigned f2601(unsigned x)
{
    unsigned y = x * 0xb53fc53bu + 0xdf1ad5ebu;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x4a5cdf49u; else y ^= 0xef4331e1u;
    y -= x >> 3;
    y *= 0x0dd4fb07u;
    return y ^ (y >> 16);
}
unsigned f2602(unsigned x)
{
    unsigned y = x * 0x42be4f61u + 0x2b773c19u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0xaa6a64dfu; else y ^= 0x5bbcc6bfu;
    y -= x >> 7;
    y *= 0xcaa9018du;
    return y ^ (y >> 16);
}
unsigned f2603(unsigned x)
{
    unsigned y = x * 0x085831b7u + 0x1576ceb7u;
    y ^= y >> 5;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xaf1bf625u; else y ^= 0x97bef58du;
    y -= x >> 1;
    y *= 0x832db343u;
    return y ^ (y >> 16);
}
unsigned f2604(unsigned x)
{
    unsigned y = x * 0x5435e5bdu + 0xb25a4945u;
    y ^= y >> 9;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xa322689bu; else y ^= 0xf2a1a5cbu;
    y -= x >> 2;
    y *= 0x5559a1a9u;
    return y ^ (y >> 16);
}
unsigned f2605(unsigned x)
{
    unsigned y = x * 0xa09d70f3u + 0x289f0343u;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x4784fdc1u; else y ^= 0xfb70baf9u;
    y -= x >> 2;
    y *= 0x3d8daa3fu;
    return y ^ (y >> 16);
}
unsigned f2606(unsigned x)
{
    unsigned y = x * 0x2d0cc4d9u + 0x2979d031u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x3d32c317u; else y ^= 0xff11f497u;
    y -= x >> 2;
    y *= 0x96f55685u;
    return y ^ (y >> 16);
}
unsigned f2607(unsigned x)
{
    unsigned y = x * 0x1c971eefu + 0x91d8df8fu;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x650ef21du; else y ^= 0xf2c9ce25u;
    y -= x >> 7;
    y *= 0xb25a3bfbu;
    return y ^ (y >> 16);
}
unsigned f2608(unsigned x)
{
    unsigned y = x * 0x7f1d68b5u + 0xc4a49cddu;
    y ^= y >> 15;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x51d05053u; else y ^= 0x3f975f23u;
    y -= x >> 5;
    y *= 0xaa825c21u;
    return y ^ (y >> 16);
}
unsigned f2609(unsigned x)
{
    unsigned y = x * 0x73b997abu + 0x49b78f9bu;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xbdcb8f39u; else y ^= 0xd29f3b11u;
    y -= x >> 3;
    y *= 0x31f18477u;
    return y ^ (y >> 16);
}
unsigned f2610(unsigned x)
{
    unsigned y = x * 0x81750d51u + 0x64c53b49u;
    y ^= y >> 8;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x6380ac4fu; else y ^= 0xa49d516fu;
    y -= x >> 7;
    y *= 0x30a5ae7du;
    return y ^ (y >> 16);
}
unsigned f2611(unsigned x)
{
    unsigned y = x * 0x8821f727u + 0x1d27ff67u;
    y ^= y >> 3;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x4a835115u; else y ^= 0x8615cdbdu;
    y -= x >> 7;
    y *= 0xd9265fb3u;
    return y ^ (y >> 16);
}
unsigned f2612(unsigned x)
{
    unsigned y = x * 0xf5efaeadu + 0x834df775u;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xc316330bu; else y ^= 0xd7bcf77bu;
    y -= x >> 4;
    y *= 0x12ff0999u;
    return y ^ (y >> 16);
}
unsigned f2613(unsigned x)
{
    unsigned y = x * 0x6f121963u + 0x523cdaf3u;
    y ^= y >> 5;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x999173b1u; else y ^= 0xde4e1229u;
    y -= x >> 7;
    y *= 0xe57c69afu;
    return y ^ (y >> 16);
}
unsigned f2614(unsigned x)
{
    unsigned y = x * 0x7b9408c9u + 0x4b64dd61u;
    y ^= y >> 14;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xaf6c0087u; else y ^= 0x06c93d47u;
    y -= x >> 5;
    y *= 0xa044e975u;
    return y ^ (y >> 16);
}
unsigned f2615(unsigned x)
{
    unsigned y = x * 0x4c2c9a5fu + 0x48ba8e3fu;
    y ^= y >> 7;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xd27ff30du; else y ^= 0xa3d05455u;
    y -= x >> 3;
    y *= 0x0823fe6bu;
    return y ^ (y >> 16);
}
unsigned f2616(unsigned x)
{
    unsigned y = x * 0xe9af97a5u + 0xeccfb90du;
    y ^= y >> 15;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x8be1f0c3u; else y ^= 0xde9aced3u;
    y -= x >> 4;
    y *= 0x7d208a11u;
    return y ^ (y >> 16);
}
unsigned f2617(unsigned x)
{
    unsigned y = x * 0x5b70d61bu + 0x8263454bu;
    y ^= y >> 9;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x66638b29u; else y ^= 0xb5b8a041u;
    y -= x >> 5;
    y *= 0x13b639e7u;
    return y ^ (y >> 16);
}
unsigned f2618(unsigned x)
{
    unsigned y = x * 0x2fb29741u + 0xf4a01679u;
    y ^= y >> 6;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x09989fbfu; else y ^= 0x619c181fu;
    y -= x >> 5;
    y *= 0xa5c9e76du;
    return y ^ (y >> 16);
}
unsigned f2619(unsigned x)
{
    unsigned y = x * 0x85f6e897u + 0x3f02ec17u;
    y ^= y >> 13;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x28f7b805u; else y ^= 0x42a2c1edu;
    y -= x >> 2;
    y *= 0x20b0f823u;
    return y ^ (y >> 16);
}
unsigned f2620(unsigned x)
{
    unsigned y = x * 0xf5cc039du + 0x379f41a5u;
    y ^= y >> 4;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xdf6d697bu; else y ^= 0x0615452bu;
    y -= x >> 1;
    y *= 0x7c63bd89u;
    return y ^ (y >> 16);
}
unsigned f2621(unsigned x)
{
    unsigned y = x * 0x9d6badd3u + 0x983b2ea3u;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x4e7ab5a1u; else y ^= 0xe7564559u;
    y -= x >> 6;
    y *= 0x04b2d51fu;
    return y ^ (y >> 16);
}
unsigned f2622(unsigned x)
{
    unsigned y = x * 0xfa4598b9u + 0x9a7a4691u;
    y ^= y >> 15;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x6cb669f7u; else y ^= 0x483841f7u;
    y -= x >> 3;
    y *= 0xa0178865u;
    return y ^ (y >> 16);
}
unsigned f2623(unsigned x)
{
    unsigned y = x * 0x1a4cc1cfu + 0xc90f78efu;
    y ^= y >> 12;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x8a497ffdu; else y ^= 0x3f327685u;
    y -= x >> 7;
    y *= 0xb8772cdbu;
    return y ^ (y >> 16);
}
unsigned f2624(unsigned x)
{
    unsigned y = x * 0xe79fd295u + 0xc3adf13du;
    y ^= y >> 6;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x62be7d33u; else y ^= 0x9becba83u;
    y -= x >> 4;
    y *= 0x08f18401u;
    return y ^ (y >> 16);
}
unsigned f2625(unsigned x)
{
    unsigned y = x * 0xf8e4808bu + 0x0d30f6fbu;
    y ^= y >> 9;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x4a3bd319u; else y ^= 0x325a6171u;
    y -= x >> 6;
    y *= 0x08921b57u;
    return y ^ (y >> 16);
}
unsigned f2626(unsigned x)
{
    unsigned y = x * 0x1f6ded31u + 0x8332cda9u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x51013f2fu; else y ^= 0x6a5c1acfu;
    y -= x >> 1;
    y *= 0xa47cac5du;
    return y ^ (y >> 16);
}
unsigned f2627(unsigned x)
{
    unsigned y = x * 0x11060607u + 0x440a94c7u;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xcac02af5u; else y ^= 0x0da0d21du;
    y -= x >> 7;
    y *= 0xacec7c93u;
    return y ^ (y >> 16);
}
unsigned f2628(unsigned x)
{
    unsigned y = x * 0xb5f1e48du + 0x7be927d5u;
    y ^= y >> 12;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xb0270bebu; else y ^= 0x873d8edbu;
    y -= x >> 5;
    y *= 0x6f1ebd79u;
    return y ^ (y >> 16);
}
unsigned f2629(unsigned x)
{
    unsigned y = x * 0x04892e43u + 0x438cfe53u;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x7fb7c391u; else y ^= 0x30345489u;
    y -= x >> 2;
    y *= 0xa2ffec8fu;
    return y ^ (y >> 16);
}
unsigned f2630(unsigned x)
{
    unsigned y = x * 0x9a7874a9u + 0x5ac50bc1u;
    y ^= y >> 4;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xc7c0ff67u; else y ^= 0x49e202a7u;
    y -= x >> 3;
    y *= 0xc6343355u;
    return y ^ (y >> 16);
}
unsigned f2631(unsigned x)
{
    unsigned y = x * 0xa086953fu + 0x86ba9f9fu;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x0e1298edu; else y ^= 0xdb0b34b5u;
    y -= x >> 2;
    y *= 0x66d2c74bu;
    return y ^ (y >> 16);
}
unsigned f2632(unsigned x)
{
    unsigned y = x * 0xa8751985u + 0xa7ba456du;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x8ac4f5a3u; else y ^= 0x36002233u;
    y -= x >> 7;
    y *= 0x6eec49f1u;
    return y ^ (y >> 16);
}
unsigned f2633(unsigned x)
{
    unsigned y = x * 0x4d5396fbu + 0xa3f3a4abu;
    y ^= y >> 14;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xd22b6709u; else y ^= 0x6e0f7ea1u;
    y -= x >> 1;
    y *= 0x66b428c7u;
    return y ^ (y >> 16);
}
unsigned f2634(unsigned x)
{
    unsigned y = x * 0x1d5e0f21u + 0xfc6860d9u;
    y ^= y >> 4;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x46c98a9fu; else y ^= 0xe040597fu;
    y -= x >> 1;
    y *= 0x8de4fd4du;
    return y ^ (y >> 16);
}
unsigned f2635(unsigned x)
{
    unsigned y = x * 0xe93e4f77u + 0xb701f977u;
    y ^= y >> 9;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xaee3a9e5u; else y ^= 0x1f0afe4du;
    y -= x >> 5;
    y *= 0xcdb7ed03u;
    return y ^ (y >> 16);
}
unsigned f2636(unsigned x)
{
    unsigned y = x * 0xaf48517du + 0x2c86aa05u;
    y ^= y >> 7;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0xc2021a5bu; else y ^= 0x7a88d48bu;
    y -= x >> 7;
    y *= 0x8b870969u;
    return y ^ (y >> 16);
}
unsigned f2637(unsigned x)
{
    unsigned y = x * 0x2a099ab3u + 0xaae54a03u;
    y ^= y >> 3;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xa17f9d81u; else y ^= 0xf6533fb9u;
    y -= x >> 5;
    y *= 0x80f2afffu;
    return y ^ (y >> 16);
}
unsigned f2638(unsigned x)
{
    unsigned y = x * 0x40439c99u + 0xac102cf1u;
    y ^= y >> 4;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x23fac0d7u; else y ^= 0x34097f57u;
    y -= x >> 4;
    y *= 0xa121ea45u;
    return y ^ (y >> 16);
}
unsigned f2639(unsigned x)
{
    unsigned y = x * 0x612914afu + 0x0f5f024fu;
    y ^= y >> 9;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x56423dddu; else y ^= 0x9d358ee5u;
    y -= x >> 1;
    y *= 0xeb75cdbbu;
    return y ^ (y >> 16);
}
unsigned f2640(unsigned x)
{
    unsigned y = x * 0xea766c75u + 0x3f2fb59du;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0xc5145a13u; else y ^= 0x590805e3u;
    y -= x >> 5;
    y *= 0x8ac7dbe1u;
    return y ^ (y >> 16);
}
unsigned f2641(unsigned x)
{
    unsigned y = x * 0x3ebd196bu + 0xe63e4e5bu;
    y ^= y >> 5;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xb9c946f9u; else y ^= 0x4a22f7d1u;
    y -= x >> 4;
    y *= 0xf50b6237u;
    return y ^ (y >> 16);
}
unsigned f2642(unsigned x)
{
    unsigned y = x * 0xe0f9fd11u + 0xbfebd009u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xc0c0820fu; else y ^= 0xde6bd42fu;
    y -= x >> 2;
    y *= 0x99e9da3du;
    return y ^ (y >> 16);
}
unsigned f2643(unsigned x)
{
    unsigned y = x * 0xef4ec4e7u + 0x946c1a27u;
    y ^= y >> 15;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x432934d5u; else y ^= 0xd69c467du;
    y -= x >> 7;
    y *= 0x3fb24973u;
    return y ^ (y >> 16);
}
unsigned f2644(unsigned x)
{
    unsigned y = x * 0x61764a6du + 0x8592c835u;
    y ^= y >> 3;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xe67d94cbu; else y ^= 0xc50a163bu;
    y -= x >> 7;
    y *= 0x24b3a159u;
    return y ^ (y >> 16);
}
unsigned f2645(unsigned x)
{
    unsigned y = x * 0xb04bf323u + 0xe2b711b3u;
    y ^= y >> 5;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x72c94371u; else y ^= 0xcade06e9u;
    y -= x >> 4;
    y *= 0x87da1f6fu;
    return y ^ (y >> 16);
}
unsigned f2646(unsigned x)
{
    unsigned y = x * 0xb27e1089u + 0xb9e6aa21u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x6592ae47u; else y ^= 0x80b1b807u;
    y -= x >> 4;
    y *= 0x0e27ad35u;
    return y ^ (y >> 16);
}
unsigned f2647(unsigned x)
{
    unsigned y = x * 0xb743401fu + 0xba5fa0ffu;
    y ^= y >> 12;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0xc1ff6ecdu; else y ^= 0xeb4c8515u;
    y -= x >> 4;
    y *= 0xc35f402bu;
    return y ^ (y >> 16);
}
unsigned f2648(unsigned x)
{
    unsigned y = x * 0xeaaacb65u + 0xa80941cdu;
    y ^= y >> 12;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x4f8baa83u; else y ^= 0x4ef76593u;
    y -= x >> 5;
    y *= 0xe2fb39d1u;
    return y ^ (y >> 16);
}
unsigned f2649(unsigned x)
{
    unsigned y = x * 0x07e007dbu + 0x0963f40bu;
    y ^= y >> 12;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xff6c72e9u; else y ^= 0x939fcd01u;
    y -= x >> 1;
    y *= 0x5b46c7a7u;
    return y ^ (y >> 16);
}
unsigned f2650(unsigned x)
{
    unsigned y = x * 0xfc78b701u + 0xd1281b39u;
    y ^= y >> 13;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xcd75257fu; else y ^= 0x29c18adfu;
    y -= x >> 5;
    y *= 0xc732432du;
    return y ^ (y >> 16);
}
unsigned f2651(unsigned x)
{
    unsigned y = x * 0x94a66657u + 0xfa8bf6d7u;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xd417cbc5u; else y ^= 0xebcfaaadu;
    y -= x >> 6;
    y *= 0x9c3a91e3u;
    return y ^ (y >> 16);
}
unsigned f2652(unsigned x)
{
    unsigned y = x * 0x42e2cf5du + 0x52e88265u;
    y ^= y >> 12;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xa3d87b3bu; else y ^= 0xc19453ebu;
    y -= x >> 5;
    y *= 0x307b8549u;
    return y ^ (y >> 16);
}
unsigned f2653(unsigned x)
{
    unsigned y = x * 0xc66f3793u + 0x6d355563u;
    y ^= y >> 7;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xed4bb561u; else y ^= 0xc2bfaa19u;
    y -= x >> 3;
    y *= 0x39c53adfu;
    return y ^ (y >> 16);
}
unsigned f2654(unsigned x)
{
    unsigned y = x * 0x8abed079u + 0xeb938351u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x6177c7b7u; else y ^= 0xab9dacb7u;
    y -= x >> 3;
    y *= 0x294c7c25u;
    return y ^ (y >> 16);
}
unsigned f2655(unsigned x)
{
    unsigned y = x * 0x46a4178fu + 0x58df7bafu;
    y ^= y >> 14;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x07312bbdu; else y ^= 0x9aab1745u;
    y -= x >> 5;
    y *= 0x804e1e9bu;
    return y ^ (y >> 16);
}
unsigned f2656(unsigned x)
{
    unsigned y = x * 0x54d93655u + 0xa801e9fdu;
    y ^= y >> 13;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x54c9e6f3u; else y ^= 0xaf814143u;
    y -= x >> 1;
    y *= 0x98bd63c1u;
    return y ^ (y >> 16);
}
unsigned f2657(unsigned x)
{
    unsigned y = x * 0xa83b624bu + 0x887795bbu;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xd42bead9u; else y ^= 0x3350fe31u;
    y -= x >> 1;
    y *= 0x91d55917u;
    return y ^ (y >> 16);
}
unsigned f2658(unsigned x)
{
    unsigned y = x * 0xccd13cf1u + 0x07484269u;
    y ^= y >> 14;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x243674efu; else y ^= 0xe0e47d8fu;
    y -= x >> 4;
    y *= 0xcb25381du;
    return y ^ (y >> 16);
}
unsigned f2659(unsigned x)
{
    unsigned y = x * 0x4b7433c7u + 0xd9648f87u;
    y ^= y >> 14;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x7cf66eb5u; else y ^= 0x9de02addu;
    y -= x >> 4;
    y *= 0xc96fc653u;
    return y ^ (y >> 16);
}
unsigned f2660(unsigned x)
{
    unsigned y = x * 0xb0b4e04du + 0x2022d895u;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xa511cdabu; else y ^= 0xf0ba8d9bu;
    y -= x >> 4;
    y *= 0x3775b539u;
    return y ^ (y >> 16);
}
unsigned f2661(unsigned x)
{
    unsigned y = x * 0x98526803u + 0xea531513u;
    y ^= y >> 15;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x357df351u; else y ^= 0xa6a32949u;
    y -= x >> 3;
    y *= 0x2183024fu;
    return y ^ (y >> 16);
}
unsigned f2662(unsigned x)
{
    unsigned y = x * 0x255cdc69u + 0x1421b881u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x4d590d27u; else y ^= 0xe2505d67u;
    y -= x >> 7;
    y *= 0x3d575715u;
    return y ^ (y >> 16);
}
unsigned f2663(unsigned x)
{
    unsigned y = x * 0x6bda9affu + 0xe5c1925fu;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x227e74adu; else y ^= 0x206c4575u;
    y -= x >> 7;
    y *= 0x38c1690bu;
    return y ^ (y >> 16);
}
unsigned f2664(unsigned x)
{
    unsigned y = x * 0x3388ad45u + 0xdc94ae2du;
    y ^= y >> 9;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x5c2e0f63u; else y ^= 0x101898f3u;
    y -= x >> 4;
    y *= 0x580559b1u;
    return y ^ (y >> 16);
}
unsigned f2665(unsigned x)
{
    unsigned y = x * 0x540e28bbu + 0xd44c336bu;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x8bdeaec9u; else y ^= 0x5dc18b61u;
    y -= x >> 1;
    y *= 0x51e61687u;
    return y ^ (y >> 16);
}
unsigned f2666(unsigned x)
{
    unsigned y = x * 0x69ba8ee1u + 0x3d374599u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x9513705fu; else y ^= 0x2c37ac3fu;
    y -= x >> 7;
    y *= 0x01e9b90du;
    return y ^ (y >> 16);
}
unsigned f2667(unsigned x)
{
    unsigned y = x * 0xf6a72d37u + 0xa2b8e437u;
    y ^= y >> 6;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x17cc1da5u; else y ^= 0xe3c8c70du;
    y -= x >> 7;
    y *= 0x6a30e6c3u;
    return y ^ (y >> 16);
}
unsigned f2668(unsigned x)
{
    unsigned y = x * 0xded37d3du + 0x689ccac5u;
    y ^= y >> 5;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x29e88c1bu; else y ^= 0xa8cfc34bu;
    y -= x >> 1;
    y *= 0x44f93129u;
    return y ^ (y >> 16);
}
unsigned f2669(unsigned x)
{
    unsigned y = x * 0xbe948473u + 0xc7c350c3u;
    y ^= y >> 7;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x8a96fd41u; else y ^= 0x22f38479u;
    y -= x >> 5;
    y *= 0x42a275bfu;
    return y ^ (y >> 16);
}
unsigned f2670(unsigned x)
{
    unsigned y = x * 0x916f3459u + 0xa25c49b1u;
    y ^= y >> 8;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x2fa57e97u; else y ^= 0xb40cca17u;
    y -= x >> 7;
    y *= 0xb3cf3e05u;
    return y ^ (y >> 16);
}
unsigned f2671(unsigned x)
{
    unsigned y = x * 0xac35ca6fu + 0x35a8e50fu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x474e499du; else y ^= 0xc16b0fa5u;
    y -= x >> 2;
    y *= 0xf7f81f7bu;
    return y ^ (y >> 16);
}
unsigned f2672(unsigned x)
{
    unsigned y = x * 0xe0003035u + 0xeafc8e5du;
    y ^= y >> 8;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xb9d723d3u; else y ^= 0xb3f06ca3u;
    y -= x >> 2;
    y *= 0x478a1ba1u;
    return y ^ (y >> 16);
}
unsigned f2673(unsigned x)
{
    unsigned y = x * 0xe4575b2bu + 0x0374cd1bu;
    y ^= y >> 5;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x8d1bbeb9u; else y ^= 0xc33c7491u;
    y -= x >> 4;
    y *= 0x8567fff7u;
    return y ^ (y >> 16);
}
unsigned f2674(unsigned x)
{
    unsigned y = x * 0x95abacd1u + 0x81a024c9u;
    y ^= y >> 14;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x78db17cfu; else y ^= 0xedde16efu;
    y -= x >> 2;
    y *= 0x5e66c5fdu;
    return y ^ (y >> 16);
}
unsigned f2675(unsigned x)
{
    unsigned y = x * 0x59ee52a7u + 0xfa0bf4e7u;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x2d5fd895u; else y ^= 0x9c447f3du;
    y -= x >> 1;
    y *= 0x4e1cf333u;
    return y ^ (y >> 16);
}
unsigned f2676(unsigned x)
{
    unsigned y = x * 0xc7e5a62du + 0xc77158f5u;
    y ^= y >> 14;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x76dbb68bu; else y ^= 0xc5e6f4fbu;
    y -= x >> 7;
    y *= 0xd71cf919u;
    return y ^ (y >> 16);
}
unsigned f2677(unsigned x)
{
    unsigned y = x * 0xae948ce3u + 0xf0f90873u;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x368dd331u; else y ^= 0xf7dbbba9u;
    y -= x >> 4;
    y *= 0x8972952fu;
    return y ^ (y >> 16);
}
unsigned f2678(unsigned x)
{
    unsigned y = x * 0x80ccd849u + 0xd0ce36e1u;
    y ^= y >> 10;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x4f8c1c07u; else y ^= 0xc1d5f2c7u;
    y -= x >> 2;
    y *= 0x04fb30f5u;
    return y ^ (y >> 16);
}
unsigned f2679(unsigned x)
{
    unsigned y = x * 0x25c4a5dfu + 0xa6f873bfu;
    y ^= y >> 9;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xcfc7aa8du; else y ^= 0xc24275d5u;
    y -= x >> 4;
    y *= 0x2df141ebu;
    return y ^ (y >> 16);
}
unsigned f2680(unsigned x)
{
    unsigned y = x * 0xf246bf25u + 0xb0348a8du;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xfea42443u; else y ^= 0x3bfbbc53u;
    y -= x >> 3;
    y *= 0xf8c2a991u;
    return y ^ (y >> 16);
}
unsigned f2681(unsigned x)
{
    unsigned y = x * 0x46d5f99bu + 0x824462cbu;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x413a1aa9u; else y ^= 0xbfccb9c1u;
    y -= x >> 4;
    y *= 0xb70a1567u;
    return y ^ (y >> 16);
}
unsigned f2682(unsigned x)
{
    unsigned y = x * 0xaddb96c1u + 0x46eddff9u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x211c6b3fu; else y ^= 0x71babd9fu;
    y -= x >> 3;
    y *= 0x5a435eedu;
    return y ^ (y >> 16);
}
unsigned f2683(unsigned x)
{
    unsigned y = x * 0x89b8a417u + 0x64a0c197u;
    y ^= y >> 13;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xe5389f85u; else y ^= 0xbdce536du;
    y -= x >> 7;
    y *= 0xe192eba3u;
    return y ^ (y >> 16);
}
unsigned f2684(unsigned x)
{
    unsigned y = x * 0x1d525b1du + 0x277b8325u;
    y ^= y >> 13;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x452a4cfbu; else y ^= 0x59d322abu;
    y -= x >> 3;
    y *= 0xceb80d09u;
    return y ^ (y >> 16);
}
unsigned f2685(unsigned x)
{
    unsigned y = x * 0x2a718153u + 0x7f273c23u;
    y ^= y >> 7;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x7e197521u; else y ^= 0x2946ced9u;
    y -= x >> 5;
    y *= 0x3b02609fu;
    return y ^ (y >> 16);
}
unsigned f2686(unsigned x)
{
    unsigned y = x * 0x380cc839u + 0xd5c28011u;
    y ^= y >> 3;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xa4fbe577u; else y ^= 0x6e6ed777u;
    y -= x >> 7;
    y *= 0xa7e22fe5u;
    return y ^ (y >> 16);
}
unsigned f2687(unsigned x)
{
    unsigned y = x * 0xff562d4fu + 0xd1d33e6fu;
    y ^= y >> 12;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x2cd1977du; else y ^= 0x974d7805u;
    y -= x >> 3;
    y *= 0x1f6bd05bu;
    return y ^ (y >> 16);
}
unsigned f2688(unsigned x)
{
    unsigned y = x * 0x31235a15u + 0x70f7a2bdu;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x683410b3u; else y ^= 0x56ed8803u;
    y -= x >> 4;
    y *= 0x57e60381u;
    return y ^ (y >> 16);
}
unsigned f2689(unsigned x)
{
    unsigned y = x * 0xee09040bu + 0xc2cdf47bu;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x0450c299u; else y ^= 0x8b3d5af1u;
    y -= x >> 4;
    y *= 0x823b56d7u;
    return y ^ (y >> 16);
}
unsigned f2690(unsigned x)
{
    unsigned y = x * 0x9a414cb1u + 0x934b7729u;
    y ^= y >> 12;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x48266aafu; else y ^= 0x1d70a04fu;
    y -= x >> 2;
    y *= 0xe5e683ddu;
    return y ^ (y >> 16);
}
unsigned f2691(unsigned x)
{
    unsigned y = x * 0x5b352187u + 0xf97a4a47u;
    y ^= y >> 11;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xf59d7275u; else y ^= 0x86a1439du;
    y -= x >> 1;
    y *= 0x9db1d013u;
    return y ^ (y >> 16);
}
unsigned f2692(unsigned x)
{
    unsigned y = x * 0x37409c0du + 0xf3564955u;
    y ^= y >> 12;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x32d34f6bu; else y ^= 0x5c274c5bu;
    y -= x >> 5;
    y *= 0x5f616cf9u;
    return y ^ (y >> 16);
}
unsigned f2693(unsigned x)
{
    unsigned y = x * 0xb10a61c3u + 0x6940ebd3u;
    y ^= y >> 11;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x90b0e311u; else y ^= 0x2edfbe09u;
    y -= x >> 6;
    y *= 0x6520d80fu;
    return y ^ (y >> 16);
}
unsigned f2694(unsigned x)
{
    unsigned y = x * 0x7e860429u + 0x13442541u;
    y ^= y >> 6;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x48a3dae7u; else y ^= 0x8e5a7827u;
    y -= x >> 7;
    y *= 0x024b3ad5u;
    return y ^ (y >> 16);
}
unsigned f2695(unsigned x)
{
    unsigned y = x * 0xd87960bfu + 0x381c451fu;
    y ^= y >> 3;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xd613106du; else y ^= 0x14a71635u;
    y -= x >> 6;
    y *= 0x55e6cacbu;
    return y ^ (y >> 16);
}
unsigned f2696(unsigned x)
{
    unsigned y = x * 0x821d0105u + 0x09c0d6edu;
    y ^= y >> 7;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x50e5e923u; else y ^= 0x7138cfb3u;
    y -= x >> 6;
    y *= 0x9beb2971u;
    return y ^ (y >> 16);
}
unsigned f2697(unsigned x)
{
    unsigned y = x * 0x412f7a7bu + 0xece4822bu;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x1536b689u; else y ^= 0x69195821u;
    y -= x >> 1;
    y *= 0x032ac447u;
    return y ^ (y >> 16);
}
unsigned f2698(unsigned x)
{
    unsigned y = x * 0xbd93cea1u + 0x30a3ea59u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x8108161fu; else y ^= 0x2062beffu;
    y -= x >> 4;
    y *= 0x587734cdu;
    return y ^ (y >> 16);
}
unsigned f2699(unsigned x)
{
    unsigned y = x * 0xd452caf7u + 0x115b8ef7u;
    y ^= y >> 8;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x93955165u; else y ^= 0xacb84fcdu;
    y -= x >> 1;
    y *= 0x7858a083u;
    return y ^ (y >> 16);
}
unsigned f2700(unsigned x)
{
    unsigned y = x * 0x049768fdu + 0x455cab85u;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x3295bddbu; else y ^= 0x5a36720bu;
    y -= x >> 2;
    y *= 0xff7018e9u;
    return y ^ (y >> 16);
}
unsigned f2701(unsigned x)
{
    unsigned y = x * 0xedfe2e33u + 0x33f91783u;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x788b1d01u; else y ^= 0x24118939u;
    y -= x >> 3;
    y *= 0x4e5cfb7fu;
    return y ^ (y >> 16);
}
unsigned f2702(unsigned x)
{
    unsigned y = x * 0x8e4f8c19u + 0x471e2671u;
    y ^= y >> 12;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xe3f2fc57u; else y ^= 0x17dbd4d7u;
    y -= x >> 5;
    y *= 0x58bd51c5u;
    return y ^ (y >> 16);
}
unsigned f2703(unsigned x)
{
    unsigned y = x * 0x397d402fu + 0xf57687cfu;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x39f3155du; else y ^= 0x9e2a5065u;
    y -= x >> 7;
    y *= 0x0fa1313bu;
    return y ^ (y >> 16);
}
unsigned f2704(unsigned x)
{
    unsigned y = x * 0xd97ab3f5u + 0x1ecb271du;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x9fd8ad93u; else y ^= 0x65109363u;
    y -= x >> 1;
    y *= 0x36891b61u;
    return y ^ (y >> 16);
}
unsigned f2705(unsigned x)
{
    unsigned y = x * 0x0c485cebu + 0x8e1b0bdbu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x8582f679u; else y ^= 0xd8abb151u;
    y -= x >> 3;
    y *= 0x46c75db7u;
    return y ^ (y >> 16);
}
unsigned f2706(unsigned x)
{
    unsigned y = x * 0xe54a1c91u + 0xdca23989u;
    y ^= y >> 9;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xa7906d8fu; else y ^= 0x23b419afu;
    y -= x >> 5;
    y *= 0x5fdc71bdu;
    return y ^ (y >> 16);
}
unsigned f2707(unsigned x)
{
    unsigned y = x * 0x9bc0a067u + 0xf6c78fa7u;
    y ^= y >> 9;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x62e73c55u; else y ^= 0x8dce77fdu;
    y -= x >> 4;
    y *= 0x54265cf3u;
    return y ^ (y >> 16);
}
unsigned f2708(unsigned x)
{
    unsigned y = x * 0xfafdc1edu + 0x17a9a9b5u;
    y ^= y >> 4;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xfbf0984bu; else y ^= 0x271393bbu;
    y -= x >> 3;
    y *= 0x57fb10d9u;
    return y ^ (y >> 16);
}
unsigned f2709(unsigned x)
{
    unsigned y = x * 0x29abe6a3u + 0xa1c2bf33u;
    y ^= y >> 10;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x0a9f22f1u; else y ^= 0xf8073069u;
    y -= x >> 4;
    y *= 0xe605caefu;
    return y ^ (y >> 16);
}
unsigned f2710(unsigned x)
{
    unsigned y = x * 0x04406009u + 0xbadb83a1u;
    y ^= y >> 14;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x211849c7u; else y ^= 0xd2f5ed87u;
    y -= x >> 5;
    y *= 0xbe7f74b5u;
    return y ^ (y >> 16);
}
unsigned f2711(unsigned x)
{
    unsigned y = x * 0x0370cb9fu + 0x6f45067fu;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xad98a64du; else y ^= 0x57722695u;
    y -= x >> 5;
    y *= 0xaf9a03abu;
    return y ^ (y >> 16);
}
unsigned f2712(unsigned x)
{
    unsigned y = x * 0x2a4372e5u + 0x4c11934du;
    y ^= y >> 7;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x38eb5e03u; else y ^= 0x2a67d313u;
    y -= x >> 3;
    y *= 0xc436d951u;
    return y ^ (y >> 16);
}
unsigned f2713(unsigned x)
{
    unsigned y = x * 0xf012ab5bu + 0x49c4918bu;
    y ^= y >> 8;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x298c8269u; else y ^= 0xc4ff6681u;
    y -= x >> 3;
    y *= 0xbac02327u;
    return y ^ (y >> 16);
}
unsigned f2714(unsigned x)
{
    unsigned y = x * 0x399b3681u + 0x78b164b9u;
    y ^= y >> 3;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x504e70ffu; else y ^= 0xfa47b05fu;
    y -= x >> 3;
    y *= 0xf0bd3aadu;
    return y ^ (y >> 16);
}
unsigned f2715(unsigned x)
{
    unsigned y = x * 0x68eda1d7u + 0x96014c57u;
    y ^= y >> 10;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x661a3345u; else y ^= 0x5f5ebc2du;
    y -= x >> 5;
    y *= 0x707a0563u;
    return y ^ (y >> 16);
}
unsigned f2716(unsigned x)
{
    unsigned y = x * 0x06daa6ddu + 0x741843e5u;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x7b22debbu; else y ^= 0x8b91b16bu;
    y -= x >> 4;
    y *= 0x34d954c9u;
    return y ^ (y >> 16);
}
unsigned f2717(unsigned x)
{
    unsigned y = x * 0xb9328b13u + 0x62d0e2e3u;
    y ^= y >> 10;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xd6a3f4e1u; else y ^= 0x9dabb399u;
    y -= x >> 1;
    y *= 0x342a465fu;
    return y ^ (y >> 16);
}
unsigned f2718(unsigned x)
{
    unsigned y = x * 0xcfef7ff9u + 0x73c73cd1u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x1b02c337u; else y ^= 0x096bc237u;
    y -= x >> 5;
    y *= 0x0598a3a5u;
    return y ^ (y >> 16);
}
unsigned f2719(unsigned x)
{
    unsigned y = x * 0xe023030fu + 0x04aac12fu;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x5ceac33du; else y ^= 0x53d998c5u;
    y -= x >> 4;
    y *= 0x2d90421bu;
    return y ^ (y >> 16);
}
unsigned f2720(unsigned x)
{
    unsigned y = x * 0x563e3dd5u + 0x554f1b7du;
    y ^= y >> 5;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x6cbcfa73u; else y ^= 0x86f18ec3u;
    y -= x >> 2;
    y *= 0xfc2b6341u;
    return y ^ (y >> 16);
}
unsigned f2721(unsigned x)
{
    unsigned y = x * 0xd20d65cbu + 0x88f4133bu;
    y ^= y >> 6;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x886a5a59u; else y ^= 0xb4df77b1u;
    y -= x >> 7;
    y *= 0x9d841497u;
    return y ^ (y >> 16);
}
unsigned f2722(unsigned x)
{
    unsigned y = x * 0x2d7e1c71u + 0x39fc6be9u;
    y ^= y >> 11;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x3891206fu; else y ^= 0x50c0830fu;
    y -= x >> 4;
    y *= 0x36808f9du;
    return y ^ (y >> 16);
}
unsigned f2723(unsigned x)
{
    unsigned y = x * 0x7408cf47u + 0x2d0bc507u;
    y ^= y >> 12;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xee753635u; else y ^= 0x5ea41c5du;
    y -= x >> 5;
    y *= 0xd97299d3u;
    return y ^ (y >> 16);
}
unsigned f2724(unsigned x)
{
    unsigned y = x * 0x7b5517cdu + 0xa4437a15u;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x412b912bu; else y ^= 0xf643cb1bu;
    y -= x >> 7;
    y *= 0x74a1e4b9u;
    return y ^ (y >> 16);
}
unsigned f2725(unsigned x)
{
    unsigned y = x * 0x6e711b83u + 0xc5168293u;
    y ^= y >> 10;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x171092d1u; else y ^= 0x3baa12c9u;
    y -= x >> 2;
    y *= 0xc9996dcfu;
    return y ^ (y >> 16);
}
unsigned f2726(unsigned x)
{
    unsigned y = x * 0x23b3ebe9u + 0x62ec5201u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xcd6168a7u; else y ^= 0x36c052e7u;
    y -= x >> 7;
    y *= 0xaecfde95u;
    return y ^ (y >> 16);
}
unsigned f2727(unsigned x)
{
    unsigned y = x * 0xb222e67fu + 0xbe8ab7dfu;
    y ^= y >> 4;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x3a906c2du; else y ^= 0xc67ba6f5u;
    y -= x >> 2;
    y *= 0x8602ec8bu;
    return y ^ (y >> 16);
}
unsigned f2728(unsigned x)
{
    unsigned y = x * 0x1df214c5u + 0x55febfadu;
    y ^= y >> 13;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x68ac82e3u; else y ^= 0xbe20c673u;
    y -= x >> 5;
    y *= 0xa05db931u;
    return y ^ (y >> 16);
}
unsigned f2729(unsigned x)
{
    unsigned y = x * 0x4c778c3bu + 0x2a7c90ebu;
    y ^= y >> 4;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xcbf37e49u; else y ^= 0xfad6e4e1u;
    y -= x >> 2;
    y *= 0x6e423207u;
    return y ^ (y >> 16);
}
unsigned f2730(unsigned x)
{
    unsigned y = x * 0x6ea9ce61u + 0xd96e4f19u;
    y ^= y >> 7;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xb6677bdfu; else y ^= 0x5d8191bfu;
    y -= x >> 1;
    y *= 0x834d708du;
    return y ^ (y >> 16);
}
unsigned f2731(unsigned x)
{
    unsigned y = x * 0xe60128b7u + 0xfba9f9b7u;
    y ^= y >> 3;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x8bff4525u; else y ^= 0x0099988du;
    y -= x >> 7;
    y *= 0xd7ef1a43u;
    return y ^ (y >> 16);
}
unsigned f2732(unsigned x)
{
    unsigned y = x * 0x025414bdu + 0x61864c45u;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xf3c9af9bu; else y ^= 0x2b7ce0cbu;
    y -= x >> 3;
    y *= 0xf8abc0a9u;
    return y ^ (y >> 16);
}
unsigned f2733(unsigned x)
{
    unsigned y = x * 0x080697f3u + 0x64469e43u;
    y ^= y >> 15;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xa11bfcc1u; else y ^= 0x5c6d4df9u;
    y -= x >> 7;
    y *= 0x2fe2413fu;
    return y ^ (y >> 16);
}
unsigned f2734(unsigned x)
{
    unsigned y = x * 0x64a4a3d9u + 0x9515c331u;
    y ^= y >> 3;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x84a33a17u; else y ^= 0xb8369f97u;
    y -= x >> 6;
    y *= 0xd9ac2585u;
    return y ^ (y >> 16);
}
unsigned f2735(unsigned x)
{
    unsigned y = x * 0x04bf75efu + 0xff87ea8fu;
    y ^= y >> 4;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xeff0a11du; else y ^= 0x32335125u;
    y -= x >> 4;
    y *= 0x2a3102fbu;
    return y ^ (y >> 16);
}
unsigned f2736(unsigned x)
{
    unsigned y = x * 0x10a5f7b5u + 0xf15b7fddu;
    y ^= y >> 5;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xa6d8f753u; else y ^= 0x41287a23u;
    y -= x >> 3;
    y *= 0x6d84db21u;
    return y ^ (y >> 16);
}
unsigned f2737(unsigned x)
{
    unsigned y = x * 0x1e501eabu + 0x32f10a9bu;
    y ^= y >> 12;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xb0beee39u; else y ^= 0xe530ae11u;
    y -= x >> 5;
    y *= 0x5ce97b77u;
    return y ^ (y >> 16);
}
unsigned f2738(unsigned x)
{
    unsigned y = x * 0xd5954c51u + 0xc3b20e49u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x28a0834fu; else y ^= 0x90addc6fu;
    y -= x >> 7;
    y *= 0x400add7du;
    return y ^ (y >> 16);
}
unsigned f2739(unsigned x)
{
    unsigned y = x * 0x4885ae27u + 0xf35eea67u;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xfd7f6015u; else y ^= 0x21fa30bdu;
    y -= x >> 6;
    y *= 0x618e86b3u;
    return y ^ (y >> 16);
}
unsigned f2740(unsigned x)
{
    unsigned y = x * 0x8c7e9dadu + 0x04fbba75u;
    y ^= y >> 6;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xbd7c3a0bu; else y ^= 0xf54ff27bu;
    y -= x >> 3;
    y *= 0x950de899u;
    return y ^ (y >> 16);
}
unsigned f2741(unsigned x)
{
    unsigned y = x * 0xa1520063u + 0xd9d435f3u;
    y ^= y >> 12;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xd4bd32b1u; else y ^= 0x1e206529u;
    y -= x >> 4;
    y *= 0x5953c0afu;
    return y ^ (y >> 16);
}
unsigned f2742(unsigned x)
{
    unsigned y = x * 0x1a98a7c9u + 0x62ce9061u;
    y ^= y >> 14;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x4df73787u; else y ^= 0x7cd1a847u;
    y -= x >> 4;
    y *= 0x34747875u;
    return y ^ (y >> 16);
}
unsigned f2743(unsigned x)
{
    unsigned y = x * 0x7c07b15fu + 0x3405593fu;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xcd32620du; else y ^= 0x999b9755u;
    y -= x >> 6;
    y *= 0x7019856bu;
    return y ^ (y >> 16);
}
unsigned f2744(unsigned x)
{
    unsigned y = x * 0x7c60e6a5u + 0x82605c0du;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x5e2157c3u; else y ^= 0x5efba9d3u;
    y -= x >> 7;
    y *= 0x0b17c911u;
    return y ^ (y >> 16);
}
unsigned f2745(unsigned x)
{
    unsigned y = x * 0x9b561d1bu + 0x7ca4804bu;
    y ^= y >> 10;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x7623aa29u; else y ^= 0xedf7d341u;
    y -= x >> 4;
    y *= 0xba28f0e7u;
    return y ^ (y >> 16);
}
unsigned f2746(unsigned x)
{
    unsigned y = x * 0x55779641u + 0x4932a979u;
    y ^= y >> 10;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x66cb36bfu; else y ^= 0x4428631fu;
    y -= x >> 5;
    y *= 0xdc5fd66du;
    return y ^ (y >> 16);
}
unsigned f2747(unsigned x)
{
    unsigned y = x * 0xf6055f97u + 0x676d9717u;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x207c8705u; else y ^= 0x3740e4edu;
    y -= x >> 7;
    y *= 0x88afdf23u;
    return y ^ (y >> 16);
}
unsigned f2748(unsigned x)
{
    unsigned y = x * 0x413bb29du + 0xb77ec4a5u;
    y ^= y >> 11;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xbd82307bu; else y ^= 0xd390002bu;
    y -= x >> 7;
    y *= 0x009f5c89u;
    return y ^ (y >> 16);
}
unsigned f2749(unsigned x)
{
    unsigned y = x * 0x227254d3u + 0x6cf249a3u;
    y ^= y >> 10;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x8cab34a1u; else y ^= 0x62ae5859u;
    y -= x >> 7;
    y *= 0x10fcec1fu;
    return y ^ (y >> 16);
}
unsigned f2750(unsigned x)
{
    unsigned y = x * 0xe026f7b9u + 0xa061b991u;
    y ^= y >> 11;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x674c60f7u; else y ^= 0xb5546cf7u;
    y -= x >> 6;
    y *= 0xec2fd765u;
    return y ^ (y >> 16);
}
unsigned f2751(unsigned x)
{
    unsigned y = x * 0x44ca98cfu + 0x822603efu;
    y ^= y >> 3;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xb93caefdu; else y ^= 0xaf0f7985u;
    y -= x >> 3;
    y *= 0x027b73dbu;
    return y ^ (y >> 16);
}
unsigned f2752(unsigned x)
{
    unsigned y = x * 0x5de9e195u + 0x4bc8543du;
    y ^= y >> 13;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xf224a433u; else y ^= 0xf44d5583u;
    y -= x >> 7;
    y *= 0xfb4d8301u;
    return y ^ (y >> 16);
}
unsigned f2753(unsigned x)
{
    unsigned y = x * 0x1c08878bu + 0x67a9f1fbu;
    y ^= y >> 10;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xce38b219u; else y ^= 0xeaf75471u;
    y -= x >> 1;
    y *= 0x676f9257u;
    return y ^ (y >> 16);
}
unsigned f2754(unsigned x)
{
    unsigned y = x * 0xec47ac31u + 0xce1b20a9u;
    y ^= y >> 13;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x3136962fu; else y ^= 0x6b9425cfu;
    y -= x >> 3;
    y *= 0xbeb35b5du;
    return y ^ (y >> 16);
}
unsigned f2755(unsigned x)
{
    unsigned y = x * 0x89af3d07u + 0xbcd8ffc7u;
    y ^= y >> 15;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xe13db9f5u; else y ^= 0x7ca8b51du;
    y -= x >> 6;
    y *= 0xec722393u;
    return y ^ (y >> 16);
}
unsigned f2756(unsigned x)
{
    unsigned y = x * 0x6eb2538du + 0xa1aa6ad5u;
    y ^= y >> 10;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x77da92ebu; else y ^= 0xabd009dbu;
    y -= x >> 6;
    y *= 0xc4f71c79u;
    return y ^ (y >> 16);
}
unsigned f2757(unsigned x)
{
    unsigned y = x * 0xb0469543u + 0xc293d953u;
    y ^= y >> 9;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x0e5d0291u; else y ^= 0xffc22789u;
    y -= x >> 3;
    y *= 0x6aacc38fu;
    return y ^ (y >> 16);
}
unsigned f2758(unsigned x)
{
    unsigned y = x * 0x52a693a9u + 0xcdda3ec1u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xaf51b667u; else y ^= 0x8441eda7u;
    y -= x >> 7;
    y *= 0x9ca54255u;
    return y ^ (y >> 16);
}
unsigned f2759(unsigned x)
{
    unsigned y = x * 0x84972c3fu + 0x79ccea9fu;
    y ^= y >> 12;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x21b687edu; else y ^= 0x04a9f7b5u;
    y -= x >> 6;
    y *= 0x50d5ce4bu;
    return y ^ (y >> 16);
}
unsigned f2760(unsigned x)
{
    unsigned y = x * 0x50c7e885u + 0xa80e686du;
    y ^= y >> 4;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x6341dca3u; else y ^= 0x1b907d33u;
    y -= x >> 4;
    y *= 0x8b1d08f1u;
    return y ^ (y >> 16);
}
unsigned f2761(unsigned x)
{
    unsigned y = x * 0x6da65dfbu + 0x89d45fabu;
    y ^= y >> 8;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xcdd50609u; else y ^= 0x3dba31a1u;
    y -= x >> 1;
    y *= 0x46ec5fc7u;
    return y ^ (y >> 16);
}
unsigned f2762(unsigned x)
{
    unsigned y = x * 0x92bc8e21u + 0xfa5673d9u;
    y ^= y >> 9;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xa0f1a19fu; else y ^= 0x4454247fu;
    y -= x >> 3;
    y *= 0x342c6c4du;
    return y ^ (y >> 16);
}
unsigned f2763(unsigned x)
{
    unsigned y = x * 0x4f724677u + 0x1a642477u;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x2ac9f8e5u; else y ^= 0x262ca14du;
    y -= x >> 4;
    y *= 0x28b45403u;
    return y ^ (y >> 16);
}
unsigned f2764(unsigned x)
{
    unsigned y = x * 0x79c9807du + 0x1bd9ad05u;
    y ^= y >> 9;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x4544615bu; else y ^= 0x79630f8bu;
    y -= x >> 4;
    y *= 0x2e6c2869u;
    return y ^ (y >> 16);
}
unsigned f2765(unsigned x)
{
    unsigned y = x * 0x1c6dc1b3u + 0x8d6be503u;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xfa099c81u; else y ^= 0xeec6d2b9u;
    y -= x >> 6;
    y *= 0x32f246ffu;
    return y ^ (y >> 16);
}
unsigned f2766(unsigned x)
{
    unsigned y = x * 0x022e7b99u + 0x47031ff1u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x157637d7u; else y ^= 0xaddd2a57u;
    y -= x >> 7;
    y *= 0x405bb945u;
    return y ^ (y >> 16);
}
unsigned f2767(unsigned x)
{
    unsigned y = x * 0xc9bc6bafu + 0xc49d0d4fu;
    y ^= y >> 6;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xeb06ecddu; else y ^= 0x3c4611e5u;
    y -= x >> 6;
    y *= 0xff6794bbu;
    return y ^ (y >> 16);
}
unsigned f2768(unsigned x)
{
    unsigned y = x * 0x7f41fb75u + 0x396d989du;
    y ^= y >> 7;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xbe980113u; else y ^= 0xdcf820e3u;
    y -= x >> 7;
    y *= 0xc23d5ae1u;
    return y ^ (y >> 16);
}
unsigned f2769(unsigned x)
{
    unsigned y = x * 0x422ea06bu + 0x5eb6c95bu;
    y ^= y >> 6;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xdc8fa5f9u; else y ^= 0x038b6ad1u;
    y -= x >> 6;
    y *= 0xab8e5937u;
    return y ^ (y >> 16);
}
unsigned f2770(unsigned x)
{
    unsigned y = x * 0x2c4d3c11u + 0xe98fa309u;
    y ^= y >> 13;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x97cb590fu; else y ^= 0x058b5f2fu;
    y -= x >> 2;
    y *= 0x60b2093du;
    return y ^ (y >> 16);
}
unsigned f2771(unsigned x)
{
    unsigned y = x * 0xb3fd7be7u + 0x18920527u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0xd6e843d5u; else y ^= 0x8f87a97du;
    y -= x >> 3;
    y *= 0x46157073u;
    return y ^ (y >> 16);
}
unsigned f2772(unsigned x)
{
    unsigned y = x * 0xce28396du + 0xde278b35u;
    y ^= y >> 8;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xc33e9bcbu; else y ^= 0xfd5c113bu;
    y -= x >> 7;
    y *= 0x3c158059u;
    return y ^ (y >> 16);
}
unsigned f2773(unsigned x)
{
    unsigned y = x * 0x5546da23u + 0x3ded6cb3u;
    y ^= y >> 7;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x3aa80271u; else y ^= 0x7ce759e9u;
    y -= x >> 2;
    y *= 0x5f1c766fu;
    return y ^ (y >> 16);
}
unsigned f2774(unsigned x)
{
    unsigned y = x * 0x6195af89u + 0x73675d21u;
    y ^= y >> 4;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x09e8e547u; else y ^= 0x48292307u;
    y -= x >> 3;
    y *= 0x209a3c35u;
    return y ^ (y >> 16);
}
unsigned f2775(unsigned x)
{
    unsigned y = x * 0x7b49571fu + 0xd5f96bffu;
    y ^= y >> 13;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x6054ddcdu; else y ^= 0x377ec815u;
    y -= x >> 3;
    y *= 0x572fc72bu;
    return y ^ (y >> 16);
}
unsigned f2776(unsigned x)
{
    unsigned y = x * 0x925f1a65u + 0x19e0e4cdu;
    y ^= y >> 12;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x8e061183u; else y ^= 0xde774093u;
    y -= x >> 4;
    y *= 0x532578d1u;
    return y ^ (y >> 16);
}
unsigned f2777(unsigned x)
{
    unsigned y = x * 0xa0604edbu + 0xf7a42f0bu;
    y ^= y >> 8;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xa4bf91e9u; else y ^= 0x45760001u;
    y -= x >> 5;
    y *= 0xc9047ea7u;
    return y ^ (y >> 16);
}
unsigned f2778(unsigned x)
{
    unsigned y = x * 0x7730b601u + 0x5b31ae39u;
    y ^= y >> 14;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x3052bc7fu; else y ^= 0x901cd5dfu;
    y -= x >> 2;
    y *= 0x2eeb322du;
    return y ^ (y >> 16);
}
unsigned f2779(unsigned x)
{
    unsigned y = x * 0xb4bfdd57u + 0x71a5a1d7u;
    y ^= y >> 5;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x9e1f9ac5u; else y ^= 0x6c34cdadu;
    y -= x >> 1;
    y *= 0x29f478e3u;
    return y ^ (y >> 16);
}
unsigned f2780(unsigned x)
{
    unsigned y = x * 0xce357e5du + 0x306f0565u;
    y ^= y >> 5;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x4408423bu; else y ^= 0x6e8e0eebu;
    y -= x >> 5;
    y *= 0x8fca2449u;
    return y ^ (y >> 16);
}
unsigned f2781(unsigned x)
{
    unsigned y = x * 0xd5f0de93u + 0xb24b7063u;
    y ^= y >> 6;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xf5ef3461u; else y ^= 0x7b0ebd19u;
    y -= x >> 6;
    y *= 0x7d3a51dfu;
    return y ^ (y >> 16);
}
unsigned f2782(unsigned x)
{
    unsigned y = x * 0xb6732f79u + 0xf651f651u;
    y ^= y >> 3;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xed98beb7u; else y ^= 0x6ae8d7b7u;
    y -= x >> 1;
    y *= 0xc567cb25u;
    return y ^ (y >> 16);
}
unsigned f2783(unsigned x)
{
    unsigned y = x * 0x490cee8fu + 0x9b0506afu;
    y ^= y >> 11;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x23875abdu; else y ^= 0x47af1a45u;
    y -= x >> 2;
    y *= 0xb5ed659bu;
    return y ^ (y >> 16);
}
unsigned f2784(unsigned x)
{
    unsigned y = x * 0xa1e64555u + 0x0b234cfdu;
    y ^= y >> 8;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x482b0df3u; else y ^= 0x13c0dc43u;
    y -= x >> 7;
    y *= 0x8b0c62c1u;
    return y ^ (y >> 16);
}
unsigned f2785(unsigned x)
{
    unsigned y = x * 0x53ba694bu + 0xabaf90bbu;
    y ^= y >> 8;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x037bc9d9u; else y ^= 0x2844f131u;
    y -= x >> 1;
    y *= 0x23bdd017u;
    return y ^ (y >> 16);
}
unsigned f2786(unsigned x)
{
    unsigned y = x * 0xfc5dfbf1u + 0xe2679569u;
    y ^= y >> 6;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x2dd6cbefu; else y ^= 0x1eab888fu;
    y -= x >> 7;
    y *= 0x403ee71du;
    return y ^ (y >> 16);
}
unsigned f2787(unsigned x)
{
    unsigned y = x * 0x4fe86ac7u + 0xb1a1fa87u;
    y ^= y >> 11;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x07b6fdb5u; else y ^= 0xf76f0dddu;
    y -= x >> 2;
    y *= 0x06706d53u;
    return y ^ (y >> 16);
}
unsigned f2788(unsigned x)
{
    unsigned y = x * 0xc3184f4du + 0x1a4b1b95u;
    y ^= y >> 11;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x3ea054abu; else y ^= 0x298c089bu;
    y -= x >> 6;
    y *= 0x5e211439u;
    return y ^ (y >> 16);
}
unsigned f2789(unsigned x)
{
    unsigned y = x * 0x164acf03u + 0xe678f013u;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x7c563251u; else y ^= 0x6de7fc49u;
    y -= x >> 2;
    y *= 0x241ad94fu;
    return y ^ (y >> 16);
}
unsigned f2790(unsigned x)
{
    unsigned y = x * 0x091dfb69u + 0xdecdeb81u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x8234c427u; else y ^= 0xdf9f4867u;
    y -= x >> 1;
    y *= 0xe58b6615u;
    return y ^ (y >> 16);
}
unsigned f2791(unsigned x)
{
    unsigned y = x * 0x9b9631ffu + 0x2aa2dd5fu;
    y ^= y >> 13;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x1d4563adu; else y ^= 0x5df20875u;
    y -= x >> 1;
    y *= 0xfe1f700bu;
    return y ^ (y >> 16);
}
unsigned f2792(unsigned x)
{
    unsigned y = x * 0x245e7c45u + 0xa6afd12du;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xc065f663u; else y ^= 0x6e47f3f3u;
    y -= x >> 1;
    y *= 0x41e918b1u;
    return y ^ (y >> 16);
}
unsigned f2793(unsigned x)
{
    unsigned y = x * 0x5c7befbbu + 0xc7abee6bu;
    y ^= y >> 14;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xf89b4dc9u; else y ^= 0x1c833e61u;
    y -= x >> 5;
    y *= 0x00e94d87u;
    return y ^ (y >> 16);
}
unsigned f2794(unsigned x)
{
    unsigned y = x * 0xff8c0de1u + 0x161c5899u;
    y ^= y >> 10;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x6c66875fu; else y ^= 0xf59a773fu;
    y -= x >> 4;
    y *= 0xdcd4280du;
    return y ^ (y >> 16);
}
unsigned f2795(unsigned x)
{
    unsigned y = x * 0xf4662437u + 0xe64a0f37u;
    y ^= y >> 8;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x59b56ca5u; else y ^= 0x24316a0du;
    y -= x >> 2;
    y *= 0xca684dc3u;
    return y ^ (y >> 16);
}
unsigned f2796(unsigned x)
{
    unsigned y = x * 0xccb7ac3du + 0x9316cdc5u;
    y ^= y >> 10;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xbec5d31bu; else y ^= 0x60a8fe4bu;
    y -= x >> 7;
    y *= 0x5e715029u;
    return y ^ (y >> 16);
}
unsigned f2797(unsigned x)
{
    unsigned y = x * 0xfaf3ab73u + 0xa428ebc3u;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x3913fc41u; else y ^= 0xbdde1779u;
    y -= x >> 3;
    y *= 0x634d0cbfu;
    return y ^ (y >> 16);
}
unsigned f2798(unsigned x)
{
    unsigned y = x * 0x14ad1359u + 0xd7a63cb1u;
    y ^= y >> 6;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x5a2bf597u; else y ^= 0xd18f7517u;
    y -= x >> 7;
    y *= 0x568c0d05u;
    return y ^ (y >> 16);
}
unsigned f2799(unsigned x)
{
    unsigned y = x * 0x0434216fu + 0x7575f00fu;
    y ^= y >> 4;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x6cf5f89du; else y ^= 0x3b2292a5u;
    y -= x >> 3;
    y *= 0x0704e67bu;
    return y ^ (y >> 16);
}
unsigned f2800(unsigned x)
{
    unsigned y = x * 0xdf0ebf35u + 0x8dc1715du;
    y ^= y >> 6;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x96d5cad3u; else y ^= 0x8d3f87a3u;
    y -= x >> 2;
    y *= 0xca729aa1u;
    return y ^ (y >> 16);
}
unsigned f2801(unsigned x)
{
    unsigned y = x * 0x5fa3e22bu + 0x3e2c481bu;
    y ^= y >> 4;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x96b51db9u; else y ^= 0x0e7be791u;
    y -= x >> 1;
    y *= 0xd675f6f7u;
    return y ^ (y >> 16);
}
unsigned f2802(unsigned x)
{
    unsigned y = x * 0x6f31ebd1u + 0xc0faf7c9u;
    y ^= y >> 13;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x50d0eecfu; else y ^= 0x130ca1efu;
    y -= x >> 6;
    y *= 0xe391f4fdu;
    return y ^ (y >> 16);
}
unsigned f2803(unsigned x)
{
    unsigned y = x * 0xf1e809a7u + 0x4f20dfe7u;
    y ^= y >> 13;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x88e1e795u; else y ^= 0xcd36e23du;
    y -= x >> 4;
    y *= 0x917b1a33u;
    return y ^ (y >> 16);
}
unsigned f2804(unsigned x)
{
    unsigned y = x * 0xd1ba952du + 0xb1ed1bf5u;
    y ^= y >> 15;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xd4f7bd8bu; else y ^= 0xcbf7effbu;
    y -= x >> 4;
    y *= 0xbad1d819u;
    return y ^ (y >> 16);
}
unsigned f2805(unsigned x)
{
    unsigned y = x * 0x454a73e3u + 0x32ce6373u;
    y ^= y >> 5;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xa21f9231u; else y ^= 0xe71c0ea9u;
    y -= x >> 7;
    y *= 0x331fec2fu;
    return y ^ (y >> 16);
}
unsigned f2806(unsigned x)
{
    unsigned y = x * 0x36f77749u + 0x5765e9e1u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x48ad5307u; else y ^= 0x7dbc5dc7u;
    y -= x >> 6;
    y *= 0xfcb0bff5u;
    return y ^ (y >> 16);
}
unsigned f2807(unsigned x)
{
    unsigned y = x * 0xacf5bcdfu + 0xf5e13ebfu;
    y ^= y >> 14;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x58c0198du; else y ^= 0x9fdbb8d5u;
    y -= x >> 4;
    y *= 0x0c9cc8ebu;
    return y ^ (y >> 16);
}
unsigned f2808(unsigned x)
{
    unsigned y = x * 0xd5fe0e25u + 0x99532d8du;
    y ^= y >> 4;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xa8598b43u; else y ^= 0x6d9a9753u;
    y -= x >> 5;
    y *= 0xe21fe891u;
    return y ^ (y >> 16);
}
unsigned f2809(unsigned x)
{
    unsigned y = x * 0x16f1409bu + 0x57839dcbu;
    y ^= y >> 5;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xf32039a9u; else y ^= 0x9639ecc1u;
    y -= x >> 7;
    y *= 0xbb12cc67u;
    return y ^ (y >> 16);
}
unsigned f2810(unsigned x)
{
    unsigned y = x * 0xd48695c1u + 0x116e72f9u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x38a5023fu; else y ^= 0xdee5089fu;
    y -= x >> 6;
    y *= 0xba1f4dedu;
    return y ^ (y >> 16);
}
unsigned f2811(unsigned x)
{
    unsigned y = x * 0xe8dd1b17u + 0x0d696c97u;
    y ^= y >> 4;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x28c36e85u; else y ^= 0xe4fa766du;
    y -= x >> 1;
    y *= 0x1407d2a3u;
    return y ^ (y >> 16);
}
unsigned f2812(unsigned x)
{
    unsigned y = x * 0x6f880a1du + 0xdda90625u;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x067513fbu; else y ^= 0x594bddabu;
    y -= x >> 5;
    y *= 0x0019ac09u;
    return y ^ (y >> 16);
}
unsigned f2813(unsigned x)
{
    unsigned y = x * 0x036e2853u + 0x079c5723u;
    y ^= y >> 11;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x282ff421u; else y ^= 0xa98ce1d9u;
    y -= x >> 6;
    y *= 0xe4a2779fu;
    return y ^ (y >> 16);
}
unsigned f2814(unsigned x)
{
    unsigned y = x * 0x60942739u + 0xd057f311u;
    y ^= y >> 11;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xd1a7dc77u; else y ^= 0xe2e90277u;
    y -= x >> 4;
    y *= 0xbb007ee5u;
    return y ^ (y >> 16);
}
unsigned f2815(unsigned x)
{
    unsigned y = x * 0xc8aa044fu + 0x6007c96fu;
    y ^= y >> 15;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x3d8ac67du; else y ^= 0x7c787b05u;
    y -= x >> 4;
    y *= 0x1fa6175bu;
    return y ^ (y >> 16);
}
unsigned f2816(unsigned x)
{
    unsigned y = x * 0x3bf36915u + 0x0a2005bdu;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x7e9037b3u; else y ^= 0x1a0c2303u;
    y -= x >> 2;
    y *= 0xa1280281u;
    return y ^ (y >> 16);
}
unsigned f2817(unsigned x)
{
    unsigned y = x * 0xc0e30b0bu + 0x61c4ef7bu;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x15f3a199u; else y ^= 0x27884df1u;
    y -= x >> 6;
    y *= 0xd62ecdd7u;
    return y ^ (y >> 16);
}
unsigned f2818(unsigned x)
{
    unsigned y = x * 0x43810bb1u + 0xc9a1ca29u;
    y ^= y >> 11;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xea31c1afu; else y ^= 0xdac6ab4fu;
    y -= x >> 7;
    y *= 0x3ce332ddu;
    return y ^ (y >> 16);
}
unsigned f2819(unsigned x)
{
    unsigned y = x * 0x3a745887u + 0xd426b547u;
    y ^= y >> 4;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x5ba10175u; else y ^= 0xa5b7269du;
    y -= x >> 3;
    y *= 0x172d7713u;
    return y ^ (y >> 16);
}
unsigned f2820(unsigned x)
{
    unsigned y = x * 0xea470b0du + 0xfce58c55u;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xbd3cd66bu; else y ^= 0xdc37c75bu;
    y -= x >> 5;
    y *= 0x0ddfcbf9u;
    return y ^ (y >> 16);
}
unsigned f2821(unsigned x)
{
    unsigned y = x * 0x003dc8c3u + 0x7585c6d3u;
    y ^= y >> 11;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x26bc2211u; else y ^= 0x38db9109u;
    y -= x >> 2;
    y *= 0x91a3af0fu;
    return y ^ (y >> 16);
}
unsigned f2822(unsigned x)
{
    unsigned y = x * 0x04da2329u + 0xe0875841u;
    y ^= y >> 15;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x99ca91e7u; else y ^= 0x71986327u;
    y -= x >> 5;
    y *= 0x634249d5u;
    return y ^ (y >> 16);
}
unsigned f2823(unsigned x)
{
    unsigned y = x * 0x02dff7bfu + 0x51cc901fu;
    y ^= y >> 11;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x7efcff6du; else y ^= 0x2113d935u;
    y -= x >> 7;
    y *= 0x959fd1cbu;
    return y ^ (y >> 16);
}
unsigned f2824(unsigned x)
{
    unsigned y = x * 0x6275d005u + 0xb8a2f9edu;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xbfd8d023u; else y ^= 0x5b072ab3u;
    y -= x >> 5;
    y *= 0x6a81e871u;
    return y ^ (y >> 16);
}
unsigned f2825(unsigned x)
{
    unsigned y = x * 0x90b8417bu + 0x60c33d2bu;
    y ^= y >> 6;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0xea065589u; else y ^= 0x41f20b21u;
    y -= x >> 2;
    y *= 0xcff8fb47u;
    return y ^ (y >> 16);
}
unsigned f2826(unsigned x)
{
    unsigned y = x * 0x4ad84da1u + 0x6f7ffd59u;
    y ^= y >> 6;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x04862d1fu; else y ^= 0x521489ffu;
    y -= x >> 3;
    y *= 0xaf04a3cdu;
    return y ^ (y >> 16);
}
unsigned f2827(unsigned x)
{
    unsigned y = x * 0x789cc1f7u + 0x981bb9f7u;
    y ^= y >> 3;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xc281a065u; else y ^= 0xc167f2cdu;
    y -= x >> 4;
    y *= 0xdccb0783u;
    return y ^ (y >> 16);
}
unsigned f2828(unsigned x)
{
    unsigned y = x * 0x1cde97fdu + 0xa5fdae85u;
    y ^= y >> 9;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xb80e04dbu; else y ^= 0xbe0ead0bu;
    y -= x >> 6;
    y *= 0x067b37e9u;
    return y ^ (y >> 16);
}
unsigned f2829(unsigned x)
{
    unsigned y = x * 0x33585533u + 0x5d3db283u;
    y ^= y >> 7;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xd3fb1c01u; else y ^= 0x6c731c39u;
    y -= x >> 6;
    y *= 0x8cb2927fu;
    return y ^ (y >> 16);
}
unsigned f2830(unsigned x)
{
    unsigned y = x * 0x09e06b19u + 0x81bf1971u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xd6847357u; else y ^= 0xbc0d7fd7u;
    y -= x >> 1;
    y *= 0xa5fd20c5u;
    return y ^ (y >> 16);
}
unsigned f2831(unsigned x)
{
    unsigned y = x * 0xefe6972fu + 0x02d292cfu;
    y ^= y >> 14;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x777dc45du; else y ^= 0x6d88d365u;
    y -= x >> 2;
    y *= 0x78c8f83bu;
    return y ^ (y >> 16);
}
unsigned f2832(unsigned x)
{
    unsigned y = x * 0xa9cc42f5u + 0x45170a1du;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x9f525493u; else y ^= 0x66beae63u;
    y -= x >> 7;
    y *= 0xdbe49a61u;
    return y ^ (y >> 16);
}
unsigned f2833(unsigned x)
{
    unsigned y = x * 0x1e6fe3ebu + 0xbe1186dbu;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x2cef5579u; else y ^= 0xa0c22451u;
    y -= x >> 5;
    y *= 0x416054b7u;
    return y ^ (y >> 16);
}
unsigned f2834(unsigned x)
{
    unsigned y = x * 0xe4035b91u + 0x7cb40c89u;
    y ^= y >> 13;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x6f71448fu; else y ^= 0x09f1a4afu;
    y -= x >> 2;
    y *= 0xaa6aa0bdu;
    return y ^ (y >> 16);
}
unsigned f2835(unsigned x)
{
    unsigned y = x * 0xd6055767u + 0x3fcb7aa7u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x6d2c4b55u; else y ^= 0x91c7dafdu;
    y -= x >> 7;
    y *= 0x937f83f3u;
    return y ^ (y >> 16);
}
unsigned f2836(unsigned x)
{
    unsigned y = x * 0x68f5b0edu + 0x4f0c6cb5u;
    y ^= y >> 12;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x7a679f4bu; else y ^= 0xade38ebbu;
    y -= x >> 6;
    y *= 0x3f02efd9u;
    return y ^ (y >> 16);
}
unsigned f2837(unsigned x)
{
    unsigned y = x * 0x311ccda3u + 0xdd371a33u;
    y ^= y >> 8;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x30e3e1f1u; else y ^= 0xef7e8369u;
    y -= x >> 2;
    y *= 0xd11e21efu;
    return y ^ (y >> 16);
}
unsigned f2838(unsigned x)
{
    unsigned y = x * 0xb87dff09u + 0x398a36a1u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xbe0480c7u; else y ^= 0x264b5887u;
    y -= x >> 1;
    y *= 0x027803b5u;
    return y ^ (y >> 16);
}
unsigned f2839(unsigned x)
{
    unsigned y = x * 0x7ccce29fu + 0xf47cd17fu;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x6834154du; else y ^= 0x01726995u;
    y -= x >> 7;
    y *= 0xf8208aabu;
    return y ^ (y >> 16);
}
unsigned f2840(unsigned x)
{
    unsigned y = x * 0x70fdc1e5u + 0x4777364du;
    y ^= y >> 4;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x4cdbc503u; else y ^= 0x9125ae13u;
    y -= x >> 5;
    y *= 0xbdc71851u;
    return y ^ (y >> 16);
}
unsigned f2841(unsigned x)
{
    unsigned y = x * 0xd6c8f25bu + 0xf902cc8bu;
    y ^= y >> 9;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x5f05a169u; else y ^= 0x6b039981u;
    y -= x >> 7;
    y *= 0x2413da27u;
    return y ^ (y >> 16);
}
unsigned f2842(unsigned x)
{
    unsigned y = x * 0x63393581u + 0x8ea8f7b9u;
    y ^= y >> 12;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xcb8207ffu; else y ^= 0xf140fb5fu;
    y -= x >> 7;
    y *= 0x0fbc29adu;
    return y ^ (y >> 16);
}
unsigned f2843(unsigned x)
{
    unsigned y = x * 0x961d18d7u + 0x5378f757u;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xca280245u; else y ^= 0x4851df2du;
    y -= x >> 1;
    y *= 0xc6a9ec63u;
    return y ^ (y >> 16);
}
unsigned f2844(unsigned x)
{
    unsigned y = x * 0xa6f355ddu + 0x7decc6e5u;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xbc88a5bbu; else y ^= 0x50896c6bu;
    y -= x >> 3;
    y *= 0x2f4df3c9u;
    return y ^ (y >> 16);
}
unsigned f2845(unsigned x)
{
    unsigned y = x * 0x9aaa3213u + 0x01a4fde3u;
    y ^= y >> 5;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xf92d73e1u; else y ^= 0x70e8c699u;
    y -= x >> 3;
    y *= 0x72f55d5fu;
    return y ^ (y >> 16);
}
unsigned f2846(unsigned x)
{
    unsigned y = x * 0xac49def9u + 0x4933afd1u;
    y ^= y >> 15;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xf739ba37u; else y ^= 0x9614ed37u;
    y -= x >> 1;
    y *= 0xb6b9f2a5u;
    return y ^ (y >> 16);
}
unsigned f2847(unsigned x)
{
    unsigned y = x * 0x5f61da0fu + 0xa1ee4c2fu;
    y ^= y >> 3;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x6906f23du; else y ^= 0x6c2b9bc5u;
    y -= x >> 3;
    y *= 0xd765891bu;
    return y ^ (y >> 16);
}
unsigned f2848(unsigned x)
{
    unsigned y = x * 0x05d14cd5u + 0x7f7e7e7du;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x65142173u; else y ^= 0xfbef29c3u;
    y -= x >> 5;
    y *= 0xf3606241u;
    return y ^ (y >> 16);
}
unsigned f2849(unsigned x)
{
    unsigned y = x * 0x6b426ccbu + 0x56aa0e3bu;
    y ^= y >> 11;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xb3603959u; else y ^= 0x63816ab1u;
    y -= x >> 2;
    y *= 0x42828b97u;
    return y ^ (y >> 16);
}
unsigned f2850(unsigned x)
{
    unsigned y = x * 0x6770db71u + 0x9689bee9u;
    y ^= y >> 6;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xe207776fu; else y ^= 0xd0a58e0fu;
    y -= x >> 2;
    y *= 0xf6603e9du;
    return y ^ (y >> 16);
}
unsigned f2851(unsigned x)
{
    unsigned y = x * 0x7d130647u + 0xad273007u;
    y ^= y >> 4;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x96bbc535u; else y ^= 0x1e40ff5du;
    y -= x >> 5;
    y *= 0xce6940d3u;
    return y ^ (y >> 16);
}
unsigned f2852(unsigned x)
{
    unsigned y = x * 0x15fe86cdu + 0xf839bd15u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xdb70182bu; else y ^= 0xf093461bu;
    y -= x >> 6;
    y *= 0x61f343b9u;
    return y ^ (y >> 16);
}
unsigned f2853(unsigned x)
{
    unsigned y = x * 0x8ddf8283u + 0x747a5d93u;
    y ^= y >> 9;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x934ed1d1u; else y ^= 0xd35ce5c9u;
    y -= x >> 4;
    y *= 0x0f0744cfu;
    return y ^ (y >> 16);
}
unsigned f2854(unsigned x)
{
    unsigned y = x * 0xc39b0ae9u + 0xddc68501u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x09d31fa7u; else y ^= 0x22ed3de7u;
    y -= x >> 5;
    y *= 0xaf89ed95u;
    return y ^ (y >> 16);
}
unsigned f2855(unsigned x)
{
    unsigned y = x * 0x86347d7fu + 0x300a02dfu;
    y ^= y >> 11;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x589d5b2du; else y ^= 0x5ccf69f5u;
    y -= x >> 2;
    y *= 0xdf16f38bu;
    return y ^ (y >> 16);
}
unsigned f2856(unsigned x)
{
    unsigned y = x * 0x94cde3c5u + 0x04a7e2adu;
    y ^= y >> 12;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x615a69e3u; else y ^= 0x468e2173u;
    y -= x >> 4;
    y *= 0x6aa77831u;
    return y ^ (y >> 16);
}
unsigned f2857(unsigned x)
{
    unsigned y = x * 0x421b533bu + 0x91da4bebu;
    y ^= y >> 12;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xffd61d49u; else y ^= 0x18c697e1u;
    y -= x >> 4;
    y *= 0xa7db6907u;
    return y ^ (y >> 16);
}
unsigned f2858(unsigned x)
{
    unsigned y = x * 0xca614d61u + 0x09416219u;
    y ^= y >> 7;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x151092dfu; else y ^= 0xfa825cbfu;
    y -= x >> 3;
    y *= 0x9c7ddf8du;
    return y ^ (y >> 16);
}
unsigned f2859(unsigned x)
{
    unsigned y = x * 0x3fd61fb7u + 0x289924b7u;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xceee9425u; else y ^= 0x84903b8du;
    y -= x >> 4;
    y *= 0x3f9c8143u;
    return y ^ (y >> 16);
}
unsigned f2860(unsigned x)
{
    unsigned y = x * 0x4bfe43bdu + 0xf34e4f45u;
    y ^= y >> 13;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x48dcf69bu; else y ^= 0x2e541bcbu;
    y -= x >> 5;
    y *= 0x6449dfa9u;
    return y ^ (y >> 16);
}
unsigned f2861(unsigned x)
{
    unsigned y = x * 0x155bbef3u + 0x2d6a3943u;
    y ^= y >> 6;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x007efbc1u; else y ^= 0x5d45e0f9u;
    y -= x >> 6;
    y *= 0x3ae2d83fu;
    return y ^ (y >> 16);
}
unsigned f2862(unsigned x)
{
    unsigned y = x * 0x0f8882d9u + 0x400db631u;
    y ^= y >> 6;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xce3fb117u; else y ^= 0xc6174a97u;
    y -= x >> 7;
    y *= 0x786ef485u;
    return y ^ (y >> 16);
}
unsigned f2863(unsigned x)
{
    unsigned y = x * 0x8893ccefu + 0x1d72f58fu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xcc5e501du; else y ^= 0xd238d425u;
    y -= x >> 6;
    y *= 0x4c73c9fbu;
    return y ^ (y >> 16);
}
unsigned f2864(unsigned x)
{
    unsigned y = x * 0x193a86b5u + 0x762e62ddu;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x07cd9e53u; else y ^= 0x3e359523u;
    y -= x >> 5;
    y *= 0x0c535a21u;
    return y ^ (y >> 16);
}
unsigned f2865(unsigned x)
{
    unsigned y = x * 0xe652a5abu + 0x8b26859bu;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xacfe4d39u; else y ^= 0x151e2111u;
    y -= x >> 1;
    y *= 0x100d7277u;
    return y ^ (y >> 16);
}
unsigned f2866(unsigned x)
{
    unsigned y = x * 0x90818b51u + 0x0f7ae149u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xcf6c5a4fu; else y ^= 0xfafa676fu;
    y -= x >> 3;
    y *= 0x56fc0c7du;
    return y ^ (y >> 16);
}
unsigned f2867(unsigned x)
{
    unsigned y = x * 0xf4156527u + 0x5351d567u;
    y ^= y >> 5;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x9d876f15u; else y ^= 0x53fa93bdu;
    y -= x >> 5;
    y *= 0x5be2adb3u;
    return y ^ (y >> 16);
}
unsigned f2868(unsigned x)
{
    unsigned y = x * 0x25998cadu + 0x44457d75u;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xfb4e410bu; else y ^= 0xafdeed7bu;
    y -= x >> 7;
    y *= 0xb668c799u;
    return y ^ (y >> 16);
}
unsigned f2869(unsigned x)
{
    unsigned y = x * 0x987de763u + 0x21e790f3u;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xccb4f1b1u; else y ^= 0xe8ceb829u;
    y -= x >> 7;
    y *= 0xf4d717afu;
    return y ^ (y >> 16);
}
unsigned f2870(unsigned x)
{
    unsigned y = x * 0xc3e946c9u + 0x04944361u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0xddae6e87u; else y ^= 0x0a961347u;
    y -= x >> 3;
    y *= 0x2bb00775u;
    return y ^ (y >> 16);
}
unsigned f2871(unsigned x)
{
    unsigned y = x * 0x168ec85fu + 0xf28c243fu;
    y ^= y >> 4;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x0070d10du; else y ^= 0x4b02da55u;
    y -= x >> 3;
    y *= 0x417b0c6bu;
    return y ^ (y >> 16);
}
unsigned f2872(unsigned x)
{
    unsigned y = x * 0x4d1e35a5u + 0x2b0cff0du;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xdb4cbec3u; else y ^= 0x8dd884d3u;
    y -= x >> 2;
    y *= 0xabdb0811u;
    return y ^ (y >> 16);
}
unsigned f2873(unsigned x)
{
    unsigned y = x * 0x77a7641bu + 0xf8e1bb4bu;
    y ^= y >> 3;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xa62fc929u; else y ^= 0x0e930641u;
    y -= x >> 7;
    y *= 0x57c7a7e7u;
    return y ^ (y >> 16);
}
unsigned f2874(unsigned x)
{
    unsigned y = x * 0xd9089541u + 0xb5a13c79u;
    y ^= y >> 4;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xf4a9cdbfu; else y ^= 0x47f0ae1fu;
    y -= x >> 3;
    y *= 0x8181c56du;
    return y ^ (y >> 16);
}
unsigned f2875(unsigned x)
{
    unsigned y = x * 0x803fd697u + 0x1c944217u;
    y ^= y >> 14;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x4c0d5605u; else y ^= 0xfcfb07edu;
    y -= x >> 3;
    y *= 0x819ac623u;
    return y ^ (y >> 16);
}
unsigned f2876(unsigned x)
{
    unsigned y = x * 0xb637619du + 0x8ffa47a5u;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xde02f77bu; else y ^= 0xd106bb2bu;
    y -= x >> 4;
    y *= 0xbb26fb89u;
    return y ^ (y >> 16);
}
unsigned f2877(unsigned x)
{
    unsigned y = x * 0x4b64fbd3u + 0xf52564a3u;
    y ^= y >> 3;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xfea7b3a1u; else y ^= 0x13e26b59u;
    y -= x >> 2;
    y *= 0x13f3031fu;
    return y ^ (y >> 16);
}
unsigned f2878(unsigned x)
{
    unsigned y = x * 0x275456b9u + 0x3ba52c91u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x020e57f7u; else y ^= 0xbd2c97f7u;
    y -= x >> 5;
    y *= 0x62542665u;
    return y ^ (y >> 16);
}
unsigned f2879(unsigned x)
{
    unsigned y = x * 0x68f46fcfu + 0xf1788eefu;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xc7bbddfdu; else y ^= 0xf5887c85u;
    y -= x >> 6;
    y *= 0x34ebbadbu;
    return y ^ (y >> 16);
}
unsigned f2880(unsigned x)
{
    unsigned y = x * 0x993ff095u + 0x61feb73du;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x8b76cb33u; else y ^= 0x6e29f083u;
    y -= x >> 4;
    y *= 0xf7758201u;
    return y ^ (y >> 16);
}
unsigned f2881(unsigned x)
{
    unsigned y = x * 0x1a988e8bu + 0x171eecfbu;
    y ^= y >> 15;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x49819119u; else y ^= 0x16f04771u;
    y -= x >> 7;
    y *= 0xec790957u;
    return y ^ (y >> 16);
}
unsigned f2882(unsigned x)
{
    unsigned y = x * 0xcded6b31u + 0x1bdf73a9u;
    y ^= y >> 5;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x5117ed2fu; else y ^= 0xf10830cfu;
    y -= x >> 3;
    y *= 0x6e760a5du;
    return y ^ (y >> 16);
}
unsigned f2883(unsigned x)
{
    unsigned y = x * 0x0b847407u + 0x85636ac7u;
    y ^= y >> 9;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x32c748f5u; else y ^= 0xb7cc981du;
    y -= x >> 6;
    y *= 0x9be3ca93u;
    return y ^ (y >> 16);
}
unsigned f2884(unsigned x)
{
    unsigned y = x * 0x37fec28du + 0x7b07add5u;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x40fa19ebu; else y ^= 0x535e84dbu;
    y -= x >> 7;
    y *= 0xa81b7b79u;
    return y ^ (y >> 16);
}
unsigned f2885(unsigned x)
{
    unsigned y = x * 0x9eeffc43u + 0xa816b453u;
    y ^= y >> 3;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x07ce4191u; else y ^= 0x702bfa89u;
    y -= x >> 6;
    y *= 0xb8059a8fu;
    return y ^ (y >> 16);
}
unsigned f2886(unsigned x)
{
    unsigned y = x * 0x8320b2a9u + 0xa14b71c1u;
    y ^= y >> 4;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xa60e6d67u; else y ^= 0x9c5dd8a7u;
    y -= x >> 4;
    y *= 0x24225155u;
    return y ^ (y >> 16);
}
unsigned f2887(unsigned x)
{
    unsigned y = x * 0xb153c33fu + 0xc61b359fu;
    y ^= y >> 11;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x7be676edu; else y ^= 0xdfe4bab5u;
    y -= x >> 4;
    y *= 0x6244d54bu;
    return y ^ (y >> 16);
}
unsigned f2888(unsigned x)
{
    unsigned y = x * 0x0526b785u + 0x717e8b6du;
    y ^= y >> 14;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x64aac3a3u; else y ^= 0x559cd833u;
    y -= x >> 5;
    y *= 0x6819c7f1u;
    return y ^ (y >> 16);
}
unsigned f2889(unsigned x)
{
    unsigned y = x * 0x686524fbu + 0x57b11aabu;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x57caa509u; else y ^= 0xcbc0e4a1u;
    y -= x >> 7;
    y *= 0x3c5096c7u;
    return y ^ (y >> 16);
}
unsigned f2890(unsigned x)
{
    unsigned y = x * 0x93e70d21u + 0xa62086d9u;
    y ^= y >> 11;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x09c5b89fu; else y ^= 0x4fa3ef7fu;
    y -= x >> 2;
    y *= 0x56ffdb4du;
    return y ^ (y >> 16);
}
unsigned f2891(unsigned x)
{
    unsigned y = x * 0x6dd23d77u + 0x50824f77u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xa8bc47e5u; else y ^= 0xb46a444du;
    y -= x >> 3;
    y *= 0x929cbb03u;
    return y ^ (y >> 16);
}
unsigned f2892(unsigned x)
{
    unsigned y = x * 0xfbd6af7du + 0xd9c8b005u;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x48f2a85bu; else y ^= 0x0e394a8bu;
    y -= x >> 3;
    y *= 0x759d4769u;
    return y ^ (y >> 16);
}
unsigned f2893(unsigned x)
{
    unsigned y = x * 0xb0bde8b3u + 0x496e8003u;
    y ^= y >> 5;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xb45f9b81u; else y ^= 0xb31665b9u;
    y -= x >> 2;
    y *= 0xb99dddffu;
    return y ^ (y >> 16);
}
unsigned f2894(unsigned x)
{
    unsigned y = x * 0x13655a99u + 0xcd5212f1u;
    y ^= y >> 8;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x451daed7u; else y ^= 0x086cd557u;
    y -= x >> 1;
    y *= 0xd7a18845u;
    return y ^ (y >> 16);
}
unsigned f2895(unsigned x)
{
    unsigned y = x * 0x89fbc2afu + 0x3617184fu;
    y ^= y >> 7;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xed579bddu; else y ^= 0x27f294e5u;
    y -= x >> 6;
    y *= 0x39c55bbbu;
    return y ^ (y >> 16);
}
unsigned f2896(unsigned x)
{
    unsigned y = x * 0x27198a75u + 0xf7c77b9du;
    y ^= y >> 3;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xc007a813u; else y ^= 0xa8643be3u;
    y -= x >> 6;
    y *= 0x317ed9e1u;
    return y ^ (y >> 16);
}
unsigned f2897(unsigned x)
{
    unsigned y = x * 0xdf0c276bu + 0x122b445bu;
    y ^= y >> 3;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xe4a204f9u; else y ^= 0x864fddd1u;
    y -= x >> 5;
    y *= 0x263d5037u;
    return y ^ (y >> 16);
}
unsigned f2898(unsigned x)
{
    unsigned y = x * 0x3a6c7b11u + 0x2c0f7609u;
    y ^= y >> 4;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x0c82300fu; else y ^= 0xb6e6ea2fu;
    y -= x >> 1;
    y *= 0x4b06383du;
    return y ^ (y >> 16);
}
unsigned f2899(unsigned x)
{
    unsigned y = x * 0x9fd832e7u + 0xb273f027u;
    y ^= y >> 11;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xf3b352d5u; else y ^= 0x4a8f0c7du;
    y -= x >> 1;
    y *= 0xba649773u;
    return y ^ (y >> 16);
}
unsigned f2900(unsigned x)
{
    unsigned y = x * 0x5966286du + 0xe0584e35u;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x5f6ba2cbu; else y ^= 0x9eaa0c3bu;
    y -= x >> 7;
    y *= 0xcec35f59u;
    return y ^ (y >> 16);
}
unsigned f2901(unsigned x)
{
    unsigned y = x * 0xbb2dc123u + 0xa59fc7b3u;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x1b52c171u; else y ^= 0xe5ccace9u;
    y -= x >> 4;
    y *= 0x1a0acd6fu;
    return y ^ (y >> 16);
}
unsigned f2902(unsigned x)
{
    unsigned y = x * 0xf6f94e89u + 0x63441021u;
    y ^= y >> 7;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xdb6b1c47u; else y ^= 0xb35c8e07u;
    y -= x >> 7;
    y *= 0x3218cb35u;
    return y ^ (y >> 16);
}
unsigned f2903(unsigned x)
{
    unsigned y = x * 0x65fb6e1fu + 0xd0cf36ffu;
    y ^= y >> 10;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x53364ccdu; else y ^= 0x2b4d0b15u;
    y -= x >> 4;
    y *= 0xd06c4e2bu;
    return y ^ (y >> 16);
}
unsigned f2904(unsigned x)
{
    unsigned y = x * 0x141f6965u + 0x0ad487cdu;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x736c7883u; else y ^= 0x68731b93u;
    y -= x >> 6;
    y *= 0x321bb7d1u;
    return y ^ (y >> 16);
}
unsigned f2905(unsigned x)
{
    unsigned y = x * 0x514c95dbu + 0x33e06a0bu;
    y ^= y >> 15;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x465eb0e9u; else y ^= 0x8ba83301u;
    y -= x >> 2;
    y *= 0x69ee35a7u;
    return y ^ (y >> 16);
}
unsigned f2906(unsigned x)
{
    unsigned y = x * 0xabb4b501u + 0x29174139u;
    y ^= y >> 15;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x7fdc537fu; else y ^= 0x23b420dfu;
    y -= x >> 6;
    y *= 0x2130212du;
    return y ^ (y >> 16);
}
unsigned f2907(unsigned x)
{
    unsigned y = x * 0x2b055457u + 0x017b4cd7u;
    y ^= y >> 7;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x383369c5u; else y ^= 0x29b5f0adu;
    y -= x >> 6;
    y *= 0x449a5fe3u;
    return y ^ (y >> 16);
}
unsigned f2908(unsigned x)
{
    unsigned y = x * 0x9f142d5du + 0x52918865u;
    y ^= y >> 9;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xa2a4093bu; else y ^= 0x1783c9ebu;
    y -= x >> 1;
    y *= 0x0164c349u;
    return y ^ (y >> 16);
}
unsigned f2909(unsigned x)
{
    unsigned y = x * 0x855e8593u + 0xf6dd8b63u;
    y ^= y >> 13;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x8e5eb361u; else y ^= 0x9539d019u;
    y -= x >> 1;
    y *= 0x735b68dfu;
    return y ^ (y >> 16);
}
unsigned f2910(unsigned x)
{
    unsigned y = x * 0x1f738e79u + 0x426c6951u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x55e5b5b7u; else y ^= 0x50f002b7u;
    y -= x >> 6;
    y *= 0x278f1a25u;
    return y ^ (y >> 16);
}
unsigned f2911(unsigned x)
{
    unsigned y = x * 0x0121c58fu + 0x9f6691afu;
    y ^= y >> 14;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x3b6989bdu; else y ^= 0xb74f1d45u;
    y -= x >> 3;
    y *= 0x4ff8ac9bu;
    return y ^ (y >> 16);
}
unsigned f2912(unsigned x)
{
    unsigned y = x * 0x4fff5455u + 0x6860affdu;
    y ^= y >> 10;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x417834f3u; else y ^= 0xe57c7743u;
    y -= x >> 7;
    y *= 0xe32761c1u;
    return y ^ (y >> 16);
}
unsigned f2913(unsigned x)
{
    unsigned y = x * 0x56a5704bu + 0xefe38bbbu;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x0617a8d9u; else y ^= 0x3c94e431u;
    y -= x >> 1;
    y *= 0x17d24717u;
    return y ^ (y >> 16);
}
unsigned f2914(unsigned x)
{
    unsigned y = x * 0x9cb6baf1u + 0xec62e869u;
    y ^= y >> 10;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x332322efu; else y ^= 0xecae938fu;
    y -= x >> 3;
    y *= 0x66e4961du;
    return y ^ (y >> 16);
}
unsigned f2915(unsigned x)
{
    unsigned y = x * 0x9988a1c7u + 0x659b6587u;
    y ^= y >> 5;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x69838cb5u; else y ^= 0x8919f0ddu;
    y -= x >> 3;
    y *= 0xaf5d1453u;
    return y ^ (y >> 16);
}
unsigned f2916(unsigned x)
{
    unsigned y = x * 0x0207be4du + 0xb40f5e95u;
    y ^= y >> 3;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x559adbabu; else y ^= 0xb159839bu;
    y -= x >> 7;
    y *= 0xee187339u;
    return y ^ (y >> 16);
}
unsigned f2917(unsigned x)
{
    unsigned y = x * 0xd32f3603u + 0x951acb13u;
    y ^= y >> 8;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x89fa7151u; else y ^= 0x0208cf49u;
    y -= x >> 1;
    y *= 0x685eb04fu;
    return y ^ (y >> 16);
}
unsigned f2918(unsigned x)
{
    unsigned y = x * 0x412b1a69u + 0xb5d61e81u;
    y ^= y >> 5;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x023c7b27u; else y ^= 0x46aa3367u;
    y -= x >> 4;
    y *= 0xdacb7515u;
    return y ^ (y >> 16);
}
unsigned f2919(unsigned x)
{
    unsigned y = x * 0xcffdc8ffu + 0xd4c0285fu;
    y ^= y >> 5;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x7a9852adu; else y ^= 0x3913cb75u;
    y -= x >> 4;
    y *= 0x66e9770bu;
    return y ^ (y >> 16);
}
unsigned f2920(unsigned x)
{
    unsigned y = x * 0xbd404b45u + 0xa5e6f42du;
    y ^= y >> 12;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x4989dd63u; else y ^= 0x6cf34ef3u;
    y -= x >> 6;
    y *= 0x4898d7b1u;
    return y ^ (y >> 16);
}
unsigned f2921(unsigned x)
{
    unsigned y = x * 0xbb55b6bbu + 0x6f07a96bu;
    y ^= y >> 12;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xcfa3ecc9u; else y ^= 0x45a0f161u;
    y -= x >> 1;
    y *= 0x01188487u;
    return y ^ (y >> 16);
}
unsigned f2922(unsigned x)
{
    unsigned y = x * 0x7d298ce1u + 0xc8dd6b99u;
    y ^= y >> 8;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x0e659e5fu; else y ^= 0x7239423fu;
    y -= x >> 4;
    y *= 0x504a970du;
    return y ^ (y >> 16);
}
unsigned f2923(unsigned x)
{
    unsigned y = x * 0xe6511b37u + 0x88973a37u;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x39aabba5u; else y ^= 0x57b60d0du;
    y -= x >> 7;
    y *= 0x358bb4c3u;
    return y ^ (y >> 16);
}
unsigned f2924(unsigned x)
{
    unsigned y = x * 0x8e27db3du + 0x782cd0c5u;
    y ^= y >> 5;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x500f1a1bu; else y ^= 0x7a7e394bu;
    y -= x >> 3;
    y *= 0xf8356f29u;
    return y ^ (y >> 16);
}
unsigned f2925(unsigned x)
{
    unsigned y = x * 0xd53ed273u + 0xa60a86c3u;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xa55cfb41u; else y ^= 0x50a4aa79u;
    y -= x >> 4;
    y *= 0x14a3a3bfu;
    return y ^ (y >> 16);
}
unsigned f2926(unsigned x)
{
    unsigned y = x * 0xc336f259u + 0xa44c2fb1u;
    y ^= y >> 9;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xfede6c97u; else y ^= 0x5bce2017u;
    y -= x >> 6;
    y *= 0x8d54dc05u;
    return y ^ (y >> 16);
}
unsigned f2927(unsigned x)
{
    unsigned y = x * 0x6fde786fu + 0x7d7efb0fu;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x1c29a79du; else y ^= 0xed7615a5u;
    y -= x >> 3;
    y *= 0xb87dad7bu;
    return y ^ (y >> 16);
}
unsigned f2928(unsigned x)
{
    unsigned y = x * 0x8d294e35u + 0x60a2545du;
    y ^= y >> 9;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x77c071d3u; else y ^= 0xfa0aa2a3u;
    y -= x >> 6;
    y *= 0xe12719a1u;
    return y ^ (y >> 16);
}
unsigned f2929(unsigned x)
{
    unsigned y = x * 0xf05c692bu + 0x7fdfc31bu;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x619a7cb9u; else y ^= 0xcf175a91u;
    y -= x >> 5;
    y *= 0x27afedf7u;
    return y ^ (y >> 16);
}
unsigned f2930(unsigned x)
{
    unsigned y = x * 0x67842ad1u + 0x4531cac9u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x8272c5cfu; else y ^= 0xce772cefu;
    y -= x >> 1;
    y *= 0xa84923fdu;
    return y ^ (y >> 16);
}
unsigned f2931(unsigned x)
{
    unsigned y = x * 0xed0dc0a7u + 0x45f1cae7u;
    y ^= y >> 9;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x096ff695u; else y ^= 0x6c45453du;
    y -= x >> 1;
    y *= 0x3ec54133u;
    return y ^ (y >> 16);
}
unsigned f2932(unsigned x)
{
    unsigned y = x * 0x161b842du + 0x3204def5u;
    y ^= y >> 15;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x6e7fc48bu; else y ^= 0x0704eafbu;
    y -= x >> 2;
    y *= 0xf5d2b719u;
    return y ^ (y >> 16);
}
unsigned f2933(unsigned x)
{
    unsigned y = x * 0x98ec5ae3u + 0xcd1fbe73u;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x827d5131u; else y ^= 0xb93861a9u;
    y -= x >> 5;
    y *= 0x7c79432fu;
    return y ^ (y >> 16);
}
unsigned f2934(unsigned x)
{
    unsigned y = x * 0xaf6e1649u + 0xc0599ce1u;
    y ^= y >> 3;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xaafa8a07u; else y ^= 0x695ec8c7u;
    y -= x >> 5;
    y *= 0x8f724ef5u;
    return y ^ (y >> 16);
}
unsigned f2935(unsigned x)
{
    unsigned y = x * 0x16d2d3dfu + 0x300609bfu;
    y ^= y >> 6;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x5244888du; else y ^= 0x1110fbd5u;
    y -= x >> 6;
    y *= 0x4cb44febu;
    return y ^ (y >> 16);
}
unsigned f2936(unsigned x)
{
    unsigned y = x * 0x2fc15d25u + 0x6d8dd08du;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xf4faf243u; else y ^= 0xe5b57253u;
    y -= x >> 7;
    y *= 0x96492791u;
    return y ^ (y >> 16);
}
unsigned f2937(unsigned x)
{
    unsigned y = x * 0x7b78879bu + 0x46bed8cbu;
    y ^= y >> 13;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x7d5258a9u; else y ^= 0xad031fc1u;
    y -= x >> 3;
    y *= 0x2e478367u;
    return y ^ (y >> 16);
}
unsigned f2938(unsigned x)
{
    unsigned y = x * 0x10fd94c1u + 0x4bcb05f9u;
    y ^= y >> 12;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xf8d9993fu; else y ^= 0x854b539fu;
    y -= x >> 1;
    y *= 0xc0873cedu;
    return y ^ (y >> 16);
}
unsigned f2939(unsigned x)
{
    unsigned y = x * 0xda2d9217u + 0x5aee1797u;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xd85a3d85u; else y ^= 0xb542996du;
    y -= x >> 4;
    y *= 0xcf68b9a3u;
    return y ^ (y >> 16);
}
unsigned f2940(unsigned x)
{
    unsigned y = x * 0x2349b91du + 0xc4728925u;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x022bdafbu; else y ^= 0x20c098abu;
    y -= x >> 5;
    y *= 0x1fc74b09u;
    return y ^ (y >> 16);
}
unsigned f2941(unsigned x)
{
    unsigned y = x * 0x7856cf53u + 0xdb8d7223u;
    y ^= y >> 5;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xbe127321u; else y ^= 0xb7aef4d9u;
    y -= x >> 7;
    y *= 0xfcee8e9fu;
    return y ^ (y >> 16);
}
unsigned f2942(unsigned x)
{
    unsigned y = x * 0xa2678639u + 0xb8496611u;
    y ^= y >> 15;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x167fd377u; else y ^= 0x0a1f2d77u;
    y -= x >> 5;
    y *= 0x302acde5u;
    return y ^ (y >> 16);
}
unsigned f2943(unsigned x)
{
    unsigned y = x * 0x03a9db4fu + 0xbc78546fu;
    y ^= y >> 15;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x65cff57du; else y ^= 0x103f7e05u;
    y -= x >> 6;
    y *= 0x004c5e5bu;
    return y ^ (y >> 16);
}
unsigned f2944(unsigned x)
{
    unsigned y = x * 0x43cf7815u + 0x096468bdu;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x96d85eb3u; else y ^= 0x96a6be03u;
    y -= x >> 4;
    y *= 0xac360181u;
    return y ^ (y >> 16);
}
unsigned f2945(unsigned x)
{
    unsigned y = x * 0x6729120bu + 0xedb7ea7bu;
    y ^= y >> 10;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xd6e28099u; else y ^= 0x8f2f40f1u;
    y -= x >> 1;
    y *= 0xc84e44d7u;
    return y ^ (y >> 16);
}
unsigned f2946(unsigned x)
{
    unsigned y = x * 0xb98ccab1u + 0x5ad41d29u;
    y ^= y >> 11;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x43e918afu; else y ^= 0x3458b64fu;
    y -= x >> 1;
    y *= 0x616be1ddu;
    return y ^ (y >> 16);
}
unsigned f2947(unsigned x)
{
    unsigned y = x * 0x9adf8f87u + 0x168f2047u;
    y ^= y >> 5;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x34b09075u; else y ^= 0x68e9099du;
    y -= x >> 7;
    y *= 0xf8951e13u;
    return y ^ (y >> 16);
}
unsigned f2948(unsigned x)
{
    unsigned y = x * 0xe5d97a0du + 0x9210cf55u;
    y ^= y >> 14;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x41125d6bu; else y ^= 0x7744425bu;
    y -= x >> 6;
    y *= 0x01aa2af9u;
    return y ^ (y >> 16);
}
unsigned f2949(unsigned x)
{
    unsigned y = x * 0x8a5d2fc3u + 0x8046a1d3u;
    y ^= y >> 15;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xdf936111u; else y ^= 0x3bb36409u;
    y -= x >> 6;
    y *= 0xbbd2860fu;
    return y ^ (y >> 16);
}
unsigned f2950(unsigned x)
{
    unsigned y = x * 0xbb7a4229u + 0x66268b41u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x721d48e7u; else y ^= 0x4a924e27u;
    y -= x >> 6;
    y *= 0xad4558d5u;
    return y ^ (y >> 16);
}
unsigned f2951(unsigned x)
{
    unsigned y = x * 0xedf28ebfu + 0xdcb8db1fu;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xa672ee6du; else y ^= 0xb71c9c35u;
    y -= x >> 3;
    y *= 0xf4c4d8cbu;
    return y ^ (y >> 16);
}
unsigned f2952(unsigned x)
{
    unsigned y = x * 0x86da9f05u + 0x08a11cedu;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x4fb7b723u; else y ^= 0x315185b3u;
    y -= x >> 1;
    y *= 0xb1e4a771u;
    return y ^ (y >> 16);
}
unsigned f2953(unsigned x)
{
    unsigned y = x * 0xb2ad087bu + 0x549df82bu;
    y ^= y >> 7;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x0521f489u; else y ^= 0x3126be21u;
    y -= x >> 5;
    y *= 0x29f33247u;
    return y ^ (y >> 16);
}
unsigned f2954(unsigned x)
{
    unsigned y = x * 0x1be8cca1u + 0xb4381059u;
    y ^= y >> 7;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x0eb0441fu; else y ^= 0x430254ffu;
    y -= x >> 1;
    y *= 0xba1e12cdu;
    return y ^ (y >> 16);
}
unsigned f2955(unsigned x)
{
    unsigned y = x * 0x4d12b8f7u + 0x0997e4f7u;
    y ^= y >> 7;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x2b79ef65u; else y ^= 0x353395cdu;
    y -= x >> 5;
    y *= 0x48296e83u;
    return y ^ (y >> 16);
}
unsigned f2956(unsigned x)
{
    unsigned y = x * 0x24b1c6fdu + 0xad3ab185u;
    y ^= y >> 3;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xb5f24bdbu; else y ^= 0x4fe2e80bu;
    y -= x >> 2;
    y *= 0x69d256e9u;
    return y ^ (y >> 16);
}
unsigned f2957(unsigned x)
{
    unsigned y = x * 0x129e7c33u + 0xf7fe4d83u;
    y ^= y >> 15;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x49371b01u; else y ^= 0xd8b0af39u;
    y -= x >> 3;
    y *= 0x17b4297fu;
    return y ^ (y >> 16);
}
unsigned f2958(unsigned x)
{
    unsigned y = x * 0x8cbd4a19u + 0xffbc0c71u;
    y ^= y >> 8;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x7f41ea57u; else y ^= 0x58fb2ad7u;
    y -= x >> 7;
    y *= 0x2348efc5u;
    return y ^ (y >> 16);
}
unsigned f2959(unsigned x)
{
    unsigned y = x * 0x75fbee2fu + 0xe46a9dcfu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x5a94735du; else y ^= 0x61835665u;
    y -= x >> 7;
    y *= 0x005cbf3bu;
    return y ^ (y >> 16);
}
unsigned f2960(unsigned x)
{
    unsigned y = x * 0xc529d1f5u + 0x077eed1du;
    y ^= y >> 14;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x9eb7fb93u; else y ^= 0x47e8c963u;
    y -= x >> 6;
    y *= 0x710c1961u;
    return y ^ (y >> 16);
}
unsigned f2961(unsigned x)
{
    unsigned y = x * 0xc2036aebu + 0xc10401dbu;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x71a7b479u; else y ^= 0x8a349751u;
    y -= x >> 3;
    y *= 0x78254bb7u;
    return y ^ (y >> 16);
}
unsigned f2962(unsigned x)
{
    unsigned y = x * 0x5d889a91u + 0x8da1df89u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x4cfe1b8fu; else y ^= 0x926b2fafu;
    y -= x >> 3;
    y *= 0x5084cfbdu;
    return y ^ (y >> 16);
}
unsigned f2963(unsigned x)
{
    unsigned y = x * 0xaf760e67u + 0xb68b65a7u;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x387d5a55u; else y ^= 0x6fdd3dfdu;
    y -= x >> 2;
    y *= 0x38c4aaf3u;
    return y ^ (y >> 16);
}
unsigned f2964(unsigned x)
{
    unsigned y = x * 0x2d799fedu + 0x080b2fb5u;
    y ^= y >> 5;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xb04aa64bu; else y ^= 0x35af89bbu;
    y -= x >> 1;
    y *= 0x5956ced9u;
    return y ^ (y >> 16);
}
unsigned f2965(unsigned x)
{
    unsigned y = x * 0xf179b4a3u + 0xbd277533u;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x27f4a0f1u; else y ^= 0xf5d1d669u;
    y -= x >> 3;
    y *= 0x17e278efu;
    return y ^ (y >> 16);
}
unsigned f2966(unsigned x)
{
    unsigned y = x * 0x0b079e09u + 0x4694e9a1u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x001cb7c7u; else y ^= 0x355cc387u;
    y -= x >> 3;
    y *= 0x7d7c92b5u;
    return y ^ (y >> 16);
}
unsigned f2967(unsigned x)
{
    unsigned y = x * 0x94d4f99fu + 0x70f09c7fu;
    y ^= y >> 3;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0xaf5b844du; else y ^= 0x2b0eac95u;
    y -= x >> 4;
    y *= 0x1e1311abu;
    return y ^ (y >> 16);
}
unsigned f2968(unsigned x)
{
    unsigned y = x * 0xc9c410e5u + 0x99f8d94du;
    y ^= y >> 5;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xffb82c03u; else y ^= 0x8a5f8913u;
    y -= x >> 3;
    y *= 0xde235751u;
    return y ^ (y >> 16);
}
unsigned f2969(unsigned x)
{
    unsigned y = x * 0xcdeb395bu + 0x8e3d078bu;
    y ^= y >> 10;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x48cac069u; else y ^= 0xfd63cc81u;
    y -= x >> 7;
    y *= 0x38939127u;
    return y ^ (y >> 16);
}
unsigned f2970(unsigned x)
{
    unsigned y = x * 0xfea33481u + 0x407c8ab9u;
    y ^= y >> 11;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xab619effu; else y ^= 0x2d76465fu;
    y -= x >> 3;
    y *= 0xf14718adu;
    return y ^ (y >> 16);
}
unsigned f2971(unsigned x)
{
    unsigned y = x * 0x91788fd7u + 0x41aca257u;
    y ^= y >> 3;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x3641d145u; else y ^= 0x4661022du;
    y -= x >> 4;
    y *= 0xa1c5d363u;
    return y ^ (y >> 16);
}
unsigned f2972(unsigned x)
{
    unsigned y = x * 0xc49804ddu + 0xa45d49e5u;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xb45a6cbbu; else y ^= 0xa97d276bu;
    y -= x >> 5;
    y *= 0xf40e92c9u;
    return y ^ (y >> 16);
}
unsigned f2973(unsigned x)
{
    unsigned y = x * 0x140dd913u + 0x37f518e3u;
    y ^= y >> 6;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x6382f2e1u; else y ^= 0xfe01d999u;
    y -= x >> 6;
    y *= 0xdc6c745fu;
    return y ^ (y >> 16);
}
unsigned f2974(unsigned x)
{
    unsigned y = x * 0x7df03df9u + 0xb7fc22d1u;
    y ^= y >> 3;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x279cb137u; else y ^= 0x617a1837u;
    y -= x >> 2;
    y *= 0x65e741a5u;
    return y ^ (y >> 16);
}
unsigned f2975(unsigned x)
{
    unsigned y = x * 0x0c4cb10fu + 0x196dd72fu;
    y ^= y >> 5;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xa8af213du; else y ^= 0x1f199ec5u;
    y -= x >> 6;
    y *= 0xdda6d01bu;
    return y ^ (y >> 16);
}
unsigned f2976(unsigned x)
{
    unsigned y = x * 0x4e705bd5u + 0x7bc9e17du;
    y ^= y >> 14;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x5b574873u; else y ^= 0x7668c4c3u;
    y -= x >> 5;
    y *= 0x08616141u;
    return y ^ (y >> 16);
}
unsigned f2977(unsigned x)
{
    unsigned y = x * 0x53e373cbu + 0xdd5c093bu;
    y ^= y >> 6;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x69a21859u; else y ^= 0x897f5db1u;
    y -= x >> 6;
    y *= 0xc1ad0297u;
    return y ^ (y >> 16);
}
unsigned f2978(unsigned x)
{
    unsigned y = x * 0xca2f9a71u + 0x79f311e9u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xff29ce6fu; else y ^= 0xf8c6990fu;
    y -= x >> 2;
    y *= 0x9fcbed9du;
    return y ^ (y >> 16);
}
unsigned f2979(unsigned x)
{
    unsigned y = x * 0x43493d47u + 0x20fe9b07u;
    y ^= y >> 15;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x4e0e5435u; else y ^= 0xedf9e25du;
    y -= x >> 6;
    y *= 0x274be7d3u;
    return y ^ (y >> 16);
}
unsigned f2980(unsigned x)
{
    unsigned y = x * 0x1533f5cdu + 0xc3cc0015u;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xeb209f2bu; else y ^= 0xd1dec11bu;
    y -= x >> 7;
    y *= 0x7090a2b9u;
    return y ^ (y >> 16);
}
unsigned f2981(unsigned x)
{
    unsigned y = x * 0xe439e983u + 0x6e5a3893u;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x8e5910d1u; else y ^= 0x8febb8c9u;
    y -= x >> 1;
    y *= 0x0e211bcfu;
    return y ^ (y >> 16);
}
unsigned f2982(unsigned x)
{
    unsigned y = x * 0x6fce29e9u + 0xbcfcb801u;
    y ^= y >> 5;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x0970d6a7u; else y ^= 0x90d628e7u;
    y -= x >> 3;
    y *= 0x354ffc95u;
    return y ^ (y >> 16);
}
unsigned f2983(unsigned x)
{
    unsigned y = x * 0xd6f2147fu + 0x1ec54ddfu;
    y ^= y >> 10;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x11364a2du; else y ^= 0x68bf2cf5u;
    y -= x >> 5;
    y *= 0xd396fa8bu;
    return y ^ (y >> 16);
}
unsigned f2984(unsigned x)
{
    unsigned y = x * 0xebb5b2c5u + 0xc06d05adu;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x76f450e3u; else y ^= 0x07777c73u;
    y -= x >> 4;
    y *= 0x09bd3731u;
    return y ^ (y >> 16);
}
unsigned f2985(unsigned x)
{
    unsigned y = x * 0x862b1a3bu + 0x453406ebu;
    y ^= y >> 10;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x5604bc49u; else y ^= 0xf9124ae1u;
    y -= x >> 3;
    y *= 0xaaa0a007u;
    return y ^ (y >> 16);
}
unsigned f2986(unsigned x)
{
    unsigned y = x * 0xc5e4cc61u + 0x6af07519u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xb665a9dfu; else y ^= 0x62bf27bfu;
    y -= x >> 7;
    y *= 0x863a4e8du;
    return y ^ (y >> 16);
}
unsigned f2987(unsigned x)
{
    unsigned y = x * 0x05d716b7u + 0xcc444fb7u;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xe7e9e325u; else y ^= 0xd3a2de8du;
    y -= x >> 5;
    y *= 0xaa35e843u;
    return y ^ (y >> 16);
}
unsigned f2988(unsigned x)
{
    unsigned y = x * 0xa13472bdu + 0x17b25245u;
    y ^= y >> 12;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x925c3d9bu; else y ^= 0x2b2756cbu;
    y -= x >> 7;
    y *= 0x0833fea9u;
    return y ^ (y >> 16);
}
unsigned f2989(unsigned x)
{
    unsigned y = x * 0xb89ce5f3u + 0xb409d443u;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xd5adfac1u; else y ^= 0xadfa73f9u;
    y -= x >> 3;
    y *= 0x4e8f6f3fu;
    return y ^ (y >> 16);
}
unsigned f2990(unsigned x)
{
    unsigned y = x * 0x9db861d9u + 0xda61a931u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x0a082817u; else y ^= 0x58b3f597u;
    y -= x >> 5;
    y *= 0xe33dc385u;
    return y ^ (y >> 16);
}
unsigned f2991(unsigned x)
{
    unsigned y = x * 0x981423efu + 0x1b9a008fu;
    y ^= y >> 12;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x6a57ff1du; else y ^= 0x82da5725u;
    y -= x >> 4;
    y *= 0x092290fbu;
    return y ^ (y >> 16);
}
unsigned f2992(unsigned x)
{
    unsigned y = x * 0x08db15b5u + 0x031d45ddu;
    y ^= y >> 3;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x64ae4553u; else y ^= 0x66beb023u;
    y -= x >> 7;
    y *= 0xf6edd921u;
    return y ^ (y >> 16);
}
unsigned f2993(unsigned x)
{
    unsigned y = x * 0xbbc12cabu + 0x8258009bu;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x2289ac39u; else y ^= 0x12679411u;
    y -= x >> 2;
    y *= 0x3b5d6977u;
    return y ^ (y >> 16);
}
unsigned f2994(unsigned x)
{
    unsigned y = x * 0x2239ca51u + 0xf81fb449u;
    y ^= y >> 15;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x47e4314fu; else y ^= 0x1382f26fu;
    y -= x >> 3;
    y *= 0xe5793b7du;
    return y ^ (y >> 16);
}
unsigned f2995(unsigned x)
{
    unsigned y = x * 0x7ad11c27u + 0x6d00c067u;
    y ^= y >> 13;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x9a9b7e15u; else y ^= 0xcc16f6bdu;
    y -= x >> 2;
    y *= 0xb822d4b3u;
    return y ^ (y >> 16);
}
unsigned f2996(unsigned x)
{
    unsigned y = x * 0x31407badu + 0xf12b4075u;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x6c8c480bu; else y ^= 0x3769e87bu;
    y -= x >> 1;
    y *= 0xe70fa699u;
    return y ^ (y >> 16);
}
unsigned f2997(unsigned x)
{
    unsigned y = x * 0x4495ce63u + 0x5a76ebf3u;
    y ^= y >> 5;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xf178b0b1u; else y ^= 0xee590b29u;
    y -= x >> 1;
    y *= 0xa8066eafu;
    return y ^ (y >> 16);
}
unsigned f2998(unsigned x)
{
    unsigned y = x * 0xe785e5c9u + 0xe0b5f661u;
    y ^= y >> 11;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x4e91a587u; else y ^= 0xe0167e47u;
    y -= x >> 6;
    y *= 0xf5f79675u;
    return y ^ (y >> 16);
}
unsigned f2999(unsigned x)
{
    unsigned y = x * 0x0bc1df5fu + 0xb44eef3fu;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xdc3b400du; else y ^= 0x68061d55u;
    y -= x >> 3;
    y *= 0x6c48936bu;
    return y ^ (y >> 16);
}
