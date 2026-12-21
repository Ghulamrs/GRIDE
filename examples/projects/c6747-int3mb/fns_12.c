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
unsigned f6000(unsigned x)
{
    unsigned y = x * 0x81b6b635u + 0x06879c5du;
    y ^= y >> 7;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xa65019d3u; else y ^= 0x82652aa3u;
    y -= x >> 2;
    y *= 0xb52301a1u;
    return y ^ (y >> 16);
}
unsigned f6001(unsigned x)
{
    unsigned y = x * 0x1c39112bu + 0x58034b1bu;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x6c2b64b9u; else y ^= 0xe57a2291u;
    y -= x >> 6;
    y *= 0x78af15f7u;
    return y ^ (y >> 16);
}
unsigned f6002(unsigned x)
{
    unsigned y = x * 0x464a12d1u + 0xdc2592c9u;
    y ^= y >> 15;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xbf2eedcfu; else y ^= 0xeec434efu;
    y -= x >> 7;
    y *= 0x11858bfdu;
    return y ^ (y >> 16);
}
unsigned f6003(unsigned x)
{
    unsigned y = x * 0x3026e8a7u + 0x71d7d2e7u;
    y ^= y >> 10;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x00d15e95u; else y ^= 0xde6e8d3du;
    y -= x >> 5;
    y *= 0x1e48e933u;
    return y ^ (y >> 16);
}
unsigned f6004(unsigned x)
{
    unsigned y = x * 0x9b41ec2du + 0x070f26f5u;
    y ^= y >> 11;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xf5d06c8bu; else y ^= 0x278c72fbu;
    y -= x >> 7;
    y *= 0x4af79f19u;
    return y ^ (y >> 16);
}
unsigned f6005(unsigned x)
{
    unsigned y = x * 0x54aa02e3u + 0x76104673u;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xea573931u; else y ^= 0xc5b029a9u;
    y -= x >> 6;
    y *= 0xfa696b2fu;
    return y ^ (y >> 16);
}
unsigned f6006(unsigned x)
{
    unsigned y = x * 0x2b9cfe49u + 0x5b0264e1u;
    y ^= y >> 14;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xa1c7b207u; else y ^= 0xf0e8d0c7u;
    y -= x >> 5;
    y *= 0x83a7b6f5u;
    return y ^ (y >> 16);
}
unsigned f6007(unsigned x)
{
    unsigned y = x * 0x251cfbdfu + 0xcdc911bfu;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x1abef08du; else y ^= 0x28df43d5u;
    y -= x >> 7;
    y *= 0xf978f7ebu;
    return y ^ (y >> 16);
}
unsigned f6008(unsigned x)
{
    unsigned y = x * 0x7020c525u + 0x57dd188du;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x90ac9a43u; else y ^= 0x4189fa53u;
    y -= x >> 5;
    y *= 0xa1370f91u;
    return y ^ (y >> 16);
}
unsigned f6009(unsigned x)
{
    unsigned y = x * 0x56b72f9bu + 0xa79c60cbu;
    y ^= y >> 5;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x6b1540a9u; else y ^= 0xbbafe7c1u;
    y -= x >> 2;
    y *= 0xc2c8ab67u;
    return y ^ (y >> 16);
}
unsigned f6010(unsigned x)
{
    unsigned y = x * 0xc7357cc1u + 0x5a48cdf9u;
    y ^= y >> 5;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x2757c13fu; else y ^= 0xb1325b9fu;
    y -= x >> 7;
    y *= 0x0655a4edu;
    return y ^ (y >> 16);
}
unsigned f6011(unsigned x)
{
    unsigned y = x * 0x4548ba17u + 0x2bae1f97u;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x6c8da585u; else y ^= 0xe8d5e16du;
    y -= x >> 2;
    y *= 0x550e61a3u;
    return y ^ (y >> 16);
}
unsigned f6012(unsigned x)
{
    unsigned y = x * 0xcd82211du + 0xde26d125u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x91de82fbu; else y ^= 0xaf0220abu;
    y -= x >> 4;
    y *= 0xd91e3309u;
    return y ^ (y >> 16);
}
unsigned f6013(unsigned x)
{
    unsigned y = x * 0xa6b67753u + 0xaf77fa23u;
    y ^= y >> 10;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x9e5e5b21u; else y ^= 0xc8b0bcd9u;
    y -= x >> 2;
    y *= 0x75a0b69fu;
    return y ^ (y >> 16);
}
unsigned f6014(unsigned x)
{
    unsigned y = x * 0xf3486e39u + 0x1ebc2e11u;
    y ^= y >> 5;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x5e4efb77u; else y ^= 0xab833577u;
    y -= x >> 7;
    y *= 0x923235e5u;
    return y ^ (y >> 16);
}
unsigned f6015(unsigned x)
{
    unsigned y = x * 0x4136034fu + 0x95555c6fu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x445c5d7du; else y ^= 0x09b7c605u;
    y -= x >> 6;
    y *= 0x8e73065bu;
    return y ^ (y >> 16);
}
unsigned f6016(unsigned x)
{
    unsigned y = x * 0x0a80e015u + 0x209db0bdu;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x9e2c06b3u; else y ^= 0x22754603u;
    y -= x >> 1;
    y *= 0x5095e981u;
    return y ^ (y >> 16);
}
unsigned f6017(unsigned x)
{
    unsigned y = x * 0x4049ba0bu + 0x43cf727bu;
    y ^= y >> 11;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xda576899u; else y ^= 0x16a608f1u;
    y -= x >> 6;
    y *= 0x56d16cd7u;
    return y ^ (y >> 16);
}
unsigned f6018(unsigned x)
{
    unsigned y = x * 0x49b6b2b1u + 0xf15be529u;
    y ^= y >> 5;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x6aa940afu; else y ^= 0x3059be4fu;
    y -= x >> 4;
    y *= 0x2e4c49ddu;
    return y ^ (y >> 16);
}
unsigned f6019(unsigned x)
{
    unsigned y = x * 0x847cb787u + 0x60a92847u;
    y ^= y >> 13;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0xe035f875u; else y ^= 0x8666519du;
    y -= x >> 4;
    y *= 0x62dcc613u;
    return y ^ (y >> 16);
}
unsigned f6020(unsigned x)
{
    unsigned y = x * 0xffa3e20du + 0xa8ef1755u;
    y ^= y >> 5;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x67a7056bu; else y ^= 0x1fbfca5bu;
    y -= x >> 7;
    y *= 0x91b312f9u;
    return y ^ (y >> 16);
}
unsigned f6021(unsigned x)
{
    unsigned y = x * 0x09ded7c3u + 0x3bab29d3u;
    y ^= y >> 15;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x7ad14911u; else y ^= 0xa1bf2c09u;
    y -= x >> 2;
    y *= 0x75c6ae0fu;
    return y ^ (y >> 16);
}
unsigned f6022(unsigned x)
{
    unsigned y = x * 0xf38d2a29u + 0x78e35341u;
    y ^= y >> 15;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xa16e70e7u; else y ^= 0x1a505627u;
    y -= x >> 1;
    y *= 0x379ec0d5u;
    return y ^ (y >> 16);
}
unsigned f6023(unsigned x)
{
    unsigned y = x * 0x4140b6bfu + 0x152fe31fu;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x2591566du; else y ^= 0x8abee435u;
    y -= x >> 1;
    y *= 0x32cd80cbu;
    return y ^ (y >> 16);
}
unsigned f6024(unsigned x)
{
    unsigned y = x * 0x2e5e0705u + 0xd54464edu;
    y ^= y >> 5;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xe12d5f23u; else y ^= 0xe99a0db3u;
    y -= x >> 1;
    y *= 0x72368f71u;
    return y ^ (y >> 16);
}
unsigned f6025(unsigned x)
{
    unsigned y = x * 0xf82fb07bu + 0xac6f802bu;
    y ^= y >> 13;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x70c8dc89u; else y ^= 0x51e78621u;
    y -= x >> 7;
    y *= 0x88f85a47u;
    return y ^ (y >> 16);
}
unsigned f6026(unsigned x)
{
    unsigned y = x * 0xa884b4a1u + 0x8349d859u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x54326c1fu; else y ^= 0x739d5cffu;
    y -= x >> 2;
    y *= 0xd8907acdu;
    return y ^ (y >> 16);
}
unsigned f6027(unsigned x)
{
    unsigned y = x * 0x2bb1e0f7u + 0x418becf7u;
    y ^= y >> 15;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x88d15765u; else y ^= 0x051addcdu;
    y -= x >> 7;
    y *= 0xf5931683u;
    return y ^ (y >> 16);
}
unsigned f6028(unsigned x)
{
    unsigned y = x * 0x188e2efdu + 0x19c2f985u;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x21e8f3dbu; else y ^= 0x5f18700bu;
    y -= x >> 1;
    y *= 0x630d3ee9u;
    return y ^ (y >> 16);
}
unsigned f6029(unsigned x)
{
    unsigned y = x * 0xe1c22433u + 0xf75cd583u;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x01e70301u; else y ^= 0x84467739u;
    y -= x >> 2;
    y *= 0x796a517fu;
    return y ^ (y >> 16);
}
unsigned f6030(unsigned x)
{
    unsigned y = x * 0xde823219u + 0x3f42d471u;
    y ^= y >> 11;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x4c951257u; else y ^= 0x0b9332d7u;
    y -= x >> 5;
    y *= 0xb07457c5u;
    return y ^ (y >> 16);
}
unsigned f6031(unsigned x)
{
    unsigned y = x * 0xe58c162fu + 0x40fba5cfu;
    y ^= y >> 6;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x24c4db5du; else y ^= 0xa7cf9e65u;
    y -= x >> 5;
    y *= 0xdcc7673bu;
    return y ^ (y >> 16);
}
unsigned f6032(unsigned x)
{
    unsigned y = x * 0xc7ff39f5u + 0xb20c351du;
    y ^= y >> 4;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xf8cfa393u; else y ^= 0xc92b5163u;
    y -= x >> 2;
    y *= 0xefd00161u;
    return y ^ (y >> 16);
}
unsigned f6033(unsigned x)
{
    unsigned y = x * 0x026812ebu + 0xc70f89dbu;
    y ^= y >> 6;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xb8009c79u; else y ^= 0x04bf5f51u;
    y -= x >> 7;
    y *= 0x9e2c73b7u;
    return y ^ (y >> 16);
}
unsigned f6034(unsigned x)
{
    unsigned y = x * 0x29168291u + 0xe5bda789u;
    y ^= y >> 8;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xf7c2438fu; else y ^= 0xfc2037afu;
    y -= x >> 6;
    y *= 0xab0937bdu;
    return y ^ (y >> 16);
}
unsigned f6035(unsigned x)
{
    unsigned y = x * 0x19973667u + 0xf0d96da7u;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x0226c255u; else y ^= 0x5aae85fdu;
    y -= x >> 1;
    y *= 0xa7d052f3u;
    return y ^ (y >> 16);
}
unsigned f6036(unsigned x)
{
    unsigned y = x * 0x85e807edu + 0xc2bd77b5u;
    y ^= y >> 13;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x30234e4bu; else y ^= 0x981f11bbu;
    y -= x >> 5;
    y *= 0x6e43b6d9u;
    return y ^ (y >> 16);
}
unsigned f6037(unsigned x)
{
    unsigned y = x * 0x2ebf5ca3u + 0xfcfffd33u;
    y ^= y >> 10;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x809688f1u; else y ^= 0x77719e69u;
    y -= x >> 3;
    y *= 0xa7daa0efu;
    return y ^ (y >> 16);
}
unsigned f6038(unsigned x)
{
    unsigned y = x * 0xc8fe8609u + 0xd365b1a1u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x41f1dfc7u; else y ^= 0x1f4ecb87u;
    y -= x >> 3;
    y *= 0x07f9fab5u;
    return y ^ (y >> 16);
}
unsigned f6039(unsigned x)
{
    unsigned y = x * 0x4727219fu + 0x561ba47fu;
    y ^= y >> 15;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x8f1dec4du; else y ^= 0x1c84f495u;
    y -= x >> 1;
    y *= 0xa75fb9abu;
    return y ^ (y >> 16);
}
unsigned f6040(unsigned x)
{
    unsigned y = x * 0xc26b78e5u + 0xeaf0214du;
    y ^= y >> 6;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x80f1d403u; else y ^= 0x111c1113u;
    y -= x >> 7;
    y *= 0xddd93f51u;
    return y ^ (y >> 16);
}
unsigned f6041(unsigned x)
{
    unsigned y = x * 0xb7b1e15bu + 0x8f028f8bu;
    y ^= y >> 10;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xfc55a869u; else y ^= 0x32389481u;
    y -= x >> 1;
    y *= 0x3c1cb927u;
    return y ^ (y >> 16);
}
unsigned f6042(unsigned x)
{
    unsigned y = x * 0x6ba31c81u + 0x122252b9u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x21e7c6ffu; else y ^= 0x74c54e5fu;
    y -= x >> 6;
    y *= 0x925d80adu;
    return y ^ (y >> 16);
}
unsigned f6043(unsigned x)
{
    unsigned y = x * 0x3d9bb7d7u + 0x32d4aa57u;
    y ^= y >> 6;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x46bd3945u; else y ^= 0x549c4a2du;
    y -= x >> 6;
    y *= 0x70f37b63u;
    return y ^ (y >> 16);
}
unsigned f6044(unsigned x)
{
    unsigned y = x * 0x2c186cddu + 0x45b991e5u;
    y ^= y >> 11;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x369514bbu; else y ^= 0xeba6af6bu;
    y -= x >> 6;
    y *= 0xf72d7ac9u;
    return y ^ (y >> 16);
}
unsigned f6045(unsigned x)
{
    unsigned y = x * 0xfdf58113u + 0x54c7a0e3u;
    y ^= y >> 7;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xfe96dae1u; else y ^= 0x862ba199u;
    y -= x >> 6;
    y *= 0x41269c5fu;
    return y ^ (y >> 16);
}
unsigned f6046(unsigned x)
{
    unsigned y = x * 0x1a9925f9u + 0x5296ead1u;
    y ^= y >> 12;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xd473d937u; else y ^= 0x77462037u;
    y -= x >> 1;
    y *= 0x0836a9a5u;
    return y ^ (y >> 16);
}
unsigned f6047(unsigned x)
{
    unsigned y = x * 0x47e0d90fu + 0x8bb2df2fu;
    y ^= y >> 6;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x8883893du; else y ^= 0x9439e6c5u;
    y -= x >> 2;
    y *= 0x4255781bu;
    return y ^ (y >> 16);
}
unsigned f6048(unsigned x)
{
    unsigned y = x * 0xf769c3d5u + 0xdbab297du;
    y ^= y >> 10;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x8232f073u; else y ^= 0xdf1f4cc3u;
    y -= x >> 5;
    y *= 0x6b894941u;
    return y ^ (y >> 16);
}
unsigned f6049(unsigned x)
{
    unsigned y = x * 0xb58c1bcbu + 0xc55b913bu;
    y ^= y >> 12;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x3cdf0059u; else y ^= 0x791e25b1u;
    y -= x >> 3;
    y *= 0xd9382a97u;
    return y ^ (y >> 16);
}
unsigned f6050(unsigned x)
{
    unsigned y = x * 0x5b218271u + 0x55a2d9e9u;
    y ^= y >> 14;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xc7f1f66fu; else y ^= 0x622fa10fu;
    y -= x >> 7;
    y *= 0xb1f4559du;
    return y ^ (y >> 16);
}
unsigned f6051(unsigned x)
{
    unsigned y = x * 0x07ee6547u + 0x1d80a307u;
    y ^= y >> 12;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x9fdbbc35u; else y ^= 0xc81f2a5du;
    y -= x >> 1;
    y *= 0x151b8fd3u;
    return y ^ (y >> 16);
}
unsigned f6052(unsigned x)
{
    unsigned y = x * 0x56465dcdu + 0x84524815u;
    y ^= y >> 15;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x7e3d472bu; else y ^= 0x2042491bu;
    y -= x >> 5;
    y *= 0x54618ab9u;
    return y ^ (y >> 16);
}
unsigned f6053(unsigned x)
{
    unsigned y = x * 0xd9439183u + 0xa4a6c093u;
    y ^= y >> 7;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x2e5ef8d1u; else y ^= 0xef1f80c9u;
    y -= x >> 7;
    y *= 0x0e1d43cfu;
    return y ^ (y >> 16);
}
unsigned f6054(unsigned x)
{
    unsigned y = x * 0x7da911e9u + 0xc5e18001u;
    y ^= y >> 9;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x37c9fea7u; else y ^= 0x66fc30e7u;
    y -= x >> 4;
    y *= 0x29f16495u;
    return y ^ (y >> 16);
}
unsigned f6055(unsigned x)
{
    unsigned y = x * 0x02483c7fu + 0xc2a455dfu;
    y ^= y >> 15;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xfb9cb22du; else y ^= 0xda0974f5u;
    y -= x >> 3;
    y *= 0x6227a28bu;
    return y ^ (y >> 16);
}
unsigned f6056(unsigned x)
{
    unsigned y = x * 0x1f811ac5u + 0x37b84dadu;
    y ^= y >> 8;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xe1f1f8e3u; else y ^= 0xcea80473u;
    y -= x >> 6;
    y *= 0xd2d71f31u;
    return y ^ (y >> 16);
}
unsigned f6057(unsigned x)
{
    unsigned y = x * 0x4e35c23bu + 0xa0ed8eebu;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x1b73a449u; else y ^= 0x43fb12e1u;
    y -= x >> 2;
    y *= 0x2cadc807u;
    return y ^ (y >> 16);
}
unsigned f6058(unsigned x)
{
    unsigned y = x * 0x1d48b461u + 0x812a3d19u;
    y ^= y >> 5;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x77efd1dfu; else y ^= 0xd2c22fbfu;
    y -= x >> 5;
    y *= 0x53f4b68du;
    return y ^ (y >> 16);
}
unsigned f6059(unsigned x)
{
    unsigned y = x * 0xd97e3eb7u + 0xc8a057b7u;
    y ^= y >> 5;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x95894b25u; else y ^= 0xc232268du;
    y -= x >> 7;
    y *= 0x95279043u;
    return y ^ (y >> 16);
}
unsigned f6060(unsigned x)
{
    unsigned y = x * 0xa658dabdu + 0xcfe29a45u;
    y ^= y >> 3;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x64dae59bu; else y ^= 0x5244decbu;
    y -= x >> 7;
    y *= 0xdf36e6a9u;
    return y ^ (y >> 16);
}
unsigned f6061(unsigned x)
{
    unsigned y = x * 0x37488df3u + 0xe0505c43u;
    y ^= y >> 5;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x5d25e2c1u; else y ^= 0x54b83bf9u;
    y -= x >> 4;
    y *= 0xd04d973fu;
    return y ^ (y >> 16);
}
unsigned f6062(unsigned x)
{
    unsigned y = x * 0xcf4549d9u + 0x52107131u;
    y ^= y >> 3;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xf0635017u; else y ^= 0x23b3fd97u;
    y -= x >> 2;
    y *= 0x84b12b85u;
    return y ^ (y >> 16);
}
unsigned f6063(unsigned x)
{
    unsigned y = x * 0x39ac4befu + 0x3593088fu;
    y ^= y >> 10;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x89d0671du; else y ^= 0x08ce9f25u;
    y -= x >> 2;
    y *= 0x301538fbu;
    return y ^ (y >> 16);
}
unsigned f6064(unsigned x)
{
    unsigned y = x * 0xc1f87db5u + 0x3a528dddu;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xd24ded53u; else y ^= 0xa8e93823u;
    y -= x >> 6;
    y *= 0x4879c121u;
    return y ^ (y >> 16);
}
unsigned f6065(unsigned x)
{
    unsigned y = x * 0xf8add4abu + 0x7e4b889bu;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xccaa9439u; else y ^= 0xf91a5c11u;
    y -= x >> 3;
    y *= 0x9e6c9177u;
    return y ^ (y >> 16);
}
unsigned f6066(unsigned x)
{
    unsigned y = x * 0x028fb251u + 0x19637c49u;
    y ^= y >> 9;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xc8b0594fu; else y ^= 0x0e9ffa6fu;
    y -= x >> 1;
    y *= 0xd945a37du;
    return y ^ (y >> 16);
}
unsigned f6067(unsigned x)
{
    unsigned y = x * 0x73fa4427u + 0xfdb6c867u;
    y ^= y >> 5;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xde8ce615u; else y ^= 0xb7903ebdu;
    y -= x >> 5;
    y *= 0x9eb67cb3u;
    return y ^ (y >> 16);
}
unsigned f6068(unsigned x)
{
    unsigned y = x * 0x04f6e3adu + 0x19858875u;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xccecf00bu; else y ^= 0xa3c1707bu;
    y -= x >> 7;
    y *= 0xe3c48e99u;
    return y ^ (y >> 16);
}
unsigned f6069(unsigned x)
{
    unsigned y = x * 0xeb637663u + 0xf93773f3u;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x62e298b1u; else y ^= 0xed20d329u;
    y -= x >> 4;
    y *= 0xb20696afu;
    return y ^ (y >> 16);
}
unsigned f6070(unsigned x)
{
    unsigned y = x * 0x0f44cdc9u + 0x67aebe61u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x436ecd87u; else y ^= 0x74708647u;
    y -= x >> 4;
    y *= 0xbebcfe75u;
    return y ^ (y >> 16);
}
unsigned f6071(unsigned x)
{
    unsigned y = x * 0xca1c075fu + 0x28e1f73fu;
    y ^= y >> 5;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x7b45a80du; else y ^= 0xbb246555u;
    y -= x >> 2;
    y *= 0xba1d3b6bu;
    return y ^ (y >> 16);
}
unsigned f6072(unsigned x)
{
    unsigned y = x * 0x24d6eca5u + 0xd674ea0du;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x4225cdc3u; else y ^= 0x14d5e7d3u;
    y -= x >> 2;
    y *= 0xebe82f11u;
    return y ^ (y >> 16);
}
unsigned f6073(unsigned x)
{
    unsigned y = x * 0xc0b3531bu + 0x8fc87e4bu;
    y ^= y >> 4;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x07dad029u; else y ^= 0x2a870141u;
    y -= x >> 2;
    y *= 0xb72386e7u;
    return y ^ (y >> 16);
}
unsigned f6074(unsigned x)
{
    unsigned y = x * 0x762d7c41u + 0x86b99779u;
    y ^= y >> 11;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xc9c28cbfu; else y ^= 0x47ac011fu;
    y -= x >> 6;
    y *= 0xa98e1c6du;
    return y ^ (y >> 16);
}
unsigned f6075(unsigned x)
{
    unsigned y = x * 0x69d17597u + 0xe806f517u;
    y ^= y >> 8;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x506d8d05u; else y ^= 0xb4b472edu;
    y -= x >> 7;
    y *= 0xfc275523u;
    return y ^ (y >> 16);
}
unsigned f6076(unsigned x)
{
    unsigned y = x * 0x9187789du + 0x221612a5u;
    y ^= y >> 11;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x8db2667bu; else y ^= 0xec8afe2bu;
    y -= x >> 5;
    y *= 0x90e18289u;
    return y ^ (y >> 16);
}
unsigned f6077(unsigned x)
{
    unsigned y = x * 0x95b34ad3u + 0x8e8f07a3u;
    y ^= y >> 14;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x924c1aa1u; else y ^= 0xb2444659u;
    y -= x >> 2;
    y *= 0xb657421fu;
    return y ^ (y >> 16);
}
unsigned f6078(unsigned x)
{
    unsigned y = x * 0x503e9db9u + 0xf3076791u;
    y ^= y >> 13;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xa6db76f7u; else y ^= 0x61f4caf7u;
    y -= x >> 3;
    y *= 0xfd1bdd65u;
    return y ^ (y >> 16);
}
unsigned f6079(unsigned x)
{
    unsigned y = x * 0x18666ecfu + 0x9ab421efu;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xaee374fdu; else y ^= 0x3b65c785u;
    y -= x >> 1;
    y *= 0x62fea9dbu;
    return y ^ (y >> 16);
}
unsigned f6080(unsigned x)
{
    unsigned y = x * 0x3ce36795u + 0xe6da623du;
    y ^= y >> 11;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x4d189a33u; else y ^= 0x47211383u;
    y -= x >> 4;
    y *= 0xb7596901u;
    return y ^ (y >> 16);
}
unsigned f6081(unsigned x)
{
    unsigned y = x * 0xb6c53d8bu + 0x8d776ffbu;
    y ^= y >> 11;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xf71b5819u; else y ^= 0xc60c0271u;
    y -= x >> 7;
    y *= 0x9041a857u;
    return y ^ (y >> 16);
}
unsigned f6082(unsigned x)
{
    unsigned y = x * 0xee191231u + 0x45578ea9u;
    y ^= y >> 13;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x73756c2fu; else y ^= 0x498943cfu;
    y -= x >> 1;
    y *= 0x2335215du;
    return y ^ (y >> 16);
}
unsigned f6083(unsigned x)
{
    unsigned y = x * 0x8e32d307u + 0xc493ddc7u;
    y ^= y >> 10;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xcf723ff5u; else y ^= 0x8dd9c31du;
    y -= x >> 4;
    y *= 0x04991993u;
    return y ^ (y >> 16);
}
unsigned f6084(unsigned x)
{
    unsigned y = x * 0x9231998du + 0xaa2f38d5u;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xe32a48ebu; else y ^= 0x6a3487dbu;
    y -= x >> 4;
    y *= 0xe824c279u;
    return y ^ (y >> 16);
}
unsigned f6085(unsigned x)
{
    unsigned y = x * 0x13170b43u + 0x9d4a1753u;
    y ^= y >> 10;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xa8d96891u; else y ^= 0x91cd9589u;
    y -= x >> 4;
    y *= 0x290e998fu;
    return y ^ (y >> 16);
}
unsigned f6086(unsigned x)
{
    unsigned y = x * 0xa789b9a9u + 0x8c256cc1u;
    y ^= y >> 5;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x31584c67u; else y ^= 0xe6c3cba7u;
    y -= x >> 7;
    y *= 0xd394c855u;
    return y ^ (y >> 16);
}
unsigned f6087(unsigned x)
{
    unsigned y = x * 0x821a823fu + 0xf2ec889fu;
    y ^= y >> 4;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x8a50cdedu; else y ^= 0xb3adc5b5u;
    y -= x >> 3;
    y *= 0x5238844bu;
    return y ^ (y >> 16);
}
unsigned f6088(unsigned x)
{
    unsigned y = x * 0x9da4ee85u + 0x5dfdf66du;
    y ^= y >> 6;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xab8552a3u; else y ^= 0xb23dbb33u;
    y -= x >> 7;
    y *= 0x6fc46ef1u;
    return y ^ (y >> 16);
}
unsigned f6089(unsigned x)
{
    unsigned y = x * 0x602293fbu + 0x652b5dabu;
    y ^= y >> 13;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x27432c09u; else y ^= 0x45345fa1u;
    y -= x >> 6;
    y *= 0x43f5f5c7u;
    return y ^ (y >> 16);
}
unsigned f6090(unsigned x)
{
    unsigned y = x * 0xdb097421u + 0x152861d9u;
    y ^= y >> 13;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x16d7f79fu; else y ^= 0x299ac27fu;
    y -= x >> 2;
    y *= 0x8b61b24du;
    return y ^ (y >> 16);
}
unsigned f6091(unsigned x)
{
    unsigned y = x * 0x650d5c77u + 0x92208277u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x3ea1fee5u; else y ^= 0x0efb2f4du;
    y -= x >> 2;
    y *= 0x0beaca03u;
    return y ^ (y >> 16);
}
unsigned f6092(unsigned x)
{
    unsigned y = x * 0x63dc467du + 0xa22bfb05u;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xde13975bu; else y ^= 0x70110d8bu;
    y -= x >> 1;
    y *= 0xade54e69u;
    return y ^ (y >> 16);
}
unsigned f6093(unsigned x)
{
    unsigned y = x * 0xed2db7b3u + 0x301ba303u;
    y ^= y >> 15;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xbec18281u; else y ^= 0x9d27c0b9u;
    y -= x >> 1;
    y *= 0x0ebb9cffu;
    return y ^ (y >> 16);
}
unsigned f6094(unsigned x)
{
    unsigned y = x * 0x1d3d2199u + 0xa6d3cdf1u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x0a544dd7u; else y ^= 0x9f208857u;
    y -= x >> 1;
    y *= 0x34aebf45u;
    return y ^ (y >> 16);
}
unsigned f6095(unsigned x)
{
    unsigned y = x * 0xcd8741afu + 0xb32e2b4fu;
    y ^= y >> 8;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xe9f4b2ddu; else y ^= 0x5dd75fe5u;
    y -= x >> 3;
    y *= 0xe409cabbu;
    return y ^ (y >> 16);
}
unsigned f6096(unsigned x)
{
    unsigned y = x * 0x69628175u + 0x761aa69du;
    y ^= y >> 13;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x228af713u; else y ^= 0xb65edee3u;
    y -= x >> 7;
    y *= 0x94e040e1u;
    return y ^ (y >> 16);
}
unsigned f6097(unsigned x)
{
    unsigned y = x * 0x26ca566bu + 0xea77475bu;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x77e94bf9u; else y ^= 0xdd4b18d1u;
    y -= x >> 7;
    y *= 0x5d2f6f37u;
    return y ^ (y >> 16);
}
unsigned f6098(unsigned x)
{
    unsigned y = x * 0x9875a211u + 0x29d71109u;
    y ^= y >> 4;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xcdb92f0fu; else y ^= 0xf7037d2fu;
    y -= x >> 1;
    y *= 0xfdfacf3du;
    return y ^ (y >> 16);
}
unsigned f6099(unsigned x)
{
    unsigned y = x * 0x931011e7u + 0xc12fe327u;
    y ^= y >> 3;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x6fc3c9d5u; else y ^= 0x2bd3b77du;
    y -= x >> 2;
    y *= 0xd2bb6673u;
    return y ^ (y >> 16);
}
unsigned f6100(unsigned x)
{
    unsigned y = x * 0x6a2e7f6du + 0x5a275935u;
    y ^= y >> 13;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xd3ed51cbu; else y ^= 0x17338f3bu;
    y -= x >> 7;
    y *= 0x593a2659u;
    return y ^ (y >> 16);
}
unsigned f6101(unsigned x)
{
    unsigned y = x * 0xca565023u + 0x0f76aab3u;
    y ^= y >> 12;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x36fb6871u; else y ^= 0x397dc7e9u;
    y -= x >> 5;
    y *= 0x94ad4c6fu;
    return y ^ (y >> 16);
}
unsigned f6102(unsigned x)
{
    unsigned y = x * 0x9c2fd589u + 0xc29d8b21u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xd9fe7b47u; else y ^= 0x790e0107u;
    y -= x >> 6;
    y *= 0x61b0c235u;
    return y ^ (y >> 16);
}
unsigned f6103(unsigned x)
{
    unsigned y = x * 0x99bbad1fu + 0x26dc09ffu;
    y ^= y >> 5;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x10f623cdu; else y ^= 0xb37d9615u;
    y -= x >> 4;
    y *= 0x19717d2bu;
    return y ^ (y >> 16);
}
unsigned f6104(unsigned x)
{
    unsigned y = x * 0x41232065u + 0xe12b72cdu;
    y ^= y >> 15;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xf4088783u; else y ^= 0x51777e93u;
    y -= x >> 4;
    y *= 0x5123ded1u;
    return y ^ (y >> 16);
}
unsigned f6105(unsigned x)
{
    unsigned y = x * 0xc97b84dbu + 0x86ae2d0bu;
    y ^= y >> 10;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x0b64b7e9u; else y ^= 0xaf5b2e01u;
    y -= x >> 7;
    y *= 0x479d14a7u;
    return y ^ (y >> 16);
}
unsigned f6106(unsigned x)
{
    unsigned y = x * 0x5c949c01u + 0x5ace9c39u;
    y ^= y >> 10;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xeaa8127fu; else y ^= 0x6aa673dfu;
    y -= x >> 7;
    y *= 0x5da7782du;
    return y ^ (y >> 16);
}
unsigned f6107(unsigned x)
{
    unsigned y = x * 0x4da9f357u + 0xe404ffd7u;
    y ^= y >> 5;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x135ea0c5u; else y ^= 0x2fde5badu;
    y -= x >> 6;
    y *= 0xf669eee3u;
    return y ^ (y >> 16);
}
unsigned f6108(unsigned x)
{
    unsigned y = x * 0xff8f445du + 0xb1fc5365u;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xcef6783bu; else y ^= 0xee6f0cebu;
    y -= x >> 5;
    y *= 0x03fa4a49u;
    return y ^ (y >> 16);
}
unsigned f6109(unsigned x)
{
    unsigned y = x * 0xddafd493u + 0x718e2e63u;
    y ^= y >> 12;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xaf3e1a61u; else y ^= 0x4fbaab19u;
    y -= x >> 1;
    y *= 0x80f2a7dfu;
    return y ^ (y >> 16);
}
unsigned f6110(unsigned x)
{
    unsigned y = x * 0xe1f8d579u + 0x9acda451u;
    y ^= y >> 3;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x3945d4b7u; else y ^= 0x644f35b7u;
    y -= x >> 4;
    y *= 0xdaa1d125u;
    return y ^ (y >> 16);
}
unsigned f6111(unsigned x)
{
    unsigned y = x * 0xce86c48fu + 0x131924afu;
    y ^= y >> 8;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x993c20bdu; else y ^= 0x9dfb6845u;
    y -= x >> 3;
    y *= 0x082e9b9bu;
    return y ^ (y >> 16);
}
unsigned f6112(unsigned x)
{
    unsigned y = x * 0x34adcb55u + 0xf8eb5afdu;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x4e9d03f3u; else y ^= 0xcf3a9a43u;
    y -= x >> 2;
    y *= 0x69c648c1u;
    return y ^ (y >> 16);
}
unsigned f6113(unsigned x)
{
    unsigned y = x * 0xcbb51f4bu + 0xe8e30ebbu;
    y ^= y >> 9;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x36cc6fd9u; else y ^= 0xf82f9f31u;
    y -= x >> 1;
    y *= 0xbfade617u;
    return y ^ (y >> 16);
}
unsigned f6114(unsigned x)
{
    unsigned y = x * 0x285d61f1u + 0x533a0369u;
    y ^= y >> 8;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x68f3a1efu; else y ^= 0x9726a68fu;
    y -= x >> 4;
    y *= 0x43cead1du;
    return y ^ (y >> 16);
}
unsigned f6115(unsigned x)
{
    unsigned y = x * 0xcb0a00c7u + 0x5ea2d887u;
    y ^= y >> 11;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xa8b983b5u; else y ^= 0xee561bddu;
    y -= x >> 7;
    y *= 0x61156353u;
    return y ^ (y >> 16);
}
unsigned f6116(unsigned x)
{
    unsigned y = x * 0x6525954du + 0x4945e995u;
    y ^= y >> 8;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xfe2e0aabu; else y ^= 0xaa56869bu;
    y -= x >> 5;
    y *= 0x5abcba39u;
    return y ^ (y >> 16);
}
unsigned f6117(unsigned x)
{
    unsigned y = x * 0x57194503u + 0xaa552e13u;
    y ^= y >> 9;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xf0009851u; else y ^= 0x7c896a49u;
    y -= x >> 7;
    y *= 0xa25aaf4fu;
    return y ^ (y >> 16);
}
unsigned f6118(unsigned x)
{
    unsigned y = x * 0x6eef2169u + 0x566f1981u;
    y ^= y >> 8;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x21d95a27u; else y ^= 0x02672667u;
    y -= x >> 1;
    y *= 0x4e48ec15u;
    return y ^ (y >> 16);
}
unsigned f6119(unsigned x)
{
    unsigned y = x * 0x0c7787ffu + 0x66c87b5fu;
    y ^= y >> 6;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x636da9adu; else y ^= 0xa66bd675u;
    y -= x >> 6;
    y *= 0x4ac0260bu;
    return y ^ (y >> 16);
}
unsigned f6120(unsigned x)
{
    unsigned y = x * 0xb2898245u + 0xeed55f2du;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xbda76c63u; else y ^= 0x791b31f3u;
    y -= x >> 6;
    y *= 0x2ebe7eb1u;
    return y ^ (y >> 16);
}
unsigned f6121(unsigned x)
{
    unsigned y = x * 0xe5b625bbu + 0xb5e8ec6bu;
    y ^= y >> 8;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x71f773c9u; else y ^= 0x40536c61u;
    y -= x >> 1;
    y *= 0x4290e387u;
    return y ^ (y >> 16);
}
unsigned f6122(unsigned x)
{
    unsigned y = x * 0xb786f3e1u + 0xc2044699u;
    y ^= y >> 14;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x5caadd5fu; else y ^= 0x98e7153fu;
    y -= x >> 4;
    y *= 0xf0976e0du;
    return y ^ (y >> 16);
}
unsigned f6123(unsigned x)
{
    unsigned y = x * 0xb21f3a37u + 0x16cc6d37u;
    y ^= y >> 7;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x6ddb72a5u; else y ^= 0xf235f80du;
    y -= x >> 5;
    y *= 0xb99cc3c3u;
    return y ^ (y >> 16);
}
unsigned f6124(unsigned x)
{
    unsigned y = x * 0xb2d8723du + 0xaf5f1bc5u;
    y ^= y >> 7;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x2553091bu; else y ^= 0xd53cfc4bu;
    y -= x >> 6;
    y *= 0x8cd87629u;
    return y ^ (y >> 16);
}
unsigned f6125(unsigned x)
{
    unsigned y = x * 0xd331a173u + 0xdb7ea9c3u;
    y ^= y >> 4;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xdc79e241u; else y ^= 0x40550579u;
    y -= x >> 2;
    y *= 0x407462bfu;
    return y ^ (y >> 16);
}
unsigned f6126(unsigned x)
{
    unsigned y = x * 0x7629b959u + 0xb84ceab1u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x5e280b97u; else y ^= 0x5698d317u;
    y -= x >> 4;
    y *= 0x8a2d1305u;
    return y ^ (y >> 16);
}
unsigned f6127(unsigned x)
{
    unsigned y = x * 0x1cdcf76fu + 0xea8d0e0fu;
    y ^= y >> 7;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x86f1be9du; else y ^= 0x25a9e0a5u;
    y -= x >> 5;
    y *= 0x70651c7bu;
    return y ^ (y >> 16);
}
unsigned f6128(unsigned x)
{
    unsigned y = x * 0x77fd4535u + 0xfc247f5du;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x9946c0d3u; else y ^= 0x464c45a3u;
    y -= x >> 7;
    y *= 0x6ac380a1u;
    return y ^ (y >> 16);
}
unsigned f6129(unsigned x)
{
    unsigned y = x * 0x747d982bu + 0x3852c61bu;
    y ^= y >> 5;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x477cc3b9u; else y ^= 0x8c119591u;
    y -= x >> 7;
    y *= 0x7e350cf7u;
    return y ^ (y >> 16);
}
unsigned f6130(unsigned x)
{
    unsigned y = x * 0x708851d1u + 0x89d865c9u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x629cc4cfu; else y ^= 0x460abfefu;
    y -= x >> 4;
    y *= 0x3ae8bafdu;
    return y ^ (y >> 16);
}
unsigned f6131(unsigned x)
{
    unsigned y = x * 0x8a989fa7u + 0x2404bde7u;
    y ^= y >> 7;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x4f8b6d95u; else y ^= 0xae38f03du;
    y -= x >> 5;
    y *= 0xd39f1033u;
    return y ^ (y >> 16);
}
unsigned f6132(unsigned x)
{
    unsigned y = x * 0xc74edb2du + 0x9362e9f5u;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x0ce4738bu; else y ^= 0x7f356dfbu;
    y -= x >> 4;
    y *= 0x3c647e19u;
    return y ^ (y >> 16);
}
unsigned f6133(unsigned x)
{
    unsigned y = x * 0xcb57e9e3u + 0xa47da173u;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x62a0f831u; else y ^= 0x2f487ca9u;
    y -= x >> 3;
    y *= 0x8b8ec22fu;
    return y ^ (y >> 16);
}
unsigned f6134(unsigned x)
{
    unsigned y = x * 0xcd7f9d49u + 0x4ef217e1u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xf960e907u; else y ^= 0x75e73bc7u;
    y -= x >> 4;
    y *= 0x6a9545f5u;
    return y ^ (y >> 16);
}
unsigned f6135(unsigned x)
{
    unsigned y = x * 0x61c612dfu + 0xf0c9dcbfu;
    y ^= y >> 7;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x41ef5f8du; else y ^= 0x745086d5u;
    y -= x >> 3;
    y *= 0x6d1c7eebu;
    return y ^ (y >> 16);
}
unsigned f6136(unsigned x)
{
    unsigned y = x * 0x81101425u + 0x91d3bb8du;
    y ^= y >> 7;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x765a0143u; else y ^= 0x8bc0d553u;
    y -= x >> 6;
    y *= 0x534c4e91u;
    return y ^ (y >> 16);
}
unsigned f6137(unsigned x)
{
    unsigned y = x * 0xe9ca769bu + 0x10739bcbu;
    y ^= y >> 5;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x44b35fa9u; else y ^= 0x8b751ac1u;
    y -= x >> 3;
    y *= 0xc1496267u;
    return y ^ (y >> 16);
}
unsigned f6138(unsigned x)
{
    unsigned y = x * 0x54987bc1u + 0xf12160f9u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x1058583fu; else y ^= 0xde74a69fu;
    y -= x >> 7;
    y *= 0x806993edu;
    return y ^ (y >> 16);
}
unsigned f6139(unsigned x)
{
    unsigned y = x * 0x2ce53117u + 0x7f8eca97u;
    y ^= y >> 7;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xd9507485u; else y ^= 0xacda046du;
    y -= x >> 1;
    y *= 0x1f7b48a3u;
    return y ^ (y >> 16);
}
unsigned f6140(unsigned x)
{
    unsigned y = x * 0x37efd01du + 0xf42c5425u;
    y ^= y >> 10;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xf22149fbu; else y ^= 0xee12dbabu;
    y -= x >> 2;
    y *= 0x6e37d209u;
    return y ^ (y >> 16);
}
unsigned f6141(unsigned x)
{
    unsigned y = x * 0x05ab1e53u + 0xd2851523u;
    y ^= y >> 11;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x6b2cda21u; else y ^= 0x214ecfd9u;
    y -= x >> 4;
    y *= 0x0cb8cd9fu;
    return y ^ (y >> 16);
}
unsigned f6142(unsigned x)
{
    unsigned y = x * 0xdd87cd39u + 0xa4a9a111u;
    y ^= y >> 13;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xaf72f277u; else y ^= 0x37156077u;
    y -= x >> 5;
    y *= 0xca8884e5u;
    return y ^ (y >> 16);
}
unsigned f6143(unsigned x)
{
    unsigned y = x * 0x4601da4fu + 0x05a1e76fu;
    y ^= y >> 14;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xe94d8c7du; else y ^= 0x1abac905u;
    y -= x >> 7;
    y *= 0x09a54d5bu;
    return y ^ (y >> 16);
}
unsigned f6144(unsigned x)
{
    unsigned y = x * 0xf888ef15u + 0x889e13bdu;
    y ^= y >> 12;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x96802db3u; else y ^= 0xac2be103u;
    y -= x >> 7;
    y *= 0x788fe881u;
    return y ^ (y >> 16);
}
unsigned f6145(unsigned x)
{
    unsigned y = x * 0x3c1bc10bu + 0xe45e6d7bu;
    y ^= y >> 4;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xe9b24799u; else y ^= 0xca48fbf1u;
    y -= x >> 6;
    y *= 0x6b3ce3d7u;
    return y ^ (y >> 16);
}
unsigned f6146(unsigned x)
{
    unsigned y = x * 0xefae71b1u + 0xd20a3829u;
    y ^= y >> 6;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x642c97afu; else y ^= 0xbbc7c94fu;
    y -= x >> 4;
    y *= 0x9580f8ddu;
    return y ^ (y >> 16);
}
unsigned f6147(unsigned x)
{
    unsigned y = x * 0x3233ee87u + 0xb46d9347u;
    y ^= y >> 15;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x25718775u; else y ^= 0xc054349du;
    y -= x >> 3;
    y *= 0x1a506d13u;
    return y ^ (y >> 16);
}
unsigned f6148(unsigned x)
{
    unsigned y = x * 0x40e2510du + 0x50565a55u;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xf7088c6bu; else y ^= 0x4d68455bu;
    y -= x >> 5;
    y *= 0x79e971f9u;
    return y ^ (y >> 16);
}
unsigned f6149(unsigned x)
{
    unsigned y = x * 0x050a3ec3u + 0x108804d3u;
    y ^= y >> 4;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xc9948811u; else y ^= 0x6212ff09u;
    y -= x >> 5;
    y *= 0x15c1850fu;
    return y ^ (y >> 16);
}
unsigned f6150(unsigned x)
{
    unsigned y = x * 0x91994929u + 0x6f7e8641u;
    y ^= y >> 7;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x5d0d27e7u; else y ^= 0xe2a64127u;
    y -= x >> 5;
    y *= 0x73cdcfd5u;
    return y ^ (y >> 16);
}
unsigned f6151(unsigned x)
{
    unsigned y = x * 0xad1f4dbfu + 0x9ef82e1fu;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xd8b3456du; else y ^= 0x0103a735u;
    y -= x >> 6;
    y *= 0x537e87cbu;
    return y ^ (y >> 16);
}
unsigned f6152(unsigned x)
{
    unsigned y = x * 0x27eed605u + 0x50fe87edu;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x58184623u; else y ^= 0xc80068b3u;
    y -= x >> 1;
    y *= 0xb5854e71u;
    return y ^ (y >> 16);
}
unsigned f6153(unsigned x)
{
    unsigned y = x * 0x56b0777bu + 0x0fe63b2bu;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x99507b89u; else y ^= 0xe0183921u;
    y -= x >> 7;
    y *= 0x5c3e9147u;
    return y ^ (y >> 16);
}
unsigned f6154(unsigned x)
{
    unsigned y = x * 0x488133a1u + 0xca7deb59u;
    y ^= y >> 12;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x3528831fu; else y ^= 0x016727ffu;
    y -= x >> 7;
    y *= 0xb555e9cdu;
    return y ^ (y >> 16);
}
unsigned f6155(unsigned x)
{
    unsigned y = x * 0x6473d7f7u + 0x8f6417f7u;
    y ^= y >> 8;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xccf5a665u; else y ^= 0x32a280cdu;
    y -= x >> 4;
    y *= 0xbdfd7d83u;
    return y ^ (y >> 16);
}
unsigned f6156(unsigned x)
{
    unsigned y = x * 0xb50d5dfdu + 0xd63bfc85u;
    y ^= y >> 6;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x92593adbu; else y ^= 0x5e88ab0bu;
    y -= x >> 6;
    y *= 0xf9d05de9u;
    return y ^ (y >> 16);
}
unsigned f6157(unsigned x)
{
    unsigned y = x * 0x79144b33u + 0x97397083u;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x2c0f0201u; else y ^= 0xe1000a39u;
    y -= x >> 5;
    y *= 0x3137e87fu;
    return y ^ (y >> 16);
}
unsigned f6158(unsigned x)
{
    unsigned y = x * 0x47cb1119u + 0xc13bc771u;
    y ^= y >> 7;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x6f9e8957u; else y ^= 0xe2dcddd7u;
    y -= x >> 6;
    y *= 0x0eec26c5u;
    return y ^ (y >> 16);
}
unsigned f6159(unsigned x)
{
    unsigned y = x * 0x636d6d2fu + 0xcc6fb0cfu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x62878a5du; else y ^= 0x9f062165u;
    y -= x >> 1;
    y *= 0x0ce72e3bu;
    return y ^ (y >> 16);
}
unsigned f6160(unsigned x)
{
    unsigned y = x * 0x6788c8f5u + 0x2330181du;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xa6414a93u; else y ^= 0x6d716c63u;
    y -= x >> 4;
    y *= 0x1fe38061u;
    return y ^ (y >> 16);
}
unsigned f6161(unsigned x)
{
    unsigned y = x * 0x898799ebu + 0x549e04dbu;
    y ^= y >> 12;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x8924fb79u; else y ^= 0xa02dd251u;
    y -= x >> 4;
    y *= 0x653d6ab7u;
    return y ^ (y >> 16);
}
unsigned f6162(unsigned x)
{
    unsigned y = x * 0xd087c191u + 0x6c277a89u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xa31b1a8fu; else y ^= 0x4c75c2afu;
    y -= x >> 3;
    y *= 0x71cf66bdu;
    return y ^ (y >> 16);
}
unsigned f6163(unsigned x)
{
    unsigned y = x * 0x2e53ed67u + 0xcef558a7u;
    y ^= y >> 6;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xd7a3d155u; else y ^= 0xf57fe8fdu;
    y -= x >> 4;
    y *= 0xf12179f3u;
    return y ^ (y >> 16);
}
unsigned f6164(unsigned x)
{
    unsigned y = x * 0xee17f6edu + 0x93f83ab5u;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xff92554bu; else y ^= 0x28870cbbu;
    y -= x >> 6;
    y *= 0xbb0395d9u;
    return y ^ (y >> 16);
}
unsigned f6165(unsigned x)
{
    unsigned y = x * 0xae2843a3u + 0xdd0c5833u;
    y ^= y >> 5;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x0b9347f1u; else y ^= 0x6140f169u;
    y -= x >> 3;
    y *= 0x926af7efu;
    return y ^ (y >> 16);
}
unsigned f6166(unsigned x)
{
    unsigned y = x * 0xc0f42509u + 0x376c64a1u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x555616c7u; else y ^= 0x73bc3687u;
    y -= x >> 5;
    y *= 0x132a89b5u;
    return y ^ (y >> 16);
}
unsigned f6167(unsigned x)
{
    unsigned y = x * 0x8dfb389fu + 0xe76b6f7fu;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xbff15b4du; else y ^= 0x2c5d3795u;
    y -= x >> 5;
    y *= 0x1cde40abu;
    return y ^ (y >> 16);
}
unsigned f6168(unsigned x)
{
    unsigned y = x * 0x0e5dc7e5u + 0x2f2dc44du;
    y ^= y >> 5;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x68da3b03u; else y ^= 0x4871ec13u;
    y -= x >> 6;
    y *= 0xf8217e51u;
    return y ^ (y >> 16);
}
unsigned f6169(unsigned x)
{
    unsigned y = x * 0xf960285bu + 0x89d8ca8bu;
    y ^= y >> 10;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xb186c769u; else y ^= 0x4994c781u;
    y -= x >> 4;
    y *= 0xb7e87027u;
    return y ^ (y >> 16);
}
unsigned f6170(unsigned x)
{
    unsigned y = x * 0x53f91b81u + 0x6c71e5b9u;
    y ^= y >> 6;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x86935dffu; else y ^= 0x63d6995fu;
    y -= x >> 4;
    y *= 0xa3946fadu;
    return y ^ (y >> 16);
}
unsigned f6171(unsigned x)
{
    unsigned y = x * 0x0b432ed7u + 0xd3645557u;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xac030845u; else y ^= 0xd2676d2du;
    y -= x >> 6;
    y *= 0xf71b6263u;
    return y ^ (y >> 16);
}
unsigned f6172(unsigned x)
{
    unsigned y = x * 0xbc691bddu + 0xa76614e5u;
    y ^= y >> 7;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xaef2dbbbu; else y ^= 0xa8366a6bu;
    y -= x >> 3;
    y *= 0xad5a19c9u;
    return y ^ (y >> 16);
}
unsigned f6173(unsigned x)
{
    unsigned y = x * 0xfd652813u + 0x4633bbe3u;
    y ^= y >> 7;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x9bd859e1u; else y ^= 0xa9c0b499u;
    y -= x >> 7;
    y *= 0x8569b35fu;
    return y ^ (y >> 16);
}
unsigned f6174(unsigned x)
{
    unsigned y = x * 0x10ab84f9u + 0x2b5b5dd1u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xed22d037u; else y ^= 0x53074b37u;
    y -= x >> 2;
    y *= 0xb68ff8a5u;
    return y ^ (y >> 16);
}
unsigned f6175(unsigned x)
{
    unsigned y = x * 0x1a97b00fu + 0x430e6a2fu;
    y ^= y >> 5;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x00d7b83du; else y ^= 0xd063e9c5u;
    y -= x >> 3;
    y *= 0xff22bf1bu;
    return y ^ (y >> 16);
}
unsigned f6176(unsigned x)
{
    unsigned y = x * 0x6234d2d5u + 0xccb28c7du;
    y ^= y >> 11;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xf4821773u; else y ^= 0xd2b4e7c3u;
    y -= x >> 4;
    y *= 0x99764841u;
    return y ^ (y >> 16);
}
unsigned f6177(unsigned x)
{
    unsigned y = x * 0x0fb922cbu + 0x4ca98c3bu;
    y ^= y >> 7;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xbd8cdf59u; else y ^= 0xb71818b1u;
    y -= x >> 7;
    y *= 0x56aea197u;
    return y ^ (y >> 16);
}
unsigned f6178(unsigned x)
{
    unsigned y = x * 0xe9cc4171u + 0xd4882ce9u;
    y ^= y >> 3;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xe0e04d6fu; else y ^= 0xe82cac0fu;
    y -= x >> 4;
    y *= 0x5a0c049du;
    return y ^ (y >> 16);
}
unsigned f6179(unsigned x)
{
    unsigned y = x * 0xf7709c47u + 0x4eb40e07u;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xff5a4b35u; else y ^= 0x9a940d5du;
    y -= x >> 1;
    y *= 0xe00a36d3u;
    return y ^ (y >> 16);
}
unsigned f6180(unsigned x)
{
    unsigned y = x * 0x5727cccdu + 0x6e208b15u;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xb579ce2bu; else y ^= 0x8029c41bu;
    y -= x >> 7;
    y *= 0xd36ae9b9u;
    return y ^ (y >> 16);
}
unsigned f6181(unsigned x)
{
    unsigned y = x * 0x3ca9f883u + 0xd4a29b93u;
    y ^= y >> 8;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xbb5537d1u; else y ^= 0xb52a53c9u;
    y -= x >> 3;
    y *= 0xdf031acfu;
    return y ^ (y >> 16);
}
unsigned f6182(unsigned x)
{
    unsigned y = x * 0x8d4830e9u + 0xe213b301u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xf6b3b5a7u; else y ^= 0x70411be7u;
    y -= x >> 5;
    y *= 0xdde37395u;
    return y ^ (y >> 16);
}
unsigned f6183(unsigned x)
{
    unsigned y = x * 0x2fd1d37fu + 0xdc3ba0dfu;
    y ^= y >> 14;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xfbe1a12du; else y ^= 0xd23537f5u;
    y -= x >> 7;
    y *= 0x3433a98bu;
    return y ^ (y >> 16);
}
unsigned f6184(unsigned x)
{
    unsigned y = x * 0x8794e9c5u + 0xab3970adu;
    y ^= y >> 8;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x7a97dfe3u; else y ^= 0x03ad5f73u;
    y -= x >> 1;
    y *= 0x69d8de31u;
    return y ^ (y >> 16);
}
unsigned f6185(unsigned x)
{
    unsigned y = x * 0xead1893bu + 0xafe349ebu;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xfb0e4349u; else y ^= 0x8f42c5e1u;
    y -= x >> 4;
    y *= 0x84beff07u;
    return y ^ (y >> 16);
}
unsigned f6186(unsigned x)
{
    unsigned y = x * 0xe3b83361u + 0x31555019u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x4c10e8dfu; else y ^= 0x03dafabfu;
    y -= x >> 3;
    y *= 0xcb5d258du;
    return y ^ (y >> 16);
}
unsigned f6187(unsigned x)
{
    unsigned y = x * 0xdfcb35b7u + 0xf4a782b7u;
    y ^= y >> 5;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0xc5b09a25u; else y ^= 0x5700c98du;
    y -= x >> 5;
    y *= 0xf8ccf743u;
    return y ^ (y >> 16);
}
unsigned f6188(unsigned x)
{
    unsigned y = x * 0x4c3b09bdu + 0xb5829d45u;
    y ^= y >> 4;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x3ce62c9bu; else y ^= 0xa8b419cbu;
    y -= x >> 1;
    y *= 0x328d05a9u;
    return y ^ (y >> 16);
}
unsigned f6189(unsigned x)
{
    unsigned y = x * 0x2e95b4f3u + 0xd80bf743u;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xe340e1c1u; else y ^= 0xe1e8cef9u;
    y -= x >> 4;
    y *= 0x6cc62e3fu;
    return y ^ (y >> 16);
}
unsigned f6190(unsigned x)
{
    unsigned y = x * 0xbfe128d9u + 0xbc606431u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x8277c717u; else y ^= 0x9caca897u;
    y -= x >> 5;
    y *= 0x0cabfa85u;
    return y ^ (y >> 16);
}
unsigned f6191(unsigned x)
{
    unsigned y = x * 0x9cf8a2efu + 0x0996138fu;
    y ^= y >> 12;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x3e76161du; else y ^= 0xc8ac2225u;
    y -= x >> 1;
    y *= 0xb14ffffbu;
    return y ^ (y >> 16);
}
unsigned f6192(unsigned x)
{
    unsigned y = x * 0x71c50cb5u + 0x01fd70ddu;
    y ^= y >> 4;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x793a9453u; else y ^= 0x008e5323u;
    y -= x >> 3;
    y *= 0xca004021u;
    return y ^ (y >> 16);
}
unsigned f6193(unsigned x)
{
    unsigned y = x * 0xcda85babu + 0xec19039bu;
    y ^= y >> 8;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x4aa1f339u; else y ^= 0x745fcf11u;
    y -= x >> 5;
    y *= 0x36088877u;
    return y ^ (y >> 16);
}
unsigned f6194(unsigned x)
{
    unsigned y = x * 0xbe33f151u + 0xc3844f49u;
    y ^= y >> 12;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x6af4304fu; else y ^= 0x1b04856fu;
    y -= x >> 5;
    y *= 0x446ed27du;
    return y ^ (y >> 16);
}
unsigned f6195(unsigned x)
{
    unsigned y = x * 0x1201fb27u + 0x2ac1b367u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x21ccf515u; else y ^= 0x7868a1bdu;
    y -= x >> 7;
    y *= 0x3b02a3b3u;
    return y ^ (y >> 16);
}
unsigned f6196(unsigned x)
{
    unsigned y = x * 0x7049d2adu + 0xeaa74b75u;
    y ^= y >> 14;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xf3b6f70bu; else y ^= 0x1fe86b7bu;
    y -= x >> 1;
    y *= 0xc2d76d99u;
    return y ^ (y >> 16);
}
unsigned f6197(unsigned x)
{
    unsigned y = x * 0xf2875d63u + 0x9de2cef3u;
    y ^= y >> 9;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x179257b1u; else y ^= 0x22272629u;
    y -= x >> 4;
    y *= 0x6501edafu;
    return y ^ (y >> 16);
}
unsigned f6198(unsigned x)
{
    unsigned y = x * 0x544d6cc9u + 0x66cc7161u;
    y ^= y >> 8;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x619e0487u; else y ^= 0x3b4cf147u;
    y -= x >> 3;
    y *= 0x55308d75u;
    return y ^ (y >> 16);
}
unsigned f6199(unsigned x)
{
    unsigned y = x * 0x4a1b1e5fu + 0x2b80c23fu;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xfcbc170du; else y ^= 0xca63a855u;
    y -= x >> 1;
    y *= 0x5076c26bu;
    return y ^ (y >> 16);
}
unsigned f6200(unsigned x)
{
    unsigned y = x * 0xd2cc3ba5u + 0xbff98d0du;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x2b4934c3u; else y ^= 0xcc4ac2d3u;
    y -= x >> 3;
    y *= 0x05636e11u;
    return y ^ (y >> 16);
}
unsigned f6201(unsigned x)
{
    unsigned y = x * 0x8ffc9a1bu + 0x0f9db94bu;
    y ^= y >> 4;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x0f9eef29u; else y ^= 0x347a3441u;
    y -= x >> 2;
    y *= 0x7f3a3de7u;
    return y ^ (y >> 16);
}
unsigned f6202(unsigned x)
{
    unsigned y = x * 0x10767b41u + 0xaf802a79u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x591923bfu; else y ^= 0x7b8c4c1fu;
    y -= x >> 1;
    y *= 0x18e80b6du;
    return y ^ (y >> 16);
}
unsigned f6203(unsigned x)
{
    unsigned y = x * 0xac83ec97u + 0xb845a017u;
    y ^= y >> 9;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x55365c05u; else y ^= 0x074695edu;
    y -= x >> 3;
    y *= 0xbd0a3c23u;
    return y ^ (y >> 16);
}
unsigned f6204(unsigned x)
{
    unsigned y = x * 0xcebb279du + 0x4a6995a5u;
    y ^= y >> 12;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x7d2b2d7bu; else y ^= 0x9999b92bu;
    y -= x >> 2;
    y *= 0x5f212189u;
    return y ^ (y >> 16);
}
unsigned f6205(unsigned x)
{
    unsigned y = x * 0x749df1d3u + 0x215a22a3u;
    y ^= y >> 7;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xd70099a1u; else y ^= 0x2bd05959u;
    y -= x >> 1;
    y *= 0xd6c5591fu;
    return y ^ (y >> 16);
}
unsigned f6206(unsigned x)
{
    unsigned y = x * 0x0923fcb9u + 0x09a2da91u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x96156df7u; else y ^= 0xf0e4f5f7u;
    y -= x >> 7;
    y *= 0x48782c65u;
    return y ^ (y >> 16);
}
unsigned f6207(unsigned x)
{
    unsigned y = x * 0xa80845cfu + 0x5c1eacefu;
    y ^= y >> 5;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x019aa3fdu; else y ^= 0x9db6ca85u;
    y -= x >> 6;
    y *= 0x4066f0dbu;
    return y ^ (y >> 16);
}
unsigned f6208(unsigned x)
{
    unsigned y = x * 0x0b717695u + 0xbbe8c53du;
    y ^= y >> 10;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xf862c133u; else y ^= 0xf795ae83u;
    y -= x >> 5;
    y *= 0x42396801u;
    return y ^ (y >> 16);
}
unsigned f6209(unsigned x)
{
    unsigned y = x * 0x0e4d448bu + 0xae846afbu;
    y ^= y >> 10;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x201c3719u; else y ^= 0xf95cf571u;
    y -= x >> 2;
    y *= 0x05c31f57u;
    return y ^ (y >> 16);
}
unsigned f6210(unsigned x)
{
    unsigned y = x * 0x7c76d131u + 0x2d73e1a9u;
    y ^= y >> 13;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x1acec32fu; else y ^= 0x0d154ecfu;
    y -= x >> 7;
    y *= 0x932fd05du;
    return y ^ (y >> 16);
}
unsigned f6211(unsigned x)
{
    unsigned y = x * 0x0e800a07u + 0x763648c7u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xb033cef5u; else y ^= 0xd3d5a61du;
    y -= x >> 7;
    y *= 0x2202c093u;
    return y ^ (y >> 16);
}
unsigned f6212(unsigned x)
{
    unsigned y = x * 0x99b6088du + 0x11647bd5u;
    y ^= y >> 8;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xe141cfebu; else y ^= 0x2f5b02dbu;
    y -= x >> 7;
    y *= 0xb5012179u;
    return y ^ (y >> 16);
}
unsigned f6213(unsigned x)
{
    unsigned y = x * 0xddb87243u + 0xbb64f253u;
    y ^= y >> 5;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x0b02a791u; else y ^= 0xa88f6889u;
    y -= x >> 2;
    y *= 0x19df708fu;
    return y ^ (y >> 16);
}
unsigned f6214(unsigned x)
{
    unsigned y = x * 0x9fbbd8a9u + 0x78ee9fc1u;
    y ^= y >> 8;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xc28d0367u; else y ^= 0x53f7b6a7u;
    y -= x >> 4;
    y *= 0xe649d755u;
    return y ^ (y >> 16);
}
unsigned f6215(unsigned x)
{
    unsigned y = x * 0x204f193fu + 0x1f52d39fu;
    y ^= y >> 10;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x9eb8bcedu; else y ^= 0xe8c088b5u;
    y -= x >> 5;
    y *= 0x749f8b4bu;
    return y ^ (y >> 16);
}
unsigned f6216(unsigned x)
{
    unsigned y = x * 0x1b3bbd85u + 0xe446196du;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0xe4e639a3u; else y ^= 0x50e21633u;
    y -= x >> 3;
    y *= 0x71792df1u;
    return y ^ (y >> 16);
}
unsigned f6217(unsigned x)
{
    unsigned y = x * 0x99d95afbu + 0x92a018abu;
    y ^= y >> 11;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xb4f0cb09u; else y ^= 0x789312a1u;
    y -= x >> 6;
    y *= 0x6fd22cc7u;
    return y ^ (y >> 16);
}
unsigned f6218(unsigned x)
{
    unsigned y = x * 0x9eebf321u + 0xb94a74d9u;
    y ^= y >> 11;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x0d240e9fu; else y ^= 0x01028d7fu;
    y -= x >> 4;
    y *= 0xe46d214du;
    return y ^ (y >> 16);
}
unsigned f6219(unsigned x)
{
    unsigned y = x * 0x47e55377u + 0xff56ad77u;
    y ^= y >> 8;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x81cc4de5u; else y ^= 0xa610d24du;
    y -= x >> 1;
    y *= 0x09cb3103u;
    return y ^ (y >> 16);
}
unsigned f6220(unsigned x)
{
    unsigned y = x * 0x1a21757du + 0xabf2fe05u;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xfcb9de5bu; else y ^= 0x107f488bu;
    y -= x >> 1;
    y *= 0x34ce6d69u;
    return y ^ (y >> 16);
}
unsigned f6221(unsigned x)
{
    unsigned y = x * 0x0375deb3u + 0xd2b63e03u;
    y ^= y >> 14;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xf7cf8181u; else y ^= 0x65cf53b9u;
    y -= x >> 6;
    y *= 0x3edf33ffu;
    return y ^ (y >> 16);
}
unsigned f6222(unsigned x)
{
    unsigned y = x * 0xcc2c0099u + 0x647ac0f1u;
    y ^= y >> 12;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x9a73c4d7u; else y ^= 0x9cc83357u;
    y -= x >> 4;
    y *= 0x8d2c8e45u;
    return y ^ (y >> 16);
}
unsigned f6223(unsigned x)
{
    unsigned y = x * 0x853e98afu + 0x12c0364fu;
    y ^= y >> 15;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x9c7d61ddu; else y ^= 0x615be2e5u;
    y -= x >> 6;
    y *= 0x155f91bbu;
    return y ^ (y >> 16);
}
unsigned f6224(unsigned x)
{
    unsigned y = x * 0x90721075u + 0x6f4c899du;
    y ^= y >> 3;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x01f29e13u; else y ^= 0x9462f9e3u;
    y -= x >> 3;
    y *= 0x3ed9bfe1u;
    return y ^ (y >> 16);
}
unsigned f6225(unsigned x)
{
    unsigned y = x * 0x689fdd6bu + 0x6b83c25bu;
    y ^= y >> 9;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x59b3aaf9u; else y ^= 0x23678bd1u;
    y -= x >> 6;
    y *= 0xd4566637u;
    return y ^ (y >> 16);
}
unsigned f6226(unsigned x)
{
    unsigned y = x * 0xff4ce111u + 0x42aee409u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x55e8060fu; else y ^= 0x8277082fu;
    y -= x >> 5;
    y *= 0x1486fe3du;
    return y ^ (y >> 16);
}
unsigned f6227(unsigned x)
{
    unsigned y = x * 0x8962c8e7u + 0x6029ce27u;
    y ^= y >> 11;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x07c6d8d5u; else y ^= 0x6db31a7du;
    y -= x >> 3;
    y *= 0x81028d73u;
    return y ^ (y >> 16);
}
unsigned f6228(unsigned x)
{
    unsigned y = x * 0x9fa46e6du + 0xe6301c35u;
    y ^= y >> 15;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xf11258cbu; else y ^= 0x32198a3bu;
    y -= x >> 6;
    y *= 0x01a00559u;
    return y ^ (y >> 16);
}
unsigned f6229(unsigned x)
{
    unsigned y = x * 0xd8353723u + 0x8bc105b3u;
    y ^= y >> 10;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x2c5e2771u; else y ^= 0x84bb1ae9u;
    y -= x >> 1;
    y *= 0x7f13a36fu;
    return y ^ (y >> 16);
}
unsigned f6230(unsigned x)
{
    unsigned y = x * 0x254b7489u + 0x87d23e21u;
    y ^= y >> 6;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x51f8b247u; else y ^= 0x55596c07u;
    y -= x >> 6;
    y *= 0xea675135u;
    return y ^ (y >> 16);
}
unsigned f6231(unsigned x)
{
    unsigned y = x * 0x81e5c41fu + 0x9dc9d4ffu;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x2a0f92cdu; else y ^= 0xfd23d915u;
    y -= x >> 6;
    y *= 0xefa6042bu;
    return y ^ (y >> 16);
}
unsigned f6232(unsigned x)
{
    unsigned y = x * 0x781b6f65u + 0x0af715cdu;
    y ^= y >> 4;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xdd66ee83u; else y ^= 0x1c0b5993u;
    y -= x >> 3;
    y *= 0x00d21dd1u;
    return y ^ (y >> 16);
}
unsigned f6233(unsigned x)
{
    unsigned y = x * 0x055fcbdbu + 0x7e82680bu;
    y ^= y >> 15;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xdcbbd6e9u; else y ^= 0x56e56101u;
    y -= x >> 2;
    y *= 0x2afecba7u;
    return y ^ (y >> 16);
}
unsigned f6234(unsigned x)
{
    unsigned y = x * 0xffd09b01u + 0x5d0c2f39u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x53a9a97fu; else y ^= 0x6655bedfu;
    y -= x >> 5;
    y *= 0xf224672du;
    return y ^ (y >> 16);
}
unsigned f6235(unsigned x)
{
    unsigned y = x * 0x94676a57u + 0xc6f2aad7u;
    y ^= y >> 3;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x5eaa6fc5u; else y ^= 0x72377eadu;
    y -= x >> 4;
    y *= 0x7107d5e3u;
    return y ^ (y >> 16);
}
unsigned f6236(unsigned x)
{
    unsigned y = x * 0x70a5f35du + 0x1bf6d665u;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x948a3f3bu; else y ^= 0xfefcc7ebu;
    y -= x >> 3;
    y *= 0xe14ce949u;
    return y ^ (y >> 16);
}
unsigned f6237(unsigned x)
{
    unsigned y = x * 0xdb157b93u + 0x78b84963u;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x72659961u; else y ^= 0xaa3dbe19u;
    y -= x >> 1;
    y *= 0xac8bbedfu;
    return y ^ (y >> 16);
}
unsigned f6238(unsigned x)
{
    unsigned y = x * 0x14b13479u + 0xda401751u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x0e0acbb7u; else y ^= 0x096e60b7u;
    y -= x >> 1;
    y *= 0xea012025u;
    return y ^ (y >> 16);
}
unsigned f6239(unsigned x)
{
    unsigned y = x * 0x0a139b8fu + 0xa192afafu;
    y ^= y >> 5;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xcd564fbdu; else y ^= 0x21736b45u;
    y -= x >> 5;
    y *= 0xe531e29bu;
    return y ^ (y >> 16);
}
unsigned f6240(unsigned x)
{
    unsigned y = x * 0x4dfeda55u + 0x0d00bdfdu;
    y ^= y >> 3;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xf1e22af3u; else y ^= 0x8f8e3543u;
    y -= x >> 5;
    y *= 0xa89947c1u;
    return y ^ (y >> 16);
}
unsigned f6241(unsigned x)
{
    unsigned y = x * 0xbf98264bu + 0x56af09bbu;
    y ^= y >> 13;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x3f204ed9u; else y ^= 0x8bd79231u;
    y -= x >> 2;
    y *= 0xbc3a5d17u;
    return y ^ (y >> 16);
}
unsigned f6242(unsigned x)
{
    unsigned y = x * 0xcd6e20f1u + 0x6f8d5669u;
    y ^= y >> 7;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x0db7f8efu; else y ^= 0xdb41b18fu;
    y -= x >> 3;
    y *= 0x02ac5c1du;
    return y ^ (y >> 16);
}
unsigned f6243(unsigned x)
{
    unsigned y = x * 0x2b2237c7u + 0x33b44387u;
    y ^= y >> 6;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x71be12b5u; else y ^= 0x82d8feddu;
    y -= x >> 7;
    y *= 0x0ffa0a53u;
    return y ^ (y >> 16);
}
unsigned f6244(unsigned x)
{
    unsigned y = x * 0xba4d044du + 0x68e22c95u;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xe22091abu; else y ^= 0x07bc019bu;
    y -= x >> 2;
    y *= 0x2c6c1939u;
    return y ^ (y >> 16);
}
unsigned f6245(unsigned x)
{
    unsigned y = x * 0x87f5ac03u + 0x498f0913u;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xbe5cd751u; else y ^= 0x2f023d49u;
    y -= x >> 6;
    y *= 0xa216864fu;
    return y ^ (y >> 16);
}
unsigned f6246(unsigned x)
{
    unsigned y = x * 0xc6b44069u + 0xbecf4c81u;
    y ^= y >> 10;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x54591127u; else y ^= 0xf68a1167u;
    y -= x >> 7;
    y *= 0xa6c0fb15u;
    return y ^ (y >> 16);
}
unsigned f6247(unsigned x)
{
    unsigned y = x * 0xca571effu + 0x28fdc65fu;
    y ^= y >> 11;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x52f898adu; else y ^= 0xd3659975u;
    y -= x >> 5;
    y *= 0x5c822d0bu;
    return y ^ (y >> 16);
}
unsigned f6248(unsigned x)
{
    unsigned y = x * 0xeca35145u + 0xa2e4822du;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x16c35363u; else y ^= 0x945e8cf3u;
    y -= x >> 1;
    y *= 0xb2263db1u;
    return y ^ (y >> 16);
}
unsigned f6249(unsigned x)
{
    unsigned y = x * 0x1b87ecbbu + 0x74dca76bu;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xa4b812c9u; else y ^= 0x86c91f61u;
    y -= x >> 6;
    y *= 0x91381a87u;
    return y ^ (y >> 16);
}
unsigned f6250(unsigned x)
{
    unsigned y = x * 0x4fdc72e1u + 0xe51d5999u;
    y ^= y >> 13;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xa421f45fu; else y ^= 0x199de03fu;
    y -= x >> 7;
    y *= 0x7245dd0du;
    return y ^ (y >> 16);
}
unsigned f6251(unsigned x)
{
    unsigned y = x * 0x80823137u + 0x28319837u;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xeb08c1a5u; else y ^= 0x26929b0du;
    y -= x >> 6;
    y *= 0x50b82ac3u;
    return y ^ (y >> 16);
}
unsigned f6252(unsigned x)
{
    unsigned y = x * 0x8080a13du + 0xd84d1ec5u;
    y ^= y >> 6;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x6994501bu; else y ^= 0xb2aa374bu;
    y -= x >> 5;
    y *= 0xbe549529u;
    return y ^ (y >> 16);
}
unsigned f6253(unsigned x)
{
    unsigned y = x * 0xc774c873u + 0x7bf844c3u;
    y ^= y >> 11;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x1f7ae141u; else y ^= 0x4f739879u;
    y -= x >> 3;
    y *= 0xb342f9bfu;
    return y ^ (y >> 16);
}
unsigned f6254(unsigned x)
{
    unsigned y = x * 0x1a6b9859u + 0x344addb1u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x7b528297u; else y ^= 0xbbef7e17u;
    y -= x >> 2;
    y *= 0x5a2de205u;
    return y ^ (y >> 16);
}
unsigned f6255(unsigned x)
{
    unsigned y = x * 0x97ff4e6fu + 0x18ae190fu;
    y ^= y >> 8;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xbe5d6d9du; else y ^= 0xe7d563a5u;
    y -= x >> 4;
    y *= 0xb0d5e37bu;
    return y ^ (y >> 16);
}
unsigned f6256(unsigned x)
{
    unsigned y = x * 0x7d4fd435u + 0x01dd625du;
    y ^= y >> 12;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xf02967d3u; else y ^= 0x7daf60a3u;
    y -= x >> 3;
    y *= 0x142fffa1u;
    return y ^ (y >> 16);
}
unsigned f6257(unsigned x)
{
    unsigned y = x * 0x422e1f2bu + 0xff9e411bu;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x441a22b9u; else y ^= 0x88050891u;
    y -= x >> 2;
    y *= 0xe3e703f7u;
    return y ^ (y >> 16);
}
unsigned f6258(unsigned x)
{
    unsigned y = x * 0x199290d1u + 0x5c6738c9u;
    y ^= y >> 10;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xbfb69bcfu; else y ^= 0x138d4aefu;
    y -= x >> 4;
    y *= 0x03d7e9fdu;
    return y ^ (y >> 16);
}
unsigned f6259(unsigned x)
{
    unsigned y = x * 0xa83656a7u + 0x57eda8e7u;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x23517c95u; else y ^= 0xcc1f533du;
    y -= x >> 4;
    y *= 0x52e13733u;
    return y ^ (y >> 16);
}
unsigned f6260(unsigned x)
{
    unsigned y = x * 0x8de7ca2du + 0x9552acf5u;
    y ^= y >> 3;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xbf647a8bu; else y ^= 0xebda68fbu;
    y -= x >> 3;
    y *= 0xe51d5d19u;
    return y ^ (y >> 16);
}
unsigned f6261(unsigned x)
{
    unsigned y = x * 0x5ef1d0e3u + 0x0b66fc73u;
    y ^= y >> 5;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xafb6b731u; else y ^= 0x5bbccfa9u;
    y -= x >> 7;
    y *= 0x1c60192fu;
    return y ^ (y >> 16);
}
unsigned f6262(unsigned x)
{
    unsigned y = x * 0x91ae3c49u + 0x053dcae1u;
    y ^= y >> 5;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x1a262007u; else y ^= 0x0aa1a6c7u;
    y -= x >> 3;
    y *= 0x4c8ed4f5u;
    return y ^ (y >> 16);
}
unsigned f6263(unsigned x)
{
    unsigned y = x * 0xe11b29dfu + 0xdf06a7bfu;
    y ^= y >> 4;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x39abce8du; else y ^= 0x335dc9d5u;
    y -= x >> 2;
    y *= 0xa22c05ebu;
    return y ^ (y >> 16);
}
unsigned f6264(unsigned x)
{
    unsigned y = x * 0x680b6325u + 0x96e65e8du;
    y ^= y >> 4;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x5ef36843u; else y ^= 0xfc73b053u;
    y -= x >> 7;
    y *= 0x302d8d91u;
    return y ^ (y >> 16);
}
unsigned f6265(unsigned x)
{
    unsigned y = x * 0x7149bd9bu + 0x7346d6cbu;
    y ^= y >> 15;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x569d7ea9u; else y ^= 0x7b964dc1u;
    y -= x >> 2;
    y *= 0x8ef61967u;
    return y ^ (y >> 16);
}
unsigned f6266(unsigned x)
{
    unsigned y = x * 0x57c77ac1u + 0xd7d5f3f9u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x0204ef3fu; else y ^= 0x24f2f19fu;
    y -= x >> 7;
    y *= 0x010982edu;
    return y ^ (y >> 16);
}
unsigned f6267(unsigned x)
{
    unsigned y = x * 0x06ada817u + 0x582b7597u;
    y ^= y >> 8;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x121f4385u; else y ^= 0xf9fa276du;
    y -= x >> 7;
    y *= 0xd2d42fa3u;
    return y ^ (y >> 16);
}
unsigned f6268(unsigned x)
{
    unsigned y = x * 0x63e97f1du + 0x1acdd725u;
    y ^= y >> 12;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xecd010fbu; else y ^= 0xd51f96abu;
    y -= x >> 3;
    y *= 0x519d7109u;
    return y ^ (y >> 16);
}
unsigned f6269(unsigned x)
{
    unsigned y = x * 0x608bc553u + 0x210e3023u;
    y ^= y >> 13;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x83c75921u; else y ^= 0xe7c8e2d9u;
    y -= x >> 1;
    y *= 0x727ce49fu;
    return y ^ (y >> 16);
}
unsigned f6270(unsigned x)
{
    unsigned y = x * 0x41132c39u + 0xf7f31411u;
    y ^= y >> 11;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x78c2e977u; else y ^= 0x55638b77u;
    y -= x >> 2;
    y *= 0xc4ead3e5u;
    return y ^ (y >> 16);
}
unsigned f6271(unsigned x)
{
    unsigned y = x * 0x1c79b14fu + 0x242a726fu;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x05cabb7du; else y ^= 0xba59cc05u;
    y -= x >> 6;
    y *= 0xc543945bu;
    return y ^ (y >> 16);
}
unsigned f6272(unsigned x)
{
    unsigned y = x * 0x439cfe15u + 0x36ba76bdu;
    y ^= y >> 10;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xf0c054b3u; else y ^= 0xcf5e7c03u;
    y -= x >> 4;
    y *= 0xc255e781u;
    return y ^ (y >> 16);
}
unsigned f6273(unsigned x)
{
    unsigned y = x * 0x6b59c80bu + 0x51e9687bu;
    y ^= y >> 10;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x08592699u; else y ^= 0x2947eef1u;
    y -= x >> 3;
    y *= 0x7dd45ad7u;
    return y ^ (y >> 16);
}
unsigned f6274(unsigned x)
{
    unsigned y = x * 0xc27230b1u + 0xed948b29u;
    y ^= y >> 15;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x755beeafu; else y ^= 0xc371d44fu;
    y -= x >> 5;
    y *= 0x2a41a7ddu;
    return y ^ (y >> 16);
}
unsigned f6275(unsigned x)
{
    unsigned y = x * 0xc1172587u + 0x4fedfe47u;
    y ^= y >> 10;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x3db91675u; else y ^= 0x7e5e179du;
    y -= x >> 5;
    y *= 0x99b01413u;
    return y ^ (y >> 16);
}
unsigned f6276(unsigned x)
{
    unsigned y = x * 0x2aacc00du + 0x63599d55u;
    y ^= y >> 14;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xdfd6136bu; else y ^= 0x760cc05bu;
    y -= x >> 4;
    y *= 0x076bd0f9u;
    return y ^ (y >> 16);
}
unsigned f6277(unsigned x)
{
    unsigned y = x * 0x9b21a5c3u + 0xc3e0dfd3u;
    y ^= y >> 13;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x9b23c711u; else y ^= 0xfb42d209u;
    y -= x >> 3;
    y *= 0x13685c0fu;
    return y ^ (y >> 16);
}
unsigned f6278(unsigned x)
{
    unsigned y = x * 0xbff16829u + 0xfe75b941u;
    y ^= y >> 8;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xffd7dee7u; else y ^= 0x80b82c27u;
    y -= x >> 2;
    y *= 0xf908ded5u;
    return y ^ (y >> 16);
}
unsigned f6279(unsigned x)
{
    unsigned y = x * 0x39a9e4bfu + 0x79fc791fu;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x6a61346du; else y ^= 0xe0e46a35u;
    y -= x >> 1;
    y *= 0xf39b8ecbu;
    return y ^ (y >> 16);
}
unsigned f6280(unsigned x)
{
    unsigned y = x * 0xc58ba505u + 0x4dd4aaedu;
    y ^= y >> 8;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x4fef2d23u; else y ^= 0x72e2c3b3u;
    y -= x >> 3;
    y *= 0xd1a00d71u;
    return y ^ (y >> 16);
}
unsigned f6281(unsigned x)
{
    unsigned y = x * 0xe79d3e7bu + 0xd358f62bu;
    y ^= y >> 10;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x68241a89u; else y ^= 0x64a4ec21u;
    y -= x >> 6;
    y *= 0x1cb0c847u;
    return y ^ (y >> 16);
}
unsigned f6282(unsigned x)
{
    unsigned y = x * 0x8c49b2a1u + 0xf78dfe59u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xfcca9a1fu; else y ^= 0x2e6cf2ffu;
    y -= x >> 5;
    y *= 0xa6a758cdu;
    return y ^ (y >> 16);
}
unsigned f6283(unsigned x)
{
    unsigned y = x * 0x2d61cef7u + 0xa7f842f7u;
    y ^= y >> 13;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0xab25f565u; else y ^= 0x9f4623cdu;
    y -= x >> 4;
    y *= 0xed53e483u;
    return y ^ (y >> 16);
}
unsigned f6284(unsigned x)
{
    unsigned y = x * 0xa1188cfdu + 0x1950ff85u;
    y ^= y >> 11;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xdb3581dbu; else y ^= 0x6bf4e60bu;
    y -= x >> 7;
    y *= 0x4cdf7ce9u;
    return y ^ (y >> 16);
}
unsigned f6285(unsigned x)
{
    unsigned y = x * 0x0a527233u + 0x88920b83u;
    y ^= y >> 4;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xd0030101u; else y ^= 0x41959d39u;
    y -= x >> 7;
    y *= 0x95b17f7fu;
    return y ^ (y >> 16);
}
unsigned f6286(unsigned x)
{
    unsigned y = x * 0x185ff019u + 0x6690ba71u;
    y ^= y >> 15;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xa8d40057u; else y ^= 0x92e288d7u;
    y -= x >> 1;
    y *= 0xfd6ff5c5u;
    return y ^ (y >> 16);
}
unsigned f6287(unsigned x)
{
    unsigned y = x * 0x10fac42fu + 0x0c1fbbcfu;
    y ^= y >> 7;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xa5d6395du; else y ^= 0x9ad8a465u;
    y -= x >> 5;
    y *= 0xbb72f53bu;
    return y ^ (y >> 16);
}
unsigned f6288(unsigned x)
{
    unsigned y = x * 0xb21e57f5u + 0x106ffb1du;
    y ^= y >> 15;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xb39ef193u; else y ^= 0xd1338763u;
    y -= x >> 1;
    y *= 0x9fc2ff61u;
    return y ^ (y >> 16);
}
unsigned f6289(unsigned x)
{
    unsigned y = x * 0x021320ebu + 0x95287fdbu;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x57955a79u; else y ^= 0x3cf84551u;
    y -= x >> 1;
    y *= 0xc87a61b7u;
    return y ^ (y >> 16);
}
unsigned f6290(unsigned x)
{
    unsigned y = x * 0x52c50091u + 0x436d4d89u;
    y ^= y >> 8;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0xc41ff18fu; else y ^= 0x1f074dafu;
    y -= x >> 2;
    y *= 0xf42195bdu;
    return y ^ (y >> 16);
}
unsigned f6291(unsigned x)
{
    unsigned y = x * 0x423ca467u + 0xbacd43a7u;
    y ^= y >> 7;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xce2ce055u; else y ^= 0x4a6d4bfdu;
    y -= x >> 1;
    y *= 0x005ea0f3u;
    return y ^ (y >> 16);
}
unsigned f6292(unsigned x)
{
    unsigned y = x * 0x0cd3e5edu + 0xc6cefdb5u;
    y ^= y >> 11;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xe66d5c4bu; else y ^= 0x99eb07bbu;
    y -= x >> 1;
    y *= 0x9b0f74d9u;
    return y ^ (y >> 16);
}
unsigned f6293(unsigned x)
{
    unsigned y = x * 0x467d2aa3u + 0x4194b333u;
    y ^= y >> 9;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0xc75c06f1u; else y ^= 0x39ec4469u;
    y -= x >> 4;
    y *= 0x38a74eefu;
    return y ^ (y >> 16);
}
unsigned f6294(unsigned x)
{
    unsigned y = x * 0xb735c409u + 0x09cf17a1u;
    y ^= y >> 13;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x6de64dc7u; else y ^= 0x63e5a187u;
    y -= x >> 4;
    y *= 0xb56718b5u;
    return y ^ (y >> 16);
}
unsigned f6295(unsigned x)
{
    unsigned y = x * 0xd37b4f9fu + 0x4ff73a7fu;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xdd50ca4du; else y ^= 0x9bd17a95u;
    y -= x >> 6;
    y *= 0xcfc8c7abu;
    return y ^ (y >> 16);
}
unsigned f6296(unsigned x)
{
    unsigned y = x * 0xcc5c16e5u + 0xaa87674du;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x4faea203u; else y ^= 0xf243c713u;
    y -= x >> 2;
    y *= 0x9935bd51u;
    return y ^ (y >> 16);
}
unsigned f6297(unsigned x)
{
    unsigned y = x * 0xab7a6f5bu + 0x4aab058bu;
    y ^= y >> 4;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x7b03e669u; else y ^= 0x2d4cfa81u;
    y -= x >> 1;
    y *= 0x3ee02727u;
    return y ^ (y >> 16);
}
unsigned f6298(unsigned x)
{
    unsigned y = x * 0x0e1b1a81u + 0x429d78b9u;
    y ^= y >> 7;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xafeaf4ffu; else y ^= 0x7823e45fu;
    y -= x >> 5;
    y *= 0xd7575eadu;
    return y ^ (y >> 16);
}
unsigned f6299(unsigned x)
{
    unsigned y = x * 0x0716a5d7u + 0x84b00057u;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x7954d745u; else y ^= 0x454e902du;
    y -= x >> 1;
    y *= 0x622f4963u;
    return y ^ (y >> 16);
}
unsigned f6300(unsigned x)
{
    unsigned y = x * 0x2a45caddu + 0x05ae97e5u;
    y ^= y >> 13;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x3dbca2bbu; else y ^= 0xd8c2256bu;
    y -= x >> 4;
    y *= 0x8dd2b8c9u;
    return y ^ (y >> 16);
}
unsigned f6301(unsigned x)
{
    unsigned y = x * 0xf4c0cf13u + 0xaf1bd6e3u;
    y ^= y >> 7;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xe0e5d8e1u; else y ^= 0x6731c799u;
    y -= x >> 7;
    y *= 0x5458ca5fu;
    return y ^ (y >> 16);
}
unsigned f6302(unsigned x)
{
    unsigned y = x * 0x5c09e3f9u + 0x7d7bd0d1u;
    y ^= y >> 14;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xb9fdc737u; else y ^= 0x4d847637u;
    y -= x >> 6;
    y *= 0xc2f547a5u;
    return y ^ (y >> 16);
}
unsigned f6303(unsigned x)
{
    unsigned y = x * 0x7afa870fu + 0xb4a5f52fu;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x0cb7e73du; else y ^= 0x8729ecc5u;
    y -= x >> 3;
    y *= 0x785c061bu;
    return y ^ (y >> 16);
}
unsigned f6304(unsigned x)
{
    unsigned y = x * 0xc60be1d5u + 0x6fd5ef7du;
    y ^= y >> 14;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xc4bd3e73u; else y ^= 0xabc682c3u;
    y -= x >> 4;
    y *= 0x452f4741u;
    return y ^ (y >> 16);
}
unsigned f6305(unsigned x)
{
    unsigned y = x * 0x195229cbu + 0x6cf3873bu;
    y ^= y >> 8;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x2986be59u; else y ^= 0x4c6e0bb1u;
    y -= x >> 4;
    y *= 0x0e511897u;
    return y ^ (y >> 16);
}
unsigned f6306(unsigned x)
{
    unsigned y = x * 0x01430071u + 0xba497fe9u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xcd7aa46fu; else y ^= 0xf665b70fu;
    y -= x >> 4;
    y *= 0x4bafb39du;
    return y ^ (y >> 16);
}
unsigned f6307(unsigned x)
{
    unsigned y = x * 0x041ed347u + 0x53a37907u;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xcde4da35u; else y ^= 0x5d24f05du;
    y -= x >> 3;
    y *= 0x6ee4ddd3u;
    return y ^ (y >> 16);
}
unsigned f6308(unsigned x)
{
    unsigned y = x * 0x1c953bcdu + 0xaf8ace15u;
    y ^= y >> 10;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xc222552bu; else y ^= 0xa70d3f1bu;
    y -= x >> 5;
    y *= 0xd3c048b9u;
    return y ^ (y >> 16);
}
unsigned f6309(unsigned x)
{
    unsigned y = x * 0x36fc5f83u + 0x2f1a7693u;
    y ^= y >> 6;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x271776d1u; else y ^= 0x801126c9u;
    y -= x >> 6;
    y *= 0xc994f1cfu;
    return y ^ (y >> 16);
}
unsigned f6310(unsigned x)
{
    unsigned y = x * 0x09334fe9u + 0x42a1e601u;
    y ^= y >> 4;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xd8c96ca7u; else y ^= 0xdb4206e7u;
    y -= x >> 3;
    y *= 0x76e18295u;
    return y ^ (y >> 16);
}
unsigned f6311(unsigned x)
{
    unsigned y = x * 0x3a076a7fu + 0x530eebdfu;
    y ^= y >> 12;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xf6b2902du; else y ^= 0x1ffcfaf5u;
    y -= x >> 1;
    y *= 0x01abb08bu;
    return y ^ (y >> 16);
}
unsigned f6312(unsigned x)
{
    unsigned y = x * 0x2fb4b8c5u + 0x0bd693adu;
    y ^= y >> 11;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x9029c6e3u; else y ^= 0x512eba73u;
    y -= x >> 2;
    y *= 0x35a69d31u;
    return y ^ (y >> 16);
}
unsigned f6313(unsigned x)
{
    unsigned y = x * 0x35d9503bu + 0xead504ebu;
    y ^= y >> 12;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x5cf4e249u; else y ^= 0x7ce678e1u;
    y -= x >> 4;
    y *= 0x05fc3607u;
    return y ^ (y >> 16);
}
unsigned f6314(unsigned x)
{
    unsigned y = x * 0xa9f3b261u + 0xf35c6319u;
    y ^= y >> 9;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xc2ddffdfu; else y ^= 0xe02fc5bfu;
    y -= x >> 7;
    y *= 0x7351948du;
    return y ^ (y >> 16);
}
unsigned f6315(unsigned x)
{
    unsigned y = x * 0xb2442cb7u + 0x776aadb7u;
    y ^= y >> 15;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x2be3e925u; else y ^= 0x96eb6c8du;
    y -= x >> 1;
    y *= 0xbf5e5e43u;
    return y ^ (y >> 16);
}
unsigned f6316(unsigned x)
{
    unsigned y = x * 0x5da938bdu + 0x0dbea045u;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x695d739bu; else y ^= 0xd91f54cbu;
    y -= x >> 7;
    y *= 0x1e2f24a9u;
    return y ^ (y >> 16);
}
unsigned f6317(unsigned x)
{
    unsigned y = x * 0x1bcedbf3u + 0x6d439243u;
    y ^= y >> 14;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x3f27e0c1u; else y ^= 0x9ef561f9u;
    y -= x >> 4;
    y *= 0x71eac53fu;
    return y ^ (y >> 16);
}
unsigned f6318(unsigned x)
{
    unsigned y = x * 0xf3c907d9u + 0xf60c5731u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x66b83e17u; else y ^= 0x7a615397u;
    y -= x >> 6;
    y *= 0xc0b2c985u;
    return y ^ (y >> 16);
}
unsigned f6319(unsigned x)
{
    unsigned y = x * 0xebf0f9efu + 0x9dd51e8fu;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x14a7c51du; else y ^= 0x7925a525u;
    y -= x >> 4;
    y *= 0x2cf6c6fbu;
    return y ^ (y >> 16);
}
unsigned f6320(unsigned x)
{
    unsigned y = x * 0x689d9bb5u + 0xb1c453ddu;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x7c133b53u; else y ^= 0x63af6e23u;
    y -= x >> 5;
    y *= 0xf752bf21u;
    return y ^ (y >> 16);
}
unsigned f6321(unsigned x)
{
    unsigned y = x * 0x100ee2abu + 0xd8e27e9bu;
    y ^= y >> 12;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xa1e55239u; else y ^= 0x9d014211u;
    y -= x >> 7;
    y *= 0xa5d07f77u;
    return y ^ (y >> 16);
}
unsigned f6322(unsigned x)
{
    unsigned y = x * 0xb0a43051u + 0xea812249u;
    y ^= y >> 8;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x3ee4074fu; else y ^= 0xb5a5106fu;
    y -= x >> 7;
    y *= 0x8724017du;
    return y ^ (y >> 16);
}
unsigned f6323(unsigned x)
{
    unsigned y = x * 0xeb35b227u + 0xf1889e67u;
    y ^= y >> 11;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x22190415u; else y ^= 0x5f5d04bdu;
    y -= x >> 5;
    y *= 0x993acab3u;
    return y ^ (y >> 16);
}
unsigned f6324(unsigned x)
{
    unsigned y = x * 0xae28c1adu + 0x09650e75u;
    y ^= y >> 3;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xadecfe0bu; else y ^= 0x490b667bu;
    y -= x >> 4;
    y *= 0x11364c99u;
    return y ^ (y >> 16);
}
unsigned f6325(unsigned x)
{
    unsigned y = x * 0x0e974463u + 0x130a29f3u;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x590e16b1u; else y ^= 0x72097929u;
    y -= x >> 6;
    y *= 0x8fa944afu;
    return y ^ (y >> 16);
}
unsigned f6326(unsigned x)
{
    unsigned y = x * 0x73a20bc9u + 0x80462461u;
    y ^= y >> 14;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xc0f93b87u; else y ^= 0x29e55c47u;
    y -= x >> 3;
    y *= 0x1eb01c75u;
    return y ^ (y >> 16);
}
unsigned f6327(unsigned x)
{
    unsigned y = x * 0x84c6355fu + 0x115b8d3fu;
    y ^= y >> 8;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x86be860du; else y ^= 0x253eeb55u;
    y -= x >> 1;
    y *= 0xa03c496bu;
    return y ^ (y >> 16);
}
unsigned f6328(unsigned x)
{
    unsigned y = x * 0x8ecd8aa5u + 0x4c9a300du;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x0f589bc3u; else y ^= 0x423b9dd3u;
    y -= x >> 4;
    y *= 0x01aaad11u;
    return y ^ (y >> 16);
}
unsigned f6329(unsigned x)
{
    unsigned y = x * 0x4bb1e11bu + 0x216ef44bu;
    y ^= y >> 8;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x07af0e29u; else y ^= 0xb6c96741u;
    y -= x >> 6;
    y *= 0x8e7cf4e7u;
    return y ^ (y >> 16);
}
unsigned f6330(unsigned x)
{
    unsigned y = x * 0xd88b7a41u + 0x8022bd79u;
    y ^= y >> 15;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x691bbabfu; else y ^= 0xe0a8971fu;
    y -= x >> 2;
    y *= 0xc6cdfa6du;
    return y ^ (y >> 16);
}
unsigned f6331(unsigned x)
{
    unsigned y = x * 0x59626397u + 0x25404b17u;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x5e0b2b05u; else y ^= 0xbaf4b8edu;
    y -= x >> 3;
    y *= 0x5ed92323u;
    return y ^ (y >> 16);
}
unsigned f6332(unsigned x)
{
    unsigned y = x * 0x057ad69du + 0x5b5918a5u;
    y ^= y >> 9;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xff0ff47bu; else y ^= 0x86a4742bu;
    y -= x >> 5;
    y *= 0x33acc089u;
    return y ^ (y >> 16);
}
unsigned f6333(unsigned x)
{
    unsigned y = x * 0x477498d3u + 0x77a13da3u;
    y ^= y >> 4;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x1f8118a1u; else y ^= 0x6b386c59u;
    y -= x >> 7;
    y *= 0x3ddf701fu;
    return y ^ (y >> 16);
}
unsigned f6334(unsigned x)
{
    unsigned y = x * 0xf3555bb9u + 0x459a4d91u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x757b64f7u; else y ^= 0x2a9120f7u;
    y -= x >> 1;
    y *= 0x8de07b65u;
    return y ^ (y >> 16);
}
unsigned f6335(unsigned x)
{
    unsigned y = x * 0x81561ccfu + 0xe3c537efu;
    y ^= y >> 12;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x03ddd2fdu; else y ^= 0x66a3cd85u;
    y -= x >> 7;
    y *= 0x563b37dbu;
    return y ^ (y >> 16);
}
unsigned f6336(unsigned x)
{
    unsigned y = x * 0x6f0b8595u + 0xaf13283du;
    y ^= y >> 12;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xfd98e833u; else y ^= 0xd9864983u;
    y -= x >> 1;
    y *= 0xa6e56701u;
    return y ^ (y >> 16);
}
unsigned f6337(unsigned x)
{
    unsigned y = x * 0x91414b8bu + 0x348d65fbu;
    y ^= y >> 11;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x10691619u; else y ^= 0x3009e871u;
    y -= x >> 7;
    y *= 0xf1709657u;
    return y ^ (y >> 16);
}
unsigned f6338(unsigned x)
{
    unsigned y = x * 0xefa09031u + 0xa86c34a9u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x51d41a2fu; else y ^= 0x64dd59cfu;
    y -= x >> 5;
    y *= 0x68b67f5du;
    return y ^ (y >> 16);
}
unsigned f6339(unsigned x)
{
    unsigned y = x * 0xe7f94107u + 0x8794b3c7u;
    y ^= y >> 7;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x9c015df5u; else y ^= 0x75ed891du;
    y -= x >> 7;
    y *= 0xff586793u;
    return y ^ (y >> 16);
}
unsigned f6340(unsigned x)
{
    unsigned y = x * 0x81c6778du + 0xbc35bed5u;
    y ^= y >> 9;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x30c556ebu; else y ^= 0x877d7ddbu;
    y -= x >> 1;
    y *= 0xdf298079u;
    return y ^ (y >> 16);
}
unsigned f6341(unsigned x)
{
    unsigned y = x * 0x3b45d943u + 0x4ffbcd53u;
    y ^= y >> 5;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xa7f7e691u; else y ^= 0xf02d3b89u;
    y -= x >> 5;
    y *= 0xe05c478fu;
    return y ^ (y >> 16);
}
unsigned f6342(unsigned x)
{
    unsigned y = x * 0xe039f7a9u + 0x5613d2c1u;
    y ^= y >> 15;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xb2edba67u; else y ^= 0xaee7a1a7u;
    y -= x >> 6;
    y *= 0x7a0ae655u;
    return y ^ (y >> 16);
}
unsigned f6343(unsigned x)
{
    unsigned y = x * 0x572fb03fu + 0xb4f51e9fu;
    y ^= y >> 6;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xc9acabedu; else y ^= 0x5f6f4bb5u;
    y -= x >> 4;
    y *= 0x0e72924bu;
    return y ^ (y >> 16);
}
unsigned f6344(unsigned x)
{
    unsigned y = x * 0x74de8c85u + 0xc3aa3c6du;
    y ^= y >> 3;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x973320a3u; else y ^= 0x54027133u;
    y -= x >> 1;
    y *= 0x03f9ecf1u;
    return y ^ (y >> 16);
}
unsigned f6345(unsigned x)
{
    unsigned y = x * 0xfdfc21fbu + 0xb810d3abu;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0xa0ea6a09u; else y ^= 0xfa4dc5a1u;
    y -= x >> 4;
    y *= 0x00da63c7u;
    return y ^ (y >> 16);
}
unsigned f6346(unsigned x)
{
    unsigned y = x * 0xbe9a7221u + 0x9b4887d9u;
    y ^= y >> 11;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x621c259fu; else y ^= 0x8fa6587fu;
    y -= x >> 4;
    y *= 0x8a04904du;
    return y ^ (y >> 16);
}
unsigned f6347(unsigned x)
{
    unsigned y = x * 0x32e94a77u + 0x4f48d877u;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x97029ce5u; else y ^= 0x5442754du;
    y -= x >> 7;
    y *= 0x66979803u;
    return y ^ (y >> 16);
}
unsigned f6348(unsigned x)
{
    unsigned y = x * 0x57f2a47du + 0x14560105u;
    y ^= y >> 9;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xebcc255bu; else y ^= 0x56e9838bu;
    y -= x >> 5;
    y *= 0x30038c69u;
    return y ^ (y >> 16);
}
unsigned f6349(unsigned x)
{
    unsigned y = x * 0x0baa05b3u + 0x5eccd903u;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x62a98081u; else y ^= 0x8a52e6b9u;
    y -= x >> 2;
    y *= 0x93aecaffu;
    return y ^ (y >> 16);
}
unsigned f6350(unsigned x)
{
    unsigned y = x * 0x9a66df99u + 0x9d7db3f1u;
    y ^= y >> 14;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xb8bf3bd7u; else y ^= 0x8b2bde57u;
    y -= x >> 2;
    y *= 0xadb65d45u;
    return y ^ (y >> 16);
}
unsigned f6351(unsigned x)
{
    unsigned y = x * 0xe4a1efafu + 0x3e8e414fu;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x8c9210ddu; else y ^= 0x417c65e5u;
    y -= x >> 4;
    y *= 0xbd2158bbu;
    return y ^ (y >> 16);
}
unsigned f6352(unsigned x)
{
    unsigned y = x * 0x9a8d9f75u + 0xbc9a6c9du;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x39464513u; else y ^= 0xc9e314e3u;
    y -= x >> 4;
    y *= 0xf09f3ee1u;
    return y ^ (y >> 16);
}
unsigned f6353(unsigned x)
{
    unsigned y = x * 0x93e1646bu + 0x378c3d5bu;
    y ^= y >> 9;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xf0ca09f9u; else y ^= 0xc2dffed1u;
    y -= x >> 1;
    y *= 0x5fa95d37u;
    return y ^ (y >> 16);
}
unsigned f6354(unsigned x)
{
    unsigned y = x * 0xf8f02011u + 0x0462b709u;
    y ^= y >> 10;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xcbc2dd0fu; else y ^= 0xa826932fu;
    y -= x >> 2;
    y *= 0x1e9f2d3du;
    return y ^ (y >> 16);
}
unsigned f6355(unsigned x)
{
    unsigned y = x * 0xf6e17fe7u + 0x24dfb927u;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xf8d5e7d5u; else y ^= 0x41ae7d7du;
    y -= x >> 5;
    y *= 0xed35b473u;
    return y ^ (y >> 16);
}
unsigned f6356(unsigned x)
{
    unsigned y = x * 0xc3a65d6du + 0xabd4df35u;
    y ^= y >> 14;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x1da35fcbu; else y ^= 0xc5fb853bu;
    y -= x >> 6;
    y *= 0xf551e459u;
    return y ^ (y >> 16);
}
unsigned f6357(unsigned x)
{
    unsigned y = x * 0xf7001e23u + 0x248760b3u;
    y ^= y >> 10;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x0a8ce671u; else y ^= 0x16d46de9u;
    y -= x >> 1;
    y *= 0x9d25fa6fu;
    return y ^ (y >> 16);
}
unsigned f6358(unsigned x)
{
    unsigned y = x * 0x64b31389u + 0x1362f121u;
    y ^= y >> 6;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x471ee947u; else y ^= 0xe560d707u;
    y -= x >> 1;
    y *= 0x4229e035u;
    return y ^ (y >> 16);
}
unsigned f6359(unsigned x)
{
    unsigned y = x * 0xe0bbdb1fu + 0x03f39fffu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x67b501cdu; else y ^= 0x7e661c15u;
    y -= x >> 6;
    y *= 0xfb468b2bu;
    return y ^ (y >> 16);
}
unsigned f6360(unsigned x)
{
    unsigned y = x * 0x591fbe65u + 0x43deb8cdu;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xbdb15583u; else y ^= 0xf11b3493u;
    y -= x >> 6;
    y *= 0xef4c5cd1u;
    return y ^ (y >> 16);
}
unsigned f6361(unsigned x)
{
    unsigned y = x * 0xa9b012dbu + 0xd452a30bu;
    y ^= y >> 12;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x7a5ef5e9u; else y ^= 0x22cb9401u;
    y -= x >> 4;
    y *= 0x918c82a7u;
    return y ^ (y >> 16);
}
unsigned f6362(unsigned x)
{
    unsigned y = x * 0x2cd89a01u + 0x3325c239u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xf957407fu; else y ^= 0x9f4109dfu;
    y -= x >> 1;
    y *= 0xe12d562du;
    return y ^ (y >> 16);
}
unsigned f6363(unsigned x)
{
    unsigned y = x * 0x8150e157u + 0xd29c55d7u;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x4a023ec5u; else y ^= 0x81aca1adu;
    y -= x >> 5;
    y *= 0xc891bce3u;
    return y ^ (y >> 16);
}
unsigned f6364(unsigned x)
{
    unsigned y = x * 0xf748a25du + 0x5a8d5965u;
    y ^= y >> 15;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x688a063bu; else y ^= 0x1b8682ebu;
    y -= x >> 2;
    y *= 0xa0eb8849u;
    return y ^ (y >> 16);
}
unsigned f6365(unsigned x)
{
    unsigned y = x * 0xc8672293u + 0x8f5e6463u;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x95591861u; else y ^= 0xf69cd119u;
    y -= x >> 6;
    y *= 0xdad0d5dfu;
    return y ^ (y >> 16);
}
unsigned f6366(unsigned x)
{
    unsigned y = x * 0x54b59379u + 0xeb0e8a51u;
    y ^= y >> 3;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x0efbc2b7u; else y ^= 0xe5498bb7u;
    y -= x >> 6;
    y *= 0x8f6c6f25u;
    return y ^ (y >> 16);
}
unsigned f6367(unsigned x)
{
    unsigned y = x * 0x4b4c728fu + 0x02483aafu;
    y ^= y >> 7;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xccfc7ebdu; else y ^= 0xf7876e45u;
    y -= x >> 7;
    y *= 0x76a1299bu;
    return y ^ (y >> 16);
}
unsigned f6368(unsigned x)
{
    unsigned y = x * 0x985be955u + 0xab3220fdu;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0xeb1351f3u; else y ^= 0xcd5dd043u;
    y -= x >> 3;
    y *= 0x1d3846c1u;
    return y ^ (y >> 16);
}
unsigned f6369(unsigned x)
{
    unsigned y = x * 0x5ae72d4bu + 0xf57704bbu;
    y ^= y >> 3;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xeac02dd9u; else y ^= 0xcedb8531u;
    y -= x >> 2;
    y *= 0x6af2d417u;
    return y ^ (y >> 16);
}
unsigned f6370(unsigned x)
{
    unsigned y = x * 0xb34adff1u + 0x4abca969u;
    y ^= y >> 15;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xfe284fefu; else y ^= 0xbf98bc8fu;
    y -= x >> 7;
    y *= 0x43160b1du;
    return y ^ (y >> 16);
}
unsigned f6371(unsigned x)
{
    unsigned y = x * 0x20666ec7u + 0xf481ae87u;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xe1cea1b5u; else y ^= 0xdf77e1ddu;
    y -= x >> 3;
    y *= 0x7acab153u;
    return y ^ (y >> 16);
}
unsigned f6372(unsigned x)
{
    unsigned y = x * 0x0c00734du + 0xb81a6f95u;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x937f18abu; else y ^= 0xc41d7c9bu;
    y -= x >> 3;
    y *= 0x37677839u;
    return y ^ (y >> 16);
}
unsigned f6373(unsigned x)
{
    unsigned y = x * 0x47be1303u + 0xab44e413u;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x23851651u; else y ^= 0x3e571049u;
    y -= x >> 4;
    y *= 0x337e5d4fu;
    return y ^ (y >> 16);
}
unsigned f6374(unsigned x)
{
    unsigned y = x * 0x42c55f69u + 0xc38b7f81u;
    y ^= y >> 7;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x2204c827u; else y ^= 0x6468fc67u;
    y -= x >> 2;
    y *= 0x1c450a15u;
    return y ^ (y >> 16);
}
unsigned f6375(unsigned x)
{
    unsigned y = x * 0xdce2b5ffu + 0x606f115fu;
    y ^= y >> 6;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x750f87adu; else y ^= 0x2dfb5c75u;
    y -= x >> 1;
    y *= 0x61b0340bu;
    return y ^ (y >> 16);
}
unsigned f6376(unsigned x)
{
    unsigned y = x * 0x9ec92045u + 0x1c0fa52du;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xe4cb3a63u; else y ^= 0x601de7f3u;
    y -= x >> 1;
    y *= 0x2259fcb1u;
    return y ^ (y >> 16);
}
unsigned f6377(unsigned x)
{
    unsigned y = x * 0xf7c5b3bbu + 0xf7cc626bu;
    y ^= y >> 3;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x11c4b1c9u; else y ^= 0xc79ad261u;
    y -= x >> 5;
    y *= 0x810b5187u;
    return y ^ (y >> 16);
}
unsigned f6378(unsigned x)
{
    unsigned y = x * 0x9ffdf1e1u + 0x72126c99u;
    y ^= y >> 7;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x06450b5fu; else y ^= 0x5d90ab3fu;
    y -= x >> 4;
    y *= 0x5c804c0du;
    return y ^ (y >> 16);
}
unsigned f6379(unsigned x)
{
    unsigned y = x * 0x93112837u + 0xa852c337u;
    y ^= y >> 3;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xd64210a5u; else y ^= 0xde0b3e0du;
    y -= x >> 5;
    y *= 0x42bf91c3u;
    return y ^ (y >> 16);
}
unsigned f6380(unsigned x)
{
    unsigned y = x * 0xf1b4d03du + 0x4bd721c5u;
    y ^= y >> 5;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xfa41971bu; else y ^= 0x0213724bu;
    y -= x >> 6;
    y *= 0x401cb429u;
    return y ^ (y >> 16);
}
unsigned f6381(unsigned x)
{
    unsigned y = x * 0xa9a3ef73u + 0x51eddfc3u;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xf047e041u; else y ^= 0xe66e2b79u;
    y -= x >> 3;
    y *= 0x06bd90bfu;
    return y ^ (y >> 16);
}
unsigned f6382(unsigned x)
{
    unsigned y = x * 0xb9f97759u + 0xd7a4d0b1u;
    y ^= y >> 9;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x62a8f997u; else y ^= 0x9e022917u;
    y -= x >> 3;
    y *= 0x8e3ab105u;
    return y ^ (y >> 16);
}
unsigned f6383(unsigned x)
{
    unsigned y = x * 0x76cda56fu + 0x1f0b240fu;
    y ^= y >> 3;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x4f551c9du; else y ^= 0x729ce6a5u;
    y -= x >> 1;
    y *= 0xe3b2aa7bu;
    return y ^ (y >> 16);
}
unsigned f6384(unsigned x)
{
    unsigned y = x * 0x01ae6335u + 0xc7b2455du;
    y ^= y >> 9;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x9af80ed3u; else y ^= 0x588e7ba3u;
    y -= x >> 4;
    y *= 0x21687ea1u;
    return y ^ (y >> 16);
}
unsigned f6385(unsigned x)
{
    unsigned y = x * 0x754aa62bu + 0xdde5bc1bu;
    y ^= y >> 5;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xd20381b9u; else y ^= 0x89547b91u;
    y -= x >> 3;
    y *= 0x99c4faf7u;
    return y ^ (y >> 16);
}
unsigned f6386(unsigned x)
{
    unsigned y = x * 0xb168cfd1u + 0x03d20bc9u;
    y ^= y >> 5;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xc67c72cfu; else y ^= 0x874bd5efu;
    y -= x >> 3;
    y *= 0xdc5318fdu;
    return y ^ (y >> 16);
}
unsigned f6387(unsigned x)
{
    unsigned y = x * 0x79000da7u + 0x3d9293e7u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xec238b95u; else y ^= 0xe821b63du;
    y -= x >> 3;
    y *= 0x8c0f5e33u;
    return y ^ (y >> 16);
}
unsigned f6388(unsigned x)
{
    unsigned y = x * 0x5f0cb92du + 0xbcde6ff5u;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xfd50818bu; else y ^= 0x9d7b63fbu;
    y -= x >> 5;
    y *= 0xb5223c19u;
    return y ^ (y >> 16);
}
unsigned f6389(unsigned x)
{
    unsigned y = x * 0xff77b7e3u + 0xdacc5773u;
    y ^= y >> 4;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x41987631u; else y ^= 0xfb0d22a9u;
    y -= x >> 5;
    y *= 0x9cdd702fu;
    return y ^ (y >> 16);
}
unsigned f6390(unsigned x)
{
    unsigned y = x * 0xe828db49u + 0x2de57de1u;
    y ^= y >> 5;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0xf4175707u; else y ^= 0xdf1811c7u;
    y -= x >> 5;
    y *= 0x999463f5u;
    return y ^ (y >> 16);
}
unsigned f6391(unsigned x)
{
    unsigned y = x * 0x931c40dfu + 0xc87f72bfu;
    y ^= y >> 13;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x71f43d8du; else y ^= 0x16070cd5u;
    y -= x >> 3;
    y *= 0x88a78cebu;
    return y ^ (y >> 16);
}
unsigned f6392(unsigned x)
{
    unsigned y = x * 0x9512b225u + 0x1715018du;
    y ^= y >> 14;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x3a78cf43u; else y ^= 0xc3a28b53u;
    y -= x >> 1;
    y *= 0xa7dacc91u;
    return y ^ (y >> 16);
}
unsigned f6393(unsigned x)
{
    unsigned y = x * 0xdd35049bu + 0x001611cbu;
    y ^= y >> 14;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x10d39da9u; else y ^= 0x3c1380c1u;
    y -= x >> 7;
    y *= 0x1bced067u;
    return y ^ (y >> 16);
}
unsigned f6394(unsigned x)
{
    unsigned y = x * 0x40c279c1u + 0xbe6686f9u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xec5d863fu; else y ^= 0xb4ad3c9fu;
    y -= x >> 1;
    y *= 0xf83571edu;
    return y ^ (y >> 16);
}
unsigned f6395(unsigned x)
{
    unsigned y = x * 0xc2a21f17u + 0xe5842097u;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x86fa1285u; else y ^= 0x80364a6du;
    y -= x >> 7;
    y *= 0x5f1916a3u;
    return y ^ (y >> 16);
}
unsigned f6396(unsigned x)
{
    unsigned y = x * 0xc16f2e1du + 0x020b5a25u;
    y ^= y >> 11;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x71ead7fbu; else y ^= 0x942851abu;
    y -= x >> 6;
    y *= 0xf34f1009u;
    return y ^ (y >> 16);
}
unsigned f6397(unsigned x)
{
    unsigned y = x * 0xa7586c53u + 0xcb134b23u;
    y ^= y >> 12;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x582dd821u; else y ^= 0xcc1ef5d9u;
    y -= x >> 4;
    y *= 0x96ecfb9fu;
    return y ^ (y >> 16);
}
unsigned f6398(unsigned x)
{
    unsigned y = x * 0x8dea8b39u + 0xc8988711u;
    y ^= y >> 15;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xaa3ee077u; else y ^= 0x366db677u;
    y -= x >> 1;
    y *= 0xf15922e5u;
    return y ^ (y >> 16);
}
unsigned f6399(unsigned x)
{
    unsigned y = x * 0xb49d884fu + 0x20eefd6fu;
    y ^= y >> 11;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x09d3ea7du; else y ^= 0x9894cf05u;
    y -= x >> 5;
    y *= 0xb14ddb5bu;
    return y ^ (y >> 16);
}
unsigned f6400(unsigned x)
{
    unsigned y = x * 0x5bbd0d15u + 0xdaf2d9bdu;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x9cec7bb3u; else y ^= 0xbc0d1703u;
    y -= x >> 6;
    y *= 0x9de7e681u;
    return y ^ (y >> 16);
}
unsigned f6401(unsigned x)
{
    unsigned y = x * 0xbe03cf0bu + 0xbc70637bu;
    y ^= y >> 12;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xa64c0599u; else y ^= 0xe3a2e1f1u;
    y -= x >> 2;
    y *= 0x7e97d1d7u;
    return y ^ (y >> 16);
}
unsigned f6402(unsigned x)
{
    unsigned y = x * 0x3201efb1u + 0xf3fade29u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x8e3745afu; else y ^= 0x7757df4fu;
    y -= x >> 6;
    y *= 0x5c8e56ddu;
    return y ^ (y >> 16);
}
unsigned f6403(unsigned x)
{
    unsigned y = x * 0x21265c87u + 0x632a6947u;
    y ^= y >> 12;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x990ca575u; else y ^= 0x7083fa9du;
    y -= x >> 5;
    y *= 0xd0fbbb13u;
    return y ^ (y >> 16);
}
unsigned f6404(unsigned x)
{
    unsigned y = x * 0x2d032f0du + 0x91f8e055u;
    y ^= y >> 3;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x120f9a6bu; else y ^= 0xc9ad3b5bu;
    y -= x >> 5;
    y *= 0xaa3a2ff9u;
    return y ^ (y >> 16);
}
unsigned f6405(unsigned x)
{
    unsigned y = x * 0xbc250cc3u + 0x85b5bad3u;
    y ^= y >> 3;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x5f7f0611u; else y ^= 0x1d4ea509u;
    y -= x >> 5;
    y *= 0x5ebb330fu;
    return y ^ (y >> 16);
}
unsigned f6406(unsigned x)
{
    unsigned y = x * 0xee958729u + 0xd5c8ec41u;
    y ^= y >> 3;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x79ce95e7u; else y ^= 0x24861727u;
    y -= x >> 3;
    y *= 0x374fedd5u;
    return y ^ (y >> 16);
}
unsigned f6407(unsigned x)
{
    unsigned y = x * 0xd6e07bbfu + 0xd63cc41fu;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x4a9b236du; else y ^= 0xda612d35u;
    y -= x >> 1;
    y *= 0x032495cbu;
    return y ^ (y >> 16);
}
unsigned f6408(unsigned x)
{
    unsigned y = x * 0x77347405u + 0x7bc6cdedu;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xb8b21423u; else y ^= 0x1a411eb3u;
    y -= x >> 7;
    y *= 0x3686cc71u;
    return y ^ (y >> 16);
}
unsigned f6409(unsigned x)
{
    unsigned y = x * 0x9af6057bu + 0x26c7b12bu;
    y ^= y >> 15;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x4d43b989u; else y ^= 0x8f8d9f21u;
    y -= x >> 6;
    y *= 0xba4eff47u;
    return y ^ (y >> 16);
}
unsigned f6410(unsigned x)
{
    unsigned y = x * 0xe3de31a1u + 0xba7a1159u;
    y ^= y >> 10;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x9b18b11fu; else y ^= 0x2aaebdffu;
    y -= x >> 3;
    y *= 0x1c84c7cdu;
    return y ^ (y >> 16);
}
unsigned f6411(unsigned x)
{
    unsigned y = x * 0x767bc5f7u + 0xbb486df7u;
    y ^= y >> 4;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x93624465u; else y ^= 0xfb05c6cdu;
    y -= x >> 1;
    y *= 0x73964b83u;
    return y ^ (y >> 16);
}
unsigned f6412(unsigned x)
{
    unsigned y = x * 0x4cafbbfdu + 0x93020285u;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xec7dc8dbu; else y ^= 0xb75d210bu;
    y -= x >> 1;
    y *= 0xcc3a9be9u;
    return y ^ (y >> 16);
}
unsigned f6413(unsigned x)
{
    unsigned y = x * 0x857c9933u + 0xfb66a683u;
    y ^= y >> 8;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x5dc30001u; else y ^= 0x56073039u;
    y -= x >> 5;
    y *= 0x96d7167fu;
    return y ^ (y >> 16);
}
unsigned f6414(unsigned x)
{
    unsigned y = x * 0xc040cf19u + 0xdf41ad71u;
    y ^= y >> 15;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xe8357757u; else y ^= 0x4ba433d7u;
    y -= x >> 7;
    y *= 0xebffc4c5u;
    return y ^ (y >> 16);
}
unsigned f6415(unsigned x)
{
    unsigned y = x * 0xde341b2fu + 0x300bc6cfu;
    y ^= y >> 3;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x5eb0e85du; else y ^= 0x4b472765u;
    y -= x >> 7;
    y *= 0xd86abc3bu;
    return y ^ (y >> 16);
}
unsigned f6416(unsigned x)
{
    unsigned y = x * 0x17bfe6f5u + 0x29cbde1du;
    y ^= y >> 14;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x10e89893u; else y ^= 0x2471a263u;
    y -= x >> 3;
    y *= 0xdf6e7e61u;
    return y ^ (y >> 16);
}
unsigned f6417(unsigned x)
{
    unsigned y = x * 0x5c0aa7ebu + 0xb8aefadbu;
    y ^= y >> 9;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x9351b979u; else y ^= 0x8b1eb851u;
    y -= x >> 7;
    y *= 0xb7e358b7u;
    return y ^ (y >> 16);
}
unsigned f6418(unsigned x)
{
    unsigned y = x * 0x1fce3f91u + 0x1b8f2089u;
    y ^= y >> 8;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x4ad0c88fu; else y ^= 0xa3d4d8afu;
    y -= x >> 7;
    y *= 0xa1ffc4bdu;
    return y ^ (y >> 16);
}
unsigned f6419(unsigned x)
{
    unsigned y = x * 0x45515b67u + 0xe4612ea7u;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x55c1ef55u; else y ^= 0x0976aefdu;
    y -= x >> 4;
    y *= 0xc587c7f3u;
    return y ^ (y >> 16);
}
unsigned f6420(unsigned x)
{
    unsigned y = x * 0x521bd4edu + 0x0b41c0b5u;
    y ^= y >> 13;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xd4b4634bu; else y ^= 0x1c4b02bbu;
    y -= x >> 7;
    y *= 0x7e6753d9u;
    return y ^ (y >> 16);
}
unsigned f6421(unsigned x)
{
    unsigned y = x * 0xe7be11a3u + 0x5a990e33u;
    y ^= y >> 13;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x23f0c5f1u; else y ^= 0xb1739769u;
    y -= x >> 4;
    y *= 0x8a8fa5efu;
    return y ^ (y >> 16);
}
unsigned f6422(unsigned x)
{
    unsigned y = x * 0x1bc36309u + 0xfa8dcaa1u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x7ba284c7u; else y ^= 0x1fcb0c87u;
    y -= x >> 3;
    y *= 0x5eafa7b5u;
    return y ^ (y >> 16);
}
unsigned f6423(unsigned x)
{
    unsigned y = x * 0x07a7669fu + 0xbfbf057fu;
    y ^= y >> 3;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x573c394du; else y ^= 0x1ae1bd95u;
    y -= x >> 5;
    y *= 0xb01f4eabu;
    return y ^ (y >> 16);
}
unsigned f6424(unsigned x)
{
    unsigned y = x * 0x6c6665e5u + 0x0cfd0a4du;
    y ^= y >> 4;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x256f0903u; else y ^= 0x3e91a213u;
    y -= x >> 5;
    y *= 0x3115fc51u;
    return y ^ (y >> 16);
}
unsigned f6425(unsigned x)
{
    unsigned y = x * 0xbe00b65bu + 0x0179408bu;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0xc8cd0569u; else y ^= 0x8d612d81u;
    y -= x >> 7;
    y *= 0xc103de27u;
    return y ^ (y >> 16);
}
unsigned f6426(unsigned x)
{
    unsigned y = x * 0x0a091981u + 0x44a50bb9u;
    y ^= y >> 4;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x8dee8bffu; else y ^= 0xe1ad2f5fu;
    y -= x >> 2;
    y *= 0x9da64dadu;
    return y ^ (y >> 16);
}
unsigned f6427(unsigned x)
{
    unsigned y = x * 0x21161cd7u + 0x76b7ab57u;
    y ^= y >> 10;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x1eb2a645u; else y ^= 0x5d51b32du;
    y -= x >> 6;
    y *= 0xa22f3063u;
    return y ^ (y >> 16);
}
unsigned f6428(unsigned x)
{
    unsigned y = x * 0xe5ae79ddu + 0x10931ae5u;
    y ^= y >> 6;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xd2f269bbu; else y ^= 0xad49e06bu;
    y -= x >> 6;
    y *= 0x089757c9u;
    return y ^ (y >> 16);
}
unsigned f6429(unsigned x)
{
    unsigned y = x * 0xd4087613u + 0xbf7ff1e3u;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x3dbf57e1u; else y ^= 0x6e7eda99u;
    y -= x >> 1;
    y *= 0x9df3e15fu;
    return y ^ (y >> 16);
}
unsigned f6430(unsigned x)
{
    unsigned y = x * 0x6cb442f9u + 0xf8f843d1u;
    y ^= y >> 15;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x2b04be37u; else y ^= 0x96bda137u;
    y -= x >> 2;
    y *= 0x9d6696a5u;
    return y ^ (y >> 16);
}
unsigned f6431(unsigned x)
{
    unsigned y = x * 0x59095e0fu + 0x1079802fu;
    y ^= y >> 13;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x1c24163du; else y ^= 0x688befc5u;
    y -= x >> 7;
    y *= 0x9e014d1bu;
    return y ^ (y >> 16);
}
unsigned f6432(unsigned x)
{
    unsigned y = x * 0x92eef0d5u + 0x7515527du;
    y ^= y >> 13;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xe2e46573u; else y ^= 0x9a541dc3u;
    y -= x >> 6;
    y *= 0xdeb44641u;
    return y ^ (y >> 16);
}
unsigned f6433(unsigned x)
{
    unsigned y = x * 0xc25730cbu + 0x5639823bu;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xf0cc9d59u; else y ^= 0xe91ffeb1u;
    y -= x >> 3;
    y *= 0xf01f8f97u;
    return y ^ (y >> 16);
}
unsigned f6434(unsigned x)
{
    unsigned y = x * 0x1185bf71u + 0xb6e6d2e9u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x7dc0fb6fu; else y ^= 0xbcdac20fu;
    y -= x >> 4;
    y *= 0xf6df629du;
    return y ^ (y >> 16);
}
unsigned f6435(unsigned x)
{
    unsigned y = x * 0x1df90a47u + 0x5c4ee407u;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x7b7b6935u; else y ^= 0xbfd1d35du;
    y -= x >> 5;
    y *= 0xb1ab84d3u;
    return y ^ (y >> 16);
}
unsigned f6436(unsigned x)
{
    unsigned y = x * 0x168eaacdu + 0xf8911115u;
    y ^= y >> 7;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x9436dc2bu; else y ^= 0xc4ecba1bu;
    y -= x >> 3;
    y *= 0xc561a7b9u;
    return y ^ (y >> 16);
}
unsigned f6437(unsigned x)
{
    unsigned y = x * 0xb83ac683u + 0xe40e5193u;
    y ^= y >> 6;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xe1a5b5d1u; else y ^= 0xffd3f9c9u;
    y -= x >> 7;
    y *= 0xbdd2c8cfu;
    return y ^ (y >> 16);
}
unsigned f6438(unsigned x)
{
    unsigned y = x * 0x616a6ee9u + 0x978c1901u;
    y ^= y >> 6;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xce0b23a7u; else y ^= 0xd7fef1e7u;
    y -= x >> 2;
    y *= 0x64eb9195u;
    return y ^ (y >> 16);
}
unsigned f6439(unsigned x)
{
    unsigned y = x * 0x10e9017fu + 0x571e36dfu;
    y ^= y >> 13;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x5c0f7f2du; else y ^= 0x7360bdf5u;
    y -= x >> 7;
    y *= 0xba8fb78bu;
    return y ^ (y >> 16);
}
unsigned f6440(unsigned x)
{
    unsigned y = x * 0x87e087c5u + 0x098fb6adu;
    y ^= y >> 15;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x12a7ade3u; else y ^= 0xe72c1573u;
    y -= x >> 5;
    y *= 0xa6405c31u;
    return y ^ (y >> 16);
}
unsigned f6441(unsigned x)
{
    unsigned y = x * 0x1f4d173bu + 0x81c2bfebu;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xb1278149u; else y ^= 0xbce62be1u;
    y -= x >> 5;
    y *= 0xa0656d07u;
    return y ^ (y >> 16);
}
unsigned f6442(unsigned x)
{
    unsigned y = x * 0xdffb3161u + 0x773f7619u;
    y ^= y >> 12;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xcc5716dfu; else y ^= 0x97c090bfu;
    y -= x >> 3;
    y *= 0xbbd2038du;
    return y ^ (y >> 16);
}
unsigned f6443(unsigned x)
{
    unsigned y = x * 0x40e923b7u + 0x80e9d8b7u;
    y ^= y >> 13;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x38233825u; else y ^= 0x31f20f8du;
    y -= x >> 6;
    y *= 0xd8dbc543u;
    return y ^ (y >> 16);
}
unsigned f6444(unsigned x)
{
    unsigned y = x * 0x4aa367bdu + 0x8896a345u;
    y ^= y >> 9;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xda40ba9bu; else y ^= 0x13868fcbu;
    y -= x >> 4;
    y *= 0x121d43a9u;
    return y ^ (y >> 16);
}
unsigned f6445(unsigned x)
{
    unsigned y = x * 0xeef402f3u + 0xcff72d43u;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xe0dadfc1u; else y ^= 0x3bddf4f9u;
    y -= x >> 2;
    y *= 0xcfbb5c3fu;
    return y ^ (y >> 16);
}
unsigned f6446(unsigned x)
{
    unsigned y = x * 0xdafce6d9u + 0xaf144a31u;
    y ^= y >> 10;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x8d24b517u; else y ^= 0xecd1fe97u;
    y -= x >> 1;
    y *= 0x10c59885u;
    return y ^ (y >> 16);
}
unsigned f6447(unsigned x)
{
    unsigned y = x * 0x169550efu + 0x2250298fu;
    y ^= y >> 11;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x7c65741du; else y ^= 0xca3b2825u;
    y -= x >> 6;
    y *= 0x93098dfbu;
    return y ^ (y >> 16);
}
unsigned f6448(unsigned x)
{
    unsigned y = x * 0x16822ab5u + 0xf9a736ddu;
    y ^= y >> 7;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xcad7e253u; else y ^= 0x024c8923u;
    y -= x >> 5;
    y *= 0x40713e21u;
    return y ^ (y >> 16);
}
unsigned f6449(unsigned x)
{
    unsigned y = x * 0xafe169abu + 0x74a7f99bu;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x4274b139u; else y ^= 0x22feb511u;
    y -= x >> 3;
    y *= 0xddc47677u;
    return y ^ (y >> 16);
}
unsigned f6450(unsigned x)
{
    unsigned y = x * 0x49e06f51u + 0x3e59f549u;
    y ^= y >> 8;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x347fde4fu; else y ^= 0x0e819b6fu;
    y -= x >> 6;
    y *= 0x1165307du;
    return y ^ (y >> 16);
}
unsigned f6451(unsigned x)
{
    unsigned y = x * 0xef956927u + 0x820b8967u;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x4f711315u; else y ^= 0x1c6d67bdu;
    y -= x >> 4;
    y *= 0xa95ef1b3u;
    return y ^ (y >> 16);
}
unsigned f6452(unsigned x)
{
    unsigned y = x * 0x2e93b0adu + 0x25bed175u;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xeb8f050bu; else y ^= 0x4f2a617bu;
    y -= x >> 6;
    y *= 0x3ee12b99u;
    return y ^ (y >> 16);
}
unsigned f6453(unsigned x)
{
    unsigned y = x * 0x2f932b63u + 0x88ad84f3u;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x9755d5b1u; else y ^= 0x8cc7cc29u;
    y -= x >> 5;
    y *= 0x21fc9bafu;
    return y ^ (y >> 16);
}
unsigned f6454(unsigned x)
{
    unsigned y = x * 0xdd42aac9u + 0x641bd761u;
    y ^= y >> 3;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x51807287u; else y ^= 0x7039c747u;
    y -= x >> 4;
    y *= 0x8b3bab75u;
    return y ^ (y >> 16);
}
unsigned f6455(unsigned x)
{
    unsigned y = x * 0x6a1d4c5fu + 0x0a72583fu;
    y ^= y >> 8;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x894cf50du; else y ^= 0x7bb62e55u;
    y -= x >> 3;
    y *= 0x996dd06bu;
    return y ^ (y >> 16);
}
unsigned f6456(unsigned x)
{
    unsigned y = x * 0xc8dad9a5u + 0x2c56d30du;
    y ^= y >> 11;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xde5402c3u; else y ^= 0xa6a878d3u;
    y -= x >> 2;
    y *= 0x50bdec11u;
    return y ^ (y >> 16);
}
unsigned f6457(unsigned x)
{
    unsigned y = x * 0xe3d3281bu + 0xf53c2f4bu;
    y ^= y >> 3;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x600b2d29u; else y ^= 0x61749a41u;
    y -= x >> 1;
    y *= 0xd4ebabe7u;
    return y ^ (y >> 16);
}
unsigned f6458(unsigned x)
{
    unsigned y = x * 0x3e6c7941u + 0xa8a15079u;
    y ^= y >> 14;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xe9ca51bfu; else y ^= 0xa700e21fu;
    y -= x >> 5;
    y *= 0x233fe96du;
    return y ^ (y >> 16);
}
unsigned f6459(unsigned x)
{
    unsigned y = x * 0x606cda97u + 0x5ef6f617u;
    y ^= y >> 9;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0xdaebfa05u; else y ^= 0x7fbedbedu;
    y -= x >> 5;
    y *= 0xd1940a23u;
    return y ^ (y >> 16);
}
unsigned f6460(unsigned x)
{
    unsigned y = x * 0xa5c6859du + 0x04e49ba5u;
    y ^= y >> 13;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x0360bb7bu; else y ^= 0xe3ab2f2bu;
    y -= x >> 3;
    y *= 0x7e845f89u;
    return y ^ (y >> 16);
}
unsigned f6461(unsigned x)
{
    unsigned y = x * 0xfe373fd3u + 0xc16458a3u;
    y ^= y >> 13;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xdbcd97a1u; else y ^= 0x207c7f59u;
    y -= x >> 5;
    y *= 0xdba5871fu;
    return y ^ (y >> 16);
}
unsigned f6462(unsigned x)
{
    unsigned y = x * 0x7ed2bab9u + 0x56edc091u;
    y ^= y >> 6;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x350d5bf7u; else y ^= 0x3ef94bf7u;
    y -= x >> 2;
    y *= 0x3d54ca65u;
    return y ^ (y >> 16);
}
unsigned f6463(unsigned x)
{
    unsigned y = x * 0x944ff3cfu + 0x61a7c2efu;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x25ad01fdu; else y ^= 0x462cd085u;
    y -= x >> 5;
    y *= 0x947b7edbu;
    return y ^ (y >> 16);
}
unsigned f6464(unsigned x)
{
    unsigned y = x * 0xd7b19495u + 0x70598b3du;
    y ^= y >> 6;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x4cbb0f33u; else y ^= 0x1cf2e483u;
    y -= x >> 2;
    y *= 0x555d6601u;
    return y ^ (y >> 16);
}
unsigned f6465(unsigned x)
{
    unsigned y = x * 0x2fa1528bu + 0x4f9260fbu;
    y ^= y >> 15;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x3801f519u; else y ^= 0x1a12db71u;
    y -= x >> 3;
    y *= 0x434a0d57u;
    return y ^ (y >> 16);
}
unsigned f6466(unsigned x)
{
    unsigned y = x * 0xb7964f31u + 0x664087a9u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x0885712fu; else y ^= 0x80e164cfu;
    y -= x >> 5;
    y *= 0x13c92e5du;
    return y ^ (y >> 16);
}
unsigned f6467(unsigned x)
{
    unsigned y = x * 0x0a9e7807u + 0x28af1ec7u;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x02daecf5u; else y ^= 0x24216c1du;
    y -= x >> 2;
    y *= 0x8c9a0e93u;
    return y ^ (y >> 16);
}
unsigned f6468(unsigned x)
{
    unsigned y = x * 0xba62e68du + 0x5aa301d5u;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xc1b4ddebu; else y ^= 0xa29bf8dbu;
    y -= x >> 3;
    y *= 0xd69ddf79u;
    return y ^ (y >> 16);
}
unsigned f6469(unsigned x)
{
    unsigned y = x * 0x1bbf4043u + 0x8b0ea853u;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xefb92591u; else y ^= 0x18a70e89u;
    y -= x >> 4;
    y *= 0x6c851e8fu;
    return y ^ (y >> 16);
}
unsigned f6470(unsigned x)
{
    unsigned y = x * 0xd90416a9u + 0xd39505c1u;
    y ^= y >> 15;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xf27a7167u; else y ^= 0x27938ca7u;
    y -= x >> 6;
    y *= 0xfed7f555u;
    return y ^ (y >> 16);
}
unsigned f6471(unsigned x)
{
    unsigned y = x * 0x16bc473fu + 0xe3d3699fu;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x7b2c9aedu; else y ^= 0xc7ba0eb5u;
    y -= x >> 5;
    y *= 0x0fb1994bu;
    return y ^ (y >> 16);
}
unsigned f6472(unsigned x)
{
    unsigned y = x * 0x1a8d5b85u + 0xac2a5f6du;
    y ^= y >> 5;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xb26c07a3u; else y ^= 0xeb9ecc33u;
    y -= x >> 4;
    y *= 0x9746abf1u;
    return y ^ (y >> 16);
}
unsigned f6473(unsigned x)
{
    unsigned y = x * 0x7c8ae8fbu + 0x057d8eabu;
    y ^= y >> 5;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x5b300909u; else y ^= 0x7a6478a1u;
    y -= x >> 5;
    y *= 0xe70e9ac7u;
    return y ^ (y >> 16);
}
unsigned f6474(unsigned x)
{
    unsigned y = x * 0xaa14f121u + 0x6b229ad9u;
    y ^= y >> 3;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x05c03c9fu; else y ^= 0x0586237fu;
    y -= x >> 2;
    y *= 0xec27ff4du;
    return y ^ (y >> 16);
}
unsigned f6475(unsigned x)
{
    unsigned y = x * 0x16194177u + 0xb1f70377u;
    y ^= y >> 14;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xee44ebe5u; else y ^= 0xc990184du;
    y -= x >> 4;
    y *= 0x124fff03u;
    return y ^ (y >> 16);
}
unsigned f6476(unsigned x)
{
    unsigned y = x * 0x8d4fd37du + 0x8b550405u;
    y ^= y >> 9;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x9b4a6c5bu; else y ^= 0x734fbe8bu;
    y -= x >> 1;
    y *= 0x0f84ab69u;
    return y ^ (y >> 16);
}
unsigned f6477(unsigned x)
{
    unsigned y = x * 0xf5ca2cb3u + 0x045f7403u;
    y ^= y >> 4;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x6f4f7f81u; else y ^= 0xbab279b9u;
    y -= x >> 4;
    y *= 0xfd2a61ffu;
    return y ^ (y >> 16);
}
unsigned f6478(unsigned x)
{
    unsigned y = x * 0xf7edbe99u + 0x01dca6f1u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x5536b2d7u; else y ^= 0x9a4b8957u;
    y -= x >> 6;
    y *= 0x064c2c45u;
    return y ^ (y >> 16);
}
unsigned f6479(unsigned x)
{
    unsigned y = x * 0xdbb146afu + 0x66984c4fu;
    y ^= y >> 11;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x2a32bfddu; else y ^= 0xae38e8e5u;
    y -= x >> 4;
    y *= 0xcb4f1fbbu;
    return y ^ (y >> 16);
}
unsigned f6480(unsigned x)
{
    unsigned y = x * 0xf7b52e75u + 0x0e044f9du;
    y ^= y >> 10;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xb885ec13u; else y ^= 0x86df2fe3u;
    y -= x >> 3;
    y *= 0x1a30bde1u;
    return y ^ (y >> 16);
}
unsigned f6481(unsigned x)
{
    unsigned y = x * 0x988eeb6bu + 0x7e90b85bu;
    y ^= y >> 4;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xad2c68f9u; else y ^= 0x6bb471d1u;
    y -= x >> 4;
    y *= 0xef285437u;
    return y ^ (y >> 16);
}
unsigned f6482(unsigned x)
{
    unsigned y = x * 0xf55f5f11u + 0x1ef28a09u;
    y ^= y >> 5;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x1f49b40fu; else y ^= 0x98121e2fu;
    y -= x >> 6;
    y *= 0x8c435c3du;
    return y ^ (y >> 16);
}
unsigned f6483(unsigned x)
{
    unsigned y = x * 0xcb8c36e7u + 0x3f51a427u;
    y ^= y >> 9;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xb2f0f6d5u; else y ^= 0x57c5e07du;
    y -= x >> 7;
    y *= 0x0754db73u;
    return y ^ (y >> 16);
}
unsigned f6484(unsigned x)
{
    unsigned y = x * 0x46344c6du + 0x5b15a235u;
    y ^= y >> 13;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x49a066cbu; else y ^= 0x02d9803bu;
    y -= x >> 6;
    y *= 0xa44fc359u;
    return y ^ (y >> 16);
}
unsigned f6485(unsigned x)
{
    unsigned y = x * 0x16b70523u + 0x09c9bbb3u;
    y ^= y >> 4;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x4187a571u; else y ^= 0x9fc9c0e9u;
    y -= x >> 6;
    y *= 0xdee4516fu;
    return y ^ (y >> 16);
}
unsigned f6486(unsigned x)
{
    unsigned y = x * 0xca66b289u + 0x154fa421u;
    y ^= y >> 14;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0xa9712047u; else y ^= 0x59244207u;
    y -= x >> 5;
    y *= 0xd8f86f35u;
    return y ^ (y >> 16);
}
unsigned f6487(unsigned x)
{
    unsigned y = x * 0xa63df21fu + 0x89596affu;
    y ^= y >> 15;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x39e670cdu; else y ^= 0xe7445f15u;
    y -= x >> 1;
    y *= 0x2c53122bu;
    return y ^ (y >> 16);
}
unsigned f6488(unsigned x)
{
    unsigned y = x * 0x54300d65u + 0x3be25bcdu;
    y ^= y >> 9;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x84e7bc83u; else y ^= 0x00a70f93u;
    y -= x >> 6;
    y *= 0x8c929bd1u;
    return y ^ (y >> 16);
}
unsigned f6489(unsigned x)
{
    unsigned y = x * 0xa66c59dbu + 0xb81ede0bu;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x544e14e9u; else y ^= 0xc30dc701u;
    y -= x >> 7;
    y *= 0x6b4639a7u;
    return y ^ (y >> 16);
}
unsigned f6490(unsigned x)
{
    unsigned y = x * 0x53ac9901u + 0x8d1b5539u;
    y ^= y >> 3;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xcbb0d77fu; else y ^= 0x456854dfu;
    y -= x >> 5;
    y *= 0x9ac2452du;
    return y ^ (y >> 16);
}
unsigned f6491(unsigned x)
{
    unsigned y = x * 0x04665857u + 0x370200d7u;
    y ^= y >> 8;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x45660dc5u; else y ^= 0x0e3dc4adu;
    y -= x >> 6;
    y *= 0xed07a3e3u;
    return y ^ (y >> 16);
}
unsigned f6492(unsigned x)
{
    unsigned y = x * 0x0377515du + 0x1dbfdc65u;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x3af5cd3bu; else y ^= 0x740c3debu;
    y -= x >> 5;
    y *= 0xb2d62749u;
    return y ^ (y >> 16);
}
unsigned f6493(unsigned x)
{
    unsigned y = x * 0x95a4c993u + 0xe5807f63u;
    y ^= y >> 15;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x88189761u; else y ^= 0xe4d7e419u;
    y -= x >> 4;
    y *= 0xfbc1ecdfu;
    return y ^ (y >> 16);
}
unsigned f6494(unsigned x)
{
    unsigned y = x * 0x1205f279u + 0x7d38fd51u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x2c18b9b7u; else y ^= 0x27e0b6b7u;
    y -= x >> 5;
    y *= 0x3ae3be25u;
    return y ^ (y >> 16);
}
unsigned f6495(unsigned x)
{
    unsigned y = x * 0x8231498fu + 0x6539c5afu;
    y ^= y >> 5;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x082eadbdu; else y ^= 0xd0377145u;
    y -= x >> 3;
    y *= 0xac7c709bu;
    return y ^ (y >> 16);
}
unsigned f6496(unsigned x)
{
    unsigned y = x * 0x83c4f855u + 0x837f83fdu;
    y ^= y >> 10;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x2a3078f3u; else y ^= 0xb8a96b43u;
    y -= x >> 2;
    y *= 0x37a345c1u;
    return y ^ (y >> 16);
}
unsigned f6497(unsigned x)
{
    unsigned y = x * 0x8da2344bu + 0xf53affbbu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xa9ac0cd9u; else y ^= 0x713b7831u;
    y -= x >> 6;
    y *= 0xbbd74b17u;
    return y ^ (y >> 16);
}
unsigned f6498(unsigned x)
{
    unsigned y = x * 0x49f39ef1u + 0x94c7fc69u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x2a44a6efu; else y ^= 0x742bc78fu;
    y -= x >> 2;
    y *= 0x750bba1du;
    return y ^ (y >> 16);
}
unsigned f6499(unsigned x)
{
    unsigned y = x * 0x9ad6a5c7u + 0xd10b1987u;
    y ^= y >> 9;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x68eb30b5u; else y ^= 0xb432c4ddu;
    y -= x >> 3;
    y *= 0x91875853u;
    return y ^ (y >> 16);
}
