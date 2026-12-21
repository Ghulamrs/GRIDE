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
unsigned f1000(unsigned x)
{
    unsigned y = x * 0xa4f12a45u + 0xaa27e72du;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xd53b5463u; else y ^= 0x03c4f9f3u;
    y -= x >> 1;
    y *= 0xa3f8a6b1u;
    return y ^ (y >> 16);
}
unsigned f1001(unsigned x)
{
    unsigned y = x * 0x0edf0dbbu + 0x2303b46bu;
    y ^= y >> 7;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xbf4e9bc9u; else y ^= 0xac9f7461u;
    y -= x >> 2;
    y *= 0xb9604b87u;
    return y ^ (y >> 16);
}
unsigned f1002(unsigned x)
{
    unsigned y = x * 0x239b1be1u + 0xdac94e99u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x20ff455fu; else y ^= 0x58875d3fu;
    y -= x >> 3;
    y *= 0x0dc6160du;
    return y ^ (y >> 16);
}
unsigned f1003(unsigned x)
{
    unsigned y = x * 0x4f98a237u + 0x912db537u;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xdd371aa5u; else y ^= 0x396c800du;
    y -= x >> 6;
    y *= 0xd944abc3u;
    return y ^ (y >> 16);
}
unsigned f1004(unsigned x)
{
    unsigned y = x * 0xed011a3du + 0xc5dea3c5u;
    y ^= y >> 5;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xc50ff11bu; else y ^= 0xd75bc44bu;
    y -= x >> 2;
    y *= 0x84e39e29u;
    return y ^ (y >> 16);
}
unsigned f1005(unsigned x)
{
    unsigned y = x * 0x40a38973u + 0x99ae71c3u;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x15c20a41u; else y ^= 0x903e0d79u;
    y -= x >> 1;
    y *= 0x771ccabfu;
    return y ^ (y >> 16);
}
unsigned f1006(unsigned x)
{
    unsigned y = x * 0x3b4ee159u + 0xeb4ef2b1u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xe4757397u; else y ^= 0x8b3e1b17u;
    y -= x >> 7;
    y *= 0x007cbb05u;
    return y ^ (y >> 16);
}
unsigned f1007(unsigned x)
{
    unsigned y = x * 0xa26f5f6fu + 0xd593560fu;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x328e669du; else y ^= 0xe28d68a5u;
    y -= x >> 7;
    y *= 0x60b6047bu;
    return y ^ (y >> 16);
}
unsigned f1008(unsigned x)
{
    unsigned y = x * 0x1586ed35u + 0xf0f1075du;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x55cca8d3u; else y ^= 0xc8000da3u;
    y -= x >> 3;
    y *= 0x1b3fa8a1u;
    return y ^ (y >> 16);
}
unsigned f1009(unsigned x)
{
    unsigned y = x * 0xaed8802bu + 0x33b78e1bu;
    y ^= y >> 5;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xb655ebb9u; else y ^= 0xd8b79d91u;
    y -= x >> 2;
    y *= 0xe75674f7u;
    return y ^ (y >> 16);
}
unsigned f1010(unsigned x)
{
    unsigned y = x * 0x6c5e79d1u + 0xf4376dc9u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xd1832ccfu; else y ^= 0x21d507efu;
    y -= x >> 4;
    y *= 0x21f962fdu;
    return y ^ (y >> 16);
}
unsigned f1011(unsigned x)
{
    unsigned y = x * 0x52e407a7u + 0xd5d005e7u;
    y ^= y >> 9;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xa3091595u; else y ^= 0x73e9783du;
    y -= x >> 3;
    y *= 0xf938f833u;
    return y ^ (y >> 16);
}
unsigned f1012(unsigned x)
{
    unsigned y = x * 0x07d9832du + 0x3d9c71f5u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x3ed35b8bu; else y ^= 0xfc9e35fbu;
    y -= x >> 4;
    y *= 0x3ef1a619u;
    return y ^ (y >> 16);
}
unsigned f1013(unsigned x)
{
    unsigned y = x * 0x9f3bd1e3u + 0xbd376973u;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x34ab2031u; else y ^= 0xa5cb84a9u;
    y -= x >> 5;
    y *= 0x1dc92a2fu;
    return y ^ (y >> 16);
}
unsigned f1014(unsigned x)
{
    unsigned y = x * 0x41a6c549u + 0xa1ce1fe1u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x7b805107u; else y ^= 0xdef683c7u;
    y -= x >> 2;
    y *= 0x7e06edf5u;
    return y ^ (y >> 16);
}
unsigned f1015(unsigned x)
{
    unsigned y = x * 0x4b6a7adfu + 0xf37a24bfu;
    y ^= y >> 6;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xccee078du; else y ^= 0x29ee0ed5u;
    y -= x >> 2;
    y *= 0xf09f66ebu;
    return y ^ (y >> 16);
}
unsigned f1016(unsigned x)
{
    unsigned y = x * 0x483bbc25u + 0x9c9a438du;
    y ^= y >> 4;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xba51e943u; else y ^= 0x74fe9d53u;
    y -= x >> 6;
    y *= 0x258a7691u;
    return y ^ (y >> 16);
}
unsigned f1017(unsigned x)
{
    unsigned y = x * 0xe7d75e9bu + 0x9aa263cbu;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x0b8e87a9u; else y ^= 0xecf522c1u;
    y -= x >> 7;
    y *= 0x773cca67u;
    return y ^ (y >> 16);
}
unsigned f1018(unsigned x)
{
    unsigned y = x * 0x66b0a3c1u + 0xf19a68f9u;
    y ^= y >> 13;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x5450c03fu; else y ^= 0xeee8ee9fu;
    y -= x >> 2;
    y *= 0x9fdc3bedu;
    return y ^ (y >> 16);
}
unsigned f1019(unsigned x)
{
    unsigned y = x * 0x1a829917u + 0x11441297u;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xcf701c85u; else y ^= 0x0d848c6du;
    y -= x >> 2;
    y *= 0x6d8730a3u;
    return y ^ (y >> 16);
}
unsigned f1020(unsigned x)
{
    unsigned y = x * 0x8d5c781du + 0x5e9fdc25u;
    y ^= y >> 11;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xa8c231fbu; else y ^= 0x2745a3abu;
    y -= x >> 7;
    y *= 0xf1c6fa09u;
    return y ^ (y >> 16);
}
unsigned f1021(unsigned x)
{
    unsigned y = x * 0x02810653u + 0x1648dd23u;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x9c790221u; else y ^= 0x42ebd7d9u;
    y -= x >> 1;
    y *= 0x6505359fu;
    return y ^ (y >> 16);
}
unsigned f1022(unsigned x)
{
    unsigned y = x * 0x1730f539u + 0xabdfa911u;
    y ^= y >> 15;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x67e45a77u; else y ^= 0xbd0ea877u;
    y -= x >> 3;
    y *= 0x799c2ce5u;
    return y ^ (y >> 16);
}
unsigned f1023(unsigned x)
{
    unsigned y = x * 0x9e38424fu + 0x987c2f6fu;
    y ^= y >> 4;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xa22e347du; else y ^= 0x35925105u;
    y -= x >> 7;
    y *= 0x52da355bu;
    return y ^ (y >> 16);
}
unsigned f1024(unsigned x)
{
    unsigned y = x * 0x87d69715u + 0x25de9bbdu;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x646a15b3u; else y ^= 0x0d73a903u;
    y -= x >> 1;
    y *= 0x73101081u;
    return y ^ (y >> 16);
}
unsigned f1025(unsigned x)
{
    unsigned y = x * 0xd05aa90bu + 0x9dd7357bu;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x5f0f6f99u; else y ^= 0x152303f1u;
    y -= x >> 6;
    y *= 0xe8824bd7u;
    return y ^ (y >> 16);
}
unsigned f1026(unsigned x)
{
    unsigned y = x * 0xbe8899b1u + 0x4d1d4029u;
    y ^= y >> 4;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xc7b6ffafu; else y ^= 0xb966114fu;
    y -= x >> 2;
    y *= 0x7bd5a0ddu;
    return y ^ (y >> 16);
}
unsigned f1027(unsigned x)
{
    unsigned y = x * 0x5fa35687u + 0x6e8cdb47u;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x9cb32f75u; else y ^= 0x7878bc9du;
    y -= x >> 6;
    y *= 0xd34e5513u;
    return y ^ (y >> 16);
}
unsigned f1028(unsigned x)
{
    unsigned y = x * 0xd9b0f90du + 0x4783e255u;
    y ^= y >> 15;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x44db746bu; else y ^= 0x22e50d5bu;
    y -= x >> 7;
    y *= 0x14fa99f9u;
    return y ^ (y >> 16);
}
unsigned f1029(unsigned x)
{
    unsigned y = x * 0x0d5226c3u + 0xefd5ccd3u;
    y ^= y >> 10;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x40a2b011u; else y ^= 0x534a0709u;
    y -= x >> 7;
    y *= 0xbe9fed0fu;
    return y ^ (y >> 16);
}
unsigned f1030(unsigned x)
{
    unsigned y = x * 0xc7447129u + 0x5f8e8e41u;
    y ^= y >> 15;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xa6508fe7u; else y ^= 0x0e098927u;
    y -= x >> 7;
    y *= 0xdd0377d5u;
    return y ^ (y >> 16);
}
unsigned f1031(unsigned x)
{
    unsigned y = x * 0x9e67b5bfu + 0xda7c761fu;
    y ^= y >> 14;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x2df5ed6du; else y ^= 0x8d952f35u;
    y -= x >> 2;
    y *= 0xb4e56fcbu;
    return y ^ (y >> 16);
}
unsigned f1032(unsigned x)
{
    unsigned y = x * 0x3dde7e05u + 0x9d390fedu;
    y ^= y >> 5;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0xd2742e23u; else y ^= 0x51d230b3u;
    y -= x >> 3;
    y *= 0xfec77671u;
    return y ^ (y >> 16);
}
unsigned f1033(unsigned x)
{
    unsigned y = x * 0x73a15f7bu + 0x3929032bu;
    y ^= y >> 13;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x33afa389u; else y ^= 0x88cc4121u;
    y -= x >> 1;
    y *= 0x3b55f947u;
    return y ^ (y >> 16);
}
unsigned f1034(unsigned x)
{
    unsigned y = x * 0x9a9d5ba1u + 0x44aaf359u;
    y ^= y >> 15;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x22c4eb1fu; else y ^= 0x44af6fffu;
    y -= x >> 2;
    y *= 0x110c91cdu;
    return y ^ (y >> 16);
}
unsigned f1035(unsigned x)
{
    unsigned y = x * 0x0c353ff7u + 0x5a6d5ff7u;
    y ^= y >> 12;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xc3d94e65u; else y ^= 0x9ec108cdu;
    y -= x >> 3;
    y *= 0x446d6583u;
    return y ^ (y >> 16);
}
unsigned f1036(unsigned x)
{
    unsigned y = x * 0xdfbe05fdu + 0xc6a38485u;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0xa9de22dbu; else y ^= 0x50cf730bu;
    y -= x >> 6;
    y *= 0x62e385e9u;
    return y ^ (y >> 16);
}
unsigned f1037(unsigned x)
{
    unsigned y = x * 0x8f4e3333u + 0x22913883u;
    y ^= y >> 8;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xef5f2a01u; else y ^= 0x66511239u;
    y -= x >> 5;
    y *= 0xd528507fu;
    return y ^ (y >> 16);
}
unsigned f1038(unsigned x)
{
    unsigned y = x * 0xcff83919u + 0x6ea5cf71u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xc433f157u; else y ^= 0xdc2a25d7u;
    y -= x >> 4;
    y *= 0x70c3cec5u;
    return y ^ (y >> 16);
}
unsigned f1039(unsigned x)
{
    unsigned y = x * 0x3847d52fu + 0x691df8cfu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xe2ac325du; else y ^= 0x49d1a965u;
    y -= x >> 2;
    y *= 0xf900163bu;
    return y ^ (y >> 16);
}
unsigned f1040(unsigned x)
{
    unsigned y = x * 0xe29a70f5u + 0xdae4a01du;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x0f8f3293u; else y ^= 0x704d3463u;
    y -= x >> 5;
    y *= 0xfe67a861u;
    return y ^ (y >> 16);
}
unsigned f1041(unsigned x)
{
    unsigned y = x * 0x41aa81ebu + 0xce2accdbu;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xdf062379u; else y ^= 0xbb3bda51u;
    y -= x >> 1;
    y *= 0x60a6d2b7u;
    return y ^ (y >> 16);
}
unsigned f1042(unsigned x)
{
    unsigned y = x * 0x8c65e991u + 0x09ee8289u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xa549828fu; else y ^= 0xcde80aafu;
    y -= x >> 1;
    y *= 0x11680ebdu;
    return y ^ (y >> 16);
}
unsigned f1043(unsigned x)
{
    unsigned y = x * 0xaae75567u + 0x3368a0a7u;
    y ^= y >> 12;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x6ca97955u; else y ^= 0x121870fdu;
    y -= x >> 2;
    y *= 0xc78361f3u;
    return y ^ (y >> 16);
}
unsigned f1044(unsigned x)
{
    unsigned y = x * 0x192a9eedu + 0x8a19c2b5u;
    y ^= y >> 14;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x33493d4bu; else y ^= 0x5817d4bbu;
    y -= x >> 2;
    y *= 0xc898bdd9u;
    return y ^ (y >> 16);
}
unsigned f1045(unsigned x)
{
    unsigned y = x * 0xf4d42ba3u + 0xc4ee2033u;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x41a56ff1u; else y ^= 0xdf2bf969u;
    y -= x >> 2;
    y *= 0xfbed5fefu;
    return y ^ (y >> 16);
}
unsigned f1046(unsigned x)
{
    unsigned y = x * 0x12234d09u + 0x16b06ca1u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x4fbd7ec7u; else y ^= 0x03737e87u;
    y -= x >> 4;
    y *= 0xcc2431b5u;
    return y ^ (y >> 16);
}
unsigned f1047(unsigned x)
{
    unsigned y = x * 0xb0e7a09fu + 0x3dc3b77fu;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x1978034du; else y ^= 0x41e2bf95u;
    y -= x >> 6;
    y *= 0x262928abu;
    return y ^ (y >> 16);
}
unsigned f1048(unsigned x)
{
    unsigned y = x * 0xed116fe5u + 0xaedc4c4du;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x239a2303u; else y ^= 0xb4d7b413u;
    y -= x >> 7;
    y *= 0xd267a651u;
    return y ^ (y >> 16);
}
unsigned f1049(unsigned x)
{
    unsigned y = x * 0x7f35105bu + 0xd42f928bu;
    y ^= y >> 14;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x7969ef69u; else y ^= 0x8b7ccf81u;
    y -= x >> 7;
    y *= 0xaa23d827u;
    return y ^ (y >> 16);
}
unsigned f1050(unsigned x)
{
    unsigned y = x * 0x80194381u + 0xf252edb9u;
    y ^= y >> 9;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x47d3c5ffu; else y ^= 0xbbf2e15fu;
    y -= x >> 3;
    y *= 0x758f17adu;
    return y ^ (y >> 16);
}
unsigned f1051(unsigned x)
{
    unsigned y = x * 0xd72896d7u + 0xf9c19d57u;
    y ^= y >> 10;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x1daab045u; else y ^= 0x3bf9f52du;
    y -= x >> 4;
    y *= 0xbfef4a63u;
    return y ^ (y >> 16);
}
unsigned f1052(unsigned x)
{
    unsigned y = x * 0x765dc3ddu + 0x4fc19ce5u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x715bc3bbu; else y ^= 0xd591326bu;
    y -= x >> 7;
    y *= 0x55f141c9u;
    return y ^ (y >> 16);
}
unsigned f1053(unsigned x)
{
    unsigned y = x * 0xb7031013u + 0xdb1f83e3u;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x8b2c81e1u; else y ^= 0x24c5bc99u;
    y -= x >> 2;
    y *= 0x9efe1b5fu;
    return y ^ (y >> 16);
}
unsigned f1054(unsigned x)
{
    unsigned y = x * 0xc15cacf9u + 0x50f965d1u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x47dc3837u; else y ^= 0xe1a89337u;
    y -= x >> 1;
    y *= 0x452ba0a5u;
    return y ^ (y >> 16);
}
unsigned f1055(unsigned x)
{
    unsigned y = x * 0x1616180fu + 0x4b90b22fu;
    y ^= y >> 3;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x0240603du; else y ^= 0x3d2371c5u;
    y -= x >> 7;
    y *= 0xd81fa71bu;
    return y ^ (y >> 16);
}
unsigned f1056(unsigned x)
{
    unsigned y = x * 0xc30a7ad5u + 0x10db147du;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x8333ff73u; else y ^= 0x3924afc3u;
    y -= x >> 3;
    y *= 0xf5fe7041u;
    return y ^ (y >> 16);
}
unsigned f1057(unsigned x)
{
    unsigned y = x * 0xb5c00acbu + 0x884a543bu;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xcdf20759u; else y ^= 0x745a20b1u;
    y -= x >> 1;
    y *= 0x3a3c0997u;
    return y ^ (y >> 16);
}
unsigned f1058(unsigned x)
{
    unsigned y = x * 0xacae6971u + 0xa70334e9u;
    y ^= y >> 5;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x2bb2b56fu; else y ^= 0x4f72f40fu;
    y -= x >> 4;
    y *= 0x6ce8ac9du;
    return y ^ (y >> 16);
}
unsigned f1059(unsigned x)
{
    unsigned y = x * 0xad280447u + 0xff7b5607u;
    y ^= y >> 12;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xac23f335u; else y ^= 0x8da0955du;
    y -= x >> 4;
    y *= 0x5dd01ed3u;
    return y ^ (y >> 16);
}
unsigned f1060(unsigned x)
{
    unsigned y = x * 0x4e7e74cdu + 0x15361315u;
    y ^= y >> 4;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x9914b62bu; else y ^= 0x0bce8c1bu;
    y -= x >> 7;
    y *= 0x2d8411b9u;
    return y ^ (y >> 16);
}
unsigned f1061(unsigned x)
{
    unsigned y = x * 0xcbb9e083u + 0x07186393u;
    y ^= y >> 4;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0xca6b5fd1u; else y ^= 0xd1c95bc9u;
    y -= x >> 3;
    y *= 0xb32982cfu;
    return y ^ (y >> 16);
}
unsigned f1062(unsigned x)
{
    unsigned y = x * 0x53fb58e9u + 0x028bbb01u;
    y ^= y >> 4;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x8c3f1da7u; else y ^= 0x064c63e7u;
    y -= x >> 4;
    y *= 0xe0a11b95u;
    return y ^ (y >> 16);
}
unsigned f1063(unsigned x)
{
    unsigned y = x * 0xae623b7fu + 0x2f67e8dfu;
    y ^= y >> 10;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x93ac492du; else y ^= 0x22aebff5u;
    y -= x >> 3;
    y *= 0xaf62918bu;
    return y ^ (y >> 16);
}
unsigned f1064(unsigned x)
{
    unsigned y = x * 0xa90c91c5u + 0x505bf8adu;
    y ^= y >> 9;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x7fbbc7e3u; else y ^= 0x94a72773u;
    y -= x >> 1;
    y *= 0xef230631u;
    return y ^ (y >> 16);
}
unsigned f1065(unsigned x)
{
    unsigned y = x * 0x238a713bu + 0x9d4e11ebu;
    y ^= y >> 8;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x4a756b49u; else y ^= 0xbc5ecde1u;
    y -= x >> 3;
    y *= 0x741e6707u;
    return y ^ (y >> 16);
}
unsigned f1066(unsigned x)
{
    unsigned y = x * 0x83dc5b61u + 0x54ea5819u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x0af550dfu; else y ^= 0x52cb42bfu;
    y -= x >> 7;
    y *= 0x4d9bcd8du;
    return y ^ (y >> 16);
}
unsigned f1067(unsigned x)
{
    unsigned y = x * 0x39d49db7u + 0x9858cab7u;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x2c1c4225u; else y ^= 0xb007518du;
    y -= x >> 1;
    y *= 0x0e04df43u;
    return y ^ (y >> 16);
}
unsigned f1068(unsigned x)
{
    unsigned y = x * 0x4f73b1bdu + 0x47d22545u;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xf433149bu; else y ^= 0x9322e1cbu;
    y -= x >> 6;
    y *= 0x74a82da9u;
    return y ^ (y >> 16);
}
unsigned f1069(unsigned x)
{
    unsigned y = x * 0x15979cf3u + 0x388bbf43u;
    y ^= y >> 13;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x989909c1u; else y ^= 0xe4a1d6f9u;
    y -= x >> 7;
    y *= 0x25fe963fu;
    return y ^ (y >> 16);
}
unsigned f1070(unsigned x)
{
    unsigned y = x * 0x731650d9u + 0x2c326c31u;
    y ^= y >> 9;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x4d552f17u; else y ^= 0xe2a1f097u;
    y -= x >> 7;
    y *= 0x420ba285u;
    return y ^ (y >> 16);
}
unsigned f1071(unsigned x)
{
    unsigned y = x * 0x691b0aefu + 0xdfec5b8fu;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x7b22be1du; else y ^= 0x295faa25u;
    y -= x >> 7;
    y *= 0xc130e7fbu;
    return y ^ (y >> 16);
}
unsigned f1072(unsigned x)
{
    unsigned y = x * 0xb25eb4b5u + 0x4499f8ddu;
    y ^= y >> 4;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xb7507c53u; else y ^= 0x8c921b23u;
    y -= x >> 6;
    y *= 0x3e8c6821u;
    return y ^ (y >> 16);
}
unsigned f1073(unsigned x)
{
    unsigned y = x * 0x2b9343abu + 0xebcdcb9bu;
    y ^= y >> 7;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xef8b1b39u; else y ^= 0xa5d5d711u;
    y -= x >> 6;
    y *= 0x6bb9f077u;
    return y ^ (y >> 16);
}
unsigned f1074(unsigned x)
{
    unsigned y = x * 0xa21a1951u + 0xdcb35749u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xa86a984fu; else y ^= 0xca1ecd6fu;
    y -= x >> 3;
    y *= 0x848f7a7du;
    return y ^ (y >> 16);
}
unsigned f1075(unsigned x)
{
    unsigned y = x * 0xeadd6327u + 0xc9dcfb67u;
    y ^= y >> 5;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xe05a9d15u; else y ^= 0xb3e929bdu;
    y -= x >> 1;
    y *= 0xea2c8bb3u;
    return y ^ (y >> 16);
}
unsigned f1076(unsigned x)
{
    unsigned y = x * 0x6de47aadu + 0xf4b0d375u;
    y ^= y >> 5;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x5135df0bu; else y ^= 0x09a1337bu;
    y -= x >> 4;
    y *= 0x43749599u;
    return y ^ (y >> 16);
}
unsigned f1077(unsigned x)
{
    unsigned y = x * 0xd3fb4563u + 0x5cec96f3u;
    y ^= y >> 15;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x19ac7fb1u; else y ^= 0xef7a2e29u;
    y -= x >> 1;
    y *= 0x4dcc55afu;
    return y ^ (y >> 16);
}
unsigned f1078(unsigned x)
{
    unsigned y = x * 0xea8494c9u + 0x1a787961u;
    y ^= y >> 3;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x7c4d6c87u; else y ^= 0x79ac3947u;
    y -= x >> 5;
    y *= 0x9bb23575u;
    return y ^ (y >> 16);
}
unsigned f1079(unsigned x)
{
    unsigned y = x * 0x4e4f865fu + 0x5d810a3fu;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x0ccabf0du; else y ^= 0x07d13055u;
    y -= x >> 7;
    y *= 0x0789aa6bu;
    return y ^ (y >> 16);
}
unsigned f1080(unsigned x)
{
    unsigned y = x * 0xb107e3a5u + 0x7c90150du;
    y ^= y >> 7;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x84d11cc3u; else y ^= 0xc3d88ad3u;
    y -= x >> 5;
    y *= 0x4fb19611u;
    return y ^ (y >> 16);
}
unsigned f1081(unsigned x)
{
    unsigned y = x * 0xc599821bu + 0x221c814bu;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x408a1729u; else y ^= 0x9eca3c41u;
    y -= x >> 2;
    y *= 0x55bda5e7u;
    return y ^ (y >> 16);
}
unsigned f1082(unsigned x)
{
    unsigned y = x * 0xbe9ea341u + 0x02c93279u;
    y ^= y >> 13;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x3fa18bbfu; else y ^= 0xa350941fu;
    y -= x >> 7;
    y *= 0x856ab36du;
    return y ^ (y >> 16);
}
unsigned f1083(unsigned x)
{
    unsigned y = x * 0xfeb15497u + 0xfb4ae817u;
    y ^= y >> 4;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x2a660405u; else y ^= 0x41c11dedu;
    y -= x >> 5;
    y *= 0x28a62423u;
    return y ^ (y >> 16);
}
unsigned f1084(unsigned x)
{
    unsigned y = x * 0xd537cf9du + 0xf8ad1da5u;
    y ^= y >> 11;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x735c157bu; else y ^= 0xc31c812bu;
    y -= x >> 2;
    y *= 0x94c04989u;
    return y ^ (y >> 16);
}
unsigned f1085(unsigned x)
{
    unsigned y = x * 0x1303d9d3u + 0x0f6deaa3u;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xec5cc1a1u; else y ^= 0x483d6159u;
    y -= x >> 6;
    y *= 0x59a1c11fu;
    return y ^ (y >> 16);
}
unsigned f1086(unsigned x)
{
    unsigned y = x * 0x98dd24b9u + 0x95a8e291u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x3b16d5f7u; else y ^= 0x102e3df7u;
    y -= x >> 3;
    y *= 0x9e9bd465u;
    return y ^ (y >> 16);
}
unsigned f1087(unsigned x)
{
    unsigned y = x * 0xeeceadcfu + 0x6248f4efu;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x338b4bfdu; else y ^= 0x245e5285u;
    y -= x >> 6;
    y *= 0xd12bd8dbu;
    return y ^ (y >> 16);
}
unsigned f1088(unsigned x)
{
    unsigned y = x * 0x25cf1e95u + 0x6ef94d3du;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x6fdca933u; else y ^= 0x6b2d7683u;
    y -= x >> 3;
    y *= 0x68c99001u;
    return y ^ (y >> 16);
}
unsigned f1089(unsigned x)
{
    unsigned y = x * 0xee1c2c8bu + 0x744d32fbu;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x33895f19u; else y ^= 0x7106fd71u;
    y -= x >> 2;
    y *= 0xf7988757u;
    return y ^ (y >> 16);
}
unsigned f1090(unsigned x)
{
    unsigned y = x * 0x9b60f931u + 0x9f56e9a9u;
    y ^= y >> 6;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xf4e92b2fu; else y ^= 0x660396cfu;
    y -= x >> 1;
    y *= 0xba94785du;
    return y ^ (y >> 16);
}
unsigned f1091(unsigned x)
{
    unsigned y = x * 0xf47f7207u + 0xa5a590c7u;
    y ^= y >> 10;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x7a8576f5u; else y ^= 0xc9ca2e1du;
    y -= x >> 6;
    y *= 0x8c90a893u;
    return y ^ (y >> 16);
}
unsigned f1092(unsigned x)
{
    unsigned y = x * 0xd794b08du + 0x306203d5u;
    y ^= y >> 7;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x82a4b7ebu; else y ^= 0x7927cadbu;
    y -= x >> 5;
    y *= 0x36224979u;
    return y ^ (y >> 16);
}
unsigned f1093(unsigned x)
{
    unsigned y = x * 0x1b905a43u + 0x4902ba53u;
    y ^= y >> 6;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x1a20cf91u; else y ^= 0x38967089u;
    y -= x >> 1;
    y *= 0xc14dd88fu;
    return y ^ (y >> 16);
}
unsigned f1094(unsigned x)
{
    unsigned y = x * 0x5f7700a9u + 0x11cea7c1u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x4c606b67u; else y ^= 0xdcaafea7u;
    y -= x >> 5;
    y *= 0x6a8f7f55u;
    return y ^ (y >> 16);
}
unsigned f1095(unsigned x)
{
    unsigned y = x * 0xd427813fu + 0x12271b9fu;
    y ^= y >> 8;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x610b64edu; else y ^= 0xc52210b5u;
    y -= x >> 4;
    y *= 0x3196734bu;
    return y ^ (y >> 16);
}
unsigned f1096(unsigned x)
{
    unsigned y = x * 0x303b6585u + 0xaa50a16du;
    y ^= y >> 14;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x9cd221a3u; else y ^= 0xf103de33u;
    y -= x >> 4;
    y *= 0x9acb55f1u;
    return y ^ (y >> 16);
}
unsigned f1097(unsigned x)
{
    unsigned y = x * 0x165a42fbu + 0x4c32e0abu;
    y ^= y >> 3;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x215ff309u; else y ^= 0x72171aa1u;
    y -= x >> 1;
    y *= 0x177994c7u;
    return y ^ (y >> 16);
}
unsigned f1098(unsigned x)
{
    unsigned y = x * 0xf5181b21u + 0xce477cd9u;
    y ^= y >> 7;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x4550769fu; else y ^= 0xe39ad57fu;
    y -= x >> 2;
    y *= 0x7533c94du;
    return y ^ (y >> 16);
}
unsigned f1099(unsigned x)
{
    unsigned y = x * 0xfc36bb77u + 0x03aff577u;
    y ^= y >> 5;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x3fbff5e5u; else y ^= 0xb3ff5a4du;
    y -= x >> 4;
    y *= 0xd5cb1903u;
    return y ^ (y >> 16);
}
unsigned f1100(unsigned x)
{
    unsigned y = x * 0xdde21d7du + 0xa82a8605u;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x7bcec65bu; else y ^= 0xfb16108bu;
    y -= x >> 1;
    y *= 0xb7f19569u;
    return y ^ (y >> 16);
}
unsigned f1101(unsigned x)
{
    unsigned y = x * 0xe33fc6b3u + 0x105e0603u;
    y ^= y >> 6;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x072fa981u; else y ^= 0x2df05bb9u;
    y -= x >> 2;
    y *= 0xb55f9bffu;
    return y ^ (y >> 16);
}
unsigned f1102(unsigned x)
{
    unsigned y = x * 0x12692899u + 0xdeb4c8f1u;
    y ^= y >> 8;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x83992cd7u; else y ^= 0xb7657b57u;
    y -= x >> 2;
    y *= 0x7e143645u;
    return y ^ (y >> 16);
}
unsigned f1103(unsigned x)
{
    unsigned y = x * 0xf0a900afu + 0xaabe7e4fu;
    y ^= y >> 9;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x7db209ddu; else y ^= 0x3ff76ae5u;
    y -= x >> 3;
    y *= 0x710879bbu;
    return y ^ (y >> 16);
}
unsigned f1104(unsigned x)
{
    unsigned y = x * 0x7e93b875u + 0x04d1119du;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x3cd08613u; else y ^= 0xb18ec1e3u;
    y -= x >> 5;
    y *= 0xb16de7e1u;
    return y ^ (y >> 16);
}
unsigned f1105(unsigned x)
{
    unsigned y = x * 0x9452c56bu + 0xf9608a5bu;
    y ^= y >> 3;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xb5a4d2f9u; else y ^= 0xb34593d1u;
    y -= x >> 5;
    y *= 0xec4fce37u;
    return y ^ (y >> 16);
}
unsigned f1106(unsigned x)
{
    unsigned y = x * 0x733b0911u + 0x1f45ec09u;
    y ^= y >> 15;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x76a66e0fu; else y ^= 0xe739502fu;
    y -= x >> 5;
    y *= 0xdd2fa63du;
    return y ^ (y >> 16);
}
unsigned f1107(unsigned x)
{
    unsigned y = x * 0x668630e7u + 0xc1ed1627u;
    y ^= y >> 10;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xd7dc80d5u; else y ^= 0x901ba27du;
    y -= x >> 3;
    y *= 0x30f47573u;
    return y ^ (y >> 16);
}
unsigned f1108(unsigned x)
{
    unsigned y = x * 0x57c7166du + 0xcc21a435u;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xa05940cbu; else y ^= 0xddfa523bu;
    y -= x >> 2;
    y *= 0x5d452d59u;
    return y ^ (y >> 16);
}
unsigned f1109(unsigned x)
{
    unsigned y = x * 0x7c711f23u + 0x29f2cdb3u;
    y ^= y >> 4;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x62804f71u; else y ^= 0xe97622e9u;
    y -= x >> 2;
    y *= 0x8f260b6fu;
    return y ^ (y >> 16);
}
unsigned f1110(unsigned x)
{
    unsigned y = x * 0x688a9c89u + 0x57e64621u;
    y ^= y >> 13;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x34f01a47u; else y ^= 0xca60b407u;
    y -= x >> 6;
    y *= 0xa670f935u;
    return y ^ (y >> 16);
}
unsigned f1111(unsigned x)
{
    unsigned y = x * 0x0f622c1fu + 0x33721cffu;
    y ^= y >> 7;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xd8a63acdu; else y ^= 0x2a796115u;
    y -= x >> 3;
    y *= 0x7c80ec2bu;
    return y ^ (y >> 16);
}
unsigned f1112(unsigned x)
{
    unsigned y = x * 0x3ddf1765u + 0xcc759dcdu;
    y ^= y >> 6;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0xfdb6d683u; else y ^= 0xa6c12193u;
    y -= x >> 7;
    y *= 0x232845d1u;
    return y ^ (y >> 16);
}
unsigned f1113(unsigned x)
{
    unsigned y = x * 0x12c4b3dbu + 0x6129300bu;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xdeaefee9u; else y ^= 0x319d6901u;
    y -= x >> 4;
    y *= 0x8dca33a7u;
    return y ^ (y >> 16);
}
unsigned f1114(unsigned x)
{
    unsigned y = x * 0x9800c301u + 0xc5bd3739u;
    y ^= y >> 4;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x077a117fu; else y ^= 0xe5c206dfu;
    y -= x >> 6;
    y *= 0xe12f0f2du;
    return y ^ (y >> 16);
}
unsigned f1115(unsigned x)
{
    unsigned y = x * 0x14dcd257u + 0xae9ff2d7u;
    y ^= y >> 7;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x7f6217c5u; else y ^= 0x459a06adu;
    y -= x >> 3;
    y *= 0xa76bbde3u;
    return y ^ (y >> 16);
}
unsigned f1116(unsigned x)
{
    unsigned y = x * 0xabaa9b5du + 0x98225e65u;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xe683273bu; else y ^= 0x2ca78febu;
    y -= x >> 7;
    y *= 0x0bf41149u;
    return y ^ (y >> 16);
}
unsigned f1117(unsigned x)
{
    unsigned y = x * 0x86436393u + 0xc7f41163u;
    y ^= y >> 4;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x15c9c161u; else y ^= 0xb012c619u;
    y -= x >> 4;
    y *= 0x40b026dfu;
    return y ^ (y >> 16);
}
unsigned f1118(unsigned x)
{
    unsigned y = x * 0xeb725c79u + 0x14ae1f51u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xa55433b7u; else y ^= 0x415fa8b7u;
    y -= x >> 3;
    y *= 0xefacc825u;
    return y ^ (y >> 16);
}
unsigned f1119(unsigned x)
{
    unsigned y = x * 0x4422038fu + 0x2d64f7afu;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x17cef7bdu; else y ^= 0x8a02f345u;
    y -= x >> 1;
    y *= 0x55beca9bu;
    return y ^ (y >> 16);
}
unsigned f1120(unsigned x)
{
    unsigned y = x * 0x09e48255u + 0xf6f945fdu;
    y ^= y >> 7;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x7a2412f3u; else y ^= 0x184dfd43u;
    y -= x >> 6;
    y *= 0x01316fc1u;
    return y ^ (y >> 16);
}
unsigned f1121(unsigned x)
{
    unsigned y = x * 0x012f0e4bu + 0xae9fd1bbu;
    y ^= y >> 8;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xbd9576d9u; else y ^= 0x05e99a31u;
    y -= x >> 6;
    y *= 0x6457c517u;
    return y ^ (y >> 16);
}
unsigned f1122(unsigned x)
{
    unsigned y = x * 0xb06048f1u + 0xc8d85e69u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x1f1a60efu; else y ^= 0xadd7f98fu;
    y -= x >> 4;
    y *= 0x2699041du;
    return y ^ (y >> 16);
}
unsigned f1123(unsigned x)
{
    unsigned y = x * 0xe9699fc7u + 0x69cb8b87u;
    y ^= y >> 13;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x4197bab5u; else y ^= 0x43b586ddu;
    y -= x >> 2;
    y *= 0x8f4ff253u;
    return y ^ (y >> 16);
}
unsigned f1124(unsigned x)
{
    unsigned y = x * 0x26b3ac4du + 0xc7c7b495u;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x694b79abu; else y ^= 0x17b0c99bu;
    y -= x >> 6;
    y *= 0x3c954139u;
    return y ^ (y >> 16);
}
unsigned f1125(unsigned x)
{
    unsigned y = x * 0x9c959403u + 0x3a54d113u;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x3582ff51u; else y ^= 0x7a714549u;
    y -= x >> 2;
    y *= 0xc4ccee4fu;
    return y ^ (y >> 16);
}
unsigned f1126(unsigned x)
{
    unsigned y = x * 0xe7776869u + 0x18175481u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x7a747927u; else y ^= 0xf9e55967u;
    y -= x >> 3;
    y *= 0x948ea315u;
    return y ^ (y >> 16);
}
unsigned f1127(unsigned x)
{
    unsigned y = x * 0x5b7786ffu + 0x437a0e5fu;
    y ^= y >> 6;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x27d340adu; else y ^= 0x03af2175u;
    y -= x >> 7;
    y *= 0x8341150bu;
    return y ^ (y >> 16);
}
unsigned f1128(unsigned x)
{
    unsigned y = x * 0xdd2af945u + 0x51d70a2du;
    y ^= y >> 15;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xa9773b63u; else y ^= 0x4ba854f3u;
    y -= x >> 1;
    y *= 0xe78065b1u;
    return y ^ (y >> 16);
}
unsigned f1129(unsigned x)
{
    unsigned y = x * 0x03d0d4bbu + 0x02976f6bu;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x962f3ac9u; else y ^= 0x94b52761u;
    y -= x >> 2;
    y *= 0x99278287u;
    return y ^ (y >> 16);
}
unsigned f1130(unsigned x)
{
    unsigned y = x * 0xc4109ae1u + 0x33826199u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xfd965c5fu; else y ^= 0x17de283fu;
    y -= x >> 1;
    y *= 0xf994850du;
    return y ^ (y >> 16);
}
unsigned f1131(unsigned x)
{
    unsigned y = x * 0x371b9937u + 0x1532e037u;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xe88469a5u; else y ^= 0xb169230du;
    y -= x >> 2;
    y *= 0xfb8012c3u;
    return y ^ (y >> 16);
}
unsigned f1132(unsigned x)
{
    unsigned y = x * 0xecc9493du + 0x066ca6c5u;
    y ^= y >> 14;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xd871381bu; else y ^= 0xa568ff4bu;
    y -= x >> 4;
    y *= 0xea7fbd29u;
    return y ^ (y >> 16);
}
unsigned f1133(unsigned x)
{
    unsigned y = x * 0xc806b073u + 0x9ec80cc3u;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xf0e30941u; else y ^= 0x24fca079u;
    y -= x >> 1;
    y *= 0x8f0b61bfu;
    return y ^ (y >> 16);
}
unsigned f1134(unsigned x)
{
    unsigned y = x * 0x5bb0c059u + 0x00ece5b1u;
    y ^= y >> 6;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x2abfea97u; else y ^= 0x3334c617u;
    y -= x >> 2;
    y *= 0xee9d8a05u;
    return y ^ (y >> 16);
}
unsigned f1135(unsigned x)
{
    unsigned y = x * 0x4ab1b66fu + 0xfa54610fu;
    y ^= y >> 13;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x2c1a159du; else y ^= 0x0c58eba5u;
    y -= x >> 2;
    y *= 0x8046cb7bu;
    return y ^ (y >> 16);
}
unsigned f1136(unsigned x)
{
    unsigned y = x * 0x00f97c35u + 0xb249ea5du;
    y ^= y >> 4;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x4fcf4fd3u; else y ^= 0x340328a3u;
    y -= x >> 1;
    y *= 0xeccc27a1u;
    return y ^ (y >> 16);
}
unsigned f1137(unsigned x)
{
    unsigned y = x * 0x63a9072bu + 0x23a3091bu;
    y ^= y >> 9;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xbf134ab9u; else y ^= 0xbe4b1091u;
    y -= x >> 4;
    y *= 0x86286bf7u;
    return y ^ (y >> 16);
}
unsigned f1138(unsigned x)
{
    unsigned y = x * 0x8588b8d1u + 0x446640c9u;
    y ^= y >> 5;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x6bbd03cfu; else y ^= 0xb5f792efu;
    y -= x >> 5;
    y *= 0x3d0891fdu;
    return y ^ (y >> 16);
}
unsigned f1139(unsigned x)
{
    unsigned y = x * 0x31a1bea7u + 0x0458f0e7u;
    y ^= y >> 12;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xecef2495u; else y ^= 0x9d6fdb3du;
    y -= x >> 7;
    y *= 0x2b9b1f33u;
    return y ^ (y >> 16);
}
unsigned f1140(unsigned x)
{
    unsigned y = x * 0xe892722du + 0x1f2c34f5u;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xe873628bu; else y ^= 0x61e330fbu;
    y -= x >> 7;
    y *= 0x83ca8519u;
    return y ^ (y >> 16);
}
unsigned f1141(unsigned x)
{
    unsigned y = x * 0xedf5b8e3u + 0x90c0c473u;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x81e0df31u; else y ^= 0x9fdfd7a9u;
    y -= x >> 2;
    y *= 0xfbba812fu;
    return y ^ (y >> 16);
}
unsigned f1142(unsigned x)
{
    unsigned y = x * 0xe9f56449u + 0x39b9d2e1u;
    y ^= y >> 7;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x6d658807u; else y ^= 0x3e50eec7u;
    y -= x >> 4;
    y *= 0x66207cf5u;
    return y ^ (y >> 16);
}
unsigned f1143(unsigned x)
{
    unsigned y = x * 0x9fdf91dfu + 0x6056efbfu;
    y ^= y >> 7;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x6eca768du; else y ^= 0x189b51d5u;
    y -= x >> 7;
    y *= 0x2cceedebu;
    return y ^ (y >> 16);
}
unsigned f1144(unsigned x)
{
    unsigned y = x * 0xfd570b25u + 0x254ce68du;
    y ^= y >> 3;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x6e0b5043u; else y ^= 0x22517853u;
    y -= x >> 6;
    y *= 0x928bb591u;
    return y ^ (y >> 16);
}
unsigned f1145(unsigned x)
{
    unsigned y = x * 0x7e76a59bu + 0x2e159ecbu;
    y ^= y >> 8;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x9198a6a9u; else y ^= 0x0eb655c1u;
    y -= x >> 4;
    y *= 0x26098167u;
    return y ^ (y >> 16);
}
unsigned f1146(unsigned x)
{
    unsigned y = x * 0x41ffa2c1u + 0x9deefbf9u;
    y ^= y >> 10;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x2b1d573fu; else y ^= 0x8407399fu;
    y -= x >> 2;
    y *= 0x5a9c2aedu;
    return y ^ (y >> 16);
}
unsigned f1147(unsigned x)
{
    unsigned y = x * 0x5d6b1017u + 0x6c80bd97u;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x665eeb85u; else y ^= 0x2e44af6du;
    y -= x >> 2;
    y *= 0xfc0017a3u;
    return y ^ (y >> 16);
}
unsigned f1148(unsigned x)
{
    unsigned y = x * 0xbb76271du + 0x2ce15f25u;
    y ^= y >> 15;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xc290f8fbu; else y ^= 0x0ef25eabu;
    y -= x >> 1;
    y *= 0xd94c9909u;
    return y ^ (y >> 16);
}
unsigned f1149(unsigned x)
{
    unsigned y = x * 0x4081ad53u + 0xd971f823u;
    y ^= y >> 6;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x1d338121u; else y ^= 0x1f05ead9u;
    y -= x >> 6;
    y *= 0xbfe94c9fu;
    return y ^ (y >> 16);
}
unsigned f1150(unsigned x)
{
    unsigned y = x * 0xc6dc5439u + 0x28c91c11u;
    y ^= y >> 8;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xaa545177u; else y ^= 0x2dfcd377u;
    y -= x >> 5;
    y *= 0x621e7be5u;
    return y ^ (y >> 16);
}
unsigned f1151(unsigned x)
{
    unsigned y = x * 0xf1d0194fu + 0xbda4ba6fu;
    y ^= y >> 3;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x50cb637du; else y ^= 0xccd15405u;
    y -= x >> 1;
    y *= 0x3d987c5bu;
    return y ^ (y >> 16);
}
unsigned f1152(unsigned x)
{
    unsigned y = x * 0x890aa615u + 0x1f9afebdu;
    y ^= y >> 6;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xb1ca3cb3u; else y ^= 0x75464403u;
    y -= x >> 1;
    y *= 0xb4f60f81u;
    return y ^ (y >> 16);
}
unsigned f1153(unsigned x)
{
    unsigned y = x * 0x36b8b00bu + 0x4402307bu;
    y ^= y >> 9;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x59d64e99u; else y ^= 0xedc1f6f1u;
    y -= x >> 6;
    y *= 0x8439c2d7u;
    return y ^ (y >> 16);
}
unsigned f1154(unsigned x)
{
    unsigned y = x * 0xd16c58b1u + 0x76479329u;
    y ^= y >> 5;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x660656afu; else y ^= 0x97b01c4fu;
    y -= x >> 1;
    y *= 0x32b64fddu;
    return y ^ (y >> 16);
}
unsigned f1155(unsigned x)
{
    unsigned y = x * 0xffa68d87u + 0x14ad4647u;
    y ^= y >> 8;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xfb1abe75u; else y ^= 0xd2229f9du;
    y -= x >> 2;
    y *= 0x55cdfc13u;
    return y ^ (y >> 16);
}
unsigned f1156(unsigned x)
{
    unsigned y = x * 0xad9b680du + 0xca272555u;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x74c8fb6bu; else y ^= 0x5429885bu;
    y -= x >> 7;
    y *= 0x0e9cf8f9u;
    return y ^ (y >> 16);
}
unsigned f1157(unsigned x)
{
    unsigned y = x * 0xae898dc3u + 0x1fcea7d3u;
    y ^= y >> 6;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xe251ef11u; else y ^= 0x4a19da09u;
    y -= x >> 1;
    y *= 0x5966c40fu;
    return y ^ (y >> 16);
}
unsigned f1158(unsigned x)
{
    unsigned y = x * 0xa9bc9029u + 0x6025c141u;
    y ^= y >> 7;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x6a3b46e7u; else y ^= 0x86bb7427u;
    y -= x >> 5;
    y *= 0x385e86d5u;
    return y ^ (y >> 16);
}
unsigned f1159(unsigned x)
{
    unsigned y = x * 0x50124cbfu + 0x4420c11fu;
    y ^= y >> 13;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x39c3dc6du; else y ^= 0x2d15f235u;
    y -= x >> 6;
    y *= 0xac2276cbu;
    return y ^ (y >> 16);
}
unsigned f1160(unsigned x)
{
    unsigned y = x * 0x799b4d05u + 0xadaf32edu;
    y ^= y >> 4;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0xe56b1523u; else y ^= 0x49548bb3u;
    y -= x >> 2;
    y *= 0x7b023571u;
    return y ^ (y >> 16);
}
unsigned f1161(unsigned x)
{
    unsigned y = x * 0x63ae267bu + 0x3d3bbe2bu;
    y ^= y >> 5;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x46a34289u; else y ^= 0xcef8f421u;
    y -= x >> 1;
    y *= 0x2ce83047u;
    return y ^ (y >> 16);
}
unsigned f1162(unsigned x)
{
    unsigned y = x * 0x8685daa1u + 0xc75b0659u;
    y ^= y >> 14;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x1f87021fu; else y ^= 0xd0553affu;
    y -= x >> 1;
    y *= 0x0c7e00cdu;
    return y ^ (y >> 16);
}
unsigned f1163(unsigned x)
{
    unsigned y = x * 0x8e4336f7u + 0x05a18af7u;
    y ^= y >> 9;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xd0299d65u; else y ^= 0x6f04abcdu;
    y -= x >> 3;
    y *= 0x9ee3cc83u;
    return y ^ (y >> 16);
}
unsigned f1164(unsigned x)
{
    unsigned y = x * 0x9de934fdu + 0x41588785u;
    y ^= y >> 13;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x61da69dbu; else y ^= 0x6edbae0bu;
    y -= x >> 2;
    y *= 0x8a12a4e9u;
    return y ^ (y >> 16);
}
unsigned f1165(unsigned x)
{
    unsigned y = x * 0x53ac5a33u + 0x9889d383u;
    y ^= y >> 4;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xcb732901u; else y ^= 0x6c86a539u;
    y -= x >> 4;
    y *= 0x7ec1e77fu;
    return y ^ (y >> 16);
}
unsigned f1166(unsigned x)
{
    unsigned y = x * 0xbcad1819u + 0xcd9ac271u;
    y ^= y >> 10;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xc6896857u; else y ^= 0xeecfd0d7u;
    y -= x >> 5;
    y *= 0x1d679dc5u;
    return y ^ (y >> 16);
}
unsigned f1167(unsigned x)
{
    unsigned y = x * 0xb2f52c2fu + 0xbf6e03cfu;
    y ^= y >> 5;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x881ae15du; else y ^= 0xcd442c65u;
    y -= x >> 7;
    y *= 0x26abdd3bu;
    return y ^ (y >> 16);
}
unsigned f1168(unsigned x)
{
    unsigned y = x * 0xb34ffff5u + 0xa3c4831du;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x600cd993u; else y ^= 0x28af4f63u;
    y -= x >> 3;
    y *= 0x46672761u;
    return y ^ (y >> 16);
}
unsigned f1169(unsigned x)
{
    unsigned y = x * 0x415608ebu + 0x575547dbu;
    y ^= y >> 12;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x59968279u; else y ^= 0x61a64d51u;
    y -= x >> 4;
    y *= 0x9d03c9b7u;
    return y ^ (y >> 16);
}
unsigned f1170(unsigned x)
{
    unsigned y = x * 0x1ec32891u + 0x7ed45589u;
    y ^= y >> 4;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xa36e598fu; else y ^= 0x871995afu;
    y -= x >> 3;
    y *= 0x85da3dbdu;
    return y ^ (y >> 16);
}
unsigned f1171(unsigned x)
{
    unsigned y = x * 0x1ff00c67u + 0x39e08ba7u;
    y ^= y >> 9;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x79528855u; else y ^= 0x92a5d3fdu;
    y -= x >> 6;
    y *= 0x29e088f3u;
    return y ^ (y >> 16);
}
unsigned f1172(unsigned x)
{
    unsigned y = x * 0xf2068dedu + 0xbc9085b5u;
    y ^= y >> 10;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xb144444bu; else y ^= 0xe21bcfbbu;
    y -= x >> 6;
    y *= 0xe4c49cd9u;
    return y ^ (y >> 16);
}
unsigned f1173(unsigned x)
{
    unsigned y = x * 0xe84912a3u + 0xb6167b33u;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x9d8e2ef1u; else y ^= 0xa5774c69u;
    y -= x >> 5;
    y *= 0x8f49b6efu;
    return y ^ (y >> 16);
}
unsigned f1174(unsigned x)
{
    unsigned y = x * 0x8c84ec09u + 0xeab31fa1u;
    y ^= y >> 6;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xd96db5c7u; else y ^= 0xde3ce987u;
    y -= x >> 1;
    y *= 0x1480c0b5u;
    return y ^ (y >> 16);
}
unsigned f1175(unsigned x)
{
    unsigned y = x * 0x6b87b79fu + 0x44ef827fu;
    y ^= y >> 10;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x80f7724du; else y ^= 0x00f70295u;
    y -= x >> 4;
    y *= 0x8033afabu;
    return y ^ (y >> 16);
}
unsigned f1176(unsigned x)
{
    unsigned y = x * 0x192fbee5u + 0xcdd5ef4du;
    y ^= y >> 9;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x758e8a03u; else y ^= 0xbb498f13u;
    y -= x >> 1;
    y *= 0xa39be551u;
    return y ^ (y >> 16);
}
unsigned f1177(unsigned x)
{
    unsigned y = x * 0xe06f575bu + 0xe5a1cd8bu;
    y ^= y >> 15;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x57070e69u; else y ^= 0xc0d50281u;
    y -= x >> 1;
    y *= 0xb23b8f27u;
    return y ^ (y >> 16);
}
unsigned f1178(unsigned x)
{
    unsigned y = x * 0xb25b4281u + 0xae1e80b9u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xf64b5cffu; else y ^= 0x3ee02c5fu;
    y -= x >> 6;
    y *= 0x837206adu;
    return y ^ (y >> 16);
}
unsigned f1179(unsigned x)
{
    unsigned y = x * 0xdc1c0dd7u + 0x4dad4857u;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xe91c7f45u; else y ^= 0xa281182du;
    y -= x >> 6;
    y *= 0xa6233163u;
    return y ^ (y >> 16);
}
unsigned f1180(unsigned x)
{
    unsigned y = x * 0x865a72ddu + 0x75aa1fe5u;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xbf458abbu; else y ^= 0x26bced6bu;
    y -= x >> 4;
    y *= 0xda89e0c9u;
    return y ^ (y >> 16);
}
unsigned f1181(unsigned x)
{
    unsigned y = x * 0x317eb713u + 0xd8a79ee3u;
    y ^= y >> 10;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xd85a00e1u; else y ^= 0x17d6cf99u;
    y -= x >> 2;
    y *= 0x030d325fu;
    return y ^ (y >> 16);
}
unsigned f1182(unsigned x)
{
    unsigned y = x * 0xf8db0bf9u + 0xecb9d8d1u;
    y ^= y >> 6;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x2dd72f37u; else y ^= 0x4ec5be37u;
    y -= x >> 2;
    y *= 0xdfb0efa5u;
    return y ^ (y >> 16);
}
unsigned f1183(unsigned x)
{
    unsigned y = x * 0x9398ef0fu + 0xe3c83d2fu;
    y ^= y >> 7;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x40408f3du; else y ^= 0x0b8974c5u;
    y -= x >> 4;
    y *= 0x2078ee1bu;
    return y ^ (y >> 16);
}
unsigned f1184(unsigned x)
{
    unsigned y = x * 0x7d0189d5u + 0x1f9e777du;
    y ^= y >> 9;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xe68f2673u; else y ^= 0x76d64ac3u;
    y -= x >> 2;
    y *= 0x39d76f41u;
    return y ^ (y >> 16);
}
unsigned f1185(unsigned x)
{
    unsigned y = x * 0x967911cbu + 0x01344f3bu;
    y ^= y >> 8;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xb60be659u; else y ^= 0xa35013b1u;
    y -= x >> 7;
    y *= 0x1afe8097u;
    return y ^ (y >> 16);
}
unsigned f1186(unsigned x)
{
    unsigned y = x * 0xa4452871u + 0xba6487e9u;
    y ^= y >> 10;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x456d0c6fu; else y ^= 0x544bff0fu;
    y -= x >> 5;
    y *= 0x20ac5b9du;
    return y ^ (y >> 16);
}
unsigned f1187(unsigned x)
{
    unsigned y = x * 0x6af63b47u + 0x2f0ac107u;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x60ce8235u; else y ^= 0x0bd1785du;
    y -= x >> 6;
    y *= 0x8fcac5d3u;
    return y ^ (y >> 16);
}
unsigned f1188(unsigned x)
{
    unsigned y = x * 0x9e0be3cdu + 0xe6405615u;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x8cdd3d2bu; else y ^= 0x5b52071bu;
    y -= x >> 1;
    y *= 0x39f970b9u;
    return y ^ (y >> 16);
}
unsigned f1189(unsigned x)
{
    unsigned y = x * 0x712c4783u + 0xfe303e93u;
    y ^= y >> 4;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xa64d9ed1u; else y ^= 0x1a502ec9u;
    y -= x >> 4;
    y *= 0xdadb59cfu;
    return y ^ (y >> 16);
}
unsigned f1190(unsigned x)
{
    unsigned y = x * 0x240677e9u + 0xf4b9ee01u;
    y ^= y >> 5;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x2f74d4a7u; else y ^= 0x6bed4ee7u;
    y -= x >> 1;
    y *= 0xefbf2a95u;
    return y ^ (y >> 16);
}
unsigned f1191(unsigned x)
{
    unsigned y = x * 0x7db7d27fu + 0x54db33dfu;
    y ^= y >> 12;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xa89d382du; else y ^= 0x501682f5u;
    y -= x >> 1;
    y *= 0x73fa988bu;
    return y ^ (y >> 16);
}
unsigned f1192(unsigned x)
{
    unsigned y = x * 0x8f4c60c5u + 0xe4991badu;
    y ^= y >> 12;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x506daee3u; else y ^= 0x4ec88273u;
    y -= x >> 1;
    y *= 0xbb10c531u;
    return y ^ (y >> 16);
}
unsigned f1193(unsigned x)
{
    unsigned y = x * 0x6db2383bu + 0x38dfccebu;
    y ^= y >> 15;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x907c0a49u; else y ^= 0x8ba280e1u;
    y -= x >> 3;
    y *= 0xc67b9e07u;
    return y ^ (y >> 16);
}
unsigned f1194(unsigned x)
{
    unsigned y = x * 0x9237da61u + 0x8c916b19u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x56e267dfu; else y ^= 0xadc00dbfu;
    y -= x >> 7;
    y *= 0x9fb03c8du;
    return y ^ (y >> 16);
}
unsigned f1195(unsigned x)
{
    unsigned y = x * 0x656d94b7u + 0xcdbbf5b7u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x606f9125u; else y ^= 0x7391f48du;
    y -= x >> 3;
    y *= 0x9fb64643u;
    return y ^ (y >> 16);
}
unsigned f1196(unsigned x)
{
    unsigned y = x * 0xd301e0bdu + 0xf7ae2845u;
    y ^= y >> 15;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x2fca5b9bu; else y ^= 0xf42e1ccbu;
    y -= x >> 2;
    y *= 0xd46a4ca9u;
    return y ^ (y >> 16);
}
unsigned f1197(unsigned x)
{
    unsigned y = x * 0xd5f0c3f3u + 0x72635a43u;
    y ^= y >> 3;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xcca008c1u; else y ^= 0x674e69f9u;
    y -= x >> 3;
    y *= 0x10432d3fu;
    return y ^ (y >> 16);
}
unsigned f1198(unsigned x)
{
    unsigned y = x * 0x631e2fd9u + 0x3f7e5f31u;
    y ^= y >> 15;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x9ab5a617u; else y ^= 0x42f69b97u;
    y -= x >> 6;
    y *= 0x54327185u;
    return y ^ (y >> 16);
}
unsigned f1199(unsigned x)
{
    unsigned y = x * 0x253361efu + 0xaacb668fu;
    y ^= y >> 11;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x53746d1du; else y ^= 0x81792d25u;
    y -= x >> 3;
    y *= 0x5bf7aefbu;
    return y ^ (y >> 16);
}
unsigned f1200(unsigned x)
{
    unsigned y = x * 0xcf5743b5u + 0xf000dbddu;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x9d492353u; else y ^= 0x64533623u;
    y -= x >> 4;
    y *= 0xd3fee721u;
    return y ^ (y >> 16);
}
unsigned f1201(unsigned x)
{
    unsigned y = x * 0x9519caabu + 0x4137469bu;
    y ^= y >> 5;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x92ee7a39u; else y ^= 0xf8174a11u;
    y -= x >> 2;
    y *= 0x54a1e777u;
    return y ^ (y >> 16);
}
unsigned f1202(unsigned x)
{
    unsigned y = x * 0x44aa5851u + 0xc1502a49u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xf97a6f4fu; else y ^= 0x6b5f586fu;
    y -= x >> 3;
    y *= 0x5964a97du;
    return y ^ (y >> 16);
}
unsigned f1203(unsigned x)
{
    unsigned y = x * 0xc5311a27u + 0xcb43e667u;
    y ^= y >> 5;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x96c6ac15u; else y ^= 0xe67d8cbdu;
    y -= x >> 5;
    y *= 0x3b84b2b3u;
    return y ^ (y >> 16);
}
unsigned f1204(unsigned x)
{
    unsigned y = x * 0x05e369adu + 0x330e9675u;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x428be60bu; else y ^= 0x6b642e7bu;
    y -= x >> 1;
    y *= 0x6df37499u;
    return y ^ (y >> 16);
}
unsigned f1205(unsigned x)
{
    unsigned y = x * 0xeb2b2c63u + 0x7eb3f1f3u;
    y ^= y >> 14;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x9b483eb1u; else y ^= 0x4cfc8129u;
    y -= x >> 4;
    y *= 0x0593acafu;
    return y ^ (y >> 16);
}
unsigned f1206(unsigned x)
{
    unsigned y = x * 0x2df933c9u + 0x55922c61u;
    y ^= y >> 7;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xecc8a387u; else y ^= 0x72e4a447u;
    y -= x >> 5;
    y *= 0xab51c475u;
    return y ^ (y >> 16);
}
unsigned f1207(unsigned x)
{
    unsigned y = x * 0x9e1a9d5fu + 0x01fbd53fu;
    y ^= y >> 11;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x80ed2e0du; else y ^= 0xd24c7355u;
    y -= x >> 3;
    y *= 0x9e6f316bu;
    return y ^ (y >> 16);
}
unsigned f1208(unsigned x)
{
    unsigned y = x * 0x7b2932a5u + 0xccd0b80du;
    y ^= y >> 11;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x740083c3u; else y ^= 0xb66965d3u;
    y -= x >> 3;
    y *= 0x1c18d511u;
    return y ^ (y >> 16);
}
unsigned f1209(unsigned x)
{
    unsigned y = x * 0xd06ec91bu + 0xa48dbc4bu;
    y ^= y >> 4;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xecba3629u; else y ^= 0x92b96f41u;
    y -= x >> 5;
    y *= 0x86205ce7u;
    return y ^ (y >> 16);
}
unsigned f1210(unsigned x)
{
    unsigned y = x * 0x9ed3a241u + 0xd90bc579u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x74c422bfu; else y ^= 0x970cdf1fu;
    y -= x >> 5;
    y *= 0xad70a26du;
    return y ^ (y >> 16);
}
unsigned f1211(unsigned x)
{
    unsigned y = x * 0x54afcb97u + 0x2ae59317u;
    y ^= y >> 4;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xd15ad305u; else y ^= 0x090f40edu;
    y -= x >> 4;
    y *= 0xe5950b23u;
    return y ^ (y >> 16);
}
unsigned f1212(unsigned x)
{
    unsigned y = x * 0x4e177e9du + 0xf13ca0a5u;
    y ^= y >> 9;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x5460dc7bu; else y ^= 0xf0c73c2bu;
    y -= x >> 3;
    y *= 0xad6be889u;
    return y ^ (y >> 16);
}
unsigned f1213(unsigned x)
{
    unsigned y = x * 0x08fa80d3u + 0x1a5505a3u;
    y ^= y >> 14;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xdcfd40a1u; else y ^= 0xdd457459u;
    y -= x >> 4;
    y *= 0xf5dbd81fu;
    return y ^ (y >> 16);
}
unsigned f1214(unsigned x)
{
    unsigned y = x * 0x0f2e83b9u + 0x3b405591u;
    y ^= y >> 14;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xd39cccf7u; else y ^= 0xdc7a68f7u;
    y -= x >> 3;
    y *= 0x12242365u;
    return y ^ (y >> 16);
}
unsigned f1215(unsigned x)
{
    unsigned y = x * 0x853c84cfu + 0x308f7fefu;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x07ee7afdu; else y ^= 0x24eb5585u;
    y -= x >> 3;
    y *= 0x56201fdbu;
    return y ^ (y >> 16);
}
unsigned f1216(unsigned x)
{
    unsigned y = x * 0x7f892d95u + 0xedc3b03du;
    y ^= y >> 4;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xa832d033u; else y ^= 0xd1be1183u;
    y -= x >> 7;
    y *= 0x05958f01u;
    return y ^ (y >> 16);
}
unsigned f1217(unsigned x)
{
    unsigned y = x * 0xe830338bu + 0x72f62dfbu;
    y ^= y >> 5;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x3ff63e19u; else y ^= 0x6153f071u;
    y -= x >> 1;
    y *= 0xac65fe57u;
    return y ^ (y >> 16);
}
unsigned f1218(unsigned x)
{
    unsigned y = x * 0x8eaab831u + 0x67ef3ca9u;
    y ^= y >> 8;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xf90e822fu; else y ^= 0xd46ba1cfu;
    y -= x >> 2;
    y *= 0xf23b275du;
    return y ^ (y >> 16);
}
unsigned f1219(unsigned x)
{
    unsigned y = x * 0x1f18a907u + 0x01a3fbc7u;
    y ^= y >> 10;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xec7305f5u; else y ^= 0x4782111du;
    y -= x >> 4;
    y *= 0xad064f93u;
    return y ^ (y >> 16);
}
unsigned f1220(unsigned x)
{
    unsigned y = x * 0xe9c51f8du + 0x8ad346d5u;
    y ^= y >> 3;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x59483eebu; else y ^= 0x19ea45dbu;
    y -= x >> 4;
    y *= 0x0c6aa879u;
    return y ^ (y >> 16);
}
unsigned f1221(unsigned x)
{
    unsigned y = x * 0xc43dc143u + 0x9a399553u;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xc7360e91u; else y ^= 0x1dd44389u;
    y -= x >> 4;
    y *= 0x64eaaf8fu;
    return y ^ (y >> 16);
}
unsigned f1222(unsigned x)
{
    unsigned y = x * 0x94151fa9u + 0xa093dac1u;
    y ^= y >> 14;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x9de12267u; else y ^= 0x523ae9a7u;
    y -= x >> 5;
    y *= 0x14708e55u;
    return y ^ (y >> 16);
}
unsigned f1223(unsigned x)
{
    unsigned y = x * 0x7028183fu + 0x7669669fu;
    y ^= y >> 5;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x461f53edu; else y ^= 0x3b70d3b5u;
    y -= x >> 2;
    y *= 0x62897a4bu;
    return y ^ (y >> 16);
}
unsigned f1224(unsigned x)
{
    unsigned y = x * 0x67fe3485u + 0xdd54c46du;
    y ^= y >> 3;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xaa3f08a3u; else y ^= 0x80c43933u;
    y -= x >> 7;
    y *= 0xcd6c14f1u;
    return y ^ (y >> 16);
}
unsigned f1225(unsigned x)
{
    unsigned y = x * 0x199d09fbu + 0xf2439babu;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x91799209u; else y ^= 0xf571cda1u;
    y -= x >> 1;
    y *= 0x19a1cbc7u;
    return y ^ (y >> 16);
}
unsigned f1226(unsigned x)
{
    unsigned y = x * 0xfce69a21u + 0x45e58fd9u;
    y ^= y >> 7;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x0f688d9fu; else y ^= 0x10dea07fu;
    y -= x >> 7;
    y *= 0x64eb384du;
    return y ^ (y >> 16);
}
unsigned f1227(unsigned x)
{
    unsigned y = x * 0xe05ab277u + 0x26422077u;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0xc31644e5u; else y ^= 0x05d0fd4du;
    y -= x >> 1;
    y *= 0x9db78003u;
    return y ^ (y >> 16);
}
unsigned f1228(unsigned x)
{
    unsigned y = x * 0x2dd34c7du + 0x882d8905u;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x1a010d5bu; else y ^= 0x92204b8bu;
    y -= x >> 7;
    y *= 0xc746b469u;
    return y ^ (y >> 16);
}
unsigned f1229(unsigned x)
{
    unsigned y = x * 0x5e93edb3u + 0x6114a103u;
    y ^= y >> 4;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xea29a881u; else y ^= 0x3813eeb9u;
    y -= x >> 7;
    y *= 0x8f4f32ffu;
    return y ^ (y >> 16);
}
unsigned f1230(unsigned x)
{
    unsigned y = x * 0x3cc40799u + 0x1157bbf1u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xab04a3d7u; else y ^= 0x48692657u;
    y -= x >> 4;
    y *= 0x9cbe0545u;
    return y ^ (y >> 16);
}
unsigned f1231(unsigned x)
{
    unsigned y = x * 0x5d2c57afu + 0x2d2c894fu;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x0fe6b8ddu; else y ^= 0xe7b7ede5u;
    y -= x >> 3;
    y *= 0xd7ea40bbu;
    return y ^ (y >> 16);
}
unsigned f1232(unsigned x)
{
    unsigned y = x * 0x4ecf4775u + 0x6dbef49du;
    y ^= y >> 4;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xf7442d13u; else y ^= 0x7baedce3u;
    y -= x >> 4;
    y *= 0x6b5366e1u;
    return y ^ (y >> 16);
}
unsigned f1233(unsigned x)
{
    unsigned y = x * 0x86b44c6bu + 0x4e09055bu;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x38db31f9u; else y ^= 0x9c5e06d1u;
    y -= x >> 7;
    y *= 0x90c2c537u;
    return y ^ (y >> 16);
}
unsigned f1234(unsigned x)
{
    unsigned y = x * 0xbcfe4811u + 0xbe99bf09u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x09a1450fu; else y ^= 0x3388db2fu;
    y -= x >> 6;
    y *= 0x1967d53du;
    return y ^ (y >> 16);
}
unsigned f1235(unsigned x)
{
    unsigned y = x * 0x7524e7e7u + 0xe1430127u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x1f0b8fd5u; else y ^= 0xcfb7057du;
    y -= x >> 3;
    y *= 0x30479c73u;
    return y ^ (y >> 16);
}
unsigned f1236(unsigned x)
{
    unsigned y = x * 0x75e9056du + 0xd1666735u;
    y ^= y >> 14;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xa40a47cbu; else y ^= 0xca7c4d3bu;
    y -= x >> 5;
    y *= 0xcd170c59u;
    return y ^ (y >> 16);
}
unsigned f1237(unsigned x)
{
    unsigned y = x * 0x365c0623u + 0x8f5928b3u;
    y ^= y >> 15;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x20cf0e71u; else y ^= 0xa92f75e9u;
    y -= x >> 5;
    y *= 0xda58626fu;
    return y ^ (y >> 16);
}
unsigned f1238(unsigned x)
{
    unsigned y = x * 0x6c123b89u + 0x2516f921u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xdb365147u; else y ^= 0x85081f07u;
    y -= x >> 4;
    y *= 0xe4538835u;
    return y ^ (y >> 16);
}
unsigned f1239(unsigned x)
{
    unsigned y = x * 0x2358431fu + 0x783be7ffu;
    y ^= y >> 10;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xa06ba9cdu; else y ^= 0x3b5ba415u;
    y -= x >> 1;
    y *= 0x6f41732bu;
    return y ^ (y >> 16);
}
unsigned f1240(unsigned x)
{
    unsigned y = x * 0xcd036665u + 0xe8fd40cdu;
    y ^= y >> 10;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x89213d83u; else y ^= 0x1870fc93u;
    y -= x >> 2;
    y *= 0x81c284d1u;
    return y ^ (y >> 16);
}
unsigned f1241(unsigned x)
{
    unsigned y = x * 0xa634fadbu + 0x47996b0bu;
    y ^= y >> 3;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xd0721de9u; else y ^= 0x8f239c01u;
    y -= x >> 7;
    y *= 0xb577eaa7u;
    return y ^ (y >> 16);
}
unsigned f1242(unsigned x)
{
    unsigned y = x * 0x7d28c201u + 0xc176ca39u;
    y ^= y >> 3;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x7247a87fu; else y ^= 0xcd4d51dfu;
    y -= x >> 5;
    y *= 0xea57fe2du;
    return y ^ (y >> 16);
}
unsigned f1243(unsigned x)
{
    unsigned y = x * 0x4ae64957u + 0x9ce99dd7u;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xa8d9e6c5u; else y ^= 0x88af29adu;
    y -= x >> 1;
    y *= 0xba15a4e3u;
    return y ^ (y >> 16);
}
unsigned f1244(unsigned x)
{
    unsigned y = x * 0x146d4a5du + 0xde58e165u;
    y ^= y >> 13;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xb9a2ee3bu; else y ^= 0xa9d14aebu;
    y -= x >> 6;
    y *= 0xafb2b049u;
    return y ^ (y >> 16);
}
unsigned f1245(unsigned x)
{
    unsigned y = x * 0x36b50a93u + 0xb33a2c63u;
    y ^= y >> 4;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x80dd4061u; else y ^= 0x7211d919u;
    y -= x >> 3;
    y *= 0x44153ddfu;
    return y ^ (y >> 16);
}
unsigned f1246(unsigned x)
{
    unsigned y = x * 0x5796bb79u + 0xaf1c9251u;
    y ^= y >> 9;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xff652ab7u; else y ^= 0xcfdad3b7u;
    y -= x >> 2;
    y *= 0x63381725u;
    return y ^ (y >> 16);
}
unsigned f1247(unsigned x)
{
    unsigned y = x * 0xe27ada8fu + 0xf4ba82afu;
    y ^= y >> 10;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x899526bdu; else y ^= 0xb7b6f645u;
    y -= x >> 1;
    y *= 0xf64e119bu;
    return y ^ (y >> 16);
}
unsigned f1248(unsigned x)
{
    unsigned y = x * 0xea619155u + 0x40caa8fdu;
    y ^= y >> 15;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x467539f3u; else y ^= 0xfabd9843u;
    y -= x >> 3;
    y *= 0x4df06ec1u;
    return y ^ (y >> 16);
}
unsigned f1249(unsigned x)
{
    unsigned y = x * 0xb39e154bu + 0xe607ccbbu;
    y ^= y >> 10;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x255555d9u; else y ^= 0x228d8d31u;
    y -= x >> 2;
    y *= 0x7c303c17u;
    return y ^ (y >> 16);
}
unsigned f1250(unsigned x)
{
    unsigned y = x * 0xb65d07f1u + 0x11a7b169u;
    y ^= y >> 14;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x7caab7efu; else y ^= 0xc8cf048fu;
    y -= x >> 6;
    y *= 0x6922b31du;
    return y ^ (y >> 16);
}
unsigned f1251(unsigned x)
{
    unsigned y = x * 0xcfcdd6c7u + 0x9538f687u;
    y ^= y >> 10;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xd7c849b5u; else y ^= 0x9bf469ddu;
    y -= x >> 5;
    y *= 0xdd409953u;
    return y ^ (y >> 16);
}
unsigned f1252(unsigned x)
{
    unsigned y = x * 0x42871b4du + 0xe69ff795u;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x41ca00abu; else y ^= 0x3cb2449bu;
    y -= x >> 7;
    y *= 0x93b0a039u;
    return y ^ (y >> 16);
}
unsigned f1253(unsigned x)
{
    unsigned y = x * 0x477dfb03u + 0x78aaac13u;
    y ^= y >> 12;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x4acb3e51u; else y ^= 0x47661849u;
    y -= x >> 2;
    y *= 0xd354c54fu;
    return y ^ (y >> 16);
}
unsigned f1254(unsigned x)
{
    unsigned y = x * 0xf7a88769u + 0xee738781u;
    y ^= y >> 13;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x49403027u; else y ^= 0xa2644467u;
    y -= x >> 1;
    y *= 0xc032b215u;
    return y ^ (y >> 16);
}
unsigned f1255(unsigned x)
{
    unsigned y = x * 0x73231dffu + 0x698b595fu;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xa40a2fadu; else y ^= 0x7de4e475u;
    y -= x >> 1;
    y *= 0xbf8f1c0bu;
    return y ^ (y >> 16);
}
unsigned f1256(unsigned x)
{
    unsigned y = x * 0x0d70c845u + 0x3ea22d2du;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x729f2263u; else y ^= 0xc407aff3u;
    y -= x >> 1;
    y *= 0x97d424b1u;
    return y ^ (y >> 16);
}
unsigned f1257(unsigned x)
{
    unsigned y = x * 0x1f2e9bbbu + 0x26272a6bu;
    y ^= y >> 9;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x275bd9c9u; else y ^= 0xf726da61u;
    y -= x >> 5;
    y *= 0x9a1ab987u;
    return y ^ (y >> 16);
}
unsigned f1258(unsigned x)
{
    unsigned y = x * 0x9c5219e1u + 0x76177499u;
    y ^= y >> 6;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x74d9735fu; else y ^= 0x1a70f33fu;
    y -= x >> 2;
    y *= 0xcdeef40du;
    return y ^ (y >> 16);
}
unsigned f1259(unsigned x)
{
    unsigned y = x * 0xe2ca9037u + 0x87f40b37u;
    y ^= y >> 12;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xe1ddb8a5u; else y ^= 0x2c81c60du;
    y -= x >> 5;
    y *= 0xf8a779c3u;
    return y ^ (y >> 16);
}
unsigned f1260(unsigned x)
{
    unsigned y = x * 0x101d783du + 0x1196a9c5u;
    y ^= y >> 8;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xb83e7f1bu; else y ^= 0x65723a4bu;
    y -= x >> 6;
    y *= 0x2067dc29u;
    return y ^ (y >> 16);
}
unsigned f1261(unsigned x)
{
    unsigned y = x * 0xbd55d773u + 0x595da7c3u;
    y ^= y >> 9;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xd9d00841u; else y ^= 0xc1973379u;
    y -= x >> 1;
    y *= 0x07a5f8bfu;
    return y ^ (y >> 16);
}
unsigned f1262(unsigned x)
{
    unsigned y = x * 0xf75e9f59u + 0xbde6d8b1u;
    y ^= y >> 3;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xbb366197u; else y ^= 0xd7e77117u;
    y -= x >> 2;
    y *= 0xc0ca5905u;
    return y ^ (y >> 16);
}
unsigned f1263(unsigned x)
{
    unsigned y = x * 0xd6a00d6fu + 0x77516c0fu;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xff31c49du; else y ^= 0x7ec06ea5u;
    y -= x >> 7;
    y *= 0x1243927bu;
    return y ^ (y >> 16);
}
unsigned f1264(unsigned x)
{
    unsigned y = x * 0xeb780b35u + 0xb3becd5du;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x1dbdf6d3u; else y ^= 0xc38243a3u;
    y -= x >> 6;
    y *= 0xa224a6a1u;
    return y ^ (y >> 16);
}
unsigned f1265(unsigned x)
{
    unsigned y = x * 0xfde58e2bu + 0xaa8a841bu;
    y ^= y >> 15;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xd91ca9b9u; else y ^= 0x293a8391u;
    y -= x >> 7;
    y *= 0xf52662f7u;
    return y ^ (y >> 16);
}
unsigned f1266(unsigned x)
{
    unsigned y = x * 0x0d7ef7d1u + 0xe97113c9u;
    y ^= y >> 15;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x2fa2dacfu; else y ^= 0x70561defu;
    y -= x >> 3;
    y *= 0xe7a3c0fdu;
    return y ^ (y >> 16);
}
unsigned f1267(unsigned x)
{
    unsigned y = x * 0x438b75a7u + 0x649ddbe7u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xabe13395u; else y ^= 0x45123e3du;
    y -= x >> 6;
    y *= 0x97e94633u;
    return y ^ (y >> 16);
}
unsigned f1268(unsigned x)
{
    unsigned y = x * 0x53d7612du + 0xa657f7f5u;
    y ^= y >> 15;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x9d7f698bu; else y ^= 0x8c242bfbu;
    y -= x >> 7;
    y *= 0x6fef6419u;
    return y ^ (y >> 16);
}
unsigned f1269(unsigned x)
{
    unsigned y = x * 0xc99b9fe3u + 0x4cc61f73u;
    y ^= y >> 13;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x93e29e31u; else y ^= 0x8cd02aa9u;
    y -= x >> 5;
    y *= 0x4957d82fu;
    return y ^ (y >> 16);
}
unsigned f1270(unsigned x)
{
    unsigned y = x * 0xa4900349u + 0xc40185e1u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x9876bf07u; else y ^= 0x5d6759c7u;
    y -= x >> 7;
    y *= 0x39460bf5u;
    return y ^ (y >> 16);
}
unsigned f1271(unsigned x)
{
    unsigned y = x * 0xa700a8dfu + 0x486fbabfu;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xd132e58du; else y ^= 0xaae494d5u;
    y -= x >> 1;
    y *= 0x9a6a74ebu;
    return y ^ (y >> 16);
}
unsigned f1272(unsigned x)
{
    unsigned y = x * 0x787e5a25u + 0xa91b898du;
    y ^= y >> 8;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x94b0b743u; else y ^= 0xa6205353u;
    y -= x >> 5;
    y *= 0x1a58f491u;
    return y ^ (y >> 16);
}
unsigned f1273(unsigned x)
{
    unsigned y = x * 0x7981ec9bu + 0x6b84d9cbu;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x3feec5a9u; else y ^= 0x80d388c1u;
    y -= x >> 5;
    y *= 0x14023867u;
    return y ^ (y >> 16);
}
unsigned f1274(unsigned x)
{
    unsigned y = x * 0x831aa1c1u + 0xca1f8ef9u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x7a95ee3fu; else y ^= 0xe261849fu;
    y -= x >> 4;
    y *= 0x0be819edu;
    return y ^ (y >> 16);
}
unsigned f1275(unsigned x)
{
    unsigned y = x * 0x027f8717u + 0xfc796897u;
    y ^= y >> 15;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xb959ba85u; else y ^= 0x0820d26du;
    y -= x >> 5;
    y *= 0xe364fea3u;
    return y ^ (y >> 16);
}
unsigned f1276(unsigned x)
{
    unsigned y = x * 0x9b1bd61du + 0x3bbee225u;
    y ^= y >> 14;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xe6cbbffbu; else y ^= 0x4e9b19abu;
    y -= x >> 3;
    y *= 0xff1e3809u;
    return y ^ (y >> 16);
}
unsigned f1277(unsigned x)
{
    unsigned y = x * 0xea6e5453u + 0x78171323u;
    y ^= y >> 6;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xd9ba0021u; else y ^= 0x98fbfdd9u;
    y -= x >> 2;
    y *= 0x5979639fu;
    return y ^ (y >> 16);
}
unsigned f1278(unsigned x)
{
    unsigned y = x * 0xdfd3b339u + 0xa30e8f11u;
    y ^= y >> 13;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xd4f04877u; else y ^= 0xe1a6fe77u;
    y -= x >> 7;
    y *= 0xfcaccae5u;
    return y ^ (y >> 16);
}
unsigned f1279(unsigned x)
{
    unsigned y = x * 0x8713f04fu + 0x4109456fu;
    y ^= y >> 9;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x66f4927du; else y ^= 0x22ac5705u;
    y -= x >> 4;
    y *= 0xd8c2c35bu;
    return y ^ (y >> 16);
}
unsigned f1280(unsigned x)
{
    unsigned y = x * 0xd74ab515u + 0x8f7361bdu;
    y ^= y >> 6;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xd11663b3u; else y ^= 0x2694df03u;
    y -= x >> 1;
    y *= 0x08a80e81u;
    return y ^ (y >> 16);
}
unsigned f1281(unsigned x)
{
    unsigned y = x * 0x4082b70bu + 0x67292b7bu;
    y ^= y >> 7;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x53e92d99u; else y ^= 0xa1bce9f1u;
    y -= x >> 6;
    y *= 0x8e1d39d7u;
    return y ^ (y >> 16);
}
unsigned f1282(unsigned x)
{
    unsigned y = x * 0x011c17b1u + 0x0a4de629u;
    y ^= y >> 5;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x8c01adafu; else y ^= 0xa236274fu;
    y -= x >> 6;
    y *= 0x0722feddu;
    return y ^ (y >> 16);
}
unsigned f1283(unsigned x)
{
    unsigned y = x * 0xf0d5c487u + 0xb289b147u;
    y ^= y >> 9;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x1c8e4d75u; else y ^= 0xdfe8829du;
    y -= x >> 1;
    y *= 0x1039a313u;
    return y ^ (y >> 16);
}
unsigned f1284(unsigned x)
{
    unsigned y = x * 0x1a11d70du + 0xe8666855u;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x6e22826bu; else y ^= 0x306a035bu;
    y -= x >> 7;
    y *= 0x9d8b57f9u;
    return y ^ (y >> 16);
}
unsigned f1285(unsigned x)
{
    unsigned y = x * 0x5aacf4c3u + 0xde4382d3u;
    y ^= y >> 7;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xf6cd2e11u; else y ^= 0x49c5ad09u;
    y -= x >> 4;
    y *= 0xc1d99b0fu;
    return y ^ (y >> 16);
}
unsigned f1286(unsigned x)
{
    unsigned y = x * 0x0c80af29u + 0x2918f441u;
    y ^= y >> 8;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x8551fde7u; else y ^= 0x85295f27u;
    y -= x >> 4;
    y *= 0xccc595d5u;
    return y ^ (y >> 16);
}
unsigned f1287(unsigned x)
{
    unsigned y = x * 0x9268e3bfu + 0xaf010c1fu;
    y ^= y >> 4;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x141dcb6du; else y ^= 0x6632b535u;
    y -= x >> 2;
    y *= 0x92cb7dcbu;
    return y ^ (y >> 16);
}
unsigned f1288(unsigned x)
{
    unsigned y = x * 0x49641c05u + 0x6f4155edu;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xe94dfc23u; else y ^= 0xbd52e6b3u;
    y -= x >> 5;
    y *= 0xc008f471u;
    return y ^ (y >> 16);
}
unsigned f1289(unsigned x)
{
    unsigned y = x * 0xf626ed7bu + 0x514a792bu;
    y ^= y >> 12;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xefe2e189u; else y ^= 0x3b81a721u;
    y -= x >> 7;
    y *= 0x7ba66747u;
    return y ^ (y >> 16);
}
unsigned f1290(unsigned x)
{
    unsigned y = x * 0x063a59a1u + 0x5fe71959u;
    y ^= y >> 8;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x72f5191fu; else y ^= 0xab3705ffu;
    y -= x >> 1;
    y *= 0x0c7b6fcdu;
    return y ^ (y >> 16);
}
unsigned f1291(unsigned x)
{
    unsigned y = x * 0x107d2df7u + 0x2b91b5f7u;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x6685ec65u; else y ^= 0xae644ecdu;
    y -= x >> 6;
    y *= 0xd0463383u;
    return y ^ (y >> 16);
}
unsigned f1292(unsigned x)
{
    unsigned y = x * 0x9ba063fdu + 0x72a98a85u;
    y ^= y >> 4;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x6242b0dbu; else y ^= 0x4ae3e90bu;
    y -= x >> 6;
    y *= 0x5d8dc3e9u;
    return y ^ (y >> 16);
}
unsigned f1293(unsigned x)
{
    unsigned y = x * 0x81f68133u + 0x0ffe6e83u;
    y ^= y >> 12;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x11532801u; else y ^= 0xa6983839u;
    y -= x >> 5;
    y *= 0x45077e7fu;
    return y ^ (y >> 16);
}
unsigned f1294(unsigned x)
{
    unsigned y = x * 0x00adf719u + 0x7febb571u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x4f0adf57u; else y ^= 0x8a317bd7u;
    y -= x >> 5;
    y *= 0x4a176cc5u;
    return y ^ (y >> 16);
}
unsigned f1295(unsigned x)
{
    unsigned y = x * 0xcd4e832fu + 0x79fa0ecfu;
    y ^= y >> 9;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x2315905du; else y ^= 0x8552af65u;
    y -= x >> 5;
    y *= 0x42c3a43bu;
    return y ^ (y >> 16);
}
unsigned f1296(unsigned x)
{
    unsigned y = x * 0x1f118ef5u + 0x18c0661du;
    y ^= y >> 11;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x80768093u; else y ^= 0x508d6a63u;
    y -= x >> 4;
    y *= 0xce32a661u;
    return y ^ (y >> 16);
}
unsigned f1297(unsigned x)
{
    unsigned y = x * 0xa26d8febu + 0x437bc2dbu;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0xc172e179u; else y ^= 0x396cc051u;
    y -= x >> 4;
    y *= 0xe58cc0b7u;
    return y ^ (y >> 16);
}
unsigned f1298(unsigned x)
{
    unsigned y = x * 0x7bec6791u + 0x74962889u;
    y ^= y >> 3;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x873f308fu; else y ^= 0x728720afu;
    y -= x >> 2;
    y *= 0xa5d86cbdu;
    return y ^ (y >> 16);
}
unsigned f1299(unsigned x)
{
    unsigned y = x * 0x0424c367u + 0xfe1476a7u;
    y ^= y >> 5;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x97079755u; else y ^= 0xfd4f36fdu;
    y -= x >> 4;
    y *= 0xc229aff3u;
    return y ^ (y >> 16);
}
unsigned f1300(unsigned x)
{
    unsigned y = x * 0x716e7cedu + 0x80a348b5u;
    y ^= y >> 11;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xb6ab4b4bu; else y ^= 0xfd1bcabbu;
    y -= x >> 2;
    y *= 0x843c7bd9u;
    return y ^ (y >> 16);
}
unsigned f1301(unsigned x)
{
    unsigned y = x * 0x64a9f9a3u + 0xdbbad633u;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x1a42edf1u; else y ^= 0x8a9e9f69u;
    y -= x >> 2;
    y *= 0x4e520defu;
    return y ^ (y >> 16);
}
unsigned f1302(unsigned x)
{
    unsigned y = x * 0xf5328b09u + 0x5d11d2a1u;
    y ^= y >> 15;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xd849ecc7u; else y ^= 0x04c25487u;
    y -= x >> 7;
    y *= 0xe3e94fb5u;
    return y ^ (y >> 16);
}
unsigned f1303(unsigned x)
{
    unsigned y = x * 0x94d3ce9fu + 0xd3574d7fu;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xc502e14du; else y ^= 0x4fa74595u;
    y -= x >> 6;
    y *= 0x87aa36abu;
    return y ^ (y >> 16);
}
unsigned f1304(unsigned x)
{
    unsigned y = x * 0xa75a0de5u + 0x53eb924du;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x366ef103u; else y ^= 0xe4376a13u;
    y -= x >> 7;
    y *= 0xeb9c2451u;
    return y ^ (y >> 16);
}
unsigned f1305(unsigned x)
{
    unsigned y = x * 0x22159e5bu + 0x6d10088bu;
    y ^= y >> 8;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x38f02d69u; else y ^= 0xf2893581u;
    y -= x >> 2;
    y *= 0x357f4627u;
    return y ^ (y >> 16);
}
unsigned f1306(unsigned x)
{
    unsigned y = x * 0xa6694181u + 0x15c613b9u;
    y ^= y >> 4;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xd96ef3ffu; else y ^= 0x9709775fu;
    y -= x >> 7;
    y *= 0xa3e0f5adu;
    return y ^ (y >> 16);
}
unsigned f1307(unsigned x)
{
    unsigned y = x * 0x7f3b84d7u + 0x6254f357u;
    y ^= y >> 14;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x0c9a4e45u; else y ^= 0x2e243b2du;
    y -= x >> 6;
    y *= 0xe1431863u;
    return y ^ (y >> 16);
}
unsigned f1308(unsigned x)
{
    unsigned y = x * 0x63e321ddu + 0xc82ea2e5u;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x939b51bbu; else y ^= 0x9be4a86bu;
    y -= x >> 3;
    y *= 0x796e7fc9u;
    return y ^ (y >> 16);
}
unsigned f1309(unsigned x)
{
    unsigned y = x * 0x13e65e13u + 0xfdabb9e3u;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xbd537fe1u; else y ^= 0xd4c3e299u;
    y -= x >> 5;
    y *= 0x61c8495fu;
    return y ^ (y >> 16);
}
unsigned f1310(unsigned x)
{
    unsigned y = x * 0x75a56af9u + 0x31d64bd1u;
    y ^= y >> 6;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x37fe2637u; else y ^= 0x8a9ee937u;
    y -= x >> 4;
    y *= 0xc8423ea5u;
    return y ^ (y >> 16);
}
unsigned f1311(unsigned x)
{
    unsigned y = x * 0x0ec7c60fu + 0xe63bc82fu;
    y ^= y >> 5;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x01ccbe3du; else y ^= 0x848b77c5u;
    y -= x >> 3;
    y *= 0x953e351bu;
    return y ^ (y >> 16);
}
unsigned f1312(unsigned x)
{
    unsigned y = x * 0x200498d5u + 0x107dda7du;
    y ^= y >> 12;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x17d64d73u; else y ^= 0x4a03e5c3u;
    y -= x >> 4;
    y *= 0xeb7c6e41u;
    return y ^ (y >> 16);
}
unsigned f1313(unsigned x)
{
    unsigned y = x * 0x969e18cbu + 0xc31a4a3bu;
    y ^= y >> 8;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x7971c559u; else y ^= 0x59a206b1u;
    y -= x >> 6;
    y *= 0xa5ecf797u;
    return y ^ (y >> 16);
}
unsigned f1314(unsigned x)
{
    unsigned y = x * 0x14a7e771u + 0x64a1dae9u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xa2d3636fu; else y ^= 0x91610a0fu;
    y -= x >> 7;
    y *= 0x0dfc0a9du;
    return y ^ (y >> 16);
}
unsigned f1315(unsigned x)
{
    unsigned y = x * 0xb5f07247u + 0xe2562c07u;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x74851135u; else y ^= 0xaa1e5b5du;
    y -= x >> 6;
    y *= 0xf5b16cd3u;
    return y ^ (y >> 16);
}
unsigned f1316(unsigned x)
{
    unsigned y = x * 0xa22552cdu + 0x3ee69915u;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xc611c42bu; else y ^= 0x21d1821bu;
    y -= x >> 4;
    y *= 0xb7bacfb9u;
    return y ^ (y >> 16);
}
unsigned f1317(unsigned x)
{
    unsigned y = x * 0x1d8aae83u + 0xcfc41993u;
    y ^= y >> 12;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x50fbddd1u; else y ^= 0x97b301c9u;
    y -= x >> 1;
    y *= 0x8c3930cfu;
    return y ^ (y >> 16);
}
unsigned f1318(unsigned x)
{
    unsigned y = x * 0x505d96e9u + 0x5b442101u;
    y ^= y >> 6;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x65d68ba7u; else y ^= 0xe34a39e7u;
    y -= x >> 1;
    y *= 0xd3e93995u;
    return y ^ (y >> 16);
}
unsigned f1319(unsigned x)
{
    unsigned y = x * 0x99b9697fu + 0x878a7edfu;
    y ^= y >> 15;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xa81a272du; else y ^= 0x031a45f5u;
    y -= x >> 2;
    y *= 0xa3fe9f8bu;
    return y ^ (y >> 16);
}
unsigned f1320(unsigned x)
{
    unsigned y = x * 0xa5982fc5u + 0x95f23eadu;
    y ^= y >> 5;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x0e0b95e3u; else y ^= 0xd165dd73u;
    y -= x >> 1;
    y *= 0xabca8431u;
    return y ^ (y >> 16);
}
unsigned f1321(unsigned x)
{
    unsigned y = x * 0xd645ff3bu + 0xb06d87ebu;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x48cea949u; else y ^= 0x2d4233e1u;
    y -= x >> 5;
    y *= 0xb204d507u;
    return y ^ (y >> 16);
}
unsigned f1322(unsigned x)
{
    unsigned y = x * 0x905f5961u + 0x06147e19u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xb57b7edfu; else y ^= 0x63f0d8bfu;
    y -= x >> 4;
    y *= 0x1250ab8du;
    return y ^ (y >> 16);
}
unsigned f1323(unsigned x)
{
    unsigned y = x * 0xcd328bb7u + 0x09db20b7u;
    y ^= y >> 10;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xbacee025u; else y ^= 0x1238978du;
    y -= x >> 2;
    y *= 0x0453ad43u;
    return y ^ (y >> 16);
}
unsigned f1324(unsigned x)
{
    unsigned y = x * 0xb21c0fbdu + 0x4a262b45u;
    y ^= y >> 14;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x2fcda29bu; else y ^= 0xdf3557cbu;
    y -= x >> 1;
    y *= 0xbc786ba9u;
    return y ^ (y >> 16);
}
unsigned f1325(unsigned x)
{
    unsigned y = x * 0xfc35eaf3u + 0xf9b6f543u;
    y ^= y >> 4;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xc67307c1u; else y ^= 0x49d6fcf9u;
    y -= x >> 2;
    y *= 0xd333c43fu;
    return y ^ (y >> 16);
}
unsigned f1326(unsigned x)
{
    unsigned y = x * 0x86720ed9u + 0x52265231u;
    y ^= y >> 11;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xaa421d17u; else y ^= 0xb8074697u;
    y -= x >> 1;
    y *= 0x82654085u;
    return y ^ (y >> 16);
}
unsigned f1327(unsigned x)
{
    unsigned y = x * 0x3cf7b8efu + 0xe5e6718fu;
    y ^= y >> 15;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x3d521c1du; else y ^= 0xfa2eb025u;
    y -= x >> 7;
    y *= 0x612a75fbu;
    return y ^ (y >> 16);
}
unsigned f1328(unsigned x)
{
    unsigned y = x * 0x235bd2b5u + 0xb383beddu;
    y ^= y >> 6;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x4f2dca53u; else y ^= 0xf7905123u;
    y -= x >> 2;
    y *= 0x053d6621u;
    return y ^ (y >> 16);
}
unsigned f1329(unsigned x)
{
    unsigned y = x * 0xdc0c51abu + 0xc59cc19bu;
    y ^= y >> 3;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0xff9dd939u; else y ^= 0x27b4bd11u;
    y -= x >> 1;
    y *= 0x85b5de77u;
    return y ^ (y >> 16);
}
unsigned f1330(unsigned x)
{
    unsigned y = x * 0x0e069751u + 0x52c8fd49u;
    y ^= y >> 15;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xec36464fu; else y ^= 0x4adbe36fu;
    y -= x >> 2;
    y *= 0xf5c5d87du;
    return y ^ (y >> 16);
}
unsigned f1331(unsigned x)
{
    unsigned y = x * 0x4ab0d127u + 0x1666d167u;
    y ^= y >> 11;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xfa3ebb15u; else y ^= 0x6f2defbdu;
    y -= x >> 5;
    y *= 0xbec8d9b3u;
    return y ^ (y >> 16);
}
unsigned f1332(unsigned x)
{
    unsigned y = x * 0x606e58adu + 0xef085975u;
    y ^= y >> 14;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x374ded0bu; else y ^= 0x2a23297bu;
    y -= x >> 2;
    y *= 0xf7be5399u;
    return y ^ (y >> 16);
}
unsigned f1333(unsigned x)
{
    unsigned y = x * 0x87471363u + 0x20f74cf3u;
    y ^= y >> 6;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x99affdb1u; else y ^= 0xf55ad429u;
    y -= x >> 2;
    y *= 0xa50703afu;
    return y ^ (y >> 16);
}
unsigned f1334(unsigned x)
{
    unsigned y = x * 0x3bb9d2c9u + 0xdb07df61u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x0e6fda87u; else y ^= 0x43d90f47u;
    y -= x >> 1;
    y *= 0xddfd5375u;
    return y ^ (y >> 16);
}
unsigned f1335(unsigned x)
{
    unsigned y = x * 0x1891b45fu + 0x39b2a03fu;
    y ^= y >> 7;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xed9b9d0du; else y ^= 0x1863b655u;
    y -= x >> 3;
    y *= 0x5ec0b86bu;
    return y ^ (y >> 16);
}
unsigned f1336(unsigned x)
{
    unsigned y = x * 0x435681a5u + 0xf02d5b0du;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xce1beac3u; else y ^= 0x177640d3u;
    y -= x >> 6;
    y *= 0xbb4c1411u;
    return y ^ (y >> 16);
}
unsigned f1337(unsigned x)
{
    unsigned y = x * 0x37b0101bu + 0x68faf74bu;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x79365529u; else y ^= 0x2f04a241u;
    y -= x >> 4;
    y *= 0x6daf13e7u;
    return y ^ (y >> 16);
}
unsigned f1338(unsigned x)
{
    unsigned y = x * 0x9cd4a141u + 0x872a5879u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x9a92b9bfu; else y ^= 0x6c052a1fu;
    y -= x >> 3;
    y *= 0x0402916du;
    return y ^ (y >> 16);
}
unsigned f1339(unsigned x)
{
    unsigned y = x * 0x84da4297u + 0xa73c3e17u;
    y ^= y >> 13;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x6c5ba205u; else y ^= 0x617963edu;
    y -= x >> 3;
    y *= 0xf36ff223u;
    return y ^ (y >> 16);
}
unsigned f1340(unsigned x)
{
    unsigned y = x * 0xb0832d9du + 0x026823a5u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x37d1a37bu; else y ^= 0x0e6df72bu;
    y -= x >> 4;
    y *= 0xbc638789u;
    return y ^ (y >> 16);
}
unsigned f1341(unsigned x)
{
    unsigned y = x * 0x62dd27d3u + 0x98b820a3u;
    y ^= y >> 10;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xc169bfa1u; else y ^= 0x68298759u;
    y -= x >> 6;
    y *= 0x48c1ef1fu;
    return y ^ (y >> 16);
}
unsigned f1342(unsigned x)
{
    unsigned y = x * 0xa6cbe2b9u + 0x3633c891u;
    y ^= y >> 3;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xcc4ec3f7u; else y ^= 0x038293f7u;
    y -= x >> 1;
    y *= 0x6fb87265u;
    return y ^ (y >> 16);
}
unsigned f1343(unsigned x)
{
    unsigned y = x * 0xd5565bcfu + 0x75120aefu;
    y ^= y >> 14;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x7bdda9fdu; else y ^= 0xbc145885u;
    y -= x >> 2;
    y *= 0x838066dbu;
    return y ^ (y >> 16);
}
unsigned f1344(unsigned x)
{
    unsigned y = x * 0x5e4f3c95u + 0xbaaa133du;
    y ^= y >> 8;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xaa74f733u; else y ^= 0x19caac83u;
    y -= x >> 7;
    y *= 0x6c2d8e01u;
    return y ^ (y >> 16);
}
unsigned f1345(unsigned x)
{
    unsigned y = x * 0x7db03a8bu + 0x869b28fbu;
    y ^= y >> 4;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x03af1d19u; else y ^= 0x84fce371u;
    y -= x >> 6;
    y *= 0x475f7557u;
    return y ^ (y >> 16);
}
unsigned f1346(unsigned x)
{
    unsigned y = x * 0x56c07731u + 0xf3638fa9u;
    y ^= y >> 8;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xfcdfd92fu; else y ^= 0x870faccfu;
    y -= x >> 3;
    y *= 0x7f6dd65du;
    return y ^ (y >> 16);
}
unsigned f1347(unsigned x)
{
    unsigned y = x * 0x12dde007u + 0x6d5e66c7u;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x596c94f5u; else y ^= 0x5155f41du;
    y -= x >> 3;
    y *= 0xfd67f693u;
    return y ^ (y >> 16);
}
unsigned f1348(unsigned x)
{
    unsigned y = x * 0xcc818e8du + 0x58e089d5u;
    y ^= y >> 6;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xf157c5ebu; else y ^= 0xfda8c0dbu;
    y -= x >> 3;
    y *= 0x2fff0779u;
    return y ^ (y >> 16);
}
unsigned f1349(unsigned x)
{
    unsigned y = x * 0x6fd72843u + 0x11ec7053u;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x9f174d91u; else y ^= 0x63ee1689u;
    y -= x >> 5;
    y *= 0x4e33868fu;
    return y ^ (y >> 16);
}
unsigned f1350(unsigned x)
{
    unsigned y = x * 0x00ff3ea9u + 0x4fb50dc1u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xbe8dd967u; else y ^= 0x6586d4a7u;
    y -= x >> 1;
    y *= 0x2f5d9d55u;
    return y ^ (y >> 16);
}
unsigned f1351(unsigned x)
{
    unsigned y = x * 0x14d4af3fu + 0xf3e7b19fu;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x31bf42edu; else y ^= 0x235b96b5u;
    y -= x >> 4;
    y *= 0x7ae8814bu;
    return y ^ (y >> 16);
}
unsigned f1352(unsigned x)
{
    unsigned y = x * 0x6bcd0385u + 0x9974e76du;
    y ^= y >> 13;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xa097efa3u; else y ^= 0x25009433u;
    y -= x >> 6;
    y *= 0x80d8d3f1u;
    return y ^ (y >> 16);
}
unsigned f1353(unsigned x)
{
    unsigned y = x * 0xb74bd0fbu + 0x405056abu;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x4fdf3109u; else y ^= 0xf72880a1u;
    y -= x >> 2;
    y *= 0xf0f602c7u;
    return y ^ (y >> 16);
}
unsigned f1354(unsigned x)
{
    unsigned y = x * 0x50811921u + 0x2b5fa2d9u;
    y ^= y >> 14;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xa82ca49fu; else y ^= 0xa55e6b7fu;
    y -= x >> 5;
    y *= 0x912ea74du;
    return y ^ (y >> 16);
}
unsigned f1355(unsigned x)
{
    unsigned y = x * 0x3caaa977u + 0xdb904b77u;
    y ^= y >> 4;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x087893e5u; else y ^= 0x9ebea04du;
    y -= x >> 5;
    y *= 0x348fe703u;
    return y ^ (y >> 16);
}
unsigned f1356(unsigned x)
{
    unsigned y = x * 0xf5507b7du + 0xf6cc8c05u;
    y ^= y >> 6;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xf89f545bu; else y ^= 0x7f26868bu;
    y -= x >> 4;
    y *= 0x3ae7d369u;
    return y ^ (y >> 16);
}
unsigned f1357(unsigned x)
{
    unsigned y = x * 0x3bd414b3u + 0x4b473c03u;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xeeefa781u; else y ^= 0xce1381b9u;
    y -= x >> 5;
    y *= 0xfdeac9ffu;
    return y ^ (y >> 16);
}
unsigned f1358(unsigned x)
{
    unsigned y = x * 0x766ae699u + 0xef56aef1u;
    y ^= y >> 4;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xd09c1ad7u; else y ^= 0x7a28d157u;
    y -= x >> 6;
    y *= 0x7373d445u;
    return y ^ (y >> 16);
}
unsigned f1359(unsigned x)
{
    unsigned y = x * 0xe15baeafu + 0x2bd6944fu;
    y ^= y >> 4;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xcfa767ddu; else y ^= 0x9c1470e5u;
    y -= x >> 7;
    y *= 0x253807bbu;
    return y ^ (y >> 16);
}
unsigned f1360(unsigned x)
{
    unsigned y = x * 0xf216d675u + 0x5ac8d79du;
    y ^= y >> 9;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x79a3d413u; else y ^= 0x4d4af7e3u;
    y -= x >> 7;
    y *= 0x1d04e5e1u;
    return y ^ (y >> 16);
}
unsigned f1361(unsigned x)
{
    unsigned y = x * 0xd281d36bu + 0x9dad805bu;
    y ^= y >> 5;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x615d90f9u; else y ^= 0x0ed279d1u;
    y -= x >> 4;
    y *= 0xb961bc37u;
    return y ^ (y >> 16);
}
unsigned f1362(unsigned x)
{
    unsigned y = x * 0x898d8711u + 0x36c99209u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xfa481c0fu; else y ^= 0xca14662fu;
    y -= x >> 5;
    y *= 0x392c043du;
    return y ^ (y >> 16);
}
unsigned f1363(unsigned x)
{
    unsigned y = x * 0x6aef9ee7u + 0xd654ec27u;
    y ^= y >> 13;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xaf469ed5u; else y ^= 0xd16e687du;
    y -= x >> 1;
    y *= 0x5d86c373u;
    return y ^ (y >> 16);
}
unsigned f1364(unsigned x)
{
    unsigned y = x * 0x7296f46du + 0x40472a35u;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x27274ecbu; else y ^= 0xdffa483bu;
    y -= x >> 6;
    y *= 0x7834eb59u;
    return y ^ (y >> 16);
}
unsigned f1365(unsigned x)
{
    unsigned y = x * 0x7132ed23u + 0xc13b83b3u;
    y ^= y >> 13;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xb7e9cd71u; else y ^= 0xdfc4c8e9u;
    y -= x >> 1;
    y *= 0xc936b96fu;
    return y ^ (y >> 16);
}
unsigned f1366(unsigned x)
{
    unsigned y = x * 0x15e5da89u + 0xe8a3ac21u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x6ea88847u; else y ^= 0xa36b8a07u;
    y -= x >> 5;
    y *= 0xe1421735u;
    return y ^ (y >> 16);
}
unsigned f1367(unsigned x)
{
    unsigned y = x * 0x1dfa5a1fu + 0x5c41b2ffu;
    y ^= y >> 6;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x7cbd18cdu; else y ^= 0xb3d9e715u;
    y -= x >> 7;
    y *= 0x076dfa2bu;
    return y ^ (y >> 16);
}
unsigned f1368(unsigned x)
{
    unsigned y = x * 0xf633b565u + 0x44a0e3cdu;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x7b77a483u; else y ^= 0x449cd793u;
    y -= x >> 2;
    y *= 0x0f28c3d1u;
    return y ^ (y >> 16);
}
unsigned f1369(unsigned x)
{
    unsigned y = x * 0x121141dbu + 0x3c05a60bu;
    y ^= y >> 9;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x7e813ce9u; else y ^= 0x4105cf01u;
    y -= x >> 6;
    y *= 0xd051a1a7u;
    return y ^ (y >> 16);
}
unsigned f1370(unsigned x)
{
    unsigned y = x * 0xdc1cc101u + 0xc10c5d39u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x89c13f7fu; else y ^= 0xa2149cdfu;
    y -= x >> 3;
    y *= 0x3e0ced2du;
    return y ^ (y >> 16);
}
unsigned f1371(unsigned x)
{
    unsigned y = x * 0x971bc057u + 0x63ef48d7u;
    y ^= y >> 7;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x625db5c5u; else y ^= 0xc8e04cadu;
    y -= x >> 1;
    y *= 0x19ab8be3u;
    return y ^ (y >> 16);
}
unsigned f1372(unsigned x)
{
    unsigned y = x * 0x82bbf95du + 0x292b6465u;
    y ^= y >> 6;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x0b2eb53bu; else y ^= 0xe2f705ebu;
    y -= x >> 7;
    y *= 0x25bd4f49u;
    return y ^ (y >> 16);
}
unsigned f1373(unsigned x)
{
    unsigned y = x * 0x4712b193u + 0x5dfc4763u;
    y ^= y >> 9;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x3bbcbf61u; else y ^= 0x55ecec19u;
    y -= x >> 7;
    y *= 0xba2654dfu;
    return y ^ (y >> 16);
}
unsigned f1374(unsigned x)
{
    unsigned y = x * 0xc1071a79u + 0x4ae70551u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0xf5a221b7u; else y ^= 0x4511feb7u;
    y -= x >> 4;
    y *= 0x5ccf6625u;
    return y ^ (y >> 16);
}
unsigned f1375(unsigned x)
{
    unsigned y = x * 0xf67fb18fu + 0x3e4c0dafu;
    y ^= y >> 14;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xb6e755bdu; else y ^= 0x6806f945u;
    y -= x >> 4;
    y *= 0xbb49589bu;
    return y ^ (y >> 16);
}
unsigned f1376(unsigned x)
{
    unsigned y = x * 0xebeaa055u + 0x44b80bfdu;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xd8b260f3u; else y ^= 0x0aa93343u;
    y -= x >> 7;
    y *= 0xc07b6dc1u;
    return y ^ (y >> 16);
}
unsigned f1377(unsigned x)
{
    unsigned y = x * 0x7d791c4bu + 0xfe6bc7bbu;
    y ^= y >> 5;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x206134d9u; else y ^= 0x1e8d8031u;
    y -= x >> 7;
    y *= 0xb634b317u;
    return y ^ (y >> 16);
}
unsigned f1378(unsigned x)
{
    unsigned y = x * 0xed25c6f1u + 0x49530469u;
    y ^= y >> 14;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x95e70eefu; else y ^= 0x34020f8fu;
    y -= x >> 4;
    y *= 0x1d38621du;
    return y ^ (y >> 16);
}
unsigned f1379(unsigned x)
{
    unsigned y = x * 0xbb5e0dc7u + 0x5c626187u;
    y ^= y >> 14;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x0504d8b5u; else y ^= 0xec4f4cddu;
    y -= x >> 4;
    y *= 0x571d4053u;
    return y ^ (y >> 16);
}
unsigned f1380(unsigned x)
{
    unsigned y = x * 0x4ae68a4du + 0x65143a95u;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x57b487abu; else y ^= 0x70afbf9bu;
    y -= x >> 6;
    y *= 0x1417ff39u;
    return y ^ (y >> 16);
}
unsigned f1381(unsigned x)
{
    unsigned y = x * 0xf1526203u + 0x297c8713u;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xe6df7d51u; else y ^= 0xa136eb49u;
    y -= x >> 5;
    y *= 0xe3889c4fu;
    return y ^ (y >> 16);
}
unsigned f1382(unsigned x)
{
    unsigned y = x * 0x1c25a669u + 0x912bba81u;
    y ^= y >> 5;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x2337e727u; else y ^= 0x749f2f67u;
    y -= x >> 7;
    y *= 0xf8e2c115u;
    return y ^ (y >> 16);
}
unsigned f1383(unsigned x)
{
    unsigned y = x * 0x4f7ab4ffu + 0xb4d8a45fu;
    y ^= y >> 12;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x42cd1eadu; else y ^= 0x55b6a775u;
    y -= x >> 3;
    y *= 0x5f49230bu;
    return y ^ (y >> 16);
}
unsigned f1384(unsigned x)
{
    unsigned y = x * 0xa5c29745u + 0x2089502du;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x20b30963u; else y ^= 0x9ce30af3u;
    y -= x >> 1;
    y *= 0x24f3e3b1u;
    return y ^ (y >> 16);
}
unsigned f1385(unsigned x)
{
    unsigned y = x * 0x50f862bbu + 0xbdb2e56bu;
    y ^= y >> 12;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xe2d478c9u; else y ^= 0x83f48d61u;
    y -= x >> 2;
    y *= 0xac39f087u;
    return y ^ (y >> 16);
}
unsigned f1386(unsigned x)
{
    unsigned y = x * 0x1c5f98e1u + 0x52888799u;
    y ^= y >> 6;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x76c88a5fu; else y ^= 0x903fbe3fu;
    y -= x >> 5;
    y *= 0xfad5630du;
    return y ^ (y >> 16);
}
unsigned f1387(unsigned x)
{
    unsigned y = x * 0x42a58737u + 0x19713637u;
    y ^= y >> 9;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x394307a5u; else y ^= 0x5ab6690du;
    y -= x >> 3;
    y *= 0xc0bae0c3u;
    return y ^ (y >> 16);
}
unsigned f1388(unsigned x)
{
    unsigned y = x * 0xc6fda73du + 0x975cacc5u;
    y ^= y >> 6;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x5477c61bu; else y ^= 0x4777754bu;
    y -= x >> 7;
    y *= 0x969bfb29u;
    return y ^ (y >> 16);
}
unsigned f1389(unsigned x)
{
    unsigned y = x * 0x1090fe73u + 0xf96f42c3u;
    y ^= y >> 3;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x40890741u; else y ^= 0x160dc679u;
    y -= x >> 7;
    y *= 0xd0ec8fbfu;
    return y ^ (y >> 16);
}
unsigned f1390(unsigned x)
{
    unsigned y = x * 0x7e587e59u + 0xd23ccbb1u;
    y ^= y >> 6;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x85d8d897u; else y ^= 0xa9561c17u;
    y -= x >> 3;
    y *= 0xe7032805u;
    return y ^ (y >> 16);
}
unsigned f1391(unsigned x)
{
    unsigned y = x * 0x363a646fu + 0x7c8a770fu;
    y ^= y >> 4;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x1bd5739du; else y ^= 0xe9c3f1a5u;
    y -= x >> 3;
    y *= 0x06ac597bu;
    return y ^ (y >> 16);
}
unsigned f1392(unsigned x)
{
    unsigned y = x * 0x45029a35u + 0xa54fb05du;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xaf989dd3u; else y ^= 0xa67d5ea3u;
    y -= x >> 7;
    y *= 0xab4925a1u;
    return y ^ (y >> 16);
}
unsigned f1393(unsigned x)
{
    unsigned y = x * 0x6d8e152bu + 0xf86dff1bu;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x747208b9u; else y ^= 0xc985f691u;
    y -= x >> 2;
    y *= 0x245059f7u;
    return y ^ (y >> 16);
}
unsigned f1394(unsigned x)
{
    unsigned y = x * 0x744136d1u + 0x9357e6c9u;
    y ^= y >> 4;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x0d34b1cfu; else y ^= 0x80f0a8efu;
    y -= x >> 2;
    y *= 0x91caeffdu;
    return y ^ (y >> 16);
}
unsigned f1395(unsigned x)
{
    unsigned y = x * 0x78a12ca7u + 0x269ec6e7u;
    y ^= y >> 4;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x4fdf4295u; else y ^= 0x1ad0a13du;
    y -= x >> 5;
    y *= 0x2e236d33u;
    return y ^ (y >> 16);
}
unsigned f1396(unsigned x)
{
    unsigned y = x * 0xb9a8502du + 0x831fbaf5u;
    y ^= y >> 12;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x4df7708bu; else y ^= 0xab6126fbu;
    y -= x >> 7;
    y *= 0x73604319u;
    return y ^ (y >> 16);
}
unsigned f1397(unsigned x)
{
    unsigned y = x * 0x222d86e3u + 0x21477a73u;
    y ^= y >> 6;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xdab05d31u; else y ^= 0x1c9c7da9u;
    y -= x >> 6;
    y *= 0xf6a12f2fu;
    return y ^ (y >> 16);
}
unsigned f1398(unsigned x)
{
    unsigned y = x * 0xe176a249u + 0xf0a538e1u;
    y ^= y >> 10;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xecb3f607u; else y ^= 0x6c39c4c7u;
    y -= x >> 4;
    y *= 0x67779af5u;
    return y ^ (y >> 16);
}
unsigned f1399(unsigned x)
{
    unsigned y = x * 0x50cdbfdfu + 0xdbc485bfu;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x6427548du; else y ^= 0x90c9d7d5u;
    y -= x >> 7;
    y *= 0x2971fbebu;
    return y ^ (y >> 16);
}
unsigned f1400(unsigned x)
{
    unsigned y = x * 0x29b1a925u + 0xd8062c8du;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x1e421e43u; else y ^= 0x306b2e53u;
    y -= x >> 2;
    y *= 0x2cf23391u;
    return y ^ (y >> 16);
}
unsigned f1401(unsigned x)
{
    unsigned y = x * 0xc8f9339bu + 0x82f014cbu;
    y ^= y >> 8;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x8690e4a9u; else y ^= 0xf34cbbc1u;
    y -= x >> 2;
    y *= 0x3126ef67u;
    return y ^ (y >> 16);
}
unsigned f1402(unsigned x)
{
    unsigned y = x * 0x9a01a0c1u + 0x262c21f9u;
    y ^= y >> 8;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x32ba853fu; else y ^= 0x39f7cf9fu;
    y -= x >> 4;
    y *= 0x23c008edu;
    return y ^ (y >> 16);
}
unsigned f1403(unsigned x)
{
    unsigned y = x * 0xf9bffe17u + 0xf12e1397u;
    y ^= y >> 10;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x38608985u; else y ^= 0x4b18f56du;
    y -= x >> 2;
    y *= 0x13b5e5a3u;
    return y ^ (y >> 16);
}
unsigned f1404(unsigned x)
{
    unsigned y = x * 0x9c4d851du + 0x3b386525u;
    y ^= y >> 6;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x057286fbu; else y ^= 0x163fd4abu;
    y -= x >> 5;
    y *= 0xd33bd709u;
    return y ^ (y >> 16);
}
unsigned f1405(unsigned x)
{
    unsigned y = x * 0xf046fb53u + 0x22382e23u;
    y ^= y >> 10;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x420c7f21u; else y ^= 0x60ce10d9u;
    y -= x >> 1;
    y *= 0x21b57a9fu;
    return y ^ (y >> 16);
}
unsigned f1406(unsigned x)
{
    unsigned y = x * 0xd2171239u + 0xcab00211u;
    y ^= y >> 7;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xd7b83f77u; else y ^= 0x080d2977u;
    y -= x >> 6;
    y *= 0xb94719e5u;
    return y ^ (y >> 16);
}
unsigned f1407(unsigned x)
{
    unsigned y = x * 0x4e03c74fu + 0x52a9d06fu;
    y ^= y >> 5;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x54a9c17du; else y ^= 0xe7235a05u;
    y -= x >> 7;
    y *= 0x14590a5bu;
    return y ^ (y >> 16);
}
unsigned f1408(unsigned x)
{
    unsigned y = x * 0xe296c415u + 0x2567c4bdu;
    y ^= y >> 10;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xb24e8ab3u; else y ^= 0x515f7a03u;
    y -= x >> 1;
    y *= 0xde260d81u;
    return y ^ (y >> 16);
}
unsigned f1409(unsigned x)
{
    unsigned y = x * 0xddb8be0bu + 0x374c267bu;
    y ^= y >> 8;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xbd480c99u; else y ^= 0xe113dcf1u;
    y -= x >> 5;
    y *= 0xf62cb0d7u;
    return y ^ (y >> 16);
}
unsigned f1410(unsigned x)
{
    unsigned y = x * 0xbd97d6b1u + 0xb9303929u;
    y ^= y >> 11;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x29a904afu; else y ^= 0x08f8324fu;
    y -= x >> 6;
    y *= 0x691badddu;
    return y ^ (y >> 16);
}
unsigned f1411(unsigned x)
{
    unsigned y = x * 0x2330fb87u + 0x78221c47u;
    y ^= y >> 15;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x710ddc75u; else y ^= 0x51ca659du;
    y -= x >> 5;
    y *= 0xf2914a13u;
    return y ^ (y >> 16);
}
unsigned f1412(unsigned x)
{
    unsigned y = x * 0x8f14460du + 0x5241ab55u;
    y ^= y >> 10;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x20e8096bu; else y ^= 0xe7a67e5bu;
    y -= x >> 3;
    y *= 0x31c5b6f9u;
    return y ^ (y >> 16);
}
unsigned f1413(unsigned x)
{
    unsigned y = x * 0x01bc5bc3u + 0x5b345dd3u;
    y ^= y >> 9;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xee146d11u; else y ^= 0x024d8009u;
    y -= x >> 7;
    y *= 0xe7f8720fu;
    return y ^ (y >> 16);
}
unsigned f1414(unsigned x)
{
    unsigned y = x * 0x5f90ce29u + 0x6a682741u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xe794b4e7u; else y ^= 0x39534a27u;
    y -= x >> 5;
    y *= 0x0a38a4d5u;
    return y ^ (y >> 16);
}
unsigned f1415(unsigned x)
{
    unsigned y = x * 0x556b7abfu + 0x4b1d571fu;
    y ^= y >> 14;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x2d03ba6du; else y ^= 0xe8eb7835u;
    y -= x >> 3;
    y *= 0x58e084cbu;
    return y ^ (y >> 16);
}
unsigned f1416(unsigned x)
{
    unsigned y = x * 0x1d38eb05u + 0x91ef78edu;
    y ^= y >> 7;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xce1ce323u; else y ^= 0xddcd41b3u;
    y -= x >> 4;
    y *= 0x3ddbb371u;
    return y ^ (y >> 16);
}
unsigned f1417(unsigned x)
{
    unsigned y = x * 0x1b0bb47bu + 0xa555342bu;
    y ^= y >> 4;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x9f6e8089u; else y ^= 0x7e665a21u;
    y -= x >> 7;
    y *= 0x17909e47u;
    return y ^ (y >> 16);
}
unsigned f1418(unsigned x)
{
    unsigned y = x * 0x89bad8a1u + 0xbe4f2c59u;
    y ^= y >> 8;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x0d0f301fu; else y ^= 0x0554d0ffu;
    y -= x >> 3;
    y *= 0x8104decdu;
    return y ^ (y >> 16);
}
unsigned f1419(unsigned x)
{
    unsigned y = x * 0x82e324f7u + 0xfc3de0f7u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xf6ee3b65u; else y ^= 0x0cdff1cdu;
    y -= x >> 2;
    y *= 0xc8949a83u;
    return y ^ (y >> 16);
}
unsigned f1420(unsigned x)
{
    unsigned y = x * 0x48e392fdu + 0x0a968d85u;
    y ^= y >> 11;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x9b16f7dbu; else y ^= 0x14e8240bu;
    y -= x >> 4;
    y *= 0x4d54e2e9u;
    return y ^ (y >> 16);
}
unsigned f1421(unsigned x)
{
    unsigned y = x * 0x0a2ca833u + 0xb8ef0983u;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x30ff2701u; else y ^= 0xc485cb39u;
    y -= x >> 6;
    y *= 0x17f9157fu;
    return y ^ (y >> 16);
}
unsigned f1422(unsigned x)
{
    unsigned y = x * 0x0bfad619u + 0x3598a871u;
    y ^= y >> 3;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x4db85657u; else y ^= 0xde4f26d7u;
    y -= x >> 7;
    y *= 0x66d33bc5u;
    return y ^ (y >> 16);
}
unsigned f1423(unsigned x)
{
    unsigned y = x * 0x7753da2fu + 0xc8c219cfu;
    y ^= y >> 5;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x239c3f5du; else y ^= 0x21fd3265u;
    y -= x >> 2;
    y *= 0x3d476b3bu;
    return y ^ (y >> 16);
}
unsigned f1424(unsigned x)
{
    unsigned y = x * 0x95df1df5u + 0xe9d8491du;
    y ^= y >> 11;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x60cc2793u; else y ^= 0x17e78563u;
    y -= x >> 1;
    y *= 0x05ca2561u;
    return y ^ (y >> 16);
}
unsigned f1425(unsigned x)
{
    unsigned y = x * 0x54f116ebu + 0xc29e3ddbu;
    y ^= y >> 3;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x869b4079u; else y ^= 0xf28f3351u;
    y -= x >> 2;
    y *= 0x2a41b7b7u;
    return y ^ (y >> 16);
}
unsigned f1426(unsigned x)
{
    unsigned y = x * 0x13e1a691u + 0x9b33fb89u;
    y ^= y >> 9;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x40bc078fu; else y ^= 0xc030abafu;
    y -= x >> 4;
    y *= 0xe1629bbdu;
    return y ^ (y >> 16);
}
unsigned f1427(unsigned x)
{
    unsigned y = x * 0x47857a67u + 0xb00461a7u;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x35c8a655u; else y ^= 0x021499fdu;
    y -= x >> 4;
    y *= 0x805ed6f3u;
    return y ^ (y >> 16);
}
unsigned f1428(unsigned x)
{
    unsigned y = x * 0x07626bedu + 0x86520bb5u;
    y ^= y >> 15;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x337e524bu; else y ^= 0xd917c5bbu;
    y -= x >> 7;
    y *= 0x17005ad9u;
    return y ^ (y >> 16);
}
unsigned f1429(unsigned x)
{
    unsigned y = x * 0x59f6e0a3u + 0x65db3133u;
    y ^= y >> 5;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x27c3acf1u; else y ^= 0x3ea1f269u;
    y -= x >> 5;
    y *= 0x290664efu;
    return y ^ (y >> 16);
}
unsigned f1430(unsigned x)
{
    unsigned y = x * 0xbc2c2a09u + 0x1dcc85a1u;
    y ^= y >> 3;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x3c5223c7u; else y ^= 0xa703bf87u;
    y -= x >> 4;
    y *= 0xaa5ddeb5u;
    return y ^ (y >> 16);
}
unsigned f1431(unsigned x)
{
    unsigned y = x * 0x1ccbe59fu + 0x18fb187fu;
    y ^= y >> 6;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x559a504du; else y ^= 0xddf38895u;
    y -= x >> 2;
    y *= 0x2c8cbdabu;
    return y ^ (y >> 16);
}
unsigned f1432(unsigned x)
{
    unsigned y = x * 0x07905ce5u + 0xf11d354du;
    y ^= y >> 8;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x563b5803u; else y ^= 0x5fa14513u;
    y -= x >> 1;
    y *= 0x1a686351u;
    return y ^ (y >> 16);
}
unsigned f1433(unsigned x)
{
    unsigned y = x * 0x3427e55bu + 0x9a7a438bu;
    y ^= y >> 15;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x8f254c69u; else y ^= 0xd0996881u;
    y -= x >> 5;
    y *= 0x23eefd27u;
    return y ^ (y >> 16);
}
unsigned f1434(unsigned x)
{
    unsigned y = x * 0xcc434081u + 0xd949a6b9u;
    y ^= y >> 14;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xe13e8affu; else y ^= 0xf46ec25fu;
    y -= x >> 5;
    y *= 0x46dbe4adu;
    return y ^ (y >> 16);
}
unsigned f1435(unsigned x)
{
    unsigned y = x * 0xb086fbd7u + 0x67b89e57u;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xf8241d45u; else y ^= 0x8ee35e2du;
    y -= x >> 2;
    y *= 0x614eff63u;
    return y ^ (y >> 16);
}
unsigned f1436(unsigned x)
{
    unsigned y = x * 0x7ef7d0ddu + 0xf74f25e5u;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xde5d18bbu; else y ^= 0x6508636bu;
    y -= x >> 4;
    y *= 0xa29f1ec9u;
    return y ^ (y >> 16);
}
unsigned f1437(unsigned x)
{
    unsigned y = x * 0x4e3a0513u + 0x7a2bd4e3u;
    y ^= y >> 6;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xaa18fee1u; else y ^= 0x0b8cf599u;
    y -= x >> 1;
    y *= 0xab2f605fu;
    return y ^ (y >> 16);
}
unsigned f1438(unsigned x)
{
    unsigned y = x * 0xa7bbc9f9u + 0xd04ebed1u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x56511d37u; else y ^= 0xc5341437u;
    y -= x >> 3;
    y *= 0x6edf8da5u;
    return y ^ (y >> 16);
}
unsigned f1439(unsigned x)
{
    unsigned y = x * 0x77a29d0fu + 0x82eb532fu;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xb6e4ed3du; else y ^= 0x58297ac5u;
    y -= x >> 3;
    y *= 0x266f7c1bu;
    return y ^ (y >> 16);
}
unsigned f1440(unsigned x)
{
    unsigned y = x * 0x1c13a7d5u + 0x93793d7du;
    y ^= y >> 11;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x07097473u; else y ^= 0xe2ad80c3u;
    y -= x >> 6;
    y *= 0x7aed6d41u;
    return y ^ (y >> 16);
}
unsigned f1441(unsigned x)
{
    unsigned y = x * 0xa62f1fcbu + 0xfdfc453bu;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x8823a459u; else y ^= 0x474ff9b1u;
    y -= x >> 6;
    y *= 0xcb076e97u;
    return y ^ (y >> 16);
}
unsigned f1442(unsigned x)
{
    unsigned y = x * 0x6dd6a671u + 0x55bb2de9u;
    y ^= y >> 3;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x33e5ba6fu; else y ^= 0x36b2150fu;
    y -= x >> 7;
    y *= 0xa4d7b99du;
    return y ^ (y >> 16);
}
unsigned f1443(unsigned x)
{
    unsigned y = x * 0x7e16a947u + 0x495d9707u;
    y ^= y >> 6;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x5747a035u; else y ^= 0x18873e5du;
    y -= x >> 2;
    y *= 0x7f8413d3u;
    return y ^ (y >> 16);
}
unsigned f1444(unsigned x)
{
    unsigned y = x * 0xcacac1cdu + 0xcf28dc15u;
    y ^= y >> 15;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x34b24b2bu; else y ^= 0x8f4cfd1bu;
    y -= x >> 1;
    y *= 0x16c82eb9u;
    return y ^ (y >> 16);
}
unsigned f1445(unsigned x)
{
    unsigned y = x * 0xc0d51583u + 0xabd3f493u;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x3a761cd1u; else y ^= 0xf9f1d4c9u;
    y -= x >> 7;
    y *= 0xb74307cfu;
    return y ^ (y >> 16);
}
unsigned f1446(unsigned x)
{
    unsigned y = x * 0x4900b5e9u + 0xe62a5401u;
    y ^= y >> 14;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x1f6442a7u; else y ^= 0x9c6324e7u;
    y -= x >> 3;
    y *= 0xfd1f4895u;
    return y ^ (y >> 16);
}
unsigned f1447(unsigned x)
{
    unsigned y = x * 0xf267007fu + 0xf775c9dfu;
    y ^= y >> 15;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x0223162du; else y ^= 0xebba08f5u;
    y -= x >> 5;
    y *= 0x2f6ea68bu;
    return y ^ (y >> 16);
}
unsigned f1448(unsigned x)
{
    unsigned y = x * 0x5beffec5u + 0x146761adu;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xa8957ce3u; else y ^= 0x4c7f3873u;
    y -= x >> 1;
    y *= 0x31504331u;
    return y ^ (y >> 16);
}
unsigned f1449(unsigned x)
{
    unsigned y = x * 0x4d45c63bu + 0x33f742ebu;
    y ^= y >> 5;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xe36d4849u; else y ^= 0x513de6e1u;
    y -= x >> 7;
    y *= 0x26ba0c07u;
    return y ^ (y >> 16);
}
unsigned f1450(unsigned x)
{
    unsigned y = x * 0xee52d861u + 0x71739119u;
    y ^= y >> 8;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x16c095dfu; else y ^= 0xa55da3bfu;
    y -= x >> 5;
    y *= 0x157d1a8du;
    return y ^ (y >> 16);
}
unsigned f1451(unsigned x)
{
    unsigned y = x * 0x612382b7u + 0x7cb64bb7u;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xab3a2f25u; else y ^= 0x3bfb3a8du;
    y -= x >> 4;
    y *= 0x2bdd1443u;
    return y ^ (y >> 16);
}
unsigned f1452(unsigned x)
{
    unsigned y = x * 0x5cc23ebdu + 0xef3a2e45u;
    y ^= y >> 10;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xe43ce99bu; else y ^= 0x843892cbu;
    y -= x >> 6;
    y *= 0x9cd28aa9u;
    return y ^ (y >> 16);
}
unsigned f1453(unsigned x)
{
    unsigned y = x * 0x786711f3u + 0xfe869043u;
    y ^= y >> 3;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xf61206c1u; else y ^= 0x3c3b8ff9u;
    y -= x >> 2;
    y *= 0x5ed05b3fu;
    return y ^ (y >> 16);
}
unsigned f1454(unsigned x)
{
    unsigned y = x * 0x4d11edd9u + 0x142a4531u;
    y ^= y >> 12;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x6bfa9417u; else y ^= 0x71d3f197u;
    y -= x >> 2;
    y *= 0x3ca40f85u;
    return y ^ (y >> 16);
}
unsigned f1455(unsigned x)
{
    unsigned y = x * 0xa0680fefu + 0xc13d7c8fu;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xa8bbcb1du; else y ^= 0x43803325u;
    y -= x >> 6;
    y *= 0xc0c93cfbu;
    return y ^ (y >> 16);
}
unsigned f1456(unsigned x)
{
    unsigned y = x * 0x1e6c61b5u + 0x3f22a1ddu;
    y ^= y >> 6;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xbcfe7153u; else y ^= 0x76496c23u;
    y -= x >> 6;
    y *= 0x4247e521u;
    return y ^ (y >> 16);
}
unsigned f1457(unsigned x)
{
    unsigned y = x * 0xf06ad8abu + 0xa8fe3c9bu;
    y ^= y >> 10;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xa5993839u; else y ^= 0xe4ae3011u;
    y -= x >> 1;
    y *= 0xeef5d577u;
    return y ^ (y >> 16);
}
unsigned f1458(unsigned x)
{
    unsigned y = x * 0x6e2ed651u + 0x411dd049u;
    y ^= y >> 7;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x709e1d4fu; else y ^= 0x98946e6fu;
    y -= x >> 7;
    y *= 0xc9b3077du;
    return y ^ (y >> 16);
}
unsigned f1459(unsigned x)
{
    unsigned y = x * 0x6b5c8827u + 0xdb45bc67u;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x7ac2ca15u; else y ^= 0xfdfa52bdu;
    y -= x >> 2;
    y *= 0x63f900b3u;
    return y ^ (y >> 16);
}
unsigned f1460(unsigned x)
{
    unsigned y = x * 0xed8547adu + 0xd89e1c75u;
    y ^= y >> 15;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x1f7bf40bu; else y ^= 0x75de247bu;
    y -= x >> 3;
    y *= 0x50d53299u;
    return y ^ (y >> 16);
}
unsigned f1461(unsigned x)
{
    unsigned y = x * 0x984efa63u + 0x73b6a7f3u;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x84e3bcb1u; else y ^= 0x98952729u;
    y -= x >> 4;
    y *= 0x1c265aafu;
    return y ^ (y >> 16);
}
unsigned f1462(unsigned x)
{
    unsigned y = x * 0x83c671c9u + 0x5ad99261u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xd1431187u; else y ^= 0x1c897a47u;
    y -= x >> 7;
    y *= 0xa3b4e275u;
    return y ^ (y >> 16);
}
unsigned f1463(unsigned x)
{
    unsigned y = x * 0xadb4cb5fu + 0x34a56b3fu;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xc2d60c0du; else y ^= 0x8a16f955u;
    y -= x >> 1;
    y *= 0x387e3f6bu;
    return y ^ (y >> 16);
}
unsigned f1464(unsigned x)
{
    unsigned y = x * 0x798fd0a5u + 0x96a5fe0du;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x832351c3u; else y ^= 0x16ff1bd3u;
    y -= x >> 4;
    y *= 0x9d4b5311u;
    return y ^ (y >> 16);
}
unsigned f1465(unsigned x)
{
    unsigned y = x * 0xeb5d571bu + 0x9f64324bu;
    y ^= y >> 9;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x55fe7429u; else y ^= 0x23abd541u;
    y -= x >> 5;
    y *= 0xfc69cae7u;
    return y ^ (y >> 16);
}
unsigned f1466(unsigned x)
{
    unsigned y = x * 0x28a1a041u + 0xbd24eb79u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xa10d50bfu; else y ^= 0x5239751fu;
    y -= x >> 5;
    y *= 0xf920806du;
    return y ^ (y >> 16);
}
unsigned f1467(unsigned x)
{
    unsigned y = x * 0x7f30b997u + 0xa04ee917u;
    y ^= y >> 5;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x6b687105u; else y ^= 0xfaff86edu;
    y -= x >> 7;
    y *= 0x4236d923u;
    return y ^ (y >> 16);
}
unsigned f1468(unsigned x)
{
    unsigned y = x * 0x6c7adc9du + 0xdc2fa6a5u;
    y ^= y >> 13;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x0dae6a7bu; else y ^= 0x4c10b22bu;
    y -= x >> 2;
    y *= 0x31a72689u;
    return y ^ (y >> 16);
}
unsigned f1469(unsigned x)
{
    unsigned y = x * 0x10abced3u + 0xba973ba3u;
    y ^= y >> 12;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x09a23ea1u; else y ^= 0x98e99a59u;
    y -= x >> 3;
    y *= 0x4254061fu;
    return y ^ (y >> 16);
}
unsigned f1470(unsigned x)
{
    unsigned y = x * 0xcfb541b9u + 0x36833b91u;
    y ^= y >> 10;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x152cbaf7u; else y ^= 0xb546bef7u;
    y -= x >> 1;
    y *= 0x2758c165u;
    return y ^ (y >> 16);
}
unsigned f1471(unsigned x)
{
    unsigned y = x * 0xcf1c32cfu + 0x5fd095efu;
    y ^= y >> 3;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xff58d8fdu; else y ^= 0x99d95b85u;
    y -= x >> 2;
    y *= 0x494caddbu;
    return y ^ (y >> 16);
}
unsigned f1472(unsigned x)
{
    unsigned y = x * 0x32214b95u + 0x85ac763du;
    y ^= y >> 13;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x66a31e33u; else y ^= 0x73534783u;
    y -= x >> 6;
    y *= 0x0c918d01u;
    return y ^ (y >> 16);
}
unsigned f1473(unsigned x)
{
    unsigned y = x * 0x9e9c418bu + 0xdf3c23fbu;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xeeb3fc19u; else y ^= 0x8c01d671u;
    y -= x >> 5;
    y *= 0xb884ec57u;
    return y ^ (y >> 16);
}
unsigned f1474(unsigned x)
{
    unsigned y = x * 0x63a23631u + 0xf1b3e2a9u;
    y ^= y >> 13;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xf05d302fu; else y ^= 0xadefb7cfu;
    y -= x >> 1;
    y *= 0xd22c855du;
    return y ^ (y >> 16);
}
unsigned f1475(unsigned x)
{
    unsigned y = x * 0xbfcf1707u + 0x18d4d1c7u;
    y ^= y >> 7;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x317223f5u; else y ^= 0x9745d71du;
    y -= x >> 7;
    y *= 0x6db59d93u;
    return y ^ (y >> 16);
}
unsigned f1476(unsigned x)
{
    unsigned y = x * 0xefc9fd8du + 0x4a89ccd5u;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x3ad34cebu; else y ^= 0x54633bdbu;
    y -= x >> 5;
    y *= 0x10df6679u;
    return y ^ (y >> 16);
}
unsigned f1477(unsigned x)
{
    unsigned y = x * 0x0e5c8f43u + 0xe01b4b53u;
    y ^= y >> 8;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x11c48c91u; else y ^= 0xbae3e989u;
    y -= x >> 1;
    y *= 0x6d285d8fu;
    return y ^ (y >> 16);
}
unsigned f1478(unsigned x)
{
    unsigned y = x * 0x16355da9u + 0xcf3240c1u;
    y ^= y >> 5;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x9e669067u; else y ^= 0x468ebfa7u;
    y -= x >> 4;
    y *= 0x2b56ac55u;
    return y ^ (y >> 16);
}
unsigned f1479(unsigned x)
{
    unsigned y = x * 0xb22d463fu + 0xbaa1fc9fu;
    y ^= y >> 12;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x93eb31edu; else y ^= 0x2ce259b5u;
    y -= x >> 5;
    y *= 0x6ab3884bu;
    return y ^ (y >> 16);
}
unsigned f1480(unsigned x)
{
    unsigned y = x * 0xaba7d285u + 0x8eb10a6du;
    y ^= y >> 3;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x6fdcd6a3u; else y ^= 0x0db8ef33u;
    y -= x >> 2;
    y *= 0x251192f1u;
    return y ^ (y >> 16);
}
unsigned f1481(unsigned x)
{
    unsigned y = x * 0xdf6697fbu + 0x665911abu;
    y ^= y >> 9;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xcc90d009u; else y ^= 0x273b33a1u;
    y -= x >> 3;
    y *= 0x8d7639c7u;
    return y ^ (y >> 16);
}
unsigned f1482(unsigned x)
{
    unsigned y = x * 0x5fe79821u + 0x2eb5b5d9u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xff9cbb9fu; else y ^= 0xd11a367fu;
    y -= x >> 6;
    y *= 0x69fe164du;
    return y ^ (y >> 16);
}
unsigned f1483(unsigned x)
{
    unsigned y = x * 0x0126a077u + 0x539a7677u;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x7fe6e2e5u; else y ^= 0x2ec8434du;
    y -= x >> 6;
    y *= 0x8a544e03u;
    return y ^ (y >> 16);
}
unsigned f1484(unsigned x)
{
    unsigned y = x * 0xa459aa7du + 0xa4078f05u;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x07a99b5bu; else y ^= 0xf228c18bu;
    y -= x >> 2;
    y *= 0x82d4f269u;
    return y ^ (y >> 16);
}
unsigned f1485(unsigned x)
{
    unsigned y = x * 0x6b003bb3u + 0xfef5d703u;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x8581a681u; else y ^= 0x9fef14b9u;
    y -= x >> 6;
    y *= 0xf13260ffu;
    return y ^ (y >> 16);
}
unsigned f1486(unsigned x)
{
    unsigned y = x * 0x2f5dc599u + 0x28b1a1f1u;
    y ^= y >> 12;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xe45f91d7u; else y ^= 0x7ca47c57u;
    y -= x >> 5;
    y *= 0x7235a345u;
    return y ^ (y >> 16);
}
unsigned f1487(unsigned x)
{
    unsigned y = x * 0x6d3705afu + 0xd6bc9f4fu;
    y ^= y >> 3;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x2cf416ddu; else y ^= 0x0d0cf3e5u;
    y -= x >> 7;
    y *= 0x48f1cebbu;
    return y ^ (y >> 16);
}
unsigned f1488(unsigned x)
{
    unsigned y = x * 0xd86a6575u + 0x7beeba9du;
    y ^= y >> 9;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xb3ef7b13u; else y ^= 0x566312e3u;
    y -= x >> 2;
    y *= 0x368264e1u;
    return y ^ (y >> 16);
}
unsigned f1489(unsigned x)
{
    unsigned y = x * 0x67bb5a6bu + 0x184dfb5bu;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x9f2beff9u; else y ^= 0xbaa2ecd1u;
    y -= x >> 2;
    y *= 0x562cb337u;
    return y ^ (y >> 16);
}
unsigned f1490(unsigned x)
{
    unsigned y = x * 0x48e8c611u + 0x37d56509u;
    y ^= y >> 14;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x389af30fu; else y ^= 0xdadbf12fu;
    y -= x >> 6;
    y *= 0xac7c333du;
    return y ^ (y >> 16);
}
unsigned f1491(unsigned x)
{
    unsigned y = x * 0x37e655e7u + 0xd122d727u;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xf88dadd5u; else y ^= 0x4541cb7du;
    y -= x >> 2;
    y *= 0xa8b1ea73u;
    return y ^ (y >> 16);
}
unsigned f1492(unsigned x)
{
    unsigned y = x * 0xbdd0e36du + 0xc8c3ed35u;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x19b055cbu; else y ^= 0x4e74433bu;
    y -= x >> 6;
    y *= 0xce9eca59u;
    return y ^ (y >> 16);
}
unsigned f1493(unsigned x)
{
    unsigned y = x * 0x1cf5d423u + 0xef99deb3u;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x97d08c71u; else y ^= 0x3d361be9u;
    y -= x >> 5;
    y *= 0x4bc1106fu;
    return y ^ (y >> 16);
}
unsigned f1494(unsigned x)
{
    unsigned y = x * 0xd6057989u + 0x528c5f21u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0xdf46bf47u; else y ^= 0x558af507u;
    y -= x >> 6;
    y *= 0x0d3ca635u;
    return y ^ (y >> 16);
}
unsigned f1495(unsigned x)
{
    unsigned y = x * 0xef48711fu + 0x0f837dffu;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xdd9a87cdu; else y ^= 0x43f42a15u;
    y -= x >> 1;
    y *= 0x3506812bu;
    return y ^ (y >> 16);
}
unsigned f1496(unsigned x)
{
    unsigned y = x * 0x29700465u + 0x8f6086cdu;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xc4ba0b83u; else y ^= 0x5b44b293u;
    y -= x >> 4;
    y *= 0x3b5b02d1u;
    return y ^ (y >> 16);
}
unsigned f1497(unsigned x)
{
    unsigned y = x * 0x465988dbu + 0x6e6de10bu;
    y ^= y >> 5;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x58dc5be9u; else y ^= 0xf7440201u;
    y -= x >> 6;
    y *= 0xce5758a7u;
    return y ^ (y >> 16);
}
unsigned f1498(unsigned x)
{
    unsigned y = x * 0x24dcc001u + 0x747df039u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x3de6d67fu; else y ^= 0x9417e7dfu;
    y -= x >> 7;
    y *= 0x4c4ddc2du;
    return y ^ (y >> 16);
}
unsigned f1499(unsigned x)
{
    unsigned y = x * 0xe97d3757u + 0x33b0f3d7u;
    y ^= y >> 13;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x1bed84c5u; else y ^= 0xb62d6fadu;
    y -= x >> 2;
    y *= 0xb62d72e3u;
    return y ^ (y >> 16);
}
