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
unsigned f5500(unsigned x)
{
    unsigned y = x * 0xf343651du + 0x6c28c525u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x590b66fbu; else y ^= 0x829734abu;
    y -= x >> 2;
    y *= 0xd3afb709u;
    return y ^ (y >> 16);
}
unsigned f5501(unsigned x)
{
    unsigned y = x * 0x421bdb53u + 0x161b8e23u;
    y ^= y >> 9;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xa11c5f21u; else y ^= 0xf0d070d9u;
    y -= x >> 5;
    y *= 0x6bf85a9fu;
    return y ^ (y >> 16);
}
unsigned f5502(unsigned x)
{
    unsigned y = x * 0x4742f239u + 0x4c9e6211u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x0b771f77u; else y ^= 0x78928977u;
    y -= x >> 4;
    y *= 0x8550f9e5u;
    return y ^ (y >> 16);
}
unsigned f5503(unsigned x)
{
    unsigned y = x * 0x9ebea74fu + 0xe27b306fu;
    y ^= y >> 6;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x9c0fa17du; else y ^= 0x97c3ba05u;
    y -= x >> 1;
    y *= 0x65e1ea5bu;
    return y ^ (y >> 16);
}
unsigned f5504(unsigned x)
{
    unsigned y = x * 0x34d8a415u + 0x7db424bdu;
    y ^= y >> 4;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xd0136ab3u; else y ^= 0x3a72da03u;
    y -= x >> 4;
    y *= 0x42a5ed81u;
    return y ^ (y >> 16);
}
unsigned f5505(unsigned x)
{
    unsigned y = x * 0x93399e0bu + 0x036b867bu;
    y ^= y >> 14;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x75e3ec99u; else y ^= 0x39b23cf1u;
    y -= x >> 4;
    y *= 0x32db90d7u;
    return y ^ (y >> 16);
}
unsigned f5506(unsigned x)
{
    unsigned y = x * 0xb1cfb6b1u + 0xfb3a9929u;
    y ^= y >> 6;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xb153e4afu; else y ^= 0x1cf9924fu;
    y -= x >> 6;
    y *= 0x98f18dddu;
    return y ^ (y >> 16);
}
unsigned f5507(unsigned x)
{
    unsigned y = x * 0xd957db87u + 0x1eef7c47u;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x49bfbc75u; else y ^= 0x07c6c59du;
    y -= x >> 1;
    y *= 0x94462a13u;
    return y ^ (y >> 16);
}
unsigned f5508(unsigned x)
{
    unsigned y = x * 0xd022260du + 0x7f6a0b55u;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xe858e96bu; else y ^= 0x76f5de5bu;
    y -= x >> 6;
    y *= 0xa5d196f9u;
    return y ^ (y >> 16);
}
unsigned f5509(unsigned x)
{
    unsigned y = x * 0x6a693bc3u + 0xd90fbdd3u;
    y ^= y >> 14;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x9bbc4d11u; else y ^= 0x5907e009u;
    y -= x >> 3;
    y *= 0xde93520fu;
    return y ^ (y >> 16);
}
unsigned f5510(unsigned x)
{
    unsigned y = x * 0x5e54ae29u + 0xd20e8741u;
    y ^= y >> 12;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xfaab94e7u; else y ^= 0x9250aa27u;
    y -= x >> 7;
    y *= 0x615a84d5u;
    return y ^ (y >> 16);
}
unsigned f5511(unsigned x)
{
    unsigned y = x * 0x187e5abfu + 0x5a66b71fu;
    y ^= y >> 12;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x4a819a6du; else y ^= 0x11c3d835u;
    y -= x >> 1;
    y *= 0xea4164cbu;
    return y ^ (y >> 16);
}
unsigned f5512(unsigned x)
{
    unsigned y = x * 0xf092cb05u + 0x3173d8edu;
    y ^= y >> 11;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x4eb9c323u; else y ^= 0xacd8a1b3u;
    y -= x >> 6;
    y *= 0x1cf39371u;
    return y ^ (y >> 16);
}
unsigned f5513(unsigned x)
{
    unsigned y = x * 0xb664947bu + 0x1e6c942bu;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x8da26089u; else y ^= 0xf8bcba21u;
    y -= x >> 4;
    y *= 0xbf977e47u;
    return y ^ (y >> 16);
}
unsigned f5514(unsigned x)
{
    unsigned y = x * 0xce8ab8a1u + 0xa1118c59u;
    y ^= y >> 3;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x1312101fu; else y ^= 0xb4ce30ffu;
    y -= x >> 5;
    y *= 0x72f2becdu;
    return y ^ (y >> 16);
}
unsigned f5515(unsigned x)
{
    unsigned y = x * 0x2a6204f7u + 0x358340f7u;
    y ^= y >> 7;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xbcb81b65u; else y ^= 0x061451cdu;
    y -= x >> 6;
    y *= 0x19217a83u;
    return y ^ (y >> 16);
}
unsigned f5516(unsigned x)
{
    unsigned y = x * 0x020972fdu + 0xa9f6ed85u;
    y ^= y >> 5;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x145fd7dbu; else y ^= 0x2d2f840bu;
    y -= x >> 3;
    y *= 0xa2f8c2e9u;
    return y ^ (y >> 16);
}
unsigned f5517(unsigned x)
{
    unsigned y = x * 0x87b18833u + 0xe6c26983u;
    y ^= y >> 12;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x5b3f0701u; else y ^= 0x77f82b39u;
    y -= x >> 1;
    y *= 0x98ebf57fu;
    return y ^ (y >> 16);
}
unsigned f5518(unsigned x)
{
    unsigned y = x * 0x8256b619u + 0xd8f70871u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xde273657u; else y ^= 0x65c486d7u;
    y -= x >> 5;
    y *= 0x170d1bc5u;
    return y ^ (y >> 16);
}
unsigned f5519(unsigned x)
{
    unsigned y = x * 0x0abeba2fu + 0x5d8379cfu;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xa5321f5du; else y ^= 0x390d9265u;
    y -= x >> 5;
    y *= 0x4c804b3bu;
    return y ^ (y >> 16);
}
unsigned f5520(unsigned x)
{
    unsigned y = x * 0x3850fdf5u + 0x0694a91du;
    y ^= y >> 15;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x42410793u; else y ^= 0xf2eae563u;
    y -= x >> 5;
    y *= 0x8d7a0561u;
    return y ^ (y >> 16);
}
unsigned f5521(unsigned x)
{
    unsigned y = x * 0x9421f6ebu + 0xcead9ddbu;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x98672079u; else y ^= 0xe49d9351u;
    y -= x >> 4;
    y *= 0xdba097b7u;
    return y ^ (y >> 16);
}
unsigned f5522(unsigned x)
{
    unsigned y = x * 0x57498691u + 0x34ae5b89u;
    y ^= y >> 5;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x2316e78fu; else y ^= 0x11220bafu;
    y -= x >> 7;
    y *= 0x23687bbdu;
    return y ^ (y >> 16);
}
unsigned f5523(unsigned x)
{
    unsigned y = x * 0xfe5c5a67u + 0x41c1c1a7u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x36aa8655u; else y ^= 0x7480f9fdu;
    y -= x >> 6;
    y *= 0x7dc3b6f3u;
    return y ^ (y >> 16);
}
unsigned f5524(unsigned x)
{
    unsigned y = x * 0x46a04bedu + 0x8dea6bb5u;
    y ^= y >> 3;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x1c9f324bu; else y ^= 0x605725bbu;
    y -= x >> 5;
    y *= 0x3c3c3ad9u;
    return y ^ (y >> 16);
}
unsigned f5525(unsigned x)
{
    unsigned y = x * 0x6a53c0a3u + 0xe9a69133u;
    y ^= y >> 5;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x7c9b8cf1u; else y ^= 0x64cc5269u;
    y -= x >> 5;
    y *= 0x925144efu;
    return y ^ (y >> 16);
}
unsigned f5526(unsigned x)
{
    unsigned y = x * 0x18200a09u + 0xd2e2e5a1u;
    y ^= y >> 7;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x681903c7u; else y ^= 0x22f11f87u;
    y -= x >> 5;
    y *= 0x01afbeb5u;
    return y ^ (y >> 16);
}
unsigned f5527(unsigned x)
{
    unsigned y = x * 0x5e8ec59fu + 0xb934787fu;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x4948304du; else y ^= 0xd93be895u;
    y -= x >> 1;
    y *= 0x779d9dabu;
    return y ^ (y >> 16);
}
unsigned f5528(unsigned x)
{
    unsigned y = x * 0x471a3ce5u + 0x4111954du;
    y ^= y >> 12;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x16883803u; else y ^= 0xec9ca513u;
    y -= x >> 6;
    y *= 0xf8b04351u;
    return y ^ (y >> 16);
}
unsigned f5529(unsigned x)
{
    unsigned y = x * 0x5530c55bu + 0x9f81a38bu;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x32892c69u; else y ^= 0x105fc881u;
    y -= x >> 3;
    y *= 0xfca5dd27u;
    return y ^ (y >> 16);
}
unsigned f5530(unsigned x)
{
    unsigned y = x * 0x3c432081u + 0xbf7c06b9u;
    y ^= y >> 5;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x7df16affu; else y ^= 0x6cd8225fu;
    y -= x >> 4;
    y *= 0xe6f9c4adu;
    return y ^ (y >> 16);
}
unsigned f5531(unsigned x)
{
    unsigned y = x * 0x14b5dbd7u + 0x97edfe57u;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x021dfd45u; else y ^= 0x3087be2du;
    y -= x >> 5;
    y *= 0x898bdf63u;
    return y ^ (y >> 16);
}
unsigned f5532(unsigned x)
{
    unsigned y = x * 0xd24db0ddu + 0xdd1f85e5u;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x7555f8bbu; else y ^= 0xc13fc36bu;
    y -= x >> 5;
    y *= 0x0572fec9u;
    return y ^ (y >> 16);
}
unsigned f5533(unsigned x)
{
    unsigned y = x * 0xef6ee513u + 0x79ef34e3u;
    y ^= y >> 4;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x5788dee1u; else y ^= 0x3a6f5599u;
    y -= x >> 3;
    y *= 0xdad2405fu;
    return y ^ (y >> 16);
}
unsigned f5534(unsigned x)
{
    unsigned y = x * 0xd747a9f9u + 0xed1d1ed1u;
    y ^= y >> 5;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xbb6ffd37u; else y ^= 0x7b997437u;
    y -= x >> 5;
    y *= 0x3b496da5u;
    return y ^ (y >> 16);
}
unsigned f5535(unsigned x)
{
    unsigned y = x * 0xc5bd7d0fu + 0x349cb32fu;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xaaaacd3du; else y ^= 0xada9dac5u;
    y -= x >> 6;
    y *= 0xeb585c1bu;
    return y ^ (y >> 16);
}
unsigned f5536(unsigned x)
{
    unsigned y = x * 0x46b587d5u + 0x4ca59d7du;
    y ^= y >> 13;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xa42e5473u; else y ^= 0x47a0e0c3u;
    y -= x >> 4;
    y *= 0xddcd4d41u;
    return y ^ (y >> 16);
}
unsigned f5537(unsigned x)
{
    unsigned y = x * 0x670fffcbu + 0xe1fba53bu;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xab1f8459u; else y ^= 0x2ace59b1u;
    y -= x >> 3;
    y *= 0x69164e97u;
    return y ^ (y >> 16);
}
unsigned f5538(unsigned x)
{
    unsigned y = x * 0xb86e8671u + 0x9ea58de9u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xe8f09a6fu; else y ^= 0xdc93750fu;
    y -= x >> 4;
    y *= 0x310d999du;
    return y ^ (y >> 16);
}
unsigned f5539(unsigned x)
{
    unsigned y = x * 0xad9d8947u + 0xde0af707u;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xb8598035u; else y ^= 0x1f639e5du;
    y -= x >> 7;
    y *= 0xd098f3d3u;
    return y ^ (y >> 16);
}
unsigned f5540(unsigned x)
{
    unsigned y = x * 0x4038a1cdu + 0x89313c15u;
    y ^= y >> 6;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x37832b2bu; else y ^= 0xa67c5d1bu;
    y -= x >> 4;
    y *= 0xa5340eb9u;
    return y ^ (y >> 16);
}
unsigned f5541(unsigned x)
{
    unsigned y = x * 0x70e1f583u + 0xcd8f5493u;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xee7dfcd1u; else y ^= 0x478c34c9u;
    y -= x >> 6;
    y *= 0x0b3de7cfu;
    return y ^ (y >> 16);
}
unsigned f5542(unsigned x)
{
    unsigned y = x * 0xba2495e9u + 0x40b0b401u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xdbdb22a7u; else y ^= 0x534084e7u;
    y -= x >> 4;
    y *= 0x8ca12895u;
    return y ^ (y >> 16);
}
unsigned f5543(unsigned x)
{
    unsigned y = x * 0x2ad9e07fu + 0x409f29dfu;
    y ^= y >> 4;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x0400f62du; else y ^= 0x917268f5u;
    y -= x >> 6;
    y *= 0x2c2f868bu;
    return y ^ (y >> 16);
}
unsigned f5544(unsigned x)
{
    unsigned y = x * 0x3fa9dec5u + 0xeccbc1adu;
    y ^= y >> 8;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0xa0925ce3u; else y ^= 0x2f6a9873u;
    y -= x >> 5;
    y *= 0xc6c82331u;
    return y ^ (y >> 16);
}
unsigned f5545(unsigned x)
{
    unsigned y = x * 0xebfea63bu + 0x5ceea2ebu;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xf4012849u; else y ^= 0xae7446e1u;
    y -= x >> 1;
    y *= 0xa820ec07u;
    return y ^ (y >> 16);
}
unsigned f5546(unsigned x)
{
    unsigned y = x * 0x4182b861u + 0xb315f119u;
    y ^= y >> 3;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xc22375dfu; else y ^= 0xfeb703bfu;
    y -= x >> 3;
    y *= 0x9bcafa8du;
    return y ^ (y >> 16);
}
unsigned f5547(unsigned x)
{
    unsigned y = x * 0xfa0262b7u + 0xbbdbabb7u;
    y ^= y >> 13;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x31640f25u; else y ^= 0x5e0f9a8du;
    y -= x >> 7;
    y *= 0x23c9f443u;
    return y ^ (y >> 16);
}
unsigned f5548(unsigned x)
{
    unsigned y = x * 0x82481ebdu + 0xf37a8e45u;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x90e5c99bu; else y ^= 0xbc5ff2cbu;
    y -= x >> 6;
    y *= 0xc4d66aa9u;
    return y ^ (y >> 16);
}
unsigned f5549(unsigned x)
{
    unsigned y = x * 0x354bf1f3u + 0x6839f043u;
    y ^= y >> 4;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xdeb1e6c1u; else y ^= 0x3e8deff9u;
    y -= x >> 3;
    y *= 0xb5233b3fu;
    return y ^ (y >> 16);
}
unsigned f5550(unsigned x)
{
    unsigned y = x * 0xedcdcdd9u + 0x0268a531u;
    y ^= y >> 11;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x1dc97417u; else y ^= 0x6f295197u;
    y -= x >> 7;
    y *= 0x5d3def85u;
    return y ^ (y >> 16);
}
unsigned f5551(unsigned x)
{
    unsigned y = x * 0x2132efefu + 0xa7dedc8fu;
    y ^= y >> 4;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x46b1ab1du; else y ^= 0xaf709325u;
    y -= x >> 6;
    y *= 0x33621cfbu;
    return y ^ (y >> 16);
}
unsigned f5552(unsigned x)
{
    unsigned y = x * 0x093e41b5u + 0x6cbf01ddu;
    y ^= y >> 7;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x0dd35153u; else y ^= 0xfd2ccc23u;
    y -= x >> 5;
    y *= 0x3857c521u;
    return y ^ (y >> 16);
}
unsigned f5553(unsigned x)
{
    unsigned y = x * 0x2afbb8abu + 0xfced9c9bu;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x91c51839u; else y ^= 0x119c9011u;
    y -= x >> 6;
    y *= 0xf1b4b577u;
    return y ^ (y >> 16);
}
unsigned f5554(unsigned x)
{
    unsigned y = x * 0x77f6b651u + 0x91783049u;
    y ^= y >> 6;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x7058fd4fu; else y ^= 0xab65ce6fu;
    y -= x >> 3;
    y *= 0xd818e77du;
    return y ^ (y >> 16);
}
unsigned f5555(unsigned x)
{
    unsigned y = x * 0x8b936827u + 0x8ae31c67u;
    y ^= y >> 12;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x7404aa15u; else y ^= 0x7146b2bdu;
    y -= x >> 4;
    y *= 0x00bde0b3u;
    return y ^ (y >> 16);
}
unsigned f5556(unsigned x)
{
    unsigned y = x * 0xd12327adu + 0x1d167c75u;
    y ^= y >> 15;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x33fcd40bu; else y ^= 0xb4fd847bu;
    y -= x >> 5;
    y *= 0x00711299u;
    return y ^ (y >> 16);
}
unsigned f5557(unsigned x)
{
    unsigned y = x * 0xe00bda63u + 0xcb6207f3u;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x501b9cb1u; else y ^= 0x659f8729u;
    y -= x >> 2;
    y *= 0xd2d13aafu;
    return y ^ (y >> 16);
}
unsigned f5558(unsigned x)
{
    unsigned y = x * 0xc21a51c9u + 0xb2cff261u;
    y ^= y >> 8;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x9669f187u; else y ^= 0x2656da47u;
    y -= x >> 6;
    y *= 0xa366c275u;
    return y ^ (y >> 16);
}
unsigned f5559(unsigned x)
{
    unsigned y = x * 0x54d7ab5fu + 0x3ebecb3fu;
    y ^= y >> 9;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x0ae3ec0du; else y ^= 0xb23f5955u;
    y -= x >> 1;
    y *= 0xdeef1f6bu;
    return y ^ (y >> 16);
}
unsigned f5560(unsigned x)
{
    unsigned y = x * 0x3979b0a5u + 0xcf7a5e0du;
    y ^= y >> 12;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xaad031c3u; else y ^= 0xe7da7bd3u;
    y -= x >> 3;
    y *= 0xa1f33311u;
    return y ^ (y >> 16);
}
unsigned f5561(unsigned x)
{
    unsigned y = x * 0xffc6371bu + 0x844b924bu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x8bc25429u; else y ^= 0xf6523541u;
    y -= x >> 1;
    y *= 0x9e80aae7u;
    return y ^ (y >> 16);
}
unsigned f5562(unsigned x)
{
    unsigned y = x * 0x17018041u + 0xb2374b79u;
    y ^= y >> 14;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xd32030bfu; else y ^= 0xa482d51fu;
    y -= x >> 6;
    y *= 0x9d9e606du;
    return y ^ (y >> 16);
}
unsigned f5563(unsigned x)
{
    unsigned y = x * 0xc4bf9997u + 0x06644917u;
    y ^= y >> 15;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xa5c25105u; else y ^= 0x7583e6edu;
    y -= x >> 4;
    y *= 0x01d3b923u;
    return y ^ (y >> 16);
}
unsigned f5564(unsigned x)
{
    unsigned y = x * 0x9c30bc9du + 0xd6e006a5u;
    y ^= y >> 14;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xc8074a7bu; else y ^= 0xf828122bu;
    y -= x >> 7;
    y *= 0xd6db0689u;
    return y ^ (y >> 16);
}
unsigned f5565(unsigned x)
{
    unsigned y = x * 0xe140aed3u + 0x263a9ba3u;
    y ^= y >> 14;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xe5721ea1u; else y ^= 0xc6abfa59u;
    y -= x >> 2;
    y *= 0x3756e61fu;
    return y ^ (y >> 16);
}
unsigned f5566(unsigned x)
{
    unsigned y = x * 0x99a121b9u + 0x4e319b91u;
    y ^= y >> 13;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x8bab9af7u; else y ^= 0x118c1ef7u;
    y -= x >> 7;
    y *= 0xd422a165u;
    return y ^ (y >> 16);
}
unsigned f5567(unsigned x)
{
    unsigned y = x * 0xfa9712cfu + 0x9361f5efu;
    y ^= y >> 13;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x7f7eb8fdu; else y ^= 0xf439bb85u;
    y -= x >> 7;
    y *= 0x61958ddbu;
    return y ^ (y >> 16);
}
unsigned f5568(unsigned x)
{
    unsigned y = x * 0x15232b95u + 0xffb8d63du;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x6327fe33u; else y ^= 0xb426a783u;
    y -= x >> 2;
    y *= 0x4dd16d01u;
    return y ^ (y >> 16);
}
unsigned f5569(unsigned x)
{
    unsigned y = x * 0x4add218bu + 0x3b1b83fbu;
    y ^= y >> 13;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x5c0fdc19u; else y ^= 0x5a603671u;
    y -= x >> 3;
    y *= 0x97f3cc57u;
    return y ^ (y >> 16);
}
unsigned f5570(unsigned x)
{
    unsigned y = x * 0xe49a1631u + 0xa17e42a9u;
    y ^= y >> 6;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xb2c8102fu; else y ^= 0x45b117cfu;
    y -= x >> 5;
    y *= 0x9ac2655du;
    return y ^ (y >> 16);
}
unsigned f5571(unsigned x)
{
    unsigned y = x * 0x48b5f707u + 0xfb6231c7u;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xfae403f5u; else y ^= 0x4f02371du;
    y -= x >> 3;
    y *= 0x4e2a7d93u;
    return y ^ (y >> 16);
}
unsigned f5572(unsigned x)
{
    unsigned y = x * 0x7997dd8du + 0xf1722cd5u;
    y ^= y >> 11;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x59042cebu; else y ^= 0x53729bdbu;
    y -= x >> 5;
    y *= 0x99ab4679u;
    return y ^ (y >> 16);
}
unsigned f5573(unsigned x)
{
    unsigned y = x * 0xe5c96f43u + 0x05b6ab53u;
    y ^= y >> 3;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xac2c6c91u; else y ^= 0x5f5e4989u;
    y -= x >> 7;
    y *= 0xfe833d8fu;
    return y ^ (y >> 16);
}
unsigned f5574(unsigned x)
{
    unsigned y = x * 0xd9b93da9u + 0x7c98a0c1u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xe43d7067u; else y ^= 0xbb4c1fa7u;
    y -= x >> 3;
    y *= 0xd3388c55u;
    return y ^ (y >> 16);
}
unsigned f5575(unsigned x)
{
    unsigned y = x * 0x4000263fu + 0x9dab5c9fu;
    y ^= y >> 6;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x5a2911edu; else y ^= 0xaf7ab9b5u;
    y -= x >> 1;
    y *= 0xb2d4684bu;
    return y ^ (y >> 16);
}
unsigned f5576(unsigned x)
{
    unsigned y = x * 0x7fc1b285u + 0xfff56a6du;
    y ^= y >> 4;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xbf39b6a3u; else y ^= 0x64844f33u;
    y -= x >> 7;
    y *= 0x50e972f1u;
    return y ^ (y >> 16);
}
unsigned f5577(unsigned x)
{
    unsigned y = x * 0x617f77fbu + 0x9f3071abu;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0xdf84b009u; else y ^= 0xc75193a1u;
    y -= x >> 4;
    y *= 0xc83d19c7u;
    return y ^ (y >> 16);
}
unsigned f5578(unsigned x)
{
    unsigned y = x * 0xa1777821u + 0x2f3815d9u;
    y ^= y >> 8;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x305f9b9fu; else y ^= 0x3453967fu;
    y -= x >> 2;
    y *= 0x64abf64du;
    return y ^ (y >> 16);
}
unsigned f5579(unsigned x)
{
    unsigned y = x * 0x6b658077u + 0xf89fd677u;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xa670c2e5u; else y ^= 0xd9bca34du;
    y -= x >> 4;
    y *= 0x09a12e03u;
    return y ^ (y >> 16);
}
unsigned f5580(unsigned x)
{
    unsigned y = x * 0x163f8a7du + 0x6d27ef05u;
    y ^= y >> 4;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xc7b27b5bu; else y ^= 0xaa30218bu;
    y -= x >> 2;
    y *= 0x5d38d269u;
    return y ^ (y >> 16);
}
unsigned f5581(unsigned x)
{
    unsigned y = x * 0x47451bb3u + 0x04893703u;
    y ^= y >> 9;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x0c818681u; else y ^= 0x512174b9u;
    y -= x >> 2;
    y *= 0xfce540ffu;
    return y ^ (y >> 16);
}
unsigned f5582(unsigned x)
{
    unsigned y = x * 0xda79a599u + 0xc1d001f1u;
    y ^= y >> 10;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x978e71d7u; else y ^= 0x4fd9dc57u;
    y -= x >> 7;
    y *= 0xe32f8345u;
    return y ^ (y >> 16);
}
unsigned f5583(unsigned x)
{
    unsigned y = x * 0xbb61e5afu + 0x6f3dff4fu;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xc749f6ddu; else y ^= 0x2ddd53e5u;
    y -= x >> 7;
    y *= 0xfeeaaebbu;
    return y ^ (y >> 16);
}
unsigned f5584(unsigned x)
{
    unsigned y = x * 0xeb9c4575u + 0x1a6b1a9du;
    y ^= y >> 12;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x54245b13u; else y ^= 0xe92672e3u;
    y -= x >> 5;
    y *= 0x7af244e1u;
    return y ^ (y >> 16);
}
unsigned f5585(unsigned x)
{
    unsigned y = x * 0x7dac3a6bu + 0x141d5b5bu;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x45b7cff9u; else y ^= 0x82714cd1u;
    y -= x >> 6;
    y *= 0x8a4b9337u;
    return y ^ (y >> 16);
}
unsigned f5586(unsigned x)
{
    unsigned y = x * 0xf910a611u + 0x9f0fc509u;
    y ^= y >> 4;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x35b5d30fu; else y ^= 0x0f8d512fu;
    y -= x >> 2;
    y *= 0x6742133du;
    return y ^ (y >> 16);
}
unsigned f5587(unsigned x)
{
    unsigned y = x * 0xa17d35e7u + 0xfea03727u;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xca2f8dd5u; else y ^= 0x196e2b7du;
    y -= x >> 3;
    y *= 0xc4d6ca73u;
    return y ^ (y >> 16);
}
unsigned f5588(unsigned x)
{
    unsigned y = x * 0x25cec36du + 0xaa1c4d35u;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x399135cbu; else y ^= 0xa573a33bu;
    y -= x >> 1;
    y *= 0xe89aaa59u;
    return y ^ (y >> 16);
}
unsigned f5589(unsigned x)
{
    unsigned y = x * 0x7c12b423u + 0x7b253eb3u;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xb9686c71u; else y ^= 0x11207be9u;
    y -= x >> 4;
    y *= 0x2fcbf06fu;
    return y ^ (y >> 16);
}
unsigned f5590(unsigned x)
{
    unsigned y = x * 0xd6b95989u + 0xad62bf21u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x1dcd9f47u; else y ^= 0x4d385507u;
    y -= x >> 7;
    y *= 0x954e8635u;
    return y ^ (y >> 16);
}
unsigned f5591(unsigned x)
{
    unsigned y = x * 0xdbcb511fu + 0xe37cddffu;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x5a0867cdu; else y ^= 0xf8fc8a15u;
    y -= x >> 5;
    y *= 0x16d7612bu;
    return y ^ (y >> 16);
}
unsigned f5592(unsigned x)
{
    unsigned y = x * 0x49b9e465u + 0x1114e6cdu;
    y ^= y >> 12;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x33c6eb83u; else y ^= 0xd0001293u;
    y -= x >> 4;
    y *= 0x4662e2d1u;
    return y ^ (y >> 16);
}
unsigned f5593(unsigned x)
{
    unsigned y = x * 0x2e2268dbu + 0x9335410bu;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x01003be9u; else y ^= 0xbcca6201u;
    y -= x >> 4;
    y *= 0x19ce38a7u;
    return y ^ (y >> 16);
}
unsigned f5594(unsigned x)
{
    unsigned y = x * 0x719ca001u + 0xd8705039u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xe559b67fu; else y ^= 0x204147dfu;
    y -= x >> 6;
    y *= 0xd52bbc2du;
    return y ^ (y >> 16);
}
unsigned f5595(unsigned x)
{
    unsigned y = x * 0xf06c1757u + 0x2fa653d7u;
    y ^= y >> 12;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x66a764c5u; else y ^= 0x6991cfadu;
    y -= x >> 6;
    y *= 0xed2a52e3u;
    return y ^ (y >> 16);
}
unsigned f5596(unsigned x)
{
    unsigned y = x * 0x52ac885du + 0x982a4765u;
    y ^= y >> 15;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x88df5c3bu; else y ^= 0x641020ebu;
    y -= x >> 5;
    y *= 0xa5a7ce49u;
    return y ^ (y >> 16);
}
unsigned f5597(unsigned x)
{
    unsigned y = x * 0x87513893u + 0x2fbdc263u;
    y ^= y >> 8;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xa0981e61u; else y ^= 0x98465f19u;
    y -= x >> 3;
    y *= 0x2d464bdfu;
    return y ^ (y >> 16);
}
unsigned f5598(unsigned x)
{
    unsigned y = x * 0xdc0f5979u + 0x0a9bd851u;
    y ^= y >> 15;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xdfe9f8b7u; else y ^= 0x332a89b7u;
    y -= x >> 7;
    y *= 0xb99c9525u;
    return y ^ (y >> 16);
}
unsigned f5599(unsigned x)
{
    unsigned y = x * 0x590b688fu + 0x4f8af8afu;
    y ^= y >> 6;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xfc4b64bdu; else y ^= 0x0a335c45u;
    y -= x >> 7;
    y *= 0xe0597f9bu;
    return y ^ (y >> 16);
}
unsigned f5600(unsigned x)
{
    unsigned y = x * 0xf9e18f55u + 0x4dadcefdu;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x5cc067f3u; else y ^= 0xf4c42e43u;
    y -= x >> 3;
    y *= 0xc8724cc1u;
    return y ^ (y >> 16);
}
unsigned f5601(unsigned x)
{
    unsigned y = x * 0xc661034bu + 0x5b8b22bbu;
    y ^= y >> 11;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xb674f3d9u; else y ^= 0xc327d331u;
    y -= x >> 4;
    y *= 0x03340a17u;
    return y ^ (y >> 16);
}
unsigned f5602(unsigned x)
{
    unsigned y = x * 0x5c1265f1u + 0x9684b769u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x0a9a45efu; else y ^= 0x09127a8fu;
    y -= x >> 2;
    y *= 0x97cff11du;
    return y ^ (y >> 16);
}
unsigned f5603(unsigned x)
{
    unsigned y = x * 0x5e6124c7u + 0x7fb52c87u;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x4b1f47b5u; else y ^= 0xad628fddu;
    y -= x >> 7;
    y *= 0x3cbac753u;
    return y ^ (y >> 16);
}
unsigned f5604(unsigned x)
{
    unsigned y = x * 0x2dffd94du + 0xe6ecdd95u;
    y ^= y >> 9;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xb49beeabu; else y ^= 0x2a989a9bu;
    y -= x >> 3;
    y *= 0x90f73e39u;
    return y ^ (y >> 16);
}
unsigned f5605(unsigned x)
{
    unsigned y = x * 0x68dfa903u + 0x0645c213u;
    y ^= y >> 3;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xda879c51u; else y ^= 0x933e1e49u;
    y -= x >> 6;
    y *= 0x9423534fu;
    return y ^ (y >> 16);
}
unsigned f5606(unsigned x)
{
    unsigned y = x * 0xbad2a569u + 0x10864d81u;
    y ^= y >> 6;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xa7927e27u; else y ^= 0x33337a67u;
    y -= x >> 3;
    y *= 0x4ee0b015u;
    return y ^ (y >> 16);
}
unsigned f5607(unsigned x)
{
    unsigned y = x * 0xa3b12bffu + 0x324b4f5fu;
    y ^= y >> 8;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xdeb9edadu; else y ^= 0xfa9cca75u;
    y -= x >> 6;
    y *= 0xc5f00a0bu;
    return y ^ (y >> 16);
}
unsigned f5608(unsigned x)
{
    unsigned y = x * 0xba9a4645u + 0x11b0d32du;
    y ^= y >> 11;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x2a6fd063u; else y ^= 0x30e5c5f3u;
    y -= x >> 7;
    y *= 0xa11782b1u;
    return y ^ (y >> 16);
}
unsigned f5609(unsigned x)
{
    unsigned y = x * 0xcea709bbu + 0xa1f2006bu;
    y ^= y >> 9;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x2decf7c9u; else y ^= 0x2e14a061u;
    y -= x >> 6;
    y *= 0x93ac0787u;
    return y ^ (y >> 16);
}
unsigned f5610(unsigned x)
{
    unsigned y = x * 0xc428f7e1u + 0x9837fa99u;
    y ^= y >> 9;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x8986815fu; else y ^= 0x7663e93fu;
    y -= x >> 4;
    y *= 0x3f55b20du;
    return y ^ (y >> 16);
}
unsigned f5611(unsigned x)
{
    unsigned y = x * 0x624b5e37u + 0x648fc137u;
    y ^= y >> 6;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x059e36a5u; else y ^= 0x7fdb6c0du;
    y -= x >> 7;
    y *= 0x2a6727c3u;
    return y ^ (y >> 16);
}
unsigned f5612(unsigned x)
{
    unsigned y = x * 0x1fafb63du + 0x35bf0fc5u;
    y ^= y >> 13;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x5085ed1bu; else y ^= 0x1360104bu;
    y -= x >> 4;
    y *= 0x29dffa29u;
    return y ^ (y >> 16);
}
unsigned f5613(unsigned x)
{
    unsigned y = x * 0x8d5d0573u + 0xb0703dc3u;
    y ^= y >> 3;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x9a6de641u; else y ^= 0x9272b979u;
    y -= x >> 1;
    y *= 0x7bf206bfu;
    return y ^ (y >> 16);
}
unsigned f5614(unsigned x)
{
    unsigned y = x * 0xf61a3d59u + 0x91ed1eb1u;
    y ^= y >> 15;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x0f362f97u; else y ^= 0xe0962717u;
    y -= x >> 3;
    y *= 0x72a1d705u;
    return y ^ (y >> 16);
}
unsigned f5615(unsigned x)
{
    unsigned y = x * 0x550b9b6fu + 0xe460e20fu;
    y ^= y >> 6;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x68bb029du; else y ^= 0x3313d4a5u;
    y -= x >> 2;
    y *= 0x26da007bu;
    return y ^ (y >> 16);
}
unsigned f5616(unsigned x)
{
    unsigned y = x * 0x992b0935u + 0xa658f35du;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xc4f424d3u; else y ^= 0x0b97d9a3u;
    y -= x >> 1;
    y *= 0xeb0984a1u;
    return y ^ (y >> 16);
}
unsigned f5617(unsigned x)
{
    unsigned y = x * 0x73f37c2bu + 0x40fcda1bu;
    y ^= y >> 6;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x41ff47b9u; else y ^= 0x11dbc991u;
    y -= x >> 3;
    y *= 0x492530f7u;
    return y ^ (y >> 16);
}
unsigned f5618(unsigned x)
{
    unsigned y = x * 0x605755d1u + 0xd03519c9u;
    y ^= y >> 8;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0xceed68cfu; else y ^= 0xce5893efu;
    y -= x >> 1;
    y *= 0xf2a3fefdu;
    return y ^ (y >> 16);
}
unsigned f5619(unsigned x)
{
    unsigned y = x * 0x53d9c3a7u + 0x85b911e7u;
    y ^= y >> 5;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xd2eb3195u; else y ^= 0x63b7643du;
    y -= x >> 6;
    y *= 0x59ce7433u;
    return y ^ (y >> 16);
}
unsigned f5620(unsigned x)
{
    unsigned y = x * 0x56631f2du + 0x43bbddf5u;
    y ^= y >> 11;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xf51c578bu; else y ^= 0xbe7981fbu;
    y -= x >> 6;
    y *= 0x62790219u;
    return y ^ (y >> 16);
}
unsigned f5621(unsigned x)
{
    unsigned y = x * 0x3e284de3u + 0x5db03573u;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x1e41fc31u; else y ^= 0x3a0f30a9u;
    y -= x >> 3;
    y *= 0xe501662fu;
    return y ^ (y >> 16);
}
unsigned f5622(unsigned x)
{
    unsigned y = x * 0xb3bd2149u + 0x2d5b4be1u;
    y ^= y >> 9;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xf2040d07u; else y ^= 0xe0558fc7u;
    y -= x >> 4;
    y *= 0x512709f5u;
    return y ^ (y >> 16);
}
unsigned f5623(unsigned x)
{
    unsigned y = x * 0x9f29b6dfu + 0x482eb0bfu;
    y ^= y >> 6;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x2875a38du; else y ^= 0x1c337ad5u;
    y -= x >> 2;
    y *= 0xc71662ebu;
    return y ^ (y >> 16);
}
unsigned f5624(unsigned x)
{
    unsigned y = x * 0xe19ad825u + 0x8ca12f8du;
    y ^= y >> 14;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x912c6543u; else y ^= 0x69cd6953u;
    y -= x >> 5;
    y *= 0x2bbf5291u;
    return y ^ (y >> 16);
}
unsigned f5625(unsigned x)
{
    unsigned y = x * 0xf8055a9bu + 0x68feafcbu;
    y ^= y >> 11;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xd002e3a9u; else y ^= 0x2e884ec1u;
    y -= x >> 5;
    y *= 0x424e8667u;
    return y ^ (y >> 16);
}
unsigned f5626(unsigned x)
{
    unsigned y = x * 0x81d47fc1u + 0x94e714f9u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x405dfc3fu; else y ^= 0xe0d37a9fu;
    y -= x >> 3;
    y *= 0x5f61d7edu;
    return y ^ (y >> 16);
}
unsigned f5627(unsigned x)
{
    unsigned y = x * 0xdb7b5517u + 0x6c741e97u;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x8e8d3885u; else y ^= 0xf371786du;
    y -= x >> 2;
    y *= 0x0b4faca3u;
    return y ^ (y >> 16);
}
unsigned f5628(unsigned x)
{
    unsigned y = x * 0xb781141du + 0x1fbe4825u;
    y ^= y >> 9;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xaf9e2dfbu; else y ^= 0x01b7efabu;
    y -= x >> 2;
    y *= 0x8f995609u;
    return y ^ (y >> 16);
}
unsigned f5629(unsigned x)
{
    unsigned y = x * 0x11608253u + 0x6b38a923u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x9ebade21u; else y ^= 0x71fe83d9u;
    y -= x >> 3;
    y *= 0x2860719fu;
    return y ^ (y >> 16);
}
unsigned f5630(unsigned x)
{
    unsigned y = x * 0xac525139u + 0x7d1bd511u;
    y ^= y >> 7;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xdbeb1677u; else y ^= 0x9934b477u;
    y -= x >> 2;
    y *= 0x157748e5u;
    return y ^ (y >> 16);
}
unsigned f5631(unsigned x)
{
    unsigned y = x * 0xbcda7e4fu + 0x79d7bb6fu;
    y ^= y >> 8;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xc2d0d07du; else y ^= 0x4e56bd05u;
    y -= x >> 5;
    y *= 0x3f64315bu;
    return y ^ (y >> 16);
}
unsigned f5632(unsigned x)
{
    unsigned y = x * 0x0eb0b315u + 0xad4487bdu;
    y ^= y >> 6;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xa0b791b3u; else y ^= 0x3e397503u;
    y -= x >> 4;
    y *= 0x436fec81u;
    return y ^ (y >> 16);
}
unsigned f5633(unsigned x)
{
    unsigned y = x * 0x215ba50bu + 0x500a817bu;
    y ^= y >> 9;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xa80ecb99u; else y ^= 0x1fe52ff1u;
    y -= x >> 6;
    y *= 0xae9707d7u;
    return y ^ (y >> 16);
}
unsigned f5634(unsigned x)
{
    unsigned y = x * 0x049775b1u + 0xd078ec29u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xac273bafu; else y ^= 0x97779d4fu;
    y -= x >> 4;
    y *= 0xa9f63cddu;
    return y ^ (y >> 16);
}
unsigned f5635(unsigned x)
{
    unsigned y = x * 0x625f1287u + 0x33c3e747u;
    y ^= y >> 4;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xa2cb4b75u; else y ^= 0x1144a89du;
    y -= x >> 2;
    y *= 0x8c09d113u;
    return y ^ (y >> 16);
}
unsigned f5636(unsigned x)
{
    unsigned y = x * 0xcf30950du + 0x58614e55u;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x720a706bu; else y ^= 0x98ae595bu;
    y -= x >> 5;
    y *= 0x58d7f5f9u;
    return y ^ (y >> 16);
}
unsigned f5637(unsigned x)
{
    unsigned y = x * 0x59e4a2c3u + 0x13fc98d3u;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x3f4f8c11u; else y ^= 0x95ebb309u;
    y -= x >> 2;
    y *= 0x67de290fu;
    return y ^ (y >> 16);
}
unsigned f5638(unsigned x)
{
    unsigned y = x * 0x1b30cd29u + 0x4739ba41u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x799a4be7u; else y ^= 0xe3b69527u;
    y -= x >> 5;
    y *= 0xd95993d5u;
    return y ^ (y >> 16);
}
unsigned f5639(unsigned x)
{
    unsigned y = x * 0x61acf1bfu + 0x7f3f021fu;
    y ^= y >> 5;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xe373896du; else y ^= 0xc1989b35u;
    y -= x >> 4;
    y *= 0x6d426bcbu;
    return y ^ (y >> 16);
}
unsigned f5640(unsigned x)
{
    unsigned y = x * 0xb9f39a05u + 0x88bdfbedu;
    y ^= y >> 12;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x21f4aa23u; else y ^= 0x394efcb3u;
    y -= x >> 2;
    y *= 0x5d125271u;
    return y ^ (y >> 16);
}
unsigned f5641(unsigned x)
{
    unsigned y = x * 0xab355b7bu + 0xe1f34f2bu;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x7cf9ff89u; else y ^= 0x8d7d6d21u;
    y -= x >> 5;
    y *= 0x3e2db547u;
    return y ^ (y >> 16);
}
unsigned f5642(unsigned x)
{
    unsigned y = x * 0x3f5737a1u + 0x30d59f59u;
    y ^= y >> 14;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0xb958271fu; else y ^= 0xa5a7fbffu;
    y -= x >> 4;
    y *= 0x5d882dcdu;
    return y ^ (y >> 16);
}
unsigned f5643(unsigned x)
{
    unsigned y = x * 0x8273fbf7u + 0x386b6bf7u;
    y ^= y >> 12;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xf8ac6a65u; else y ^= 0x172bf4cdu;
    y -= x >> 1;
    y *= 0xa5dbe183u;
    return y ^ (y >> 16);
}
unsigned f5644(unsigned x)
{
    unsigned y = x * 0xc058a1fdu + 0x2bfff085u;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x83201edbu; else y ^= 0xd4afbf0bu;
    y -= x >> 6;
    y *= 0xa88be1e9u;
    return y ^ (y >> 16);
}
unsigned f5645(unsigned x)
{
    unsigned y = x * 0x9753af33u + 0x20af0483u;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xfe370601u; else y ^= 0xa541be39u;
    y -= x >> 4;
    y *= 0xfe098c7fu;
    return y ^ (y >> 16);
}
unsigned f5646(unsigned x)
{
    unsigned y = x * 0xae6f9519u + 0xad7ffb71u;
    y ^= y >> 8;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x0880ad57u; else y ^= 0xba1e31d7u;
    y -= x >> 1;
    y *= 0x9554eac5u;
    return y ^ (y >> 16);
}
unsigned f5647(unsigned x)
{
    unsigned y = x * 0x29f0112fu + 0xf80784cfu;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x2cc4ce5du; else y ^= 0xfdd41565u;
    y -= x >> 4;
    y *= 0xe2f0123bu;
    return y ^ (y >> 16);
}
unsigned f5648(unsigned x)
{
    unsigned y = x * 0x8baa8cf5u + 0x67488c1du;
    y ^= y >> 12;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xd002ae93u; else y ^= 0x79410063u;
    y -= x >> 5;
    y *= 0xde5d8461u;
    return y ^ (y >> 16);
}
unsigned f5649(unsigned x)
{
    unsigned y = x * 0xb5917debu + 0x704c18dbu;
    y ^= y >> 11;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xd45b7f79u; else y ^= 0x5a9c0651u;
    y -= x >> 4;
    y *= 0x92018eb7u;
    return y ^ (y >> 16);
}
unsigned f5650(unsigned x)
{
    unsigned y = x * 0xf38ac591u + 0x57a82e89u;
    y ^= y >> 15;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x57bfbe8fu; else y ^= 0x388796afu;
    y -= x >> 4;
    y *= 0x5bfeaabdu;
    return y ^ (y >> 16);
}
unsigned f5651(unsigned x)
{
    unsigned y = x * 0x76691167u + 0xc8edaca7u;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xe7f79555u; else y ^= 0x06e25cfdu;
    y -= x >> 3;
    y *= 0x0f64ddf3u;
    return y ^ (y >> 16);
}
unsigned f5652(unsigned x)
{
    unsigned y = x * 0x34a03aedu + 0xb8b52eb5u;
    y ^= y >> 3;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xee5e394bu; else y ^= 0x4ccf20bbu;
    y -= x >> 1;
    y *= 0x9bcc19d9u;
    return y ^ (y >> 16);
}
unsigned f5653(unsigned x)
{
    unsigned y = x * 0xe60ca7a3u + 0x97c2ec33u;
    y ^= y >> 12;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xa4684bf1u; else y ^= 0x732ba569u;
    y -= x >> 5;
    y *= 0xee319befu;
    return y ^ (y >> 16);
}
unsigned f5654(unsigned x)
{
    unsigned y = x * 0x76e5a909u + 0x5d7998a1u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xc6cd3ac7u; else y ^= 0xe86e8a87u;
    y -= x >> 6;
    y *= 0x10b04db5u;
    return y ^ (y >> 16);
}
unsigned f5655(unsigned x)
{
    unsigned y = x * 0x0ab2dc9fu + 0xcd94437fu;
    y ^= y >> 4;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x27eb9f4du; else y ^= 0x4aa42b95u;
    y -= x >> 2;
    y *= 0x576c24abu;
    return y ^ (y >> 16);
}
unsigned f5656(unsigned x)
{
    unsigned y = x * 0x2adc8be5u + 0x88df384du;
    y ^= y >> 8;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x62c09f03u; else y ^= 0x3a028013u;
    y -= x >> 1;
    y *= 0x57c88251u;
    return y ^ (y >> 16);
}
unsigned f5657(unsigned x)
{
    unsigned y = x * 0x352f0c5bu + 0x6267de8bu;
    y ^= y >> 6;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xf68a4b69u; else y ^= 0xd64bfb81u;
    y -= x >> 1;
    y *= 0xabc19427u;
    return y ^ (y >> 16);
}
unsigned f5658(unsigned x)
{
    unsigned y = x * 0x3d691f81u + 0x0a5b99b9u;
    y ^= y >> 4;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x2fed01ffu; else y ^= 0xa6f96d5fu;
    y -= x >> 5;
    y *= 0xce00b3adu;
    return y ^ (y >> 16);
}
unsigned f5659(unsigned x)
{
    unsigned y = x * 0x89ad52d7u + 0xd58da957u;
    y ^= y >> 7;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x2733cc45u; else y ^= 0xb9e2e12du;
    y -= x >> 2;
    y *= 0xdc03c663u;
    return y ^ (y >> 16);
}
unsigned f5660(unsigned x)
{
    unsigned y = x * 0x4c6e5fddu + 0x2c5c08e5u;
    y ^= y >> 4;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xf403bfbbu; else y ^= 0x8ddf7e6bu;
    y -= x >> 4;
    y *= 0x726f9dc9u;
    return y ^ (y >> 16);
}
unsigned f5661(unsigned x)
{
    unsigned y = x * 0x6f2e8c13u + 0x6d6b4fe3u;
    y ^= y >> 10;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xb59a5de1u; else y ^= 0xd6946899u;
    y -= x >> 1;
    y *= 0x5465575fu;
    return y ^ (y >> 16);
}
unsigned f5662(unsigned x)
{
    unsigned y = x * 0xd82a08f9u + 0xc07191d1u;
    y ^= y >> 3;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x636ef437u; else y ^= 0xbc6a9f37u;
    y -= x >> 3;
    y *= 0xd172bca5u;
    return y ^ (y >> 16);
}
unsigned f5663(unsigned x)
{
    unsigned y = x * 0xc1c4540fu + 0xe3083e2fu;
    y ^= y >> 12;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x34cefc3du; else y ^= 0xdf63ddc5u;
    y -= x >> 2;
    y *= 0x1675a31bu;
    return y ^ (y >> 16);
}
unsigned f5664(unsigned x)
{
    unsigned y = x * 0x2d5096d5u + 0x553d007du;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xfecd7b73u; else y ^= 0x85467bc3u;
    y -= x >> 4;
    y *= 0x748a4c41u;
    return y ^ (y >> 16);
}
unsigned f5665(unsigned x)
{
    unsigned y = x * 0x638d06cbu + 0xe559a03bu;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xde9d6359u; else y ^= 0xeb584cb1u;
    y -= x >> 1;
    y *= 0x5ddcc597u;
    return y ^ (y >> 16);
}
unsigned f5666(unsigned x)
{
    unsigned y = x * 0x83e94571u + 0x621ae0e9u;
    y ^= y >> 14;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x132ef16fu; else y ^= 0x21a0800fu;
    y -= x >> 3;
    y *= 0x12f5489du;
    return y ^ (y >> 16);
}
unsigned f5667(unsigned x)
{
    unsigned y = x * 0x886fc047u + 0xa04e6207u;
    y ^= y >> 5;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xbba80f35u; else y ^= 0x1168815du;
    y -= x >> 4;
    y *= 0xebd79ad3u;
    return y ^ (y >> 16);
}
unsigned f5668(unsigned x)
{
    unsigned y = x * 0x8eea10cdu + 0xf48f7f15u;
    y ^= y >> 6;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x790fb22bu; else y ^= 0xca73d81bu;
    y -= x >> 1;
    y *= 0x7f0d6db9u;
    return y ^ (y >> 16);
}
unsigned f5669(unsigned x)
{
    unsigned y = x * 0xd8985c83u + 0x339b2f93u;
    y ^= y >> 15;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x60443bd1u; else y ^= 0xda2707c9u;
    y -= x >> 7;
    y *= 0xd573becfu;
    return y ^ (y >> 16);
}
unsigned f5670(unsigned x)
{
    unsigned y = x * 0x7893b4e9u + 0x2b72e701u;
    y ^= y >> 11;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x6e14d9a7u; else y ^= 0xb5956fe7u;
    y -= x >> 6;
    y *= 0x0c633795u;
    return y ^ (y >> 16);
}
unsigned f5671(unsigned x)
{
    unsigned y = x * 0x45b3777fu + 0xc54674dfu;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x7a15e52du; else y ^= 0x132e2bf5u;
    y -= x >> 6;
    y *= 0x708b8d8bu;
    return y ^ (y >> 16);
}
unsigned f5672(unsigned x)
{
    unsigned y = x * 0x078dadc5u + 0x8bdce4adu;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xa58843e3u; else y ^= 0xe27ff373u;
    y -= x >> 7;
    y *= 0xea99e231u;
    return y ^ (y >> 16);
}
unsigned f5673(unsigned x)
{
    unsigned y = x * 0x2eea6d3bu + 0x9bf45debu;
    y ^= y >> 13;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x2a6bc749u; else y ^= 0x504bf9e1u;
    y -= x >> 2;
    y *= 0xbb822307u;
    return y ^ (y >> 16);
}
unsigned f5674(unsigned x)
{
    unsigned y = x * 0x68c23761u + 0xfbd10419u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x6b948cdfu; else y ^= 0x62dfcebfu;
    y -= x >> 2;
    y *= 0xb103698du;
    return y ^ (y >> 16);
}
unsigned f5675(unsigned x)
{
    unsigned y = x * 0x2f9f59b7u + 0x6cf2d6b7u;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xe95b5e25u; else y ^= 0x266e3d8du;
    y -= x >> 5;
    y *= 0x5bbf5b43u;
    return y ^ (y >> 16);
}
unsigned f5676(unsigned x)
{
    unsigned y = x * 0xd9fa4dbdu + 0xeeaa9145u;
    y ^= y >> 15;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x7741109bu; else y ^= 0x8adf2dcbu;
    y -= x >> 5;
    y *= 0x16fc89a9u;
    return y ^ (y >> 16);
}
unsigned f5677(unsigned x)
{
    unsigned y = x * 0xb4e918f3u + 0xca058b43u;
    y ^= y >> 4;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x6d9ce5c1u; else y ^= 0xec4e82f9u;
    y -= x >> 5;
    y *= 0x0eebd23fu;
    return y ^ (y >> 16);
}
unsigned f5678(unsigned x)
{
    unsigned y = x * 0x3139acd9u + 0x0f489831u;
    y ^= y >> 10;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xc72deb17u; else y ^= 0x3531fc97u;
    y -= x >> 5;
    y *= 0x9508be85u;
    return y ^ (y >> 16);
}
unsigned f5679(unsigned x)
{
    unsigned y = x * 0x35cf46efu + 0x5af1e78fu;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xd5275a1du; else y ^= 0x8cde1625u;
    y -= x >> 3;
    y *= 0x2aece3fbu;
    return y ^ (y >> 16);
}
unsigned f5680(unsigned x)
{
    unsigned y = x * 0xfcdad0b5u + 0x73f9e4ddu;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xa50ff853u; else y ^= 0x06e1e723u;
    y -= x >> 7;
    y *= 0x6aae4421u;
    return y ^ (y >> 16);
}
unsigned f5681(unsigned x)
{
    unsigned y = x * 0xaa463fabu + 0x4ecb179bu;
    y ^= y >> 13;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x0a8c7739u; else y ^= 0xb7720311u;
    y -= x >> 6;
    y *= 0x88a0ac77u;
    return y ^ (y >> 16);
}
unsigned f5682(unsigned x)
{
    unsigned y = x * 0xb86af551u + 0x28290349u;
    y ^= y >> 6;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xabecd44fu; else y ^= 0x5eda596fu;
    y -= x >> 4;
    y *= 0x4512167du;
    return y ^ (y >> 16);
}
unsigned f5683(unsigned x)
{
    unsigned y = x * 0x9ceb1f27u + 0x30fe0767u;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x2314b915u; else y ^= 0x79af15bdu;
    y -= x >> 2;
    y *= 0xf55a07b3u;
    return y ^ (y >> 16);
}
unsigned f5684(unsigned x)
{
    unsigned y = x * 0x524616adu + 0x97c83f75u;
    y ^= y >> 4;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x6d16db0bu; else y ^= 0x5d347f7bu;
    y -= x >> 4;
    y *= 0x8253f199u;
    return y ^ (y >> 16);
}
unsigned f5685(unsigned x)
{
    unsigned y = x * 0xf37fc163u + 0x0e1d62f3u;
    y ^= y >> 4;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x319b5bb1u; else y ^= 0x0f35da29u;
    y -= x >> 4;
    y *= 0x071c91afu;
    return y ^ (y >> 16);
}
unsigned f5686(unsigned x)
{
    unsigned y = x * 0xfdf2f0c9u + 0x287da561u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x0fe92887u; else y ^= 0x2e434547u;
    y -= x >> 1;
    y *= 0xcdaa5175u;
    return y ^ (y >> 16);
}
unsigned f5687(unsigned x)
{
    unsigned y = x * 0x4a26c25fu + 0x946d963fu;
    y ^= y >> 10;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xca2a5b0du; else y ^= 0x730e9c55u;
    y -= x >> 3;
    y *= 0xef98a66bu;
    return y ^ (y >> 16);
}
unsigned f5688(unsigned x)
{
    unsigned y = x * 0x0f3effa5u + 0x0c8f010du;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x084398c3u; else y ^= 0x855f56d3u;
    y -= x >> 4;
    y *= 0x903e7211u;
    return y ^ (y >> 16);
}
unsigned f5689(unsigned x)
{
    unsigned y = x * 0x7d5f7e1bu + 0x9c30cd4bu;
    y ^= y >> 15;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x32567329u; else y ^= 0xfed56841u;
    y -= x >> 5;
    y *= 0xa9e761e7u;
    return y ^ (y >> 16);
}
unsigned f5690(unsigned x)
{
    unsigned y = x * 0x5a1a7f41u + 0x1b8dde79u;
    y ^= y >> 5;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xbfc6c7bfu; else y ^= 0xf373201fu;
    y -= x >> 4;
    y *= 0x72c84f6du;
    return y ^ (y >> 16);
}
unsigned f5691(unsigned x)
{
    unsigned y = x * 0xbec21097u + 0x43b2f417u;
    y ^= y >> 6;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xfa5b2005u; else y ^= 0x23a609edu;
    y -= x >> 6;
    y *= 0x9f06a023u;
    return y ^ (y >> 16);
}
unsigned f5692(unsigned x)
{
    unsigned y = x * 0x53346b9du + 0x3cc389a5u;
    y ^= y >> 9;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xcdd0117bu; else y ^= 0x8546cd2bu;
    y -= x >> 6;
    y *= 0xebeaa589u;
    return y ^ (y >> 16);
}
unsigned f5693(unsigned x)
{
    unsigned y = x * 0x507b55d3u + 0x8b15b6a3u;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x7af69da1u; else y ^= 0x08c80d59u;
    y -= x >> 7;
    y *= 0x9d14fd1fu;
    return y ^ (y >> 16);
}
unsigned f5694(unsigned x)
{
    unsigned y = x * 0xed5680b9u + 0xaf5d0e91u;
    y ^= y >> 10;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x1a3591f7u; else y ^= 0xd58c49f7u;
    y -= x >> 1;
    y *= 0x974ef065u;
    return y ^ (y >> 16);
}
unsigned f5695(unsigned x)
{
    unsigned y = x * 0xc388e9cfu + 0x1bdc80efu;
    y ^= y >> 8;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x7405e7fdu; else y ^= 0x9c1abe85u;
    y -= x >> 2;
    y *= 0xbd4dd4dbu;
    return y ^ (y >> 16);
}
unsigned f5696(unsigned x)
{
    unsigned y = x * 0xef813a95u + 0x3c57393du;
    y ^= y >> 14;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x06c22533u; else y ^= 0x7eab4283u;
    y -= x >> 5;
    y *= 0xd1816c01u;
    return y ^ (y >> 16);
}
unsigned f5697(unsigned x)
{
    unsigned y = x * 0x54b5288bu + 0xa8387efbu;
    y ^= y >> 9;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xc7e0bb19u; else y ^= 0x60412971u;
    y -= x >> 4;
    y *= 0x94c54357u;
    return y ^ (y >> 16);
}
unsigned f5698(unsigned x)
{
    unsigned y = x * 0x3fc7d531u + 0x1e2a95a9u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x7b71672fu; else y ^= 0x984d22cfu;
    y -= x >> 3;
    y *= 0xd48d145du;
    return y ^ (y >> 16);
}
unsigned f5699(unsigned x)
{
    unsigned y = x * 0xc4532e07u + 0x0e149cc7u;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x0f7592f5u; else y ^= 0x048e1a1du;
    y -= x >> 1;
    y *= 0xcbe42493u;
    return y ^ (y >> 16);
}
unsigned f5700(unsigned x)
{
    unsigned y = x * 0x5eec4c8du + 0x2a376fd5u;
    y ^= y >> 3;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x716bb3ebu; else y ^= 0xaca916dbu;
    y -= x >> 3;
    y *= 0x5157a579u;
    return y ^ (y >> 16);
}
unsigned f5701(unsigned x)
{
    unsigned y = x * 0xc4bad643u + 0x29e18653u;
    y ^= y >> 12;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x8325ab91u; else y ^= 0x92b01c89u;
    y -= x >> 5;
    y *= 0xf8a4148fu;
    return y ^ (y >> 16);
}
unsigned f5702(unsigned x)
{
    unsigned y = x * 0x10bb5ca9u + 0x87f1d3c1u;
    y ^= y >> 7;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x58c22767u; else y ^= 0x51900aa7u;
    y -= x >> 1;
    y *= 0x41bd9b55u;
    return y ^ (y >> 16);
}
unsigned f5703(unsigned x)
{
    unsigned y = x * 0xdb84bd3fu + 0x0521a79fu;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x746100edu; else y ^= 0xbe1d7cb5u;
    y -= x >> 1;
    y *= 0x578b6f4bu;
    return y ^ (y >> 16);
}
unsigned f5704(unsigned x)
{
    unsigned y = x * 0xed288185u + 0x01cd8d6du;
    y ^= y >> 3;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x74ea9da3u; else y ^= 0x5138aa33u;
    y -= x >> 6;
    y *= 0x6f6e31f1u;
    return y ^ (y >> 16);
}
unsigned f5705(unsigned x)
{
    unsigned y = x * 0x51863efbu + 0xccb52cabu;
    y ^= y >> 8;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x54024f09u; else y ^= 0xa14046a1u;
    y -= x >> 2;
    y *= 0xbf6950c7u;
    return y ^ (y >> 16);
}
unsigned f5706(unsigned x)
{
    unsigned y = x * 0x5629f721u + 0xbbea28d9u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x0bfbb29fu; else y ^= 0x0ecb617fu;
    y -= x >> 2;
    y *= 0xeb87654du;
    return y ^ (y >> 16);
}
unsigned f5707(unsigned x)
{
    unsigned y = x * 0x8d8d7777u + 0xbae60177u;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x016b11e5u; else y ^= 0xf462464du;
    y -= x >> 2;
    y *= 0xebd19503u;
    return y ^ (y >> 16);
}
unsigned f5708(unsigned x)
{
    unsigned y = x * 0x0e54b97du + 0xdc7ef205u;
    y ^= y >> 9;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x04a8c25bu; else y ^= 0x92ae5c8bu;
    y -= x >> 1;
    y *= 0x72f1f169u;
    return y ^ (y >> 16);
}
unsigned f5709(unsigned x)
{
    unsigned y = x * 0xf5dd42b3u + 0xe133d203u;
    y ^= y >> 3;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xde5f8581u; else y ^= 0x8a5907b9u;
    y -= x >> 1;
    y *= 0xfa58d7ffu;
    return y ^ (y >> 16);
}
unsigned f5710(unsigned x)
{
    unsigned y = x * 0x6c388499u + 0x7206f4f1u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x4efde8d7u; else y ^= 0x6a918757u;
    y -= x >> 5;
    y *= 0x7b7d5245u;
    return y ^ (y >> 16);
}
unsigned f5711(unsigned x)
{
    unsigned y = x * 0x34693cafu + 0x7de00a4fu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xe3a2a5ddu; else y ^= 0x9ef1d6e5u;
    y -= x >> 3;
    y *= 0xb69075bbu;
    return y ^ (y >> 16);
}
unsigned f5712(unsigned x)
{
    unsigned y = x * 0xe67bd475u + 0xa32cfd9du;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x33dc0213u; else y ^= 0x493a8de3u;
    y -= x >> 3;
    y *= 0x65bbc3e1u;
    return y ^ (y >> 16);
}
unsigned f5713(unsigned x)
{
    unsigned y = x * 0x79d1c16bu + 0x4939d65bu;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xb2522ef9u; else y ^= 0x431dbfd1u;
    y -= x >> 2;
    y *= 0x10c28a37u;
    return y ^ (y >> 16);
}
unsigned f5714(unsigned x)
{
    unsigned y = x * 0x74b7e511u + 0xf4779809u;
    y ^= y >> 6;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x6734aa0fu; else y ^= 0x1210dc2fu;
    y -= x >> 3;
    y *= 0x0f9e423du;
    return y ^ (y >> 16);
}
unsigned f5715(unsigned x)
{
    unsigned y = x * 0x1b1fece7u + 0xe6aa2227u;
    y ^= y >> 9;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x5e029cd5u; else y ^= 0xf2dd8e7du;
    y -= x >> 2;
    y *= 0xdb6df173u;
    return y ^ (y >> 16);
}
unsigned f5716(unsigned x)
{
    unsigned y = x * 0x0114b26du + 0x2fb51035u;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x79063ccbu; else y ^= 0xbc699e3bu;
    y -= x >> 2;
    y *= 0xc3d08959u;
    return y ^ (y >> 16);
}
unsigned f5717(unsigned x)
{
    unsigned y = x * 0xa6419b23u + 0x657f99b3u;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x6b9b2b71u; else y ^= 0x20edcee9u;
    y -= x >> 5;
    y *= 0xab82476fu;
    return y ^ (y >> 16);
}
unsigned f5718(unsigned x)
{
    unsigned y = x * 0xe6a4f889u + 0x39277221u;
    y ^= y >> 9;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x0117d647u; else y ^= 0x3a93c007u;
    y -= x >> 7;
    y *= 0x41d51535u;
    return y ^ (y >> 16);
}
unsigned f5719(unsigned x)
{
    unsigned y = x * 0x4945681fu + 0x7d7aa8ffu;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x40f1d6cdu; else y ^= 0x4432cd15u;
    y -= x >> 5;
    y *= 0x775be82bu;
    return y ^ (y >> 16);
}
unsigned f5720(unsigned x)
{
    unsigned y = x * 0x38823365u + 0xde7089cdu;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xa1755283u; else y ^= 0x50a3ed93u;
    y -= x >> 7;
    y *= 0x5ae121d1u;
    return y ^ (y >> 16);
}
unsigned f5721(unsigned x)
{
    unsigned y = x * 0x2856afdbu + 0xf3197c0bu;
    y ^= y >> 9;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x01275ae9u; else y ^= 0xb2e49501u;
    y -= x >> 5;
    y *= 0x507fefa7u;
    return y ^ (y >> 16);
}
unsigned f5722(unsigned x)
{
    unsigned y = x * 0x4da89f01u + 0x6b3de339u;
    y ^= y >> 4;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xbbab4d7fu; else y ^= 0x070092dfu;
    y -= x >> 1;
    y *= 0x5f78ab2du;
    return y ^ (y >> 16);
}
unsigned f5723(unsigned x)
{
    unsigned y = x * 0xfe798e57u + 0x4fa3fed7u;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x91c333c5u; else y ^= 0x577af2adu;
    y -= x >> 2;
    y *= 0x541839e3u;
    return y ^ (y >> 16);
}
unsigned f5724(unsigned x)
{
    unsigned y = x * 0xcd93375du + 0x8fb4ca65u;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x74c3233bu; else y ^= 0x24addbebu;
    y -= x >> 2;
    y *= 0x59ca6d49u;
    return y ^ (y >> 16);
}
unsigned f5725(unsigned x)
{
    unsigned y = x * 0x2506df93u + 0xd8f7dd63u;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x448f9d61u; else y ^= 0x0b597219u;
    y -= x >> 4;
    y *= 0xae2f62dfu;
    return y ^ (y >> 16);
}
unsigned f5726(unsigned x)
{
    unsigned y = x * 0x3997b879u + 0xe49e4b51u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x63feefb7u; else y ^= 0xdd59b4b7u;
    y -= x >> 1;
    y *= 0xd0cbe425u;
    return y ^ (y >> 16);
}
unsigned f5727(unsigned x)
{
    unsigned y = x * 0xdde83f8fu + 0x751483afu;
    y ^= y >> 4;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x623593bdu; else y ^= 0x233b5f45u;
    y -= x >> 1;
    y *= 0x4bacc69bu;
    return y ^ (y >> 16);
}
unsigned f5728(unsigned x)
{
    unsigned y = x * 0xaf029e55u + 0x195331fdu;
    y ^= y >> 13;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x08558ef3u; else y ^= 0x9f27c943u;
    y -= x >> 1;
    y *= 0x90154bc1u;
    return y ^ (y >> 16);
}
unsigned f5729(unsigned x)
{
    unsigned y = x * 0x7c940a4bu + 0xe5671dbbu;
    y ^= y >> 12;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x9198d2d9u; else y ^= 0x795fc631u;
    y -= x >> 6;
    y *= 0x97108117u;
    return y ^ (y >> 16);
}
unsigned f5730(unsigned x)
{
    unsigned y = x * 0x5df324f1u + 0x97680a69u;
    y ^= y >> 10;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xe0ae9cefu; else y ^= 0xac3d858fu;
    y -= x >> 7;
    y *= 0xb07da01du;
    return y ^ (y >> 16);
}
unsigned f5731(unsigned x)
{
    unsigned y = x * 0xc9c95bc7u + 0x85d69787u;
    y ^= y >> 15;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xd7f3d6b5u; else y ^= 0x017572ddu;
    y -= x >> 1;
    y *= 0x5bef6e53u;
    return y ^ (y >> 16);
}
unsigned f5732(unsigned x)
{
    unsigned y = x * 0xf0f7484du + 0x28192095u;
    y ^= y >> 11;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xc2de75abu; else y ^= 0xec0e159bu;
    y -= x >> 6;
    y *= 0xdd769d39u;
    return y ^ (y >> 16);
}
unsigned f5733(unsigned x)
{
    unsigned y = x * 0xbe0c1003u + 0x7b8f9d13u;
    y ^= y >> 10;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xadb3db51u; else y ^= 0xb246f149u;
    y -= x >> 3;
    y *= 0xad2f2a4fu;
    return y ^ (y >> 16);
}
unsigned f5734(unsigned x)
{
    unsigned y = x * 0xe167c469u + 0xe7768081u;
    y ^= y >> 15;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xcd623527u; else y ^= 0x20666567u;
    y -= x >> 4;
    y *= 0x9328bf15u;
    return y ^ (y >> 16);
}
unsigned f5735(unsigned x)
{
    unsigned y = x * 0x6ee0c2ffu + 0xff909a5fu;
    y ^= y >> 3;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x6414dcadu; else y ^= 0x51268d75u;
    y -= x >> 5;
    y *= 0x6a02110bu;
    return y ^ (y >> 16);
}
unsigned f5736(unsigned x)
{
    unsigned y = x * 0x74841545u + 0x914ff62du;
    y ^= y >> 12;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x0fdbb763u; else y ^= 0x6a3920f3u;
    y -= x >> 5;
    y *= 0xd14f41b1u;
    return y ^ (y >> 16);
}
unsigned f5737(unsigned x)
{
    unsigned y = x * 0xcac8d0bbu + 0x30f5bb6bu;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xd77d96c9u; else y ^= 0x6b1a5361u;
    y -= x >> 7;
    y *= 0xbda33e87u;
    return y ^ (y >> 16);
}
unsigned f5738(unsigned x)
{
    unsigned y = x * 0xdd4e76e1u + 0xf3e10d99u;
    y ^= y >> 12;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xc64d985fu; else y ^= 0xca2ab43fu;
    y -= x >> 5;
    y *= 0x7ed4210du;
    return y ^ (y >> 16);
}
unsigned f5739(unsigned x)
{
    unsigned y = x * 0x7ffe5537u + 0x9b04ec37u;
    y ^= y >> 8;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x2a9b85a5u; else y ^= 0x87c80f0du;
    y -= x >> 5;
    y *= 0xb5d28ec3u;
    return y ^ (y >> 16);
}
unsigned f5740(unsigned x)
{
    unsigned y = x * 0xbf27e53du + 0x143d12c5u;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xc317341bu; else y ^= 0x08dd4b4bu;
    y -= x >> 2;
    y *= 0x7a2c1929u;
    return y ^ (y >> 16);
}
unsigned f5741(unsigned x)
{
    unsigned y = x * 0x29f02c73u + 0x5af9d8c3u;
    y ^= y >> 9;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x063ee541u; else y ^= 0x62214c79u;
    y -= x >> 1;
    y *= 0xcc109dbfu;
    return y ^ (y >> 16);
}
unsigned f5742(unsigned x)
{
    unsigned y = x * 0x0d2c1c59u + 0x507b11b1u;
    y ^= y >> 6;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x63b0a697u; else y ^= 0x32fcd217u;
    y -= x >> 7;
    y *= 0x1272a605u;
    return y ^ (y >> 16);
}
unsigned f5743(unsigned x)
{
    unsigned y = x * 0xa17df26fu + 0x9191ed0fu;
    y ^= y >> 8;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x99f6b19du; else y ^= 0xb2cf57a5u;
    y -= x >> 6;
    y *= 0xfd9ac77bu;
    return y ^ (y >> 16);
}
unsigned f5744(unsigned x)
{
    unsigned y = x * 0x024d9835u + 0x8ba1d65du;
    y ^= y >> 10;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x2c26cbd3u; else y ^= 0x950af4a3u;
    y -= x >> 6;
    y *= 0x654603a1u;
    return y ^ (y >> 16);
}
unsigned f5745(unsigned x)
{
    unsigned y = x * 0x0bf4032bu + 0x8c58551bu;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x596ca6b9u; else y ^= 0xd85f3c91u;
    y -= x >> 7;
    y *= 0xce2727f7u;
    return y ^ (y >> 16);
}
unsigned f5746(unsigned x)
{
    unsigned y = x * 0xae3194d1u + 0x2f53ecc9u;
    y ^= y >> 7;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xe5573fcfu; else y ^= 0xe2eb1eefu;
    y -= x >> 5;
    y *= 0xdd632dfdu;
    return y ^ (y >> 16);
}
unsigned f5747(unsigned x)
{
    unsigned y = x * 0x04c77aa7u + 0xd2b1fce7u;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x32814095u; else y ^= 0x692dc73du;
    y -= x >> 5;
    y *= 0x51609b33u;
    return y ^ (y >> 16);
}
unsigned f5748(unsigned x)
{
    unsigned y = x * 0x52cc0e2du + 0x8f3ba0f5u;
    y ^= y >> 4;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xd9ec5e8bu; else y ^= 0xf72e7cfbu;
    y -= x >> 4;
    y *= 0xce01e119u;
    return y ^ (y >> 16);
}
unsigned f5749(unsigned x)
{
    unsigned y = x * 0xfe1234e3u + 0x02a99073u;
    y ^= y >> 14;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xb827bb31u; else y ^= 0x7b1383a9u;
    y -= x >> 6;
    y *= 0x1722bd2fu;
    return y ^ (y >> 16);
}
unsigned f5750(unsigned x)
{
    unsigned y = x * 0x8ebbc049u + 0xfa36fee1u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x8e194407u; else y ^= 0x561ffac7u;
    y -= x >> 3;
    y *= 0xe6f098f5u;
    return y ^ (y >> 16);
}
unsigned f5751(unsigned x)
{
    unsigned y = x * 0xb3cecddfu + 0x297b7bbfu;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x7e02128du; else y ^= 0x2cd0bdd5u;
    y -= x >> 1;
    y *= 0x9675e9ebu;
    return y ^ (y >> 16);
}
unsigned f5752(unsigned x)
{
    unsigned y = x * 0x10662725u + 0x8543d28du;
    y ^= y >> 5;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x0e15cc43u; else y ^= 0x60904453u;
    y -= x >> 3;
    y *= 0xfd709191u;
    return y ^ (y >> 16);
}
unsigned f5753(unsigned x)
{
    unsigned y = x * 0x4dd4a19bu + 0x03e1eacbu;
    y ^= y >> 4;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xa0bd02a9u; else y ^= 0xbd3981c1u;
    y -= x >> 1;
    y *= 0x734b3d67u;
    return y ^ (y >> 16);
}
unsigned f5754(unsigned x)
{
    unsigned y = x * 0x4dd37ec1u + 0x5c2ba7f9u;
    y ^= y >> 11;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xaf5a933fu; else y ^= 0xe261c59fu;
    y -= x >> 7;
    y *= 0x65d1c6edu;
    return y ^ (y >> 16);
}
unsigned f5755(unsigned x)
{
    unsigned y = x * 0x8c93cc17u + 0x5220c997u;
    y ^= y >> 15;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x372c0785u; else y ^= 0x3c219b6du;
    y -= x >> 4;
    y *= 0xbaf893a3u;
    return y ^ (y >> 16);
}
unsigned f5756(unsigned x)
{
    unsigned y = x * 0x7d4ac31du + 0x23efcb25u;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xe09cf4fbu; else y ^= 0x68d4aaabu;
    y -= x >> 5;
    y *= 0xd9cef509u;
    return y ^ (y >> 16);
}
unsigned f5757(unsigned x)
{
    unsigned y = x * 0x1c912953u + 0x2bd1c423u;
    y ^= y >> 11;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x28255d21u; else y ^= 0xa10896d9u;
    y -= x >> 3;
    y *= 0xf374889fu;
    return y ^ (y >> 16);
}
unsigned f5758(unsigned x)
{
    unsigned y = x * 0xcaadb039u + 0xbaf54811u;
    y ^= y >> 11;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x648b0d77u; else y ^= 0x8c92df77u;
    y -= x >> 7;
    y *= 0xa7a997e5u;
    return y ^ (y >> 16);
}
unsigned f5759(unsigned x)
{
    unsigned y = x * 0xeca2554fu + 0xff70466fu;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xa11dff7du; else y ^= 0xd385c005u;
    y -= x >> 5;
    y *= 0x9952785bu;
    return y ^ (y >> 16);
}
unsigned f5760(unsigned x)
{
    unsigned y = x * 0x8594c215u + 0x62f0eabdu;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x1347b8b3u; else y ^= 0x1b7c1003u;
    y -= x >> 3;
    y *= 0xa605eb81u;
    return y ^ (y >> 16);
}
unsigned f5761(unsigned x)
{
    unsigned y = x * 0x22e9ac0bu + 0xa9a57c7bu;
    y ^= y >> 3;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x2985aa99u; else y ^= 0xf17422f1u;
    y -= x >> 6;
    y *= 0x687e7ed7u;
    return y ^ (y >> 16);
}
unsigned f5762(unsigned x)
{
    unsigned y = x * 0xc42b34b1u + 0x20933f29u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xfea692afu; else y ^= 0xce31a84fu;
    y -= x >> 4;
    y *= 0x2886ebddu;
    return y ^ (y >> 16);
}
unsigned f5763(unsigned x)
{
    unsigned y = x * 0x0c924987u + 0xd0545247u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x0ee2da75u; else y ^= 0xdede8b9du;
    y -= x >> 7;
    y *= 0x8bb97813u;
    return y ^ (y >> 16);
}
unsigned f5764(unsigned x)
{
    unsigned y = x * 0xb6cb040du + 0xdcf49155u;
    y ^= y >> 4;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x9527f76bu; else y ^= 0xf562d45bu;
    y -= x >> 7;
    y *= 0xf12a54f9u;
    return y ^ (y >> 16);
}
unsigned f5765(unsigned x)
{
    unsigned y = x * 0x244c09c3u + 0x6d6573d3u;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xa5aecb11u; else y ^= 0xebab8609u;
    y -= x >> 7;
    y *= 0x8ed5000fu;
    return y ^ (y >> 16);
}
unsigned f5766(unsigned x)
{
    unsigned y = x * 0xa858ec29u + 0x94c0ed41u;
    y ^= y >> 10;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x1fb502e7u; else y ^= 0x4ad88027u;
    y -= x >> 4;
    y *= 0xda64a2d5u;
    return y ^ (y >> 16);
}
unsigned f5767(unsigned x)
{
    unsigned y = x * 0x0b8788bfu + 0x35534d1fu;
    y ^= y >> 13;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x9af1786du; else y ^= 0x1b095e35u;
    y -= x >> 1;
    y *= 0xafaf72cbu;
    return y ^ (y >> 16);
}
unsigned f5768(unsigned x)
{
    unsigned y = x * 0x67606905u + 0xa1241eedu;
    y ^= y >> 14;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0xb61b9123u; else y ^= 0xd24157b3u;
    y -= x >> 1;
    y *= 0xb5fd1171u;
    return y ^ (y >> 16);
}
unsigned f5769(unsigned x)
{
    unsigned y = x * 0x1272227bu + 0x45760a2bu;
    y ^= y >> 10;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x529d9e89u; else y ^= 0x589a2021u;
    y -= x >> 2;
    y *= 0xe9efec47u;
    return y ^ (y >> 16);
}
unsigned f5770(unsigned x)
{
    unsigned y = x * 0x93efb6a1u + 0xe675b259u;
    y ^= y >> 14;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x864a3e1fu; else y ^= 0x75bdc6ffu;
    y -= x >> 4;
    y *= 0x9ca99ccdu;
    return y ^ (y >> 16);
}
unsigned f5771(unsigned x)
{
    unsigned y = x * 0xaab1f2f7u + 0x460f96f7u;
    y ^= y >> 15;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x0eacb965u; else y ^= 0xa75f97cdu;
    y -= x >> 7;
    y *= 0xd9824883u;
    return y ^ (y >> 16);
}
unsigned f5772(unsigned x)
{
    unsigned y = x * 0x0e33d0fdu + 0x74a4f385u;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x0a4c65dbu; else y ^= 0xca2bfa0bu;
    y -= x >> 3;
    y *= 0xaa6b00e9u;
    return y ^ (y >> 16);
}
unsigned f5773(unsigned x)
{
    unsigned y = x * 0xe0e1d633u + 0xec179f83u;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x5afb0501u; else y ^= 0x16675139u;
    y -= x >> 3;
    y *= 0x4fd3237fu;
    return y ^ (y >> 16);
}
unsigned f5774(unsigned x)
{
    unsigned y = x * 0x81d47419u + 0xe564ee71u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x89062457u; else y ^= 0x2733dcd7u;
    y -= x >> 2;
    y *= 0xe3a8b9c5u;
    return y ^ (y >> 16);
}
unsigned f5775(unsigned x)
{
    unsigned y = x * 0xb8cd682fu + 0x86c78fcfu;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xf9e37d5du; else y ^= 0x07369865u;
    y -= x >> 1;
    y *= 0x37cbd93bu;
    return y ^ (y >> 16);
}
unsigned f5776(unsigned x)
{
    unsigned y = x * 0xca101bf5u + 0x84186f1du;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xfdb05593u; else y ^= 0xff131b63u;
    y -= x >> 4;
    y *= 0xbf0d0361u;
    return y ^ (y >> 16);
}
unsigned f5777(unsigned x)
{
    unsigned y = x * 0x086d04ebu + 0x04e693dbu;
    y ^= y >> 8;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x4d9bde79u; else y ^= 0x11f67951u;
    y -= x >> 5;
    y *= 0x248e85b7u;
    return y ^ (y >> 16);
}
unsigned f5778(unsigned x)
{
    unsigned y = x * 0xaa980491u + 0x0b7e0189u;
    y ^= y >> 15;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x4214958fu; else y ^= 0x222921afu;
    y -= x >> 1;
    y *= 0x9020d9bdu;
    return y ^ (y >> 16);
}
unsigned f5779(unsigned x)
{
    unsigned y = x * 0x2da1c867u + 0x9dd597a7u;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xfa50a455u; else y ^= 0x935fbffdu;
    y -= x >> 2;
    y *= 0xa6f204f3u;
    return y ^ (y >> 16);
}
unsigned f5780(unsigned x)
{
    unsigned y = x * 0x192c29edu + 0x851bf1b5u;
    y ^= y >> 11;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x1789404bu; else y ^= 0x5a431bbbu;
    y -= x >> 2;
    y *= 0xcea7f8d9u;
    return y ^ (y >> 16);
}
unsigned f5781(unsigned x)
{
    unsigned y = x * 0xbab18ea3u + 0x0a5b4733u;
    y ^= y >> 5;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x3d010af1u; else y ^= 0xb066f869u;
    y -= x >> 4;
    y *= 0x45bdf2efu;
    return y ^ (y >> 16);
}
unsigned f5782(unsigned x)
{
    unsigned y = x * 0x13f74809u + 0x966c4ba1u;
    y ^= y >> 15;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x6aad71c7u; else y ^= 0x89a7f587u;
    y -= x >> 5;
    y *= 0xf6bcdcb5u;
    return y ^ (y >> 16);
}
unsigned f5783(unsigned x)
{
    unsigned y = x * 0xf582f39fu + 0xf9300e7fu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x331b0e4du; else y ^= 0x5ba86e95u;
    y -= x >> 1;
    y *= 0xb4a6ababu;
    return y ^ (y >> 16);
}
unsigned f5784(unsigned x)
{
    unsigned y = x * 0xc0aadae5u + 0x47c8db4du;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xede50603u; else y ^= 0x39e45b13u;
    y -= x >> 1;
    y *= 0x7dacc151u;
    return y ^ (y >> 16);
}
unsigned f5785(unsigned x)
{
    unsigned y = x * 0xc599535bu + 0x2b4a198bu;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x0ed76a69u; else y ^= 0xa8942e81u;
    y -= x >> 1;
    y *= 0xa6094b27u;
    return y ^ (y >> 16);
}
unsigned f5786(unsigned x)
{
    unsigned y = x * 0x505b1e81u + 0x11172cb9u;
    y ^= y >> 8;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xe69498ffu; else y ^= 0x4656b85fu;
    y -= x >> 6;
    y *= 0x1793a2adu;
    return y ^ (y >> 16);
}
unsigned f5787(unsigned x)
{
    unsigned y = x * 0x6cd0c9d7u + 0x63e95457u;
    y ^= y >> 6;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xf4559b45u; else y ^= 0x785a042du;
    y -= x >> 6;
    y *= 0x5367ad63u;
    return y ^ (y >> 16);
}
unsigned f5788(unsigned x)
{
    unsigned y = x * 0xe41b0eddu + 0xb8348be5u;
    y ^= y >> 14;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xc91d86bbu; else y ^= 0x0e7b396bu;
    y -= x >> 1;
    y *= 0x49b83cc9u;
    return y ^ (y >> 16);
}
unsigned f5789(unsigned x)
{
    unsigned y = x * 0x26da3313u + 0x18636ae3u;
    y ^= y >> 11;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xfb77dce1u; else y ^= 0x4c957b99u;
    y -= x >> 3;
    y *= 0x98a46e5fu;
    return y ^ (y >> 16);
}
unsigned f5790(unsigned x)
{
    unsigned y = x * 0x6e5867f9u + 0x4d2204d1u;
    y ^= y >> 11;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xff99eb37u; else y ^= 0x5bf7ca37u;
    y -= x >> 1;
    y *= 0x05a80ba5u;
    return y ^ (y >> 16);
}
unsigned f5791(unsigned x)
{
    unsigned y = x * 0x8b772b0fu + 0x8bafc92fu;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x927f2b3du; else y ^= 0xcbb9e0c5u;
    y -= x >> 1;
    y *= 0x3dfeea1bu;
    return y ^ (y >> 16);
}
unsigned f5792(unsigned x)
{
    unsigned y = x * 0x4cf7a5d5u + 0x4ff0637du;
    y ^= y >> 9;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xf758a273u; else y ^= 0xe86816c3u;
    y -= x >> 3;
    y *= 0xc9134b41u;
    return y ^ (y >> 16);
}
unsigned f5793(unsigned x)
{
    unsigned y = x * 0x4f760dcbu + 0xc1b39b3bu;
    y ^= y >> 7;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x3d674259u; else y ^= 0x433e3fb1u;
    y -= x >> 3;
    y *= 0xcccf3c97u;
    return y ^ (y >> 16);
}
unsigned f5794(unsigned x)
{
    unsigned y = x * 0x18300471u + 0xcc6c33e9u;
    y ^= y >> 7;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x5119486fu; else y ^= 0x2ee98b0fu;
    y -= x >> 6;
    y *= 0x7e68f79du;
    return y ^ (y >> 16);
}
unsigned f5795(unsigned x)
{
    unsigned y = x * 0xc06df747u + 0x764dcd07u;
    y ^= y >> 14;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x6e029e35u; else y ^= 0x3389645du;
    y -= x >> 4;
    y *= 0x0b0241d3u;
    return y ^ (y >> 16);
}
unsigned f5796(unsigned x)
{
    unsigned y = x * 0xe2277fcdu + 0xf789c215u;
    y ^= y >> 13;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xd008392bu; else y ^= 0xf567531bu;
    y -= x >> 2;
    y *= 0x1a32ccb9u;
    return y ^ (y >> 16);
}
unsigned f5797(unsigned x)
{
    unsigned y = x * 0x173ac383u + 0x04230a93u;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xf0d67ad1u; else y ^= 0xb19ddac9u;
    y -= x >> 2;
    y *= 0xf95595cfu;
    return y ^ (y >> 16);
}
unsigned f5798(unsigned x)
{
    unsigned y = x * 0xe34ed3e9u + 0x9a911a01u;
    y ^= y >> 4;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x637a90a7u; else y ^= 0xb9a65ae7u;
    y -= x >> 6;
    y *= 0xb1314695u;
    return y ^ (y >> 16);
}
unsigned f5799(unsigned x)
{
    unsigned y = x * 0x7d390e7fu + 0xe729bfdfu;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x2ab6d42du; else y ^= 0x2a85eef5u;
    y -= x >> 4;
    y *= 0xf053948bu;
    return y ^ (y >> 16);
}
unsigned f5800(unsigned x)
{
    unsigned y = x * 0x4f7d7cc5u + 0x580a07adu;
    y ^= y >> 15;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x676a2ae3u; else y ^= 0xee114e73u;
    y -= x >> 5;
    y *= 0x8337a131u;
    return y ^ (y >> 16);
}
unsigned f5801(unsigned x)
{
    unsigned y = x * 0x6042343bu + 0x46f618ebu;
    y ^= y >> 12;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x23226649u; else y ^= 0xd47face1u;
    y -= x >> 3;
    y *= 0x380f5a07u;
    return y ^ (y >> 16);
}
unsigned f5802(unsigned x)
{
    unsigned y = x * 0xcfcdb661u + 0x96681719u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xf7b1a3dfu; else y ^= 0xb24499bfu;
    y -= x >> 1;
    y *= 0x36c7d88du;
    return y ^ (y >> 16);
}
unsigned f5803(unsigned x)
{
    unsigned y = x * 0x716850b7u + 0xb4c601b7u;
    y ^= y >> 15;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x175ead25u; else y ^= 0xd9e8e08du;
    y -= x >> 5;
    y *= 0x36a0c243u;
    return y ^ (y >> 16);
}
unsigned f5804(unsigned x)
{
    unsigned y = x * 0xdd387cbdu + 0x9c769445u;
    y ^= y >> 13;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xf208579bu; else y ^= 0x735a68cbu;
    y -= x >> 7;
    y *= 0x416ea8a9u;
    return y ^ (y >> 16);
}
unsigned f5805(unsigned x)
{
    unsigned y = x * 0x6a723ff3u + 0x094d2643u;
    y ^= y >> 7;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x1253e4c1u; else y ^= 0x09eb15f9u;
    y -= x >> 1;
    y *= 0x1160693fu;
    return y ^ (y >> 16);
}
unsigned f5806(unsigned x)
{
    unsigned y = x * 0xf7f18bd9u + 0x2b848b31u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x02be6217u; else y ^= 0x9ff6a797u;
    y -= x >> 2;
    y *= 0x38df8d85u;
    return y ^ (y >> 16);
}
unsigned f5807(unsigned x)
{
    unsigned y = x * 0x76179defu + 0x0e40f28fu;
    y ^= y >> 8;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xc529091du; else y ^= 0x9ae79925u;
    y -= x >> 1;
    y *= 0x5ce3aafbu;
    return y ^ (y >> 16);
}
unsigned f5808(unsigned x)
{
    unsigned y = x * 0x77835fb5u + 0xa350c7ddu;
    y ^= y >> 10;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xd8389f53u; else y ^= 0x5c130223u;
    y -= x >> 1;
    y *= 0x88d0c321u;
    return y ^ (y >> 16);
}
unsigned f5809(unsigned x)
{
    unsigned y = x * 0xd6fcc6abu + 0x5fa4929bu;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x9c9fd639u; else y ^= 0x4aa37611u;
    y -= x >> 7;
    y *= 0x37b8a377u;
    return y ^ (y >> 16);
}
unsigned f5810(unsigned x)
{
    unsigned y = x * 0x6fab3451u + 0x7bb5d649u;
    y ^= y >> 6;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x592cab4fu; else y ^= 0xe08ae46fu;
    y -= x >> 7;
    y *= 0xc997457du;
    return y ^ (y >> 16);
}
unsigned f5811(unsigned x)
{
    unsigned y = x * 0x296ed627u + 0xb0d4f267u;
    y ^= y >> 6;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xcf30c815u; else y ^= 0xe83378bdu;
    y -= x >> 4;
    y *= 0xebe22eb3u;
    return y ^ (y >> 16);
}
unsigned f5812(unsigned x)
{
    unsigned y = x * 0xe5f505adu + 0xa0160275u;
    y ^= y >> 8;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x799ce20bu; else y ^= 0xf2677a7bu;
    y -= x >> 7;
    y *= 0xb382d099u;
    return y ^ (y >> 16);
}
unsigned f5813(unsigned x)
{
    unsigned y = x * 0x5bdfa863u + 0x6154bdf3u;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xdfe71ab1u; else y ^= 0x13a82d29u;
    y -= x >> 2;
    y *= 0xf313e8afu;
    return y ^ (y >> 16);
}
unsigned f5814(unsigned x)
{
    unsigned y = x * 0x54178fc9u + 0xf8875861u;
    y ^= y >> 8;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x0a945f87u; else y ^= 0x9debb047u;
    y -= x >> 1;
    y *= 0x6af9e075u;
    return y ^ (y >> 16);
}
unsigned f5815(unsigned x)
{
    unsigned y = x * 0x3a21d95fu + 0x0d58613fu;
    y ^= y >> 9;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xd1fcca0du; else y ^= 0xbf79df55u;
    y -= x >> 6;
    y *= 0xf9ae2d6bu;
    return y ^ (y >> 16);
}
unsigned f5816(unsigned x)
{
    unsigned y = x * 0x33104ea5u + 0x2cbfa40du;
    y ^= y >> 12;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xa0a2ffc3u; else y ^= 0x216031d3u;
    y -= x >> 2;
    y *= 0xa155b111u;
    return y ^ (y >> 16);
}
unsigned f5817(unsigned x)
{
    unsigned y = x * 0x2764c51bu + 0x8612084bu;
    y ^= y >> 14;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x09369229u; else y ^= 0xbfb49b41u;
    y -= x >> 7;
    y *= 0x3c7a18e7u;
    return y ^ (y >> 16);
}
unsigned f5818(unsigned x)
{
    unsigned y = x * 0x0aff7e41u + 0x6cc07179u;
    y ^= y >> 7;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x6d195ebfu; else y ^= 0xb39f6b1fu;
    y -= x >> 2;
    y *= 0xc67e3e6du;
    return y ^ (y >> 16);
}
unsigned f5819(unsigned x)
{
    unsigned y = x * 0x62f08797u + 0x5dbd9f17u;
    y ^= y >> 11;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x92ffef05u; else y ^= 0x72e42cedu;
    y -= x >> 3;
    y *= 0x5d258723u;
    return y ^ (y >> 16);
}
unsigned f5820(unsigned x)
{
    unsigned y = x * 0x43c41a9du + 0xcb430ca5u;
    y ^= y >> 3;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xa604d87bu; else y ^= 0x9261882bu;
    y -= x >> 5;
    y *= 0x47464489u;
    return y ^ (y >> 16);
}
unsigned f5821(unsigned x)
{
    unsigned y = x * 0xf3a1fcd3u + 0xf36cd1a3u;
    y ^= y >> 15;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x54471ca1u; else y ^= 0x50c02059u;
    y -= x >> 3;
    y *= 0x897f141fu;
    return y ^ (y >> 16);
}
unsigned f5822(unsigned x)
{
    unsigned y = x * 0xb257dfb9u + 0x75e48191u;
    y ^= y >> 8;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xd8eb88f7u; else y ^= 0x844874f7u;
    y -= x >> 3;
    y *= 0x94873f65u;
    return y ^ (y >> 16);
}
unsigned f5823(unsigned x)
{
    unsigned y = x * 0x1626c0cfu + 0xaa930befu;
    y ^= y >> 11;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x581916fdu; else y ^= 0xea97c185u;
    y -= x >> 4;
    y *= 0x91721bdbu;
    return y ^ (y >> 16);
}
unsigned f5824(unsigned x)
{
    unsigned y = x * 0x9eeb4995u + 0xd7119c3du;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x44484c33u; else y ^= 0xbaabdd83u;
    y -= x >> 7;
    y *= 0x6efd6b01u;
    return y ^ (y >> 16);
}
unsigned f5825(unsigned x)
{
    unsigned y = x * 0xc9f92f8bu + 0xba5179fbu;
    y ^= y >> 11;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x3afd9a19u; else y ^= 0xa97e1c71u;
    y -= x >> 6;
    y *= 0x47c2ba57u;
    return y ^ (y >> 16);
}
unsigned f5826(unsigned x)
{
    unsigned y = x * 0xbfc19431u + 0x6db2e8a9u;
    y ^= y >> 15;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x13c6be2fu; else y ^= 0xbf252dcfu;
    y -= x >> 4;
    y *= 0xb3e3c35du;
    return y ^ (y >> 16);
}
unsigned f5827(unsigned x)
{
    unsigned y = x * 0xd91c6507u + 0xc08307c7u;
    y ^= y >> 12;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x6f1321f5u; else y ^= 0x5635fd1du;
    y -= x >> 1;
    y *= 0x4989cb93u;
    return y ^ (y >> 16);
}
unsigned f5828(unsigned x)
{
    unsigned y = x * 0x64ccbb8du + 0xe698b2d5u;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x1b3f3aebu; else y ^= 0xd8db91dbu;
    y -= x >> 7;
    y *= 0xa6500479u;
    return y ^ (y >> 16);
}
unsigned f5829(unsigned x)
{
    unsigned y = x * 0x76983d43u + 0x04886153u;
    y ^= y >> 7;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xd4eaea91u; else y ^= 0x36ddef89u;
    y -= x >> 2;
    y *= 0x0870eb8fu;
    return y ^ (y >> 16);
}
unsigned f5830(unsigned x)
{
    unsigned y = x * 0xd0097ba9u + 0xc3a706c1u;
    y ^= y >> 9;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x6c72de67u; else y ^= 0x158ff5a7u;
    y -= x >> 2;
    y *= 0x714eaa55u;
    return y ^ (y >> 16);
}
unsigned f5831(unsigned x)
{
    unsigned y = x * 0x4fb5543fu + 0x15d3f29fu;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xe524efedu; else y ^= 0x4e5c3fb5u;
    y -= x >> 3;
    y *= 0xb3ae764bu;
    return y ^ (y >> 16);
}
unsigned f5832(unsigned x)
{
    unsigned y = x * 0x769b5085u + 0x9cc1b06du;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xe38784a3u; else y ^= 0xe2690533u;
    y -= x >> 5;
    y *= 0x5ebef0f1u;
    return y ^ (y >> 16);
}
unsigned f5833(unsigned x)
{
    unsigned y = x * 0xabf905fbu + 0x3235e7abu;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x66cbee09u; else y ^= 0x098af9a1u;
    y -= x >> 2;
    y *= 0x5bc187c7u;
    return y ^ (y >> 16);
}
unsigned f5834(unsigned x)
{
    unsigned y = x * 0xa6a87621u + 0xc6783bd9u;
    y ^= y >> 10;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x8643c99fu; else y ^= 0xe07f2c7fu;
    y -= x >> 1;
    y *= 0xfeeed44du;
    return y ^ (y >> 16);
}
unsigned f5835(unsigned x)
{
    unsigned y = x * 0xf7e16e77u + 0x9fe82c77u;
    y ^= y >> 14;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x6e7160e5u; else y ^= 0x6623e94du;
    y -= x >> 4;
    y *= 0x6cedfc03u;
    return y ^ (y >> 16);
}
unsigned f5836(unsigned x)
{
    unsigned y = x * 0xcdf5e87du + 0xea71f505u;
    y ^= y >> 14;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x520b095bu; else y ^= 0x6128978bu;
    y -= x >> 4;
    y *= 0x3cf71069u;
    return y ^ (y >> 16);
}
unsigned f5837(unsigned x)
{
    unsigned y = x * 0xd66169b3u + 0xe75a6d03u;
    y ^= y >> 12;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x22098481u; else y ^= 0x5f6c9ab9u;
    y -= x >> 5;
    y *= 0x5c786effu;
    return y ^ (y >> 16);
}
unsigned f5838(unsigned x)
{
    unsigned y = x * 0x5d436399u + 0xdd99e7f1u;
    y ^= y >> 4;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xd4995fd7u; else y ^= 0xb6053257u;
    y -= x >> 3;
    y *= 0x1bd72145u;
    return y ^ (y >> 16);
}
unsigned f5839(unsigned x)
{
    unsigned y = x * 0x951c93afu + 0x98be154fu;
    y ^= y >> 5;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x7d8754ddu; else y ^= 0x2ca259e5u;
    y -= x >> 1;
    y *= 0x24a23cbbu;
    return y ^ (y >> 16);
}
unsigned f5840(unsigned x)
{
    unsigned y = x * 0x04676375u + 0xc00ae09du;
    y ^= y >> 8;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xab7fa913u; else y ^= 0x40caa8e3u;
    y -= x >> 3;
    y *= 0x985142e1u;
    return y ^ (y >> 16);
}
unsigned f5841(unsigned x)
{
    unsigned y = x * 0x9f63486bu + 0x0952515bu;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x14388df9u; else y ^= 0x9d2632d1u;
    y -= x >> 1;
    y *= 0xeb658137u;
    return y ^ (y >> 16);
}
unsigned f5842(unsigned x)
{
    unsigned y = x * 0xc32b2411u + 0x32bb6b09u;
    y ^= y >> 10;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xc65f810fu; else y ^= 0xeed0672fu;
    y -= x >> 5;
    y *= 0xeb86713du;
    return y ^ (y >> 16);
}
unsigned f5843(unsigned x)
{
    unsigned y = x * 0x4beea3e7u + 0x34700d27u;
    y ^= y >> 11;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x8ae1abd5u; else y ^= 0x9e68f17du;
    y -= x >> 7;
    y *= 0xeff11873u;
    return y ^ (y >> 16);
}
unsigned f5844(unsigned x)
{
    unsigned y = x * 0x0ae6a16du + 0x2ee9d335u;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x07e743cbu; else y ^= 0x8c5b993bu;
    y -= x >> 5;
    y *= 0x2a526859u;
    return y ^ (y >> 16);
}
unsigned f5845(unsigned x)
{
    unsigned y = x * 0x215c8223u + 0xac55f4b3u;
    y ^= y >> 13;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x4699ea71u; else y ^= 0xb79721e9u;
    y -= x >> 3;
    y *= 0x9ae49e6fu;
    return y ^ (y >> 16);
}
unsigned f5846(unsigned x)
{
    unsigned y = x * 0xecdc9789u + 0xcb482521u;
    y ^= y >> 5;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xa18e0d47u; else y ^= 0x1bab2b07u;
    y -= x >> 6;
    y *= 0xfd67a435u;
    return y ^ (y >> 16);
}
unsigned f5847(unsigned x)
{
    unsigned y = x * 0x6d6b7f1fu + 0x46b473ffu;
    y ^= y >> 13;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x8c6745cdu; else y ^= 0x07051015u;
    y -= x >> 3;
    y *= 0x4d4c6f2bu;
    return y ^ (y >> 16);
}
unsigned f5848(unsigned x)
{
    unsigned y = x * 0x11568265u + 0xfae82ccdu;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x460fb983u; else y ^= 0x1bc3c893u;
    y -= x >> 4;
    y *= 0xee2b60d1u;
    return y ^ (y >> 16);
}
unsigned f5849(unsigned x)
{
    unsigned y = x * 0xcaf6f6dbu + 0xf0f9b70bu;
    y ^= y >> 5;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x0d9a79e9u; else y ^= 0x0d5ac801u;
    y -= x >> 3;
    y *= 0x4a5da6a7u;
    return y ^ (y >> 16);
}
unsigned f5850(unsigned x)
{
    unsigned y = x * 0xf3809e01u + 0x11e77639u;
    y ^= y >> 13;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x0ea8e47fu; else y ^= 0x6afbdddfu;
    y -= x >> 1;
    y *= 0x84519a2du;
    return y ^ (y >> 16);
}
unsigned f5851(unsigned x)
{
    unsigned y = x * 0xf2b30557u + 0xd85da9d7u;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x9ceb02c5u; else y ^= 0x528015adu;
    y -= x >> 1;
    y *= 0xd7f220e3u;
    return y ^ (y >> 16);
}
unsigned f5852(unsigned x)
{
    unsigned y = x * 0x9e05e65du + 0x9bdb4d65u;
    y ^= y >> 12;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xaf12ea3bu; else y ^= 0x314796ebu;
    y -= x >> 4;
    y *= 0x30390c49u;
    return y ^ (y >> 16);
}
unsigned f5853(unsigned x)
{
    unsigned y = x * 0xf2a88693u + 0xd1adf863u;
    y ^= y >> 9;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x88531c61u; else y ^= 0xb0488519u;
    y -= x >> 4;
    y *= 0x71c479dfu;
    return y ^ (y >> 16);
}
unsigned f5854(unsigned x)
{
    unsigned y = x * 0xe46c1779u + 0xcffcbe51u;
    y ^= y >> 5;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x543fe6b7u; else y ^= 0xfe44dfb7u;
    y -= x >> 4;
    y *= 0xbe073325u;
    return y ^ (y >> 16);
}
unsigned f5855(unsigned x)
{
    unsigned y = x * 0xa871168fu + 0xacda0eafu;
    y ^= y >> 10;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xd3abc2bdu; else y ^= 0xcedf6245u;
    y -= x >> 6;
    y *= 0xab6c0d9bu;
    return y ^ (y >> 16);
}
unsigned f5856(unsigned x)
{
    unsigned y = x * 0xd52fad55u + 0xaf1494fdu;
    y ^= y >> 13;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x49d6b5f3u; else y ^= 0x07076443u;
    y -= x >> 5;
    y *= 0xcd844ac1u;
    return y ^ (y >> 16);
}
unsigned f5857(unsigned x)
{
    unsigned y = x * 0x1a33114bu + 0xe03f18bbu;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x5008b1d9u; else y ^= 0x1ef3b931u;
    y -= x >> 1;
    y *= 0x1d18f817u;
    return y ^ (y >> 16);
}
unsigned f5858(unsigned x)
{
    unsigned y = x * 0xe09fe3f1u + 0x97275d69u;
    y ^= y >> 3;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x426ef3efu; else y ^= 0x2fa4908fu;
    y -= x >> 4;
    y *= 0x8ab74f1du;
    return y ^ (y >> 16);
}
unsigned f5859(unsigned x)
{
    unsigned y = x * 0x0a5d92c7u + 0xb7b40287u;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x4bd465b5u; else y ^= 0x5da455ddu;
    y -= x >> 2;
    y *= 0x77101553u;
    return y ^ (y >> 16);
}
unsigned f5860(unsigned x)
{
    unsigned y = x * 0xf07ab74du + 0xd8e16395u;
    y ^= y >> 13;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xde8cfcabu; else y ^= 0x4c7f909bu;
    y -= x >> 3;
    y *= 0xa341fc39u;
    return y ^ (y >> 16);
}
unsigned f5861(unsigned x)
{
    unsigned y = x * 0xe2247703u + 0xf3557813u;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x57ac1a51u; else y ^= 0x6e2bc449u;
    y -= x >> 7;
    y *= 0x97e7014fu;
    return y ^ (y >> 16);
}
unsigned f5862(unsigned x)
{
    unsigned y = x * 0x6c48e369u + 0x9ac2b381u;
    y ^= y >> 13;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xce5dec27u; else y ^= 0xc7555067u;
    y -= x >> 1;
    y *= 0x347cce15u;
    return y ^ (y >> 16);
}
unsigned f5863(unsigned x)
{
    unsigned y = x * 0xcebc59ffu + 0x8211e55fu;
    y ^= y >> 13;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x5bfbcbadu; else y ^= 0x154c5075u;
    y -= x >> 6;
    y *= 0x4180180bu;
    return y ^ (y >> 16);
}
unsigned f5864(unsigned x)
{
    unsigned y = x * 0xe679e445u + 0x160b192du;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xaa339e63u; else y ^= 0x94087bf3u;
    y -= x >> 3;
    y *= 0x2e5300b1u;
    return y ^ (y >> 16);
}
unsigned f5865(unsigned x)
{
    unsigned y = x * 0xad5697bbu + 0xc3f5766bu;
    y ^= y >> 8;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xfb5a35c9u; else y ^= 0xe27c0661u;
    y -= x >> 7;
    y *= 0xc8c67587u;
    return y ^ (y >> 16);
}
unsigned f5866(unsigned x)
{
    unsigned y = x * 0xee3ff5e1u + 0xf9662099u;
    y ^= y >> 5;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x5dc0af5fu; else y ^= 0x212d7f3fu;
    y -= x >> 1;
    y *= 0x66de900du;
    return y ^ (y >> 16);
}
unsigned f5867(unsigned x)
{
    unsigned y = x * 0x21dd4c37u + 0x80361737u;
    y ^= y >> 6;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xfda4d4a5u; else y ^= 0x52d0b20du;
    y -= x >> 6;
    y *= 0xdc29f5c3u;
    return y ^ (y >> 16);
}
unsigned f5868(unsigned x)
{
    unsigned y = x * 0x422c143du + 0x7d5715c5u;
    y ^= y >> 3;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xc2147b1bu; else y ^= 0xb056864bu;
    y -= x >> 6;
    y *= 0x5ac43829u;
    return y ^ (y >> 16);
}
unsigned f5869(unsigned x)
{
    unsigned y = x * 0xf46f5373u + 0x7aff73c3u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x3fdbe441u; else y ^= 0xf9abdf79u;
    y -= x >> 4;
    y *= 0x3cdb34bfu;
    return y ^ (y >> 16);
}
unsigned f5870(unsigned x)
{
    unsigned y = x * 0x5f89fb59u + 0x766504b1u;
    y ^= y >> 15;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0xc2571d97u; else y ^= 0x421f7d17u;
    y -= x >> 1;
    y *= 0x564f7505u;
    return y ^ (y >> 16);
}
unsigned f5871(unsigned x)
{
    unsigned y = x * 0x919c496fu + 0x56fef80fu;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x64be609du; else y ^= 0x3b26daa5u;
    y -= x >> 2;
    y *= 0x06c78e7bu;
    return y ^ (y >> 16);
}
unsigned f5872(unsigned x)
{
    unsigned y = x * 0x2a7c2735u + 0x7106b95du;
    y ^= y >> 7;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x274572d3u; else y ^= 0x01fa0fa3u;
    y -= x >> 3;
    y *= 0x834e82a1u;
    return y ^ (y >> 16);
}
unsigned f5873(unsigned x)
{
    unsigned y = x * 0x49608a2bu + 0x2eafd01bu;
    y ^= y >> 3;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x422605b9u; else y ^= 0xe43eaf91u;
    y -= x >> 4;
    y *= 0xe3551ef7u;
    return y ^ (y >> 16);
}
unsigned f5874(unsigned x)
{
    unsigned y = x * 0x2ad7d3d1u + 0xa34ebfc9u;
    y ^= y >> 10;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xe56d16cfu; else y ^= 0xddb9a9efu;
    y -= x >> 6;
    y *= 0x17ae5cfdu;
    return y ^ (y >> 16);
}
unsigned f5875(unsigned x)
{
    unsigned y = x * 0xa8e131a7u + 0x1166e7e7u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xc7234f95u; else y ^= 0xacc02a3du;
    y -= x >> 2;
    y *= 0x42dec233u;
    return y ^ (y >> 16);
}
unsigned f5876(unsigned x)
{
    unsigned y = x * 0x99c0fd2du + 0x405763f5u;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x8a28658bu; else y ^= 0xb4df77fbu;
    y -= x >> 6;
    y *= 0xa0d6c019u;
    return y ^ (y >> 16);
}
unsigned f5877(unsigned x)
{
    unsigned y = x * 0x0ae81be3u + 0x501eeb73u;
    y ^= y >> 10;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xd6d97a31u; else y ^= 0x6ef3d6a9u;
    y -= x >> 4;
    y *= 0x78f0142fu;
    return y ^ (y >> 16);
}
unsigned f5878(unsigned x)
{
    unsigned y = x * 0x3c065f49u + 0x796eb1e1u;
    y ^= y >> 5;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x235a7b07u; else y ^= 0x4ba665c7u;
    y -= x >> 2;
    y *= 0x27c627f5u;
    return y ^ (y >> 16);
}
unsigned f5879(unsigned x)
{
    unsigned y = x * 0x3b1fe4dfu + 0x460446bfu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x541a818du; else y ^= 0xa10a00d5u;
    y -= x >> 2;
    y *= 0x574170ebu;
    return y ^ (y >> 16);
}
unsigned f5880(unsigned x)
{
    unsigned y = x * 0xc53d7625u + 0x3902758du;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xbdeb3343u; else y ^= 0xedcf1f53u;
    y -= x >> 2;
    y *= 0xa9edd091u;
    return y ^ (y >> 16);
}
unsigned f5881(unsigned x)
{
    unsigned y = x * 0xc80fe89bu + 0x08c125cbu;
    y ^= y >> 15;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x59c321a9u; else y ^= 0x5c46b4c1u;
    y -= x >> 1;
    y *= 0xa373f467u;
    return y ^ (y >> 16);
}
unsigned f5882(unsigned x)
{
    unsigned y = x * 0x3f9e7dc1u + 0x634c3af9u;
    y ^= y >> 6;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x57032a3fu; else y ^= 0x6d2c109fu;
    y -= x >> 5;
    y *= 0x22cdb5edu;
    return y ^ (y >> 16);
}
unsigned f5883(unsigned x)
{
    unsigned y = x * 0x5fd84317u + 0x2c897497u;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x5bd6d685u; else y ^= 0xfdedbe6du;
    y -= x >> 1;
    y *= 0x838d7aa3u;
    return y ^ (y >> 16);
}
unsigned f5884(unsigned x)
{
    unsigned y = x * 0xb4a0721du + 0x28bd4e25u;
    y ^= y >> 13;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xdc07bbfbu; else y ^= 0xe7ed65abu;
    y -= x >> 5;
    y *= 0x22509409u;
    return y ^ (y >> 16);
}
unsigned f5885(unsigned x)
{
    unsigned y = x * 0x53add053u + 0x87e6df23u;
    y ^= y >> 10;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xad5bdc21u; else y ^= 0x2deea9d9u;
    y -= x >> 3;
    y *= 0xbd349f9fu;
    return y ^ (y >> 16);
}
unsigned f5886(unsigned x)
{
    unsigned y = x * 0x12550f39u + 0xb62abb11u;
    y ^= y >> 11;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x95570477u; else y ^= 0x82ad0a77u;
    y -= x >> 4;
    y *= 0xabe7e6e5u;
    return y ^ (y >> 16);
}
unsigned f5887(unsigned x)
{
    unsigned y = x * 0x1e162c4fu + 0xa344d16fu;
    y ^= y >> 14;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xa6f72e7du; else y ^= 0xd750c305u;
    y -= x >> 6;
    y *= 0x63acbf5bu;
    return y ^ (y >> 16);
}
unsigned f5888(unsigned x)
{
    unsigned y = x * 0x0984d115u + 0x4eb94dbdu;
    y ^= y >> 5;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x17c3dfb3u; else y ^= 0x023aab03u;
    y -= x >> 1;
    y *= 0xda67ea81u;
    return y ^ (y >> 16);
}
unsigned f5889(unsigned x)
{
    unsigned y = x * 0x87e3b30bu + 0x403c777bu;
    y ^= y >> 5;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x6a488999u; else y ^= 0x5e5f15f1u;
    y -= x >> 2;
    y *= 0x5091f5d7u;
    return y ^ (y >> 16);
}
unsigned f5890(unsigned x)
{
    unsigned y = x * 0x608af3b1u + 0x9b899229u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x98d1e9afu; else y ^= 0xf127b34fu;
    y -= x >> 2;
    y *= 0x84a39addu;
    return y ^ (y >> 16);
}
unsigned f5891(unsigned x)
{
    unsigned y = x * 0xc7f18087u + 0x24a0bd47u;
    y ^= y >> 13;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xfe066975u; else y ^= 0x20946e9du;
    y -= x >> 7;
    y *= 0x83551f13u;
    return y ^ (y >> 16);
}
unsigned f5892(unsigned x)
{
    unsigned y = x * 0xf6f1730du + 0xbd23d455u;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x41b17e6bu; else y ^= 0xbd134f5bu;
    y -= x >> 1;
    y *= 0xdec8b3f9u;
    return y ^ (y >> 16);
}
unsigned f5893(unsigned x)
{
    unsigned y = x * 0xb99f70c3u + 0x154a4ed3u;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x3eda0a11u; else y ^= 0x0a475909u;
    y -= x >> 7;
    y *= 0x4377d70fu;
    return y ^ (y >> 16);
}
unsigned f5894(unsigned x)
{
    unsigned y = x * 0x75cd0b29u + 0x6aa42041u;
    y ^= y >> 4;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xdcfbb9e7u; else y ^= 0xf7b66b27u;
    y -= x >> 4;
    y *= 0xd47bb1d5u;
    return y ^ (y >> 16);
}
unsigned f5895(unsigned x)
{
    unsigned y = x * 0x060e1fbfu + 0xaca3981fu;
    y ^= y >> 6;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xe0fb676du; else y ^= 0xce162135u;
    y -= x >> 1;
    y *= 0xa18879cbu;
    return y ^ (y >> 16);
}
unsigned f5896(unsigned x)
{
    unsigned y = x * 0x68d93805u + 0x2aa641edu;
    y ^= y >> 15;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xfb2e7823u; else y ^= 0xa7afb2b3u;
    y -= x >> 3;
    y *= 0x97b3d071u;
    return y ^ (y >> 16);
}
unsigned f5897(unsigned x)
{
    unsigned y = x * 0xdc1ae97bu + 0x78f4c52bu;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x7e8d3d89u; else y ^= 0x0a12d321u;
    y -= x >> 5;
    y *= 0xb2de2347u;
    return y ^ (y >> 16);
}
unsigned f5898(unsigned x)
{
    unsigned y = x * 0x3c5435a1u + 0x71f1c559u;
    y ^= y >> 10;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x69e8551fu; else y ^= 0x550f91ffu;
    y -= x >> 1;
    y *= 0xa0570bcdu;
    return y ^ (y >> 16);
}
unsigned f5899(unsigned x)
{
    unsigned y = x * 0x931be9f7u + 0x8e6fc1f7u;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x6eb90865u; else y ^= 0x66af3acdu;
    y -= x >> 4;
    y *= 0xa414af83u;
    return y ^ (y >> 16);
}
unsigned f5900(unsigned x)
{
    unsigned y = x * 0x5b9afffdu + 0x33e5f685u;
    y ^= y >> 3;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x99e4acdbu; else y ^= 0x3da4350bu;
    y -= x >> 7;
    y *= 0x18961fe9u;
    return y ^ (y >> 16);
}
unsigned f5901(unsigned x)
{
    unsigned y = x * 0x545bfd33u + 0x78fc3a83u;
    y ^= y >> 5;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xe18b0401u; else y ^= 0x7b68e439u;
    y -= x >> 3;
    y *= 0x7e48ba7fu;
    return y ^ (y >> 16);
}
unsigned f5902(unsigned x)
{
    unsigned y = x * 0x6c855319u + 0x30a5e171u;
    y ^= y >> 7;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x4fb79b57u; else y ^= 0xdd0587d7u;
    y -= x >> 1;
    y *= 0x720888c5u;
    return y ^ (y >> 16);
}
unsigned f5903(unsigned x)
{
    unsigned y = x * 0xa756bf2fu + 0x39c39acfu;
    y ^= y >> 9;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x7c8e2c5du; else y ^= 0x05351b65u;
    y -= x >> 4;
    y *= 0x3b13a03bu;
    return y ^ (y >> 16);
}
unsigned f5904(unsigned x)
{
    unsigned y = x * 0x6381aaf5u + 0x0d04521du;
    y ^= y >> 4;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xbb49fc93u; else y ^= 0xb4613663u;
    y -= x >> 2;
    y *= 0x9f888261u;
    return y ^ (y >> 16);
}
unsigned f5905(unsigned x)
{
    unsigned y = x * 0x7cb48bebu + 0xbc7d0edbu;
    y ^= y >> 9;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x74283d79u; else y ^= 0xbaacec51u;
    y -= x >> 2;
    y *= 0x83477cb7u;
    return y ^ (y >> 16);
}
unsigned f5906(unsigned x)
{
    unsigned y = x * 0xec714391u + 0x002fd489u;
    y ^= y >> 12;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xd2156c8fu; else y ^= 0xfe06acafu;
    y -= x >> 4;
    y *= 0x2fcf08bdu;
    return y ^ (y >> 16);
}
unsigned f5907(unsigned x)
{
    unsigned y = x * 0x14067f67u + 0xf07982a7u;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0xddb5b355u; else y ^= 0xc9f922fdu;
    y -= x >> 1;
    y *= 0x346b2bf3u;
    return y ^ (y >> 16);
}
unsigned f5908(unsigned x)
{
    unsigned y = x * 0x644418edu + 0xa31eb4b5u;
    y ^= y >> 12;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x8820474bu; else y ^= 0xb8b316bbu;
    y -= x >> 1;
    y *= 0x44cfd7d9u;
    return y ^ (y >> 16);
}
unsigned f5909(unsigned x)
{
    unsigned y = x * 0xd84275a3u + 0x716fa233u;
    y ^= y >> 10;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xb665c9f1u; else y ^= 0xcc7e4b69u;
    y -= x >> 6;
    y *= 0x88f649efu;
    return y ^ (y >> 16);
}
unsigned f5910(unsigned x)
{
    unsigned y = x * 0x5f54e709u + 0x2dbafea1u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x43b9a8c7u; else y ^= 0x369d6087u;
    y -= x >> 2;
    y *= 0x23d56bb5u;
    return y ^ (y >> 16);
}
unsigned f5911(unsigned x)
{
    unsigned y = x * 0x0eff0a9fu + 0x6c07d97fu;
    y ^= y >> 6;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xdad67d4du; else y ^= 0xbc48b195u;
    y -= x >> 6;
    y *= 0x7f4d32abu;
    return y ^ (y >> 16);
}
unsigned f5912(unsigned x)
{
    unsigned y = x * 0x788529e5u + 0x2dce7e4du;
    y ^= y >> 7;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xa7f56d03u; else y ^= 0x1c423613u;
    y -= x >> 2;
    y *= 0xda5d0051u;
    return y ^ (y >> 16);
}
unsigned f5913(unsigned x)
{
    unsigned y = x * 0xf66f9a5bu + 0x2a28548bu;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xeb708969u; else y ^= 0x37386181u;
    y -= x >> 4;
    y *= 0xdb7d0227u;
    return y ^ (y >> 16);
}
unsigned f5914(unsigned x)
{
    unsigned y = x * 0xe5191d81u + 0x83aebfb9u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x91e82fffu; else y ^= 0x7af0035fu;
    y -= x >> 4;
    y *= 0x33b291adu;
    return y ^ (y >> 16);
}
unsigned f5915(unsigned x)
{
    unsigned y = x * 0xae2040d7u + 0x7300ff57u;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xd9836a45u; else y ^= 0x1bed272du;
    y -= x >> 3;
    y *= 0xdfb79463u;
    return y ^ (y >> 16);
}
unsigned f5916(unsigned x)
{
    unsigned y = x * 0x0953bdddu + 0x30a90ee5u;
    y ^= y >> 14;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xe4a34dbbu; else y ^= 0x7312f46bu;
    y -= x >> 3;
    y *= 0xfb4cdbc9u;
    return y ^ (y >> 16);
}
unsigned f5917(unsigned x)
{
    unsigned y = x * 0x0671da13u + 0xaad785e3u;
    y ^= y >> 7;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x99215be1u; else y ^= 0x4c728e99u;
    y -= x >> 3;
    y *= 0x978f855fu;
    return y ^ (y >> 16);
}
unsigned f5918(unsigned x)
{
    unsigned y = x * 0x09d2c6f9u + 0x432e77d1u;
    y ^= y >> 6;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x7ff0e237u; else y ^= 0x8a40f537u;
    y -= x >> 3;
    y *= 0x47e95aa5u;
    return y ^ (y >> 16);
}
unsigned f5919(unsigned x)
{
    unsigned y = x * 0x12d6020fu + 0x5e93542fu;
    y ^= y >> 7;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x33bb5a3du; else y ^= 0x22abe3c5u;
    y -= x >> 2;
    y *= 0x51f4311bu;
    return y ^ (y >> 16);
}
unsigned f5920(unsigned x)
{
    unsigned y = x * 0x15aab4d5u + 0xecbfc67du;
    y ^= y >> 13;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x7dcfc973u; else y ^= 0xa105b1c3u;
    y -= x >> 5;
    y *= 0x4b684a41u;
    return y ^ (y >> 16);
}
unsigned f5921(unsigned x)
{
    unsigned y = x * 0x1acb14cbu + 0xa709963bu;
    y ^= y >> 9;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x377d2159u; else y ^= 0xe28032b1u;
    y -= x >> 1;
    y *= 0xa5edb397u;
    return y ^ (y >> 16);
}
unsigned f5922(unsigned x)
{
    unsigned y = x * 0xe542c371u + 0x8d9986e9u;
    y ^= y >> 6;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x92af9f6fu; else y ^= 0x346e960fu;
    y -= x >> 3;
    y *= 0xe368a69du;
    return y ^ (y >> 16);
}
unsigned f5923(unsigned x)
{
    unsigned y = x * 0x45982e47u + 0x90093807u;
    y ^= y >> 9;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x3f692d35u; else y ^= 0x35c6475du;
    y -= x >> 5;
    y *= 0x1e18e8d3u;
    return y ^ (y >> 16);
}
unsigned f5924(unsigned x)
{
    unsigned y = x * 0xa9f0eecdu + 0x42200515u;
    y ^= y >> 8;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x2c6cc02bu; else y ^= 0x5756ce1bu;
    y -= x >> 7;
    y *= 0xe6a42bb9u;
    return y ^ (y >> 16);
}
unsigned f5925(unsigned x)
{
    unsigned y = x * 0x1cc92a83u + 0x6f26e593u;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x1034b9d1u; else y ^= 0x7df0adc9u;
    y -= x >> 6;
    y *= 0x66e36ccfu;
    return y ^ (y >> 16);
}
unsigned f5926(unsigned x)
{
    unsigned y = x * 0x6a55f2e9u + 0x3e0b4d01u;
    y ^= y >> 11;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0xac0c47a7u; else y ^= 0x8f7345e7u;
    y -= x >> 1;
    y *= 0xeb0b5595u;
    return y ^ (y >> 16);
}
unsigned f5927(unsigned x)
{
    unsigned y = x * 0xc16aa57fu + 0xd6490adfu;
    y ^= y >> 10;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x85e3c32du; else y ^= 0x8779b1f5u;
    y -= x >> 5;
    y *= 0x9b879b8bu;
    return y ^ (y >> 16);
}
unsigned f5928(unsigned x)
{
    unsigned y = x * 0x87794bc5u + 0x01532aadu;
    y ^= y >> 8;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0xd63811e3u; else y ^= 0x821ea973u;
    y -= x >> 6;
    y *= 0x00a16031u;
    return y ^ (y >> 16);
}
unsigned f5929(unsigned x)
{
    unsigned y = x * 0x7005fb3bu + 0x8df3d3ebu;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x4e250549u; else y ^= 0xeb0f5fe1u;
    y -= x >> 1;
    y *= 0x0dc89107u;
    return y ^ (y >> 16);
}
unsigned f5930(unsigned x)
{
    unsigned y = x * 0xe6a53561u + 0x32db2a19u;
    y ^= y >> 8;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x567abadfu; else y ^= 0x1ce564bfu;
    y -= x >> 3;
    y *= 0x9d18478du;
    return y ^ (y >> 16);
}
unsigned f5931(unsigned x)
{
    unsigned y = x * 0xaf5d47b7u + 0xc3552cb7u;
    y ^= y >> 14;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x2b6dfc25u; else y ^= 0x287f838du;
    y -= x >> 2;
    y *= 0xa46e2943u;
    return y ^ (y >> 16);
}
unsigned f5932(unsigned x)
{
    unsigned y = x * 0xfc02abbdu + 0xacde9745u;
    y ^= y >> 11;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xf13b9e9bu; else y ^= 0xa5d1a3cbu;
    y -= x >> 1;
    y *= 0xb42cc7a9u;
    return y ^ (y >> 16);
}
unsigned f5933(unsigned x)
{
    unsigned y = x * 0x45e766f3u + 0x5610c143u;
    y ^= y >> 13;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x3cd6e3c1u; else y ^= 0x4763a8f9u;
    y -= x >> 6;
    y *= 0xac81003fu;
    return y ^ (y >> 16);
}
unsigned f5934(unsigned x)
{
    unsigned y = x * 0xb1f56ad9u + 0x071c7e31u;
    y ^= y >> 10;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xc07ad917u; else y ^= 0xdf775297u;
    y -= x >> 1;
    y *= 0xb8c25c85u;
    return y ^ (y >> 16);
}
unsigned f5935(unsigned x)
{
    unsigned y = x * 0xd20bf4efu + 0xf1cbfd8fu;
    y ^= y >> 6;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x86b6b81du; else y ^= 0x898d1c25u;
    y -= x >> 6;
    y *= 0xb94671fbu;
    return y ^ (y >> 16);
}
unsigned f5936(unsigned x)
{
    unsigned y = x * 0xe937eeb5u + 0xaac3aaddu;
    y ^= y >> 6;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x974d4653u; else y ^= 0x2cc01d23u;
    y -= x >> 4;
    y *= 0x02bf4221u;
    return y ^ (y >> 16);
}
unsigned f5937(unsigned x)
{
    unsigned y = x * 0xa11f4dabu + 0x5f7a0d9bu;
    y ^= y >> 10;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xb7ff3539u; else y ^= 0x7b30e911u;
    y -= x >> 3;
    y *= 0xeefc9a77u;
    return y ^ (y >> 16);
}
unsigned f5938(unsigned x)
{
    unsigned y = x * 0x0db77351u + 0x3c1ea949u;
    y ^= y >> 5;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x6818824fu; else y ^= 0x60776f6fu;
    y -= x >> 5;
    y *= 0xd5a8747du;
    return y ^ (y >> 16);
}
unsigned f5939(unsigned x)
{
    unsigned y = x * 0x211e8d27u + 0x3a67dd67u;
    y ^= y >> 4;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xe858d715u; else y ^= 0x6cd3dbbdu;
    y -= x >> 1;
    y *= 0xd45655b3u;
    return y ^ (y >> 16);
}
unsigned f5940(unsigned x)
{
    unsigned y = x * 0xfc2ff4adu + 0xe5ffc575u;
    y ^= y >> 8;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x498ee90bu; else y ^= 0xa496757bu;
    y -= x >> 2;
    y *= 0x03fdaf99u;
    return y ^ (y >> 16);
}
unsigned f5941(unsigned x)
{
    unsigned y = x * 0x092b8f63u + 0xf50818f3u;
    y ^= y >> 12;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xcafed9b1u; else y ^= 0x22f68029u;
    y -= x >> 2;
    y *= 0x86b73fafu;
    return y ^ (y >> 16);
}
unsigned f5942(unsigned x)
{
    unsigned y = x * 0x34882ec9u + 0xd2ed0b61u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x766b9687u; else y ^= 0xa5501b47u;
    y -= x >> 7;
    y *= 0xeb556f75u;
    return y ^ (y >> 16);
}
unsigned f5943(unsigned x)
{
    unsigned y = x * 0x14c8f05fu + 0xd97f2c3fu;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x925b390du; else y ^= 0x47812255u;
    y -= x >> 5;
    y *= 0xed2fb46bu;
    return y ^ (y >> 16);
}
unsigned f5944(unsigned x)
{
    unsigned y = x * 0x14ed9da5u + 0xe00c470du;
    y ^= y >> 13;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x63ee66c3u; else y ^= 0xebdd0cd3u;
    y -= x >> 5;
    y *= 0x4538f011u;
    return y ^ (y >> 16);
}
unsigned f5945(unsigned x)
{
    unsigned y = x * 0xedd60c1bu + 0x71ef434bu;
    y ^= y >> 3;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x8062b129u; else y ^= 0xe8efce41u;
    y -= x >> 4;
    y *= 0x4638cfe7u;
    return y ^ (y >> 16);
}
unsigned f5946(unsigned x)
{
    unsigned y = x * 0x99b07d41u + 0x55cf0479u;
    y ^= y >> 14;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xcb17f5bfu; else y ^= 0x1507b61fu;
    y -= x >> 6;
    y *= 0x08c02d6du;
    return y ^ (y >> 16);
}
unsigned f5947(unsigned x)
{
    unsigned y = x * 0xa14afe97u + 0x84844a17u;
    y ^= y >> 13;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xdfb0be05u; else y ^= 0x133e4fedu;
    y -= x >> 3;
    y *= 0x2c306e23u;
    return y ^ (y >> 16);
}
unsigned f5948(unsigned x)
{
    unsigned y = x * 0xdddfc99du + 0x325e8fa5u;
    y ^= y >> 3;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x40a59f7bu; else y ^= 0x4f78432bu;
    y -= x >> 7;
    y *= 0x58ede389u;
    return y ^ (y >> 16);
}
unsigned f5949(unsigned x)
{
    unsigned y = x * 0xbab4a3d3u + 0x8f3feca3u;
    y ^= y >> 15;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xe1639ba1u; else y ^= 0x4e943359u;
    y -= x >> 2;
    y *= 0xec952b1fu;
    return y ^ (y >> 16);
}
unsigned f5950(unsigned x)
{
    unsigned y = x * 0x58a53eb9u + 0x51c7f491u;
    y ^= y >> 5;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xb7cd7ff7u; else y ^= 0x4dc09ff7u;
    y -= x >> 6;
    y *= 0x3bcb8e65u;
    return y ^ (y >> 16);
}
unsigned f5951(unsigned x)
{
    unsigned y = x * 0xe27097cfu + 0x6f8596efu;
    y ^= y >> 9;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x9bb845fdu; else y ^= 0x8fb0c485u;
    y -= x >> 1;
    y *= 0xce0262dbu;
    return y ^ (y >> 16);
}
unsigned f5952(unsigned x)
{
    unsigned y = x * 0x93615895u + 0x7fe7ff3du;
    y ^= y >> 12;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x0bba7333u; else y ^= 0x98287883u;
    y -= x >> 1;
    y *= 0x96456a01u;
    return y ^ (y >> 16);
}
unsigned f5953(unsigned x)
{
    unsigned y = x * 0x9aa9368bu + 0xa16674fbu;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x25667919u; else y ^= 0xe6170f71u;
    y -= x >> 3;
    y *= 0xa0ec3157u;
    return y ^ (y >> 16);
}
unsigned f5954(unsigned x)
{
    unsigned y = x * 0xd4875331u + 0x40173ba9u;
    y ^= y >> 13;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x6bc8152fu; else y ^= 0xea3938cfu;
    y -= x >> 1;
    y *= 0xa8c6725du;
    return y ^ (y >> 16);
}
unsigned f5955(unsigned x)
{
    unsigned y = x * 0x77119c07u + 0x42ad72c7u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x89bcb0f5u; else y ^= 0xf3f9e01du;
    y -= x >> 7;
    y *= 0xb71b7293u;
    return y ^ (y >> 16);
}
unsigned f5956(unsigned x)
{
    unsigned y = x * 0xfb392a8du + 0xd695f5d5u;
    y ^= y >> 6;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x467ec1ebu; else y ^= 0x080a0cdbu;
    y -= x >> 3;
    y *= 0x08946379u;
    return y ^ (y >> 16);
}
unsigned f5957(unsigned x)
{
    unsigned y = x * 0xeb61a443u + 0xc5ab3c53u;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x117c2991u; else y ^= 0xfbe7c289u;
    y -= x >> 2;
    y *= 0x1de9c28fu;
    return y ^ (y >> 16);
}
unsigned f5958(unsigned x)
{
    unsigned y = x * 0x87a39aa9u + 0xdfb839c1u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x0f4f9567u; else y ^= 0x374be0a7u;
    y -= x >> 5;
    y *= 0xd1ebb955u;
    return y ^ (y >> 16);
}
unsigned f5959(unsigned x)
{
    unsigned y = x * 0x8c91eb3fu + 0xffc23d9fu;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x1c74deedu; else y ^= 0x103702b5u;
    y -= x >> 4;
    y *= 0xb73d7d4bu;
    return y ^ (y >> 16);
}
unsigned f5960(unsigned x)
{
    unsigned y = x * 0x8c1a1f85u + 0x80d1d36du;
    y ^= y >> 6;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xfb106ba3u; else y ^= 0x48156033u;
    y -= x >> 3;
    y *= 0x8edbaff1u;
    return y ^ (y >> 16);
}
unsigned f5961(unsigned x)
{
    unsigned y = x * 0x60d7ccfbu + 0xffb2a2abu;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x87e18d09u; else y ^= 0xb031aca1u;
    y -= x >> 3;
    y *= 0x8d45bec7u;
    return y ^ (y >> 16);
}
unsigned f5962(unsigned x)
{
    unsigned y = x * 0x02f2f521u + 0xfee24ed9u;
    y ^= y >> 15;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x8f37e09fu; else y ^= 0xd96ef77fu;
    y -= x >> 2;
    y *= 0x0ee2434du;
    return y ^ (y >> 16);
}
unsigned f5963(unsigned x)
{
    unsigned y = x * 0x9a616577u + 0xd7a65777u;
    y ^= y >> 15;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x5d83afe5u; else y ^= 0xdf018c4du;
    y -= x >> 1;
    y *= 0x7cf66303u;
    return y ^ (y >> 16);
}
unsigned f5964(unsigned x)
{
    unsigned y = x * 0xc523177du + 0x4700f805u;
    y ^= y >> 9;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x9fd9505bu; else y ^= 0x459ed28bu;
    y -= x >> 4;
    y *= 0x2b482f69u;
    return y ^ (y >> 16);
}
unsigned f5965(unsigned x)
{
    unsigned y = x * 0xd8d190b3u + 0x46fd0803u;
    y ^= y >> 10;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x477f8381u; else y ^= 0x805c2db9u;
    y -= x >> 2;
    y *= 0x134405ffu;
    return y ^ (y >> 16);
}
unsigned f5966(unsigned x)
{
    unsigned y = x * 0x1d9a4299u + 0xb488daf1u;
    y ^= y >> 3;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x1860d6d7u; else y ^= 0x6234dd57u;
    y -= x >> 4;
    y *= 0x343cf045u;
    return y ^ (y >> 16);
}
unsigned f5967(unsigned x)
{
    unsigned y = x * 0xcd7beaafu + 0xefd8204fu;
    y ^= y >> 12;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x04f803ddu; else y ^= 0x86eedce5u;
    y -= x >> 3;
    y *= 0x392003bbu;
    return y ^ (y >> 16);
}
unsigned f5968(unsigned x)
{
    unsigned y = x * 0xb55ef275u + 0x2104c39du;
    y ^= y >> 4;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xab0f5013u; else y ^= 0xffd6c3e3u;
    y -= x >> 6;
    y *= 0x82b2c1e1u;
    return y ^ (y >> 16);
}
unsigned f5969(unsigned x)
{
    unsigned y = x * 0xde60cf6bu + 0x8466cc5bu;
    y ^= y >> 13;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xdb6aecf9u; else y ^= 0x408aa5d1u;
    y -= x >> 6;
    y *= 0x0a347837u;
    return y ^ (y >> 16);
}
unsigned f5970(unsigned x)
{
    unsigned y = x * 0x546a6311u + 0x09db3e09u;
    y ^= y >> 10;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x4336580fu; else y ^= 0xd5cbf22fu;
    y -= x >> 1;
    y *= 0x6afaa03du;
    return y ^ (y >> 16);
}
unsigned f5971(unsigned x)
{
    unsigned y = x * 0x23e95ae7u + 0x17f1f827u;
    y ^= y >> 9;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xc0ccbad5u; else y ^= 0xcc10547du;
    y -= x >> 5;
    y *= 0xf2603f73u;
    return y ^ (y >> 16);
}
unsigned f5972(unsigned x)
{
    unsigned y = x * 0xb344906du + 0x57ba9635u;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xd6344acbu; else y ^= 0x4549943bu;
    y -= x >> 2;
    y *= 0x8c204759u;
    return y ^ (y >> 16);
}
unsigned f5973(unsigned x)
{
    unsigned y = x * 0xdd636923u + 0x7fa84fb3u;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0xba64a971u; else y ^= 0x851c74e9u;
    y -= x >> 7;
    y *= 0xedf2f56fu;
    return y ^ (y >> 16);
}
unsigned f5974(unsigned x)
{
    unsigned y = x * 0x59603689u + 0x13c4d821u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xef304447u; else y ^= 0x207e9607u;
    y -= x >> 1;
    y *= 0x38063335u;
    return y ^ (y >> 16);
}
unsigned f5975(unsigned x)
{
    unsigned y = x * 0x383d961fu + 0x6f2a3effu;
    y ^= y >> 12;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0xac68b4cdu; else y ^= 0xf1735315u;
    y -= x >> 1;
    y *= 0x88a8f62bu;
    return y ^ (y >> 16);
}
unsigned f5976(unsigned x)
{
    unsigned y = x * 0x4436d165u + 0x167bcfcdu;
    y ^= y >> 14;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x11962083u; else y ^= 0x615fa393u;
    y -= x >> 2;
    y *= 0x70419fd1u;
    return y ^ (y >> 16);
}
unsigned f5977(unsigned x)
{
    unsigned y = x * 0x06033ddbu + 0xbcd5f20bu;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x965998e9u; else y ^= 0x7c2cfb01u;
    y -= x >> 3;
    y *= 0xf7675da7u;
    return y ^ (y >> 16);
}
unsigned f5978(unsigned x)
{
    unsigned y = x * 0xd3249d01u + 0x7c6d0939u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xce527b7fu; else y ^= 0x7c3328dfu;
    y -= x >> 3;
    y *= 0xb3b6892du;
    return y ^ (y >> 16);
}
unsigned f5979(unsigned x)
{
    unsigned y = x * 0xbd187c57u + 0xf9d354d7u;
    y ^= y >> 11;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xf81ed1c5u; else y ^= 0x0aa138adu;
    y -= x >> 2;
    y *= 0x68b807e3u;
    return y ^ (y >> 16);
}
unsigned f5980(unsigned x)
{
    unsigned y = x * 0x3404955du + 0x6c9dd065u;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x27ceb13bu; else y ^= 0xb9dd51ebu;
    y -= x >> 4;
    y *= 0x98f3ab49u;
    return y ^ (y >> 16);
}
unsigned f5981(unsigned x)
{
    unsigned y = x * 0xe0362d93u + 0x49e01363u;
    y ^= y >> 3;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xdbe29b61u; else y ^= 0x37139819u;
    y -= x >> 5;
    y *= 0x680590dfu;
    return y ^ (y >> 16);
}
unsigned f5982(unsigned x)
{
    unsigned y = x * 0x4c8c7679u + 0x7cb73151u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xa0acddb7u; else y ^= 0xc5ec0ab7u;
    y -= x >> 5;
    y *= 0xf14e8225u;
    return y ^ (y >> 16);
}
unsigned f5983(unsigned x)
{
    unsigned y = x * 0xa8a5ed8fu + 0x26db99afu;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xc0adf1bdu; else y ^= 0xbd1f6545u;
    y -= x >> 3;
    y *= 0xef97549bu;
    return y ^ (y >> 16);
}
unsigned f5984(unsigned x)
{
    unsigned y = x * 0xdc68bc55u + 0xbef1f7fdu;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x1143dcf3u; else y ^= 0x5c62ff43u;
    y -= x >> 1;
    y *= 0xf0bf49c1u;
    return y ^ (y >> 16);
}
unsigned f5985(unsigned x)
{
    unsigned y = x * 0x8f3e184bu + 0x7c1313bbu;
    y ^= y >> 13;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x61c490d9u; else y ^= 0x63e3ac31u;
    y -= x >> 1;
    y *= 0x854d6f17u;
    return y ^ (y >> 16);
}
unsigned f5986(unsigned x)
{
    unsigned y = x * 0x5418a2f1u + 0x45c2b069u;
    y ^= y >> 6;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x1fdb4aefu; else y ^= 0xc3479b8fu;
    y -= x >> 3;
    y *= 0x967cfe1du;
    return y ^ (y >> 16);
}
unsigned f5987(unsigned x)
{
    unsigned y = x * 0x101dc9c7u + 0x454d6d87u;
    y ^= y >> 3;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x16c0f4b5u; else y ^= 0x71ef38ddu;
    y -= x >> 1;
    y *= 0x7e1cbc53u;
    return y ^ (y >> 16);
}
unsigned f5988(unsigned x)
{
    unsigned y = x * 0x9c8a264du + 0xa945a695u;
    y ^= y >> 8;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xf7a783abu; else y ^= 0x7bed0b9bu;
    y -= x >> 4;
    y *= 0x52595b39u;
    return y ^ (y >> 16);
}
unsigned f5989(unsigned x)
{
    unsigned y = x * 0xc528de03u + 0x9d975313u;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x48705951u; else y ^= 0x76ec9749u;
    y -= x >> 2;
    y *= 0x444ad84fu;
    return y ^ (y >> 16);
}
unsigned f5990(unsigned x)
{
    unsigned y = x * 0xcb760269u + 0xda6ae681u;
    y ^= y >> 7;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x9a85a327u; else y ^= 0x58003b67u;
    y -= x >> 5;
    y *= 0xa2dcdd15u;
    return y ^ (y >> 16);
}
unsigned f5991(unsigned x)
{
    unsigned y = x * 0xb343f0ffu + 0xe9cf305fu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x366ebaadu; else y ^= 0xf70e1375u;
    y -= x >> 7;
    y *= 0x3c6a1f0bu;
    return y ^ (y >> 16);
}
unsigned f5992(unsigned x)
{
    unsigned y = x * 0x807bb345u + 0x4fe23c2du;
    y ^= y >> 12;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0xe9778563u; else y ^= 0xde53d6f3u;
    y -= x >> 7;
    y *= 0x2822bfb1u;
    return y ^ (y >> 16);
}
unsigned f5993(unsigned x)
{
    unsigned y = x * 0x66505ebbu + 0x8af1316bu;
    y ^= y >> 13;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x0982d4c9u; else y ^= 0x4439b961u;
    y -= x >> 3;
    y *= 0xa515ac87u;
    return y ^ (y >> 16);
}
unsigned f5994(unsigned x)
{
    unsigned y = x * 0x66fd74e1u + 0x58c73399u;
    y ^= y >> 12;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x3fdfc65fu; else y ^= 0xab6c4a3fu;
    y -= x >> 2;
    y *= 0x6774ff0du;
    return y ^ (y >> 16);
}
unsigned f5995(unsigned x)
{
    unsigned y = x * 0x37e84337u + 0x44234237u;
    y ^= y >> 4;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xeeba23a5u; else y ^= 0x90f5550du;
    y -= x >> 4;
    y *= 0x8d6d5cc3u;
    return y ^ (y >> 16);
}
unsigned f5996(unsigned x)
{
    unsigned y = x * 0x18bc433du + 0x210d18c5u;
    y ^= y >> 14;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x3d7dc21bu; else y ^= 0x39cbc14bu;
    y -= x >> 5;
    y *= 0x3ba85729u;
    return y ^ (y >> 16);
}
unsigned f5997(unsigned x)
{
    unsigned y = x * 0xdcda7a73u + 0x40810ec3u;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xb744e341u; else y ^= 0x09127279u;
    y -= x >> 5;
    y *= 0xbe51cbbfu;
    return y ^ (y >> 16);
}
unsigned f5998(unsigned x)
{
    unsigned y = x * 0x5d33da59u + 0xb3aaf7b1u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x1b299497u; else y ^= 0x3dfe2817u;
    y -= x >> 6;
    y *= 0xae384405u;
    return y ^ (y >> 16);
}
unsigned f5999(unsigned x)
{
    unsigned y = x * 0x1566a06fu + 0x64a8030fu;
    y ^= y >> 4;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x39120f9du; else y ^= 0x7c1a5da5u;
    y -= x >> 6;
    y *= 0x3260557bu;
    return y ^ (y >> 16);
}
