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
unsigned f5000(unsigned x)
{
    unsigned y = x * 0xf3878f05u + 0x9f634cedu;
    y ^= y >> 9;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xcb062723u; else y ^= 0x37d735b3u;
    y -= x >> 5;
    y *= 0x54709771u;
    return y ^ (y >> 16);
}
unsigned f5001(unsigned x)
{
    unsigned y = x * 0x9b59787bu + 0x9029a82bu;
    y ^= y >> 5;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x0f3be489u; else y ^= 0x0551ee21u;
    y -= x >> 2;
    y *= 0xc8f6a247u;
    return y ^ (y >> 16);
}
unsigned f5002(unsigned x)
{
    unsigned y = x * 0x3150bca1u + 0x1c994059u;
    y ^= y >> 14;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x3cb1b41fu; else y ^= 0xe9bf04ffu;
    y -= x >> 3;
    y *= 0x561502cdu;
    return y ^ (y >> 16);
}
unsigned f5003(unsigned x)
{
    unsigned y = x * 0x2bd228f7u + 0xd53a94f7u;
    y ^= y >> 5;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x915edf65u; else y ^= 0xf8cdc5cdu;
    y -= x >> 7;
    y *= 0xab6fde83u;
    return y ^ (y >> 16);
}
unsigned f5004(unsigned x)
{
    unsigned y = x * 0xe444b6fdu + 0xa3eae185u;
    y ^= y >> 12;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x8d96bbdbu; else y ^= 0xdb06980bu;
    y -= x >> 7;
    y *= 0xa7a446e9u;
    return y ^ (y >> 16);
}
unsigned f5005(unsigned x)
{
    unsigned y = x * 0xcc60ec33u + 0xede7fd83u;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x51570b01u; else y ^= 0xa969df39u;
    y -= x >> 2;
    y *= 0x832d997fu;
    return y ^ (y >> 16);
}
unsigned f5006(unsigned x)
{
    unsigned y = x * 0x9aeb3a19u + 0xa86b3c71u;
    y ^= y >> 10;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xd2795a57u; else y ^= 0x4bb5dad7u;
    y -= x >> 6;
    y *= 0x7e65dfc5u;
    return y ^ (y >> 16);
}
unsigned f5007(unsigned x)
{
    unsigned y = x * 0x2ab15e2fu + 0xbdcb4dcfu;
    y ^= y >> 10;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x7e5f635du; else y ^= 0x140b8665u;
    y -= x >> 3;
    y *= 0xa2f92f3bu;
    return y ^ (y >> 16);
}
unsigned f5008(unsigned x)
{
    unsigned y = x * 0x5962c1f5u + 0x1cdd1d1du;
    y ^= y >> 11;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x8a726b93u; else y ^= 0x146a7963u;
    y -= x >> 1;
    y *= 0x27e40961u;
    return y ^ (y >> 16);
}
unsigned f5009(unsigned x)
{
    unsigned y = x * 0x3c9bdaebu + 0x060bb1dbu;
    y ^= y >> 7;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x4d8da479u; else y ^= 0xda3bc751u;
    y -= x >> 7;
    y *= 0xdbd4bbb7u;
    return y ^ (y >> 16);
}
unsigned f5010(unsigned x)
{
    unsigned y = x * 0x323c8a91u + 0x915f0f89u;
    y ^= y >> 8;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xa92b8b8fu; else y ^= 0x49e3dfafu;
    y -= x >> 2;
    y *= 0x5487bfbdu;
    return y ^ (y >> 16);
}
unsigned f5011(unsigned x)
{
    unsigned y = x * 0xd5e17e67u + 0x6e6a15a7u;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x7bee4a55u; else y ^= 0x30136dfdu;
    y -= x >> 4;
    y *= 0xb2771af3u;
    return y ^ (y >> 16);
}
unsigned f5012(unsigned x)
{
    unsigned y = x * 0x70188fedu + 0x72d75fb5u;
    y ^= y >> 8;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x7fdb164bu; else y ^= 0x384f39bbu;
    y -= x >> 3;
    y *= 0x3ef4bed9u;
    return y ^ (y >> 16);
}
unsigned f5013(unsigned x)
{
    unsigned y = x * 0x34a824a3u + 0x1e0d2533u;
    y ^= y >> 7;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x856090f1u; else y ^= 0x3fe70669u;
    y -= x >> 7;
    y *= 0x3787e8efu;
    return y ^ (y >> 16);
}
unsigned f5014(unsigned x)
{
    unsigned y = x * 0x4c018e09u + 0xb82019a1u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xe10027c7u; else y ^= 0xe2537387u;
    y -= x >> 4;
    y *= 0x6c2582b5u;
    return y ^ (y >> 16);
}
unsigned f5015(unsigned x)
{
    unsigned y = x * 0x60b6699fu + 0x900d4c7fu;
    y ^= y >> 14;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xcc32744du; else y ^= 0x8fb2dc95u;
    y -= x >> 7;
    y *= 0x1e9b81abu;
    return y ^ (y >> 16);
}
unsigned f5016(unsigned x)
{
    unsigned y = x * 0xec8900e5u + 0x08f3094du;
    y ^= y >> 10;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x9ade9c03u; else y ^= 0xefdd3913u;
    y -= x >> 1;
    y *= 0x80474751u;
    return y ^ (y >> 16);
}
unsigned f5017(unsigned x)
{
    unsigned y = x * 0xf96fa95bu + 0x0fc0b78bu;
    y ^= y >> 3;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xad7cb069u; else y ^= 0xb446fc81u;
    y -= x >> 6;
    y *= 0x6fef0127u;
    return y ^ (y >> 16);
}
unsigned f5018(unsigned x)
{
    unsigned y = x * 0x29a32481u + 0x2a95bab9u;
    y ^= y >> 12;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x24bb0effu; else y ^= 0xb8aaf65fu;
    y -= x >> 3;
    y *= 0x645608adu;
    return y ^ (y >> 16);
}
unsigned f5019(unsigned x)
{
    unsigned y = x * 0xce8fffd7u + 0x08c75257u;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x3e3ec145u; else y ^= 0x5e33322du;
    y -= x >> 2;
    y *= 0xf0e44363u;
    return y ^ (y >> 16);
}
unsigned f5020(unsigned x)
{
    unsigned y = x * 0x5142f4ddu + 0x3e4579e5u;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x1ad6dcbbu; else y ^= 0xd698d76bu;
    y -= x >> 6;
    y *= 0xb87882c9u;
    return y ^ (y >> 16);
}
unsigned f5021(unsigned x)
{
    unsigned y = x * 0x5fa84913u + 0x16d6c8e3u;
    y ^= y >> 8;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x2d3ae2e1u; else y ^= 0x8c730999u;
    y -= x >> 5;
    y *= 0x1f3de45fu;
    return y ^ (y >> 16);
}
unsigned f5022(unsigned x)
{
    unsigned y = x * 0xe8b62df9u + 0x1d6352d1u;
    y ^= y >> 8;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xe52c2137u; else y ^= 0x6bacc837u;
    y -= x >> 7;
    y *= 0x4f1c31a5u;
    return y ^ (y >> 16);
}
unsigned f5023(unsigned x)
{
    unsigned y = x * 0x1e5a210fu + 0x8146872fu;
    y ^= y >> 13;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x0592113du; else y ^= 0x70d9cec5u;
    y -= x >> 7;
    y *= 0x5b1b401bu;
    return y ^ (y >> 16);
}
unsigned f5024(unsigned x)
{
    unsigned y = x * 0x26c14bd5u + 0xdf60117du;
    y ^= y >> 6;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xa4e9b873u; else y ^= 0x07e274c3u;
    y -= x >> 2;
    y *= 0x2cd15141u;
    return y ^ (y >> 16);
}
unsigned f5025(unsigned x)
{
    unsigned y = x * 0x0f53e3cbu + 0x8e5bb93bu;
    y ^= y >> 8;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xce200859u; else y ^= 0x523e8db1u;
    y -= x >> 6;
    y *= 0x9bb47297u;
    return y ^ (y >> 16);
}
unsigned f5026(unsigned x)
{
    unsigned y = x * 0xa27b8a71u + 0x556841e9u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x44af3e6fu; else y ^= 0xdab7490fu;
    y -= x >> 2;
    y *= 0x48e6dd9du;
    return y ^ (y >> 16);
}
unsigned f5027(unsigned x)
{
    unsigned y = x * 0x260cad47u + 0xda554b07u;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xc1974435u; else y ^= 0x7868125du;
    y -= x >> 6;
    y *= 0xcad657d3u;
    return y ^ (y >> 16);
}
unsigned f5028(unsigned x)
{
    unsigned y = x * 0x72eae5cdu + 0x07d03015u;
    y ^= y >> 8;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x47890f2bu; else y ^= 0x9c76711bu;
    y -= x >> 1;
    y *= 0x0ac692b9u;
    return y ^ (y >> 16);
}
unsigned f5029(unsigned x)
{
    unsigned y = x * 0x77405983u + 0x9e37e893u;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x9b5d00d1u; else y ^= 0xedb8e8c9u;
    y -= x >> 5;
    y *= 0xa31e8bcfu;
    return y ^ (y >> 16);
}
unsigned f5030(unsigned x)
{
    unsigned y = x * 0xbb6019e9u + 0x013fe801u;
    y ^= y >> 3;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xb2ac46a7u; else y ^= 0x5b44d8e7u;
    y -= x >> 1;
    y *= 0x4010ec95u;
    return y ^ (y >> 16);
}
unsigned f5031(unsigned x)
{
    unsigned y = x * 0x1e2b847fu + 0x9259fddfu;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xb5253a2du; else y ^= 0xa29b5cf5u;
    y -= x >> 4;
    y *= 0xacf76a8bu;
    return y ^ (y >> 16);
}
unsigned f5032(unsigned x)
{
    unsigned y = x * 0x6092a2c5u + 0x739f35adu;
    y ^= y >> 14;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x2df2c0e3u; else y ^= 0x17ed2c73u;
    y -= x >> 7;
    y *= 0x07792731u;
    return y ^ (y >> 16);
}
unsigned f5033(unsigned x)
{
    unsigned y = x * 0x70878a3bu + 0xd8afb6ebu;
    y ^= y >> 4;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0xf14eac49u; else y ^= 0x3ead7ae1u;
    y -= x >> 4;
    y *= 0xb6541007u;
    return y ^ (y >> 16);
}
unsigned f5034(unsigned x)
{
    unsigned y = x * 0x627cbc61u + 0x02c1a519u;
    y ^= y >> 14;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x371719dfu; else y ^= 0xde6bd7bfu;
    y -= x >> 1;
    y *= 0xec613e8du;
    return y ^ (y >> 16);
}
unsigned f5035(unsigned x)
{
    unsigned y = x * 0xdd4686b7u + 0x1ad6ffb7u;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x2dfed325u; else y ^= 0xabad0e8du;
    y -= x >> 1;
    y *= 0xe12c5843u;
    return y ^ (y >> 16);
}
unsigned f5036(unsigned x)
{
    unsigned y = x * 0x16f762bdu + 0x40d28245u;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x03b0ad9bu; else y ^= 0xc63b06cbu;
    y -= x >> 2;
    y *= 0x2f35eea9u;
    return y ^ (y >> 16);
}
unsigned f5037(unsigned x)
{
    unsigned y = x * 0x920f55f3u + 0xc7e38443u;
    y ^= y >> 15;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xbcfdeac1u; else y ^= 0x2623a3f9u;
    y -= x >> 7;
    y *= 0x24b8df3fu;
    return y ^ (y >> 16);
}
unsigned f5038(unsigned x)
{
    unsigned y = x * 0x411651d9u + 0xa880d931u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x6def9817u; else y ^= 0x065ea597u;
    y -= x >> 6;
    y *= 0xf68ab385u;
    return y ^ (y >> 16);
}
unsigned f5039(unsigned x)
{
    unsigned y = x * 0xc37993efu + 0x1deab08fu;
    y ^= y >> 3;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x1c52ef1du; else y ^= 0x5fd28725u;
    y -= x >> 7;
    y *= 0xdd6f00fbu;
    return y ^ (y >> 16);
}
unsigned f5040(unsigned x)
{
    unsigned y = x * 0xc14405b5u + 0x20eb75ddu;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x0818b553u; else y ^= 0x09306023u;
    y -= x >> 3;
    y *= 0xe4f5c921u;
    return y ^ (y >> 16);
}
unsigned f5041(unsigned x)
{
    unsigned y = x * 0x34099cabu + 0x6b4fb09bu;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xeb9f9c39u; else y ^= 0xffdec411u;
    y -= x >> 4;
    y *= 0xc7bcd977u;
    return y ^ (y >> 16);
}
unsigned f5042(unsigned x)
{
    unsigned y = x * 0x5a1dba51u + 0xd74ce449u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x32c1a14fu; else y ^= 0x2beba26fu;
    y -= x >> 6;
    y *= 0x4fac2b7du;
    return y ^ (y >> 16);
}
unsigned f5043(unsigned x)
{
    unsigned y = x * 0x55ec8c27u + 0xb3cf7067u;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xda3c6e15u; else y ^= 0x8cbd26bdu;
    y -= x >> 2;
    y *= 0x818544b3u;
    return y ^ (y >> 16);
}
unsigned f5044(unsigned x)
{
    unsigned y = x * 0xc60f6badu + 0xfa677075u;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xd1ccb80bu; else y ^= 0x95f9987bu;
    y -= x >> 7;
    y *= 0x11dd9699u;
    return y ^ (y >> 16);
}
unsigned f5045(unsigned x)
{
    unsigned y = x * 0x23743e63u + 0xa54c9bf3u;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x0a14a0b1u; else y ^= 0x8bde3b29u;
    y -= x >> 6;
    y *= 0x6e5bdeafu;
    return y ^ (y >> 16);
}
unsigned f5046(unsigned x)
{
    unsigned y = x * 0x19afd5c9u + 0xa3b12661u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xfc251587u; else y ^= 0x53fd2e47u;
    y -= x >> 5;
    y *= 0xb8d08675u;
    return y ^ (y >> 16);
}
unsigned f5047(unsigned x)
{
    unsigned y = x * 0x8a534f5fu + 0x885b9f3fu;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x2342300du; else y ^= 0x631a4d55u;
    y -= x >> 2;
    y *= 0x9a81036bu;
    return y ^ (y >> 16);
}
unsigned f5048(unsigned x)
{
    unsigned y = x * 0x2edc74a5u + 0xfa3fd20du;
    y ^= y >> 9;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xc23a95c3u; else y ^= 0xa29f0fd3u;
    y -= x >> 3;
    y *= 0x84be3711u;
    return y ^ (y >> 16);
}
unsigned f5049(unsigned x)
{
    unsigned y = x * 0x05991b1bu + 0x988ea64bu;
    y ^= y >> 15;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x1469d829u; else y ^= 0x47dd6941u;
    y -= x >> 4;
    y *= 0xf89dcee7u;
    return y ^ (y >> 16);
}
unsigned f5050(unsigned x)
{
    unsigned y = x * 0x94958441u + 0x5b74ff79u;
    y ^= y >> 5;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xe73dd4bfu; else y ^= 0x1519a91fu;
    y -= x >> 6;
    y *= 0x7a6ea46du;
    return y ^ (y >> 16);
}
unsigned f5051(unsigned x)
{
    unsigned y = x * 0xc26dbd97u + 0xf0819d17u;
    y ^= y >> 4;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x3bd71505u; else y ^= 0x48135aedu;
    y -= x >> 5;
    y *= 0x16401d23u;
    return y ^ (y >> 16);
}
unsigned f5052(unsigned x)
{
    unsigned y = x * 0x3f9a009du + 0x1569faa5u;
    y ^= y >> 9;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x291c2e7bu; else y ^= 0x0385262bu;
    y -= x >> 3;
    y *= 0x81948a89u;
    return y ^ (y >> 16);
}
unsigned f5053(unsigned x)
{
    unsigned y = x * 0x6b8e12d3u + 0xf5a62fa3u;
    y ^= y >> 5;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x755822a1u; else y ^= 0x38d3ae59u;
    y -= x >> 6;
    y *= 0x23168a1fu;
    return y ^ (y >> 16);
}
unsigned f5054(unsigned x)
{
    unsigned y = x * 0xf7c3a5b9u + 0xff1bcf91u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x733bbef7u; else y ^= 0x6ce372f7u;
    y -= x >> 7;
    y *= 0x4be96565u;
    return y ^ (y >> 16);
}
unsigned f5055(unsigned x)
{
    unsigned y = x * 0x7787b6cfu + 0xefcfc9efu;
    y ^= y >> 12;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x48d9fcfdu; else y ^= 0x16cdaf85u;
    y -= x >> 6;
    y *= 0xe6ec71dbu;
    return y ^ (y >> 16);
}
unsigned f5056(unsigned x)
{
    unsigned y = x * 0x3e22ef95u + 0xfa574a3du;
    y ^= y >> 9;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x17f76233u; else y ^= 0x38ec3b83u;
    y -= x >> 6;
    y *= 0x81097101u;
    return y ^ (y >> 16);
}
unsigned f5057(unsigned x)
{
    unsigned y = x * 0x95b5058bu + 0x387f97fbu;
    y ^= y >> 6;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x35c46019u; else y ^= 0x24746a71u;
    y -= x >> 4;
    y *= 0x0265f057u;
    return y ^ (y >> 16);
}
unsigned f5058(unsigned x)
{
    unsigned y = x * 0x27db1a31u + 0x2b64f6a9u;
    y ^= y >> 15;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0xecdab42fu; else y ^= 0x8598ebcfu;
    y -= x >> 2;
    y *= 0x6b0fa95du;
    return y ^ (y >> 16);
}
unsigned f5059(unsigned x)
{
    unsigned y = x * 0x95f91b07u + 0x2df085c7u;
    y ^= y >> 10;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0xd715c7f5u; else y ^= 0xd1eaab1du;
    y -= x >> 4;
    y *= 0x967be193u;
    return y ^ (y >> 16);
}
unsigned f5060(unsigned x)
{
    unsigned y = x * 0x69be218du + 0x727520d5u;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xe59e10ebu; else y ^= 0x6c70afdbu;
    y -= x >> 3;
    y *= 0x1ff1ca79u;
    return y ^ (y >> 16);
}
unsigned f5061(unsigned x)
{
    unsigned y = x * 0xe73bd343u + 0xd5e33f53u;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x5c3f7091u; else y ^= 0x3aaefd89u;
    y -= x >> 2;
    y *= 0x2eb7e18fu;
    return y ^ (y >> 16);
}
unsigned f5062(unsigned x)
{
    unsigned y = x * 0x90a8c1a9u + 0x72cbd4c1u;
    y ^= y >> 11;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x89e29467u; else y ^= 0x6b9473a7u;
    y -= x >> 6;
    y *= 0xe39c5055u;
    return y ^ (y >> 16);
}
unsigned f5063(unsigned x)
{
    unsigned y = x * 0x88a5ca3fu + 0xdc2a309fu;
    y ^= y >> 14;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x92c155edu; else y ^= 0xc507adb5u;
    y -= x >> 4;
    y *= 0x8a304c4bu;
    return y ^ (y >> 16);
}
unsigned f5064(unsigned x)
{
    unsigned y = x * 0x229e7685u + 0x33acde6du;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x61ae1aa3u; else y ^= 0x5e8ae333u;
    y -= x >> 5;
    y *= 0x3ece76f1u;
    return y ^ (y >> 16);
}
unsigned f5065(unsigned x)
{
    unsigned y = x * 0x099c5bfbu + 0x58f585abu;
    y ^= y >> 15;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x7c863409u; else y ^= 0x2f2ec7a1u;
    y -= x >> 2;
    y *= 0x9f443dc7u;
    return y ^ (y >> 16);
}
unsigned f5066(unsigned x)
{
    unsigned y = x * 0x24a57c21u + 0x2707c9d9u;
    y ^= y >> 9;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x34a73f9fu; else y ^= 0xb2cc6a7fu;
    y -= x >> 2;
    y *= 0x06b63a4du;
    return y ^ (y >> 16);
}
unsigned f5067(unsigned x)
{
    unsigned y = x * 0xf47da477u + 0x8adf2a77u;
    y ^= y >> 6;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x2eff86e5u; else y ^= 0x163e174du;
    y -= x >> 3;
    y *= 0xf6179203u;
    return y ^ (y >> 16);
}
unsigned f5068(unsigned x)
{
    unsigned y = x * 0x4162ce7du + 0x21e3e305u;
    y ^= y >> 9;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xb8115f5bu; else y ^= 0x440f358bu;
    y -= x >> 3;
    y *= 0x514c5669u;
    return y ^ (y >> 16);
}
unsigned f5069(unsigned x)
{
    unsigned y = x * 0xc01c7fb3u + 0x70b6cb03u;
    y ^= y >> 12;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x77018a81u; else y ^= 0xc2db28b9u;
    y -= x >> 4;
    y *= 0x35cee4ffu;
    return y ^ (y >> 16);
}
unsigned f5070(unsigned x)
{
    unsigned y = x * 0x8c762999u + 0x928c35f1u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x078895d7u; else y ^= 0x0c533057u;
    y -= x >> 2;
    y *= 0x12704745u;
    return y ^ (y >> 16);
}
unsigned f5071(unsigned x)
{
    unsigned y = x * 0x23fc89afu + 0xef0dd34fu;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x7d5f3addu; else y ^= 0xc7a347e5u;
    y -= x >> 4;
    y *= 0x808b92bbu;
    return y ^ (y >> 16);
}
unsigned f5072(unsigned x)
{
    unsigned y = x * 0x9e960975u + 0x007b8e9du;
    y ^= y >> 3;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x047dbf13u; else y ^= 0x93ae06e3u;
    y -= x >> 2;
    y *= 0xddc448e1u;
    return y ^ (y >> 16);
}
unsigned f5073(unsigned x)
{
    unsigned y = x * 0x6b4e1e6bu + 0xed836f5bu;
    y ^= y >> 15;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x684653f9u; else y ^= 0xbd5780d1u;
    y -= x >> 3;
    y *= 0xfa27b737u;
    return y ^ (y >> 16);
}
unsigned f5074(unsigned x)
{
    unsigned y = x * 0x866baa11u + 0xa2087909u;
    y ^= y >> 12;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x7872770fu; else y ^= 0xcbd7252fu;
    y -= x >> 6;
    y *= 0x0949573du;
    return y ^ (y >> 16);
}
unsigned f5075(unsigned x)
{
    unsigned y = x * 0x22aa59e7u + 0x97d08b27u;
    y ^= y >> 15;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xb55b51d5u; else y ^= 0x28c89f7du;
    y -= x >> 6;
    y *= 0x95b22e73u;
    return y ^ (y >> 16);
}
unsigned f5076(unsigned x)
{
    unsigned y = x * 0xca2f076du + 0x93d14135u;
    y ^= y >> 5;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x95f519cbu; else y ^= 0xc373b73bu;
    y -= x >> 5;
    y *= 0x2cbb2e59u;
    return y ^ (y >> 16);
}
unsigned f5077(unsigned x)
{
    unsigned y = x * 0x3c8f1823u + 0xae93d2b3u;
    y ^= y >> 6;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xc8957071u; else y ^= 0x56832fe9u;
    y -= x >> 2;
    y *= 0x05aa946fu;
    return y ^ (y >> 16);
}
unsigned f5078(unsigned x)
{
    unsigned y = x * 0x7602dd89u + 0xfde7f321u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x345cc347u; else y ^= 0x5d22a907u;
    y -= x >> 1;
    y *= 0xb9ac4a35u;
    return y ^ (y >> 16);
}
unsigned f5079(unsigned x)
{
    unsigned y = x * 0x889af51fu + 0x93ddb1ffu;
    y ^= y >> 10;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xebdaabcdu; else y ^= 0xb83b7e15u;
    y -= x >> 7;
    y *= 0x6afd452bu;
    return y ^ (y >> 16);
}
unsigned f5080(unsigned x)
{
    unsigned y = x * 0xf310a865u + 0x32be5acdu;
    y ^= y >> 12;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xe2454f83u; else y ^= 0xf648a693u;
    y -= x >> 6;
    y *= 0x2861e6d1u;
    return y ^ (y >> 16);
}
unsigned f5081(unsigned x)
{
    unsigned y = x * 0x19894cdbu + 0x7f7c550bu;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xbb5bbfe9u; else y ^= 0x0ff99601u;
    y -= x >> 7;
    y *= 0x1ebf5ca7u;
    return y ^ (y >> 16);
}
unsigned f5082(unsigned x)
{
    unsigned y = x * 0x2364a401u + 0x93d20439u;
    y ^= y >> 7;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xaacb5a7fu; else y ^= 0xa99c1bdfu;
    y -= x >> 5;
    y *= 0xf570002du;
    return y ^ (y >> 16);
}
unsigned f5083(unsigned x)
{
    unsigned y = x * 0xf5ee3b57u + 0x0707a7d7u;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xbab028c5u; else y ^= 0x750543adu;
    y -= x >> 6;
    y *= 0xb2aab6e3u;
    return y ^ (y >> 16);
}
unsigned f5084(unsigned x)
{
    unsigned y = x * 0xfe89cc5du + 0xc8183b65u;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x2988403bu; else y ^= 0x997134ebu;
    y -= x >> 1;
    y *= 0x6c155249u;
    return y ^ (y >> 16);
}
unsigned f5085(unsigned x)
{
    unsigned y = x * 0x2fb29c93u + 0xe5ad5663u;
    y ^= y >> 13;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x8eb22261u; else y ^= 0xfe921319u;
    y -= x >> 1;
    y *= 0x0459efdfu;
    return y ^ (y >> 16);
}
unsigned f5086(unsigned x)
{
    unsigned y = x * 0xaae5dd79u + 0x902a0c51u;
    y ^= y >> 13;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x494e1cb7u; else y ^= 0x6dc5ddb7u;
    y -= x >> 5;
    y *= 0xf9575925u;
    return y ^ (y >> 16);
}
unsigned f5087(unsigned x)
{
    unsigned y = x * 0x3e500c8fu + 0xafbcccafu;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x181aa8bdu; else y ^= 0xa02b5045u;
    y -= x >> 3;
    y *= 0xff44639bu;
    return y ^ (y >> 16);
}
unsigned f5088(unsigned x)
{
    unsigned y = x * 0xcfd55355u + 0x443042fdu;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xc9a3cbf3u; else y ^= 0xf20dc243u;
    y -= x >> 2;
    y *= 0x83de50c1u;
    return y ^ (y >> 16);
}
unsigned f5089(unsigned x)
{
    unsigned y = x * 0x37cce74bu + 0xddf336bbu;
    y ^= y >> 5;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x6add77d9u; else y ^= 0x83e00731u;
    y -= x >> 1;
    y *= 0x697a2e17u;
    return y ^ (y >> 16);
}
unsigned f5090(unsigned x)
{
    unsigned y = x * 0x9c8769f1u + 0xc78f6b69u;
    y ^= y >> 6;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x6700e9efu; else y ^= 0x7ebe4e8fu;
    y -= x >> 6;
    y *= 0x0491351du;
    return y ^ (y >> 16);
}
unsigned f5091(unsigned x)
{
    unsigned y = x * 0x447848c7u + 0x5c878087u;
    y ^= y >> 3;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x5e450bb5u; else y ^= 0xee2f03ddu;
    y -= x >> 5;
    y *= 0xd7202b53u;
    return y ^ (y >> 16);
}
unsigned f5092(unsigned x)
{
    unsigned y = x * 0xbf9a1d4du + 0x7e53d195u;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x41c9d2abu; else y ^= 0x9a9aae9bu;
    y -= x >> 4;
    y *= 0x5bf1c239u;
    return y ^ (y >> 16);
}
unsigned f5093(unsigned x)
{
    unsigned y = x * 0x69660d03u + 0x89f65613u;
    y ^= y >> 7;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x31cea051u; else y ^= 0x77b2d249u;
    y -= x >> 6;
    y *= 0xa0abf74fu;
    return y ^ (y >> 16);
}
unsigned f5094(unsigned x)
{
    unsigned y = x * 0x4b762969u + 0x905d8181u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xe00ba227u; else y ^= 0xffbfce67u;
    y -= x >> 4;
    y *= 0x20387415u;
    return y ^ (y >> 16);
}
unsigned f5095(unsigned x)
{
    unsigned y = x * 0x85aacfffu + 0x518e235fu;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x82c631adu; else y ^= 0x288dbe75u;
    y -= x >> 3;
    y *= 0x77dfee0bu;
    return y ^ (y >> 16);
}
unsigned f5096(unsigned x)
{
    unsigned y = x * 0x436b0a45u + 0x864c472du;
    y ^= y >> 5;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0xe5f83463u; else y ^= 0xf07059f3u;
    y -= x >> 5;
    y *= 0xe03086b1u;
    return y ^ (y >> 16);
}
unsigned f5097(unsigned x)
{
    unsigned y = x * 0x1e57edbbu + 0xcdbb146bu;
    y ^= y >> 7;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x8ea27bc9u; else y ^= 0xc195d461u;
    y -= x >> 6;
    y *= 0xf7872b87u;
    return y ^ (y >> 16);
}
unsigned f5098(unsigned x)
{
    unsigned y = x * 0x4d8afbe1u + 0x0c2bae99u;
    y ^= y >> 15;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x6122255fu; else y ^= 0x87a0bd3fu;
    y -= x >> 6;
    y *= 0x16d3f60du;
    return y ^ (y >> 16);
}
unsigned f5099(unsigned x)
{
    unsigned y = x * 0x55378237u + 0x9e131537u;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x7e20faa5u; else y ^= 0x3f40e00du;
    y -= x >> 2;
    y *= 0x49f18bc3u;
    return y ^ (y >> 16);
}
unsigned f5100(unsigned x)
{
    unsigned y = x * 0xc546fa3du + 0x65df03c5u;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x4278d11bu; else y ^= 0x7143244bu;
    y -= x >> 1;
    y *= 0xcba77e29u;
    return y ^ (y >> 16);
}
unsigned f5101(unsigned x)
{
    unsigned y = x * 0x26486973u + 0xdd21d1c3u;
    y ^= y >> 3;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x3521ea41u; else y ^= 0x62506d79u;
    y -= x >> 6;
    y *= 0xc22faabfu;
    return y ^ (y >> 16);
}
unsigned f5102(unsigned x)
{
    unsigned y = x * 0x2acac159u + 0xe14d52b1u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x63045397u; else y ^= 0x36537b17u;
    y -= x >> 4;
    y *= 0x9bd69b05u;
    return y ^ (y >> 16);
}
unsigned f5103(unsigned x)
{
    unsigned y = x * 0xc7fa3f6fu + 0x61f4b60fu;
    y ^= y >> 4;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xe344469du; else y ^= 0xca3dc8a5u;
    y -= x >> 4;
    y *= 0x040ee47bu;
    return y ^ (y >> 16);
}
unsigned f5104(unsigned x)
{
    unsigned y = x * 0xab18cd35u + 0x524d675du;
    y ^= y >> 7;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x2f6188d3u; else y ^= 0x08a36da3u;
    y -= x >> 7;
    y *= 0xa80f88a1u;
    return y ^ (y >> 16);
}
unsigned f5105(unsigned x)
{
    unsigned y = x * 0xca29602bu + 0xb966ee1bu;
    y ^= y >> 4;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x5141cbb9u; else y ^= 0xed65fd91u;
    y -= x >> 6;
    y *= 0x16d554f7u;
    return y ^ (y >> 16);
}
unsigned f5106(unsigned x)
{
    unsigned y = x * 0x3ce659d1u + 0x6451cdc9u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xd5fe0ccfu; else y ^= 0xba6667efu;
    y -= x >> 7;
    y *= 0xa31f42fdu;
    return y ^ (y >> 16);
}
unsigned f5107(unsigned x)
{
    unsigned y = x * 0x4fdae7a7u + 0x032d65e7u;
    y ^= y >> 4;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xa70af595u; else y ^= 0xfaf5d83du;
    y -= x >> 5;
    y *= 0x7ebdd833u;
    return y ^ (y >> 16);
}
unsigned f5108(unsigned x)
{
    unsigned y = x * 0x8e37632du + 0x4dd4d1f5u;
    y ^= y >> 10;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x94143b8bu; else y ^= 0x4d7d95fbu;
    y -= x >> 7;
    y *= 0xfd4d8619u;
    return y ^ (y >> 16);
}
unsigned f5109(unsigned x)
{
    unsigned y = x * 0x7fb8b1e3u + 0x9ea2c973u;
    y ^= y >> 5;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x26a30031u; else y ^= 0x7295e4a9u;
    y -= x >> 7;
    y *= 0x39340a2fu;
    return y ^ (y >> 16);
}
unsigned f5110(unsigned x)
{
    unsigned y = x * 0xbebaa549u + 0x31847fe1u;
    y ^= y >> 14;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x7d673107u; else y ^= 0x4683e3c7u;
    y -= x >> 6;
    y *= 0xe878cdf5u;
    return y ^ (y >> 16);
}
unsigned f5111(unsigned x)
{
    unsigned y = x * 0x074d5adfu + 0x535384bfu;
    y ^= y >> 4;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x17bbe78du; else y ^= 0xfdd66ed5u;
    y -= x >> 5;
    y *= 0x37d046ebu;
    return y ^ (y >> 16);
}
unsigned f5112(unsigned x)
{
    unsigned y = x * 0xa2e59c25u + 0x392ea38du;
    y ^= y >> 12;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xdabec943u; else y ^= 0xaf99fd53u;
    y -= x >> 5;
    y *= 0xb0f25691u;
    return y ^ (y >> 16);
}
unsigned f5113(unsigned x)
{
    unsigned y = x * 0x4d003e9bu + 0x6149c3cbu;
    y ^= y >> 6;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xe01267a9u; else y ^= 0xd75b82c1u;
    y -= x >> 2;
    y *= 0xb613aa67u;
    return y ^ (y >> 16);
}
unsigned f5114(unsigned x)
{
    unsigned y = x * 0x0bd083c1u + 0x366cc8f9u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xfb23a03fu; else y ^= 0x76f24e9fu;
    y -= x >> 5;
    y *= 0xa71a1bedu;
    return y ^ (y >> 16);
}
unsigned f5115(unsigned x)
{
    unsigned y = x * 0xacd17917u + 0xa5197297u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x0489fc85u; else y ^= 0xcbc8ec6du;
    y -= x >> 2;
    y *= 0x85e410a3u;
    return y ^ (y >> 16);
}
unsigned f5116(unsigned x)
{
    unsigned y = x * 0x4fd2581du + 0x55103c25u;
    y ^= y >> 11;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x13db11fbu; else y ^= 0x951d03abu;
    y -= x >> 7;
    y *= 0x95bada09u;
    return y ^ (y >> 16);
}
unsigned f5117(unsigned x)
{
    unsigned y = x * 0xdbd5e653u + 0xbbac3d23u;
    y ^= y >> 15;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x8f08e221u; else y ^= 0xa06e37d9u;
    y -= x >> 4;
    y *= 0x2ec8159fu;
    return y ^ (y >> 16);
}
unsigned f5118(unsigned x)
{
    unsigned y = x * 0x0fdcd539u + 0x2b4e0911u;
    y ^= y >> 5;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x8b233a77u; else y ^= 0x27140877u;
    y -= x >> 1;
    y *= 0x81260ce5u;
    return y ^ (y >> 16);
}
unsigned f5119(unsigned x)
{
    unsigned y = x * 0x4e73224fu + 0xd1cd8f6fu;
    y ^= y >> 14;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x1514147du; else y ^= 0x6bb2b105u;
    y -= x >> 5;
    y *= 0x7be3155bu;
    return y ^ (y >> 16);
}
unsigned f5120(unsigned x)
{
    unsigned y = x * 0xf5987715u + 0x33aafbbdu;
    y ^= y >> 11;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xc9aef5b3u; else y ^= 0x68070903u;
    y -= x >> 5;
    y *= 0x2b0ff081u;
    return y ^ (y >> 16);
}
unsigned f5121(unsigned x)
{
    unsigned y = x * 0x3d5b890bu + 0x8b76957bu;
    y ^= y >> 3;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x5b2b4f99u; else y ^= 0x2b4163f1u;
    y -= x >> 6;
    y *= 0xd4b12bd7u;
    return y ^ (y >> 16);
}
unsigned f5122(unsigned x)
{
    unsigned y = x * 0xe64079b1u + 0x7ca7a029u;
    y ^= y >> 10;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x6ee1dfafu; else y ^= 0x36e7714fu;
    y -= x >> 2;
    y *= 0x972b80ddu;
    return y ^ (y >> 16);
}
unsigned f5123(unsigned x)
{
    unsigned y = x * 0xa54a3687u + 0x2eda3b47u;
    y ^= y >> 3;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x50e50f75u; else y ^= 0xa3f51c9du;
    y -= x >> 5;
    y *= 0x7c833513u;
    return y ^ (y >> 16);
}
unsigned f5124(unsigned x)
{
    unsigned y = x * 0xe63ed90du + 0x1a2c4255u;
    y ^= y >> 7;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x83cc546bu; else y ^= 0x93b46d5bu;
    y -= x >> 4;
    y *= 0x8c8679f9u;
    return y ^ (y >> 16);
}
unsigned f5125(unsigned x)
{
    unsigned y = x * 0x5d7f06c3u + 0xff312cd3u;
    y ^= y >> 15;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xe1ca9011u; else y ^= 0x57846709u;
    y -= x >> 6;
    y *= 0x94bacd0fu;
    return y ^ (y >> 16);
}
unsigned f5126(unsigned x)
{
    unsigned y = x * 0xa9885129u + 0xa4b4ee41u;
    y ^= y >> 5;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x08e76fe7u; else y ^= 0x4086e927u;
    y -= x >> 7;
    y *= 0xcfa557d5u;
    return y ^ (y >> 16);
}
unsigned f5127(unsigned x)
{
    unsigned y = x * 0x20fa95bfu + 0x7345d61fu;
    y ^= y >> 15;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xd6f3cd6du; else y ^= 0x1bed8f35u;
    y -= x >> 5;
    y *= 0x7dc64fcbu;
    return y ^ (y >> 16);
}
unsigned f5128(unsigned x)
{
    unsigned y = x * 0x8cb85e05u + 0xd23d6fedu;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xfa910e23u; else y ^= 0x725d90b3u;
    y -= x >> 4;
    y *= 0x915f5671u;
    return y ^ (y >> 16);
}
unsigned f5129(unsigned x)
{
    unsigned y = x * 0x267a3f7bu + 0xb3c0632bu;
    y ^= y >> 12;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xc5638389u; else y ^= 0xa0a2a121u;
    y -= x >> 4;
    y *= 0xf2dcd947u;
    return y ^ (y >> 16);
}
unsigned f5130(unsigned x)
{
    unsigned y = x * 0x72ed3ba1u + 0xf4ed5359u;
    y ^= y >> 15;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xa847cb1fu; else y ^= 0x3da8cfffu;
    y -= x >> 6;
    y *= 0x4e7a71cdu;
    return y ^ (y >> 16);
}
unsigned f5131(unsigned x)
{
    unsigned y = x * 0xa3341ff7u + 0x8d32bff7u;
    y ^= y >> 5;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xc5232e65u; else y ^= 0xed7568cdu;
    y -= x >> 4;
    y *= 0xfc7a4583u;
    return y ^ (y >> 16);
}
unsigned f5132(unsigned x)
{
    unsigned y = x * 0xc463e5fdu + 0xeb83e485u;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xfaa702dbu; else y ^= 0x2a96d30bu;
    y -= x >> 1;
    y *= 0x1c0765e9u;
    return y ^ (y >> 16);
}
unsigned f5133(unsigned x)
{
    unsigned y = x * 0x54531333u + 0xc1e49883u;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x6d1f0a01u; else y ^= 0xa7437239u;
    y -= x >> 1;
    y *= 0x959b307fu;
    return y ^ (y >> 16);
}
unsigned f5134(unsigned x)
{
    unsigned y = x * 0x89d41919u + 0xcf842f71u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x0422d157u; else y ^= 0x1d1f85d7u;
    y -= x >> 4;
    y *= 0x1c7daec5u;
    return y ^ (y >> 16);
}
unsigned f5135(unsigned x)
{
    unsigned y = x * 0xeb32b52fu + 0x675f58cfu;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x4fc2125du; else y ^= 0xa6620965u;
    y -= x >> 5;
    y *= 0x9fb8f63bu;
    return y ^ (y >> 16);
}
unsigned f5136(unsigned x)
{
    unsigned y = x * 0x608c50f5u + 0x6d21001du;
    y ^= y >> 8;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0xf8841293u; else y ^= 0x7cd09463u;
    y -= x >> 6;
    y *= 0x99978861u;
    return y ^ (y >> 16);
}
unsigned f5137(unsigned x)
{
    unsigned y = x * 0xf85b61ebu + 0xbbba2cdbu;
    y ^= y >> 4;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xf4520379u; else y ^= 0x2aca3a51u;
    y -= x >> 3;
    y *= 0x8185b2b7u;
    return y ^ (y >> 16);
}
unsigned f5138(unsigned x)
{
    unsigned y = x * 0xc34dc991u + 0x50e8e289u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x6724628fu; else y ^= 0x48596aafu;
    y -= x >> 3;
    y *= 0xfeedeebdu;
    return y ^ (y >> 16);
}
unsigned f5139(unsigned x)
{
    unsigned y = x * 0xb13e3567u + 0x9ea600a7u;
    y ^= y >> 10;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x090b5955u; else y ^= 0xba04d0fdu;
    y -= x >> 6;
    y *= 0x8c6841f3u;
    return y ^ (y >> 16);
}
unsigned f5140(unsigned x)
{
    unsigned y = x * 0xe3e87eedu + 0xf73222b5u;
    y ^= y >> 9;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x53ea1d4bu; else y ^= 0x80d734bbu;
    y -= x >> 4;
    y *= 0xb1549dd9u;
    return y ^ (y >> 16);
}
unsigned f5141(unsigned x)
{
    unsigned y = x * 0xacb10ba3u + 0x9a398033u;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x49fd4ff1u; else y ^= 0x72d65969u;
    y -= x >> 4;
    y *= 0x04b83fefu;
    return y ^ (y >> 16);
}
unsigned f5142(unsigned x)
{
    unsigned y = x * 0x11972d09u + 0x6946cca1u;
    y ^= y >> 8;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x8b045ec7u; else y ^= 0x18e0de87u;
    y -= x >> 1;
    y *= 0x7ef611b5u;
    return y ^ (y >> 16);
}
unsigned f5143(unsigned x)
{
    unsigned y = x * 0x722a809fu + 0x277d177fu;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x58a5e34du; else y ^= 0x62ab1f95u;
    y -= x >> 2;
    y *= 0x68ba08abu;
    return y ^ (y >> 16);
}
unsigned f5144(unsigned x)
{
    unsigned y = x * 0x681b4fe5u + 0x5450ac4du;
    y ^= y >> 3;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x4b670303u; else y ^= 0x53531413u;
    y -= x >> 6;
    y *= 0x242f8651u;
    return y ^ (y >> 16);
}
unsigned f5145(unsigned x)
{
    unsigned y = x * 0x77bdf05bu + 0x9ab6f28bu;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x804dcf69u; else y ^= 0x28c32f81u;
    y -= x >> 3;
    y *= 0x525ab827u;
    return y ^ (y >> 16);
}
unsigned f5146(unsigned x)
{
    unsigned y = x * 0x43992381u + 0x66054db9u;
    y ^= y >> 6;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x2406a5ffu; else y ^= 0x3ddc415fu;
    y -= x >> 3;
    y *= 0x212cf7adu;
    return y ^ (y >> 16);
}
unsigned f5147(unsigned x)
{
    unsigned y = x * 0xead776d7u + 0xe376fd57u;
    y ^= y >> 5;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x23249045u; else y ^= 0xf31e552du;
    y -= x >> 7;
    y *= 0x0fac2a63u;
    return y ^ (y >> 16);
}
unsigned f5148(unsigned x)
{
    unsigned y = x * 0xb533a3ddu + 0x7b11fce5u;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x9fd4a3bbu; else y ^= 0xb348926bu;
    y -= x >> 3;
    y *= 0xdc4521c9u;
    return y ^ (y >> 16);
}
unsigned f5149(unsigned x)
{
    unsigned y = x * 0x5fb7f013u + 0x0c62e3e3u;
    y ^= y >> 3;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x4c1c61e1u; else y ^= 0xa1281c99u;
    y -= x >> 4;
    y *= 0xce20fb5fu;
    return y ^ (y >> 16);
}
unsigned f5150(unsigned x)
{
    unsigned y = x * 0xf4688cf9u + 0xeb47c5d1u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x1c7b1837u; else y ^= 0x118df337u;
    y -= x >> 5;
    y *= 0xcd1580a5u;
    return y ^ (y >> 16);
}
unsigned f5151(unsigned x)
{
    unsigned y = x * 0x43b0f80fu + 0x26c2122fu;
    y ^= y >> 11;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xa186403du; else y ^= 0x9823d1c5u;
    y -= x >> 5;
    y *= 0xf488871bu;
    return y ^ (y >> 16);
}
unsigned f5152(unsigned x)
{
    unsigned y = x * 0x892c5ad5u + 0xff87747du;
    y ^= y >> 13;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xe7d8df73u; else y ^= 0x8f980fc3u;
    y -= x >> 4;
    y *= 0x2c5e5041u;
    return y ^ (y >> 16);
}
unsigned f5153(unsigned x)
{
    unsigned y = x * 0xae20eacbu + 0x0dc9b43bu;
    y ^= y >> 7;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xb46de759u; else y ^= 0x955880b1u;
    y -= x >> 1;
    y *= 0x07cae997u;
    return y ^ (y >> 16);
}
unsigned f5154(unsigned x)
{
    unsigned y = x * 0xaac64971u + 0x5d6d94e9u;
    y ^= y >> 14;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x803d956fu; else y ^= 0xded4540fu;
    y -= x >> 3;
    y *= 0x649e8c9du;
    return y ^ (y >> 16);
}
unsigned f5155(unsigned x)
{
    unsigned y = x * 0xec2ee447u + 0x2da8b607u;
    y ^= y >> 7;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x68b5d335u; else y ^= 0x89fcf55du;
    y -= x >> 7;
    y *= 0x3664fed3u;
    return y ^ (y >> 16);
}
unsigned f5156(unsigned x)
{
    unsigned y = x * 0x0f6c54cdu + 0xf4be7315u;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x9365962bu; else y ^= 0x847dec1bu;
    y -= x >> 3;
    y *= 0x3f6ff1b9u;
    return y ^ (y >> 16);
}
unsigned f5157(unsigned x)
{
    unsigned y = x * 0xe346c083u + 0x3a53c393u;
    y ^= y >> 4;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xf1f33fd1u; else y ^= 0x4ce3bbc9u;
    y -= x >> 7;
    y *= 0x66a462cfu;
    return y ^ (y >> 16);
}
unsigned f5158(unsigned x)
{
    unsigned y = x * 0x289f38e9u + 0xba921b01u;
    y ^= y >> 4;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x1835fda7u; else y ^= 0x16a9c3e7u;
    y -= x >> 4;
    y *= 0x8ba2fb95u;
    return y ^ (y >> 16);
}
unsigned f5159(unsigned x)
{
    unsigned y = x * 0x26551b7fu + 0x821148dfu;
    y ^= y >> 13;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xa10a292du; else y ^= 0xade71ff5u;
    y -= x >> 4;
    y *= 0x63a3718bu;
    return y ^ (y >> 16);
}
unsigned f5160(unsigned x)
{
    unsigned y = x * 0x884671c5u + 0x3e4058adu;
    y ^= y >> 6;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x9f38a7e3u; else y ^= 0x49128773u;
    y -= x >> 5;
    y *= 0xb81ae631u;
    return y ^ (y >> 16);
}
unsigned f5161(unsigned x)
{
    unsigned y = x * 0x59c3513bu + 0x47c571ebu;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x7e894b49u; else y ^= 0x37152de1u;
    y -= x >> 1;
    y *= 0x85054707u;
    return y ^ (y >> 16);
}
unsigned f5162(unsigned x)
{
    unsigned y = x * 0xea8c3b61u + 0xe40cb819u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xb5d830dfu; else y ^= 0x75a4a2bfu;
    y -= x >> 1;
    y *= 0x9f69ad8du;
    return y ^ (y >> 16);
}
unsigned f5163(unsigned x)
{
    unsigned y = x * 0x42337db7u + 0x50fe2ab7u;
    y ^= y >> 13;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x6dc62225u; else y ^= 0xa79bb18du;
    y -= x >> 3;
    y *= 0xed71bf43u;
    return y ^ (y >> 16);
}
unsigned f5164(unsigned x)
{
    unsigned y = x * 0x207991bdu + 0x51928545u;
    y ^= y >> 13;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0xf85bf49bu; else y ^= 0x0cca41cbu;
    y -= x >> 7;
    y *= 0x802c0da9u;
    return y ^ (y >> 16);
}
unsigned f5165(unsigned x)
{
    unsigned y = x * 0x99fc7cf3u + 0x93bf1f43u;
    y ^= y >> 6;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x54b8e9c1u; else y ^= 0xf47436f9u;
    y -= x >> 7;
    y *= 0x3bd1763fu;
    return y ^ (y >> 16);
}
unsigned f5166(unsigned x)
{
    unsigned y = x * 0xd75230d9u + 0x57f0cc31u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x2ea40f17u; else y ^= 0x19775097u;
    y -= x >> 6;
    y *= 0xde258285u;
    return y ^ (y >> 16);
}
unsigned f5167(unsigned x)
{
    unsigned y = x * 0x8965eaefu + 0xb00dbb8fu;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x84989e1du; else y ^= 0x5ad00a25u;
    y -= x >> 5;
    y *= 0x4b49c7fbu;
    return y ^ (y >> 16);
}
unsigned f5168(unsigned x)
{
    unsigned y = x * 0xf8b094b5u + 0x67b658ddu;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x8fa55c53u; else y ^= 0xc4f57b23u;
    y -= x >> 3;
    y *= 0xc81c4821u;
    return y ^ (y >> 16);
}
unsigned f5169(unsigned x)
{
    unsigned y = x * 0x5da423abu + 0xa13d2b9bu;
    y ^= y >> 4;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x5f36fb39u; else y ^= 0xd0443711u;
    y -= x >> 2;
    y *= 0x5df8d077u;
    return y ^ (y >> 16);
}
unsigned f5170(unsigned x)
{
    unsigned y = x * 0x1f61f951u + 0x5a8db749u;
    y ^= y >> 11;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x07a5784fu; else y ^= 0x86702d6fu;
    y -= x >> 7;
    y *= 0xbe755a7du;
    return y ^ (y >> 16);
}
unsigned f5171(unsigned x)
{
    unsigned y = x * 0xda944327u + 0xd2fa5b67u;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xf51c7d15u; else y ^= 0xdcb589bdu;
    y -= x >> 7;
    y *= 0xce716bb3u;
    return y ^ (y >> 16);
}
unsigned f5172(unsigned x)
{
    unsigned y = x * 0x5d025aadu + 0x1ea93375u;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x1d36bf0bu; else y ^= 0x6a40937bu;
    y -= x >> 1;
    y *= 0x36907599u;
    return y ^ (y >> 16);
}
unsigned f5173(unsigned x)
{
    unsigned y = x * 0x43382563u + 0x8617f6f3u;
    y ^= y >> 7;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x18645fb1u; else y ^= 0xaa048e29u;
    y -= x >> 7;
    y *= 0x23f735afu;
    return y ^ (y >> 16);
}
unsigned f5174(unsigned x)
{
    unsigned y = x * 0x4c5874c9u + 0x8feed961u;
    y ^= y >> 11;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xd0f44c87u; else y ^= 0x9cf99947u;
    y -= x >> 6;
    y *= 0x76e41575u;
    return y ^ (y >> 16);
}
unsigned f5175(unsigned x)
{
    unsigned y = x * 0xf4f2665fu + 0x311a6a3fu;
    y ^= y >> 14;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x20589f0du; else y ^= 0xd5799055u;
    y -= x >> 3;
    y *= 0x257a8a6bu;
    return y ^ (y >> 16);
}
unsigned f5176(unsigned x)
{
    unsigned y = x * 0x2c71c3a5u + 0x8ae4750du;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x93fdfcc3u; else y ^= 0x2633ead3u;
    y -= x >> 7;
    y *= 0x47d97611u;
    return y ^ (y >> 16);
}
unsigned f5177(unsigned x)
{
    unsigned y = x * 0x3182621bu + 0x4883e14bu;
    y ^= y >> 12;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x59cdf729u; else y ^= 0x4ef09c41u;
    y -= x >> 5;
    y *= 0x475485e7u;
    return y ^ (y >> 16);
}
unsigned f5178(unsigned x)
{
    unsigned y = x * 0x807e8341u + 0x055b9279u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x31346bbfu; else y ^= 0x7f19f41fu;
    y -= x >> 4;
    y *= 0xb568936du;
    return y ^ (y >> 16);
}
unsigned f5179(unsigned x)
{
    unsigned y = x * 0x73c03497u + 0x9ae04817u;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xe03fe405u; else y ^= 0x51c57dedu;
    y -= x >> 7;
    y *= 0x8fc30423u;
    return y ^ (y >> 16);
}
unsigned f5180(unsigned x)
{
    unsigned y = x * 0x706daf9du + 0xb8dd7da5u;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x4534f57bu; else y ^= 0x70b3e12bu;
    y -= x >> 4;
    y *= 0xdd742989u;
    return y ^ (y >> 16);
}
unsigned f5181(unsigned x)
{
    unsigned y = x * 0x6b18b9d3u + 0x2c914aa3u;
    y ^= y >> 6;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x5baca1a1u; else y ^= 0x437fc159u;
    y -= x >> 7;
    y *= 0xce24a11fu;
    return y ^ (y >> 16);
}
unsigned f5182(unsigned x)
{
    unsigned y = x * 0xe64904b9u + 0xaad74291u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xa115b5f7u; else y ^= 0x65f39df7u;
    y -= x >> 2;
    y *= 0x86e5b465u;
    return y ^ (y >> 16);
}
unsigned f5183(unsigned x)
{
    unsigned y = x * 0x79c98dcfu + 0x3f5a54efu;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xdf312bfdu; else y ^= 0x043eb285u;
    y -= x >> 1;
    y *= 0xc0f4b8dbu;
    return y ^ (y >> 16);
}
unsigned f5184(unsigned x)
{
    unsigned y = x * 0x2450fe95u + 0x9e85ad3du;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xb3e18933u; else y ^= 0x1d80d683u;
    y -= x >> 7;
    y *= 0xfd897001u;
    return y ^ (y >> 16);
}
unsigned f5185(unsigned x)
{
    unsigned y = x * 0x51dd0c8bu + 0xf1ac92fbu;
    y ^= y >> 8;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xe4653f19u; else y ^= 0xfce55d71u;
    y -= x >> 1;
    y *= 0x86876757u;
    return y ^ (y >> 16);
}
unsigned f5186(unsigned x)
{
    unsigned y = x * 0x4fd8d931u + 0x3ca149a9u;
    y ^= y >> 10;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xd6d40b2fu; else y ^= 0x6744f6cfu;
    y -= x >> 2;
    y *= 0x6eaa585du;
    return y ^ (y >> 16);
}
unsigned f5187(unsigned x)
{
    unsigned y = x * 0x0ce65207u + 0xa1b2f0c7u;
    y ^= y >> 9;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x1f7756f5u; else y ^= 0xf7068e1du;
    y -= x >> 5;
    y *= 0x74858893u;
    return y ^ (y >> 16);
}
unsigned f5188(unsigned x)
{
    unsigned y = x * 0x2ce2908du + 0x7cca63d5u;
    y ^= y >> 10;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x185597ebu; else y ^= 0x59b72adbu;
    y -= x >> 7;
    y *= 0xc26e2979u;
    return y ^ (y >> 16);
}
unsigned f5189(unsigned x)
{
    unsigned y = x * 0xda7d3a43u + 0x001e1a53u;
    y ^= y >> 10;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0xa808af91u; else y ^= 0x8a90d089u;
    y -= x >> 7;
    y *= 0x3228b88fu;
    return y ^ (y >> 16);
}
unsigned f5190(unsigned x)
{
    unsigned y = x * 0x067ae0a9u + 0x9cb507c1u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xe1b74b67u; else y ^= 0x2ae85ea7u;
    y -= x >> 2;
    y *= 0xadf15f55u;
    return y ^ (y >> 16);
}
unsigned f5191(unsigned x)
{
    unsigned y = x * 0x217a613fu + 0x7eb07b9fu;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xb2c944edu; else y ^= 0xad3a70b5u;
    y -= x >> 6;
    y *= 0xb137534bu;
    return y ^ (y >> 16);
}
unsigned f5192(unsigned x)
{
    unsigned y = x * 0x7fd54585u + 0xb115016du;
    y ^= y >> 14;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x93af01a3u; else y ^= 0x994f3e33u;
    y -= x >> 1;
    y *= 0x7a2335f1u;
    return y ^ (y >> 16);
}
unsigned f5193(unsigned x)
{
    unsigned y = x * 0xaff322fbu + 0x868a40abu;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xd7d3d309u; else y ^= 0xafad7aa1u;
    y -= x >> 1;
    y *= 0x61c074c7u;
    return y ^ (y >> 16);
}
unsigned f5194(unsigned x)
{
    unsigned y = x * 0xca27fb21u + 0x9c49dcd9u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xf593569fu; else y ^= 0x9054357fu;
    y -= x >> 3;
    y *= 0xbb61a94du;
    return y ^ (y >> 16);
}
unsigned f5195(unsigned x)
{
    unsigned y = x * 0x55f59b77u + 0xa2355577u;
    y ^= y >> 14;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xa1c9d5e5u; else y ^= 0xb473ba4du;
    y -= x >> 3;
    y *= 0xbc97f903u;
    return y ^ (y >> 16);
}
unsigned f5196(unsigned x)
{
    unsigned y = x * 0x7b47fd7du + 0xf6cae605u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x1357a65bu; else y ^= 0x749d708bu;
    y -= x >> 4;
    y *= 0xf5d57569u;
    return y ^ (y >> 16);
}
unsigned f5197(unsigned x)
{
    unsigned y = x * 0x0704a6b3u + 0x87716603u;
    y ^= y >> 14;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xe1af8981u; else y ^= 0x6ca2bbb9u;
    y -= x >> 3;
    y *= 0x00927bffu;
    return y ^ (y >> 16);
}
unsigned f5198(unsigned x)
{
    unsigned y = x * 0x01050899u + 0x355328f1u;
    y ^= y >> 8;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xe6480cd7u; else y ^= 0x441adb57u;
    y -= x >> 6;
    y *= 0xea8e1645u;
    return y ^ (y >> 16);
}
unsigned f5199(unsigned x)
{
    unsigned y = x * 0x5e53e0afu + 0xacbfde4fu;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x0387e9ddu; else y ^= 0xa647cae5u;
    y -= x >> 3;
    y *= 0xbe8159bbu;
    return y ^ (y >> 16);
}
unsigned f5200(unsigned x)
{
    unsigned y = x * 0x6d459875u + 0x18cd719du;
    y ^= y >> 9;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xe4856613u; else y ^= 0x75d221e3u;
    y -= x >> 5;
    y *= 0x095dc7e1u;
    return y ^ (y >> 16);
}
unsigned f5201(unsigned x)
{
    unsigned y = x * 0x21c3a56bu + 0xd6afea5bu;
    y ^= y >> 11;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x5fb0b2f9u; else y ^= 0xf893f3d1u;
    y -= x >> 2;
    y *= 0x8feeae37u;
    return y ^ (y >> 16);
}
unsigned f5202(unsigned x)
{
    unsigned y = x * 0x16e2e911u + 0x34004c09u;
    y ^= y >> 4;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x53414e0fu; else y ^= 0x456ab02fu;
    y -= x >> 4;
    y *= 0x4375863du;
    return y ^ (y >> 16);
}
unsigned f5203(unsigned x)
{
    unsigned y = x * 0x1f9d10e7u + 0xc8ea7627u;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x44fe60d5u; else y ^= 0x99c8027du;
    y -= x >> 3;
    y *= 0x14995573u;
    return y ^ (y >> 16);
}
unsigned f5204(unsigned x)
{
    unsigned y = x * 0x4b44f66du + 0x12fa0435u;
    y ^= y >> 4;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xf7ba20cbu; else y ^= 0xd679b23bu;
    y -= x >> 5;
    y *= 0x3ac10d59u;
    return y ^ (y >> 16);
}
unsigned f5205(unsigned x)
{
    unsigned y = x * 0x830dff23u + 0x06fe2db3u;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x37982f71u; else y ^= 0x2ae082e9u;
    y -= x >> 7;
    y *= 0x12b0eb6fu;
    return y ^ (y >> 16);
}
unsigned f5206(unsigned x)
{
    unsigned y = x * 0x0cbe7c89u + 0x503ca621u;
    y ^= y >> 4;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x82f6fa47u; else y ^= 0x5b8e1407u;
    y -= x >> 4;
    y *= 0x8a02d935u;
    return y ^ (y >> 16);
}
unsigned f5207(unsigned x)
{
    unsigned y = x * 0x7b650c1fu + 0x50eb7cffu;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xa0941acdu; else y ^= 0x0501c115u;
    y -= x >> 1;
    y *= 0x55d1cc2bu;
    return y ^ (y >> 16);
}
unsigned f5208(unsigned x)
{
    unsigned y = x * 0x99a8f765u + 0xa3a9fdcdu;
    y ^= y >> 3;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xd443b683u; else y ^= 0x2cfc8193u;
    y -= x >> 5;
    y *= 0xa1b025d1u;
    return y ^ (y >> 16);
}
unsigned f5209(unsigned x)
{
    unsigned y = x * 0xd20d93dbu + 0x4770900bu;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xea52dee9u; else y ^= 0x54a3c901u;
    y -= x >> 7;
    y *= 0xa8c113a7u;
    return y ^ (y >> 16);
}
unsigned f5210(unsigned x)
{
    unsigned y = x * 0x3840a301u + 0xb72f9739u;
    y ^= y >> 15;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xee6cf17fu; else y ^= 0x7b6b66dfu;
    y -= x >> 6;
    y *= 0x758cef2du;
    return y ^ (y >> 16);
}
unsigned f5211(unsigned x)
{
    unsigned y = x * 0xcb4bb257u + 0x641552d7u;
    y ^= y >> 14;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xc59bf7c5u; else y ^= 0x0e7e66adu;
    y -= x >> 3;
    y *= 0x05e89de3u;
    return y ^ (y >> 16);
}
unsigned f5212(unsigned x)
{
    unsigned y = x * 0x83407b5du + 0x4d32be65u;
    y ^= y >> 4;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x3bbc073bu; else y ^= 0x0a1eefebu;
    y -= x >> 4;
    y *= 0xf707f149u;
    return y ^ (y >> 16);
}
unsigned f5213(unsigned x)
{
    unsigned y = x * 0x6db84393u + 0x30f77163u;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x1379a161u; else y ^= 0x8a352619u;
    y -= x >> 7;
    y *= 0xda9306dfu;
    return y ^ (y >> 16);
}
unsigned f5214(unsigned x)
{
    unsigned y = x * 0x333e3c79u + 0x04bc7f51u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x7cb313b7u; else y ^= 0x1d0508b7u;
    y -= x >> 7;
    y *= 0x1856a825u;
    return y ^ (y >> 16);
}
unsigned f5215(unsigned x)
{
    unsigned y = x * 0x0c7ce38fu + 0x6c5657afu;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xafd4d7bdu; else y ^= 0x4ec35345u;
    y -= x >> 3;
    y *= 0xf8e7aa9bu;
    return y ^ (y >> 16);
}
unsigned f5216(unsigned x)
{
    unsigned y = x * 0x20c66255u + 0xc765a5fdu;
    y ^= y >> 7;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x7d88f2f3u; else y ^= 0x86815d43u;
    y -= x >> 2;
    y *= 0xd4514fc1u;
    return y ^ (y >> 16);
}
unsigned f5217(unsigned x)
{
    unsigned y = x * 0xb04fee4bu + 0x83df31bbu;
    y ^= y >> 3;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x18d156d9u; else y ^= 0x5ca7fa31u;
    y -= x >> 4;
    y *= 0x94a6a517u;
    return y ^ (y >> 16);
}
unsigned f5218(unsigned x)
{
    unsigned y = x * 0xfb3828f1u + 0xad02be69u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x6e6540efu; else y ^= 0x80f9598fu;
    y -= x >> 3;
    y *= 0x770ee41du;
    return y ^ (y >> 16);
}
unsigned f5219(unsigned x)
{
    unsigned y = x * 0xbb307fc7u + 0x93b8eb87u;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xaee99ab5u; else y ^= 0x01d1e6ddu;
    y -= x >> 7;
    y *= 0x66a4d253u;
    return y ^ (y >> 16);
}
unsigned f5220(unsigned x)
{
    unsigned y = x * 0xf0618c4du + 0xe1101495u;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x7a5c59abu; else y ^= 0xc020299bu;
    y -= x >> 6;
    y *= 0x23412139u;
    return y ^ (y >> 16);
}
unsigned f5221(unsigned x)
{
    unsigned y = x * 0xe2e27403u + 0xd5503113u;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x09cadf51u; else y ^= 0x034ba549u;
    y -= x >> 5;
    y *= 0xd307ce4fu;
    return y ^ (y >> 16);
}
unsigned f5222(unsigned x)
{
    unsigned y = x * 0x40db4869u + 0xd5ddb481u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xf92b5927u; else y ^= 0xe602b967u;
    y -= x >> 3;
    y *= 0x50508315u;
    return y ^ (y >> 16);
}
unsigned f5223(unsigned x)
{
    unsigned y = x * 0x5e2a66ffu + 0x29e36e5fu;
    y ^= y >> 15;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x9df120adu; else y ^= 0xa8a78175u;
    y -= x >> 2;
    y *= 0xae41f50bu;
    return y ^ (y >> 16);
}
unsigned f5224(unsigned x)
{
    unsigned y = x * 0x7d24d945u + 0xd17b6a2du;
    y ^= y >> 10;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x57b41b63u; else y ^= 0x47d3b4f3u;
    y -= x >> 7;
    y *= 0xbd3845b1u;
    return y ^ (y >> 16);
}
unsigned f5225(unsigned x)
{
    unsigned y = x * 0xe0c9b4bbu + 0x2ccecf6bu;
    y ^= y >> 10;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xaf031ac9u; else y ^= 0xf52b8761u;
    y -= x >> 7;
    y *= 0xfcce6287u;
    return y ^ (y >> 16);
}
unsigned f5226(unsigned x)
{
    unsigned y = x * 0xe7807ae1u + 0xa064c199u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x93393c5fu; else y ^= 0xae77883fu;
    y -= x >> 2;
    y *= 0x1422650du;
    return y ^ (y >> 16);
}
unsigned f5227(unsigned x)
{
    unsigned y = x * 0xc23a7937u + 0xf9984037u;
    y ^= y >> 6;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x4aee49a5u; else y ^= 0x1abd830du;
    y -= x >> 4;
    y *= 0xc9acf2c3u;
    return y ^ (y >> 16);
}
unsigned f5228(unsigned x)
{
    unsigned y = x * 0x368f293du + 0xf9ed06c5u;
    y ^= y >> 5;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xe35a181bu; else y ^= 0x7ed05f4bu;
    y -= x >> 5;
    y *= 0x3ac39d29u;
    return y ^ (y >> 16);
}
unsigned f5229(unsigned x)
{
    unsigned y = x * 0x6b2b9073u + 0x91bb6cc3u;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xc9c2e941u; else y ^= 0xf28f0079u;
    y -= x >> 5;
    y *= 0xef9e41bfu;
    return y ^ (y >> 16);
}
unsigned f5230(unsigned x)
{
    unsigned y = x * 0xb4aca059u + 0xe26b45b1u;
    y ^= y >> 3;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0xeececa97u; else y ^= 0x75ca2617u;
    y -= x >> 7;
    y *= 0x0b776a05u;
    return y ^ (y >> 16);
}
unsigned f5231(unsigned x)
{
    unsigned y = x * 0xe5bc966fu + 0x8e35c10fu;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x0e4ff59du; else y ^= 0x07894ba5u;
    y -= x >> 3;
    y *= 0x711fab7bu;
    return y ^ (y >> 16);
}
unsigned f5232(unsigned x)
{
    unsigned y = x * 0x780b5c35u + 0x17264a5du;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xa6e42fd3u; else y ^= 0xe42688a3u;
    y -= x >> 7;
    y *= 0xf31c07a1u;
    return y ^ (y >> 16);
}
unsigned f5233(unsigned x)
{
    unsigned y = x * 0x2c79e72bu + 0x88d2691bu;
    y ^= y >> 11;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x837f2ab9u; else y ^= 0x7e797091u;
    y -= x >> 5;
    y *= 0xbb274bf7u;
    return y ^ (y >> 16);
}
unsigned f5234(unsigned x)
{
    unsigned y = x * 0x2f9098d1u + 0x5000a0c9u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xa5b7e3cfu; else y ^= 0x1608f2efu;
    y -= x >> 2;
    y *= 0xafae71fdu;
    return y ^ (y >> 16);
}
unsigned f5235(unsigned x)
{
    unsigned y = x * 0x94189ea7u + 0x693650e7u;
    y ^= y >> 13;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x92710495u; else y ^= 0xe7fc3b3du;
    y -= x >> 4;
    y *= 0xee9fff33u;
    return y ^ (y >> 16);
}
unsigned f5236(unsigned x)
{
    unsigned y = x * 0xc070522du + 0xe2e494f5u;
    y ^= y >> 10;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xab34428bu; else y ^= 0x524290fbu;
    y -= x >> 1;
    y *= 0x2ba66519u;
    return y ^ (y >> 16);
}
unsigned f5237(unsigned x)
{
    unsigned y = x * 0x6bf298e3u + 0x81ac2473u;
    y ^= y >> 3;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x0d58bf31u; else y ^= 0xc82a37a9u;
    y -= x >> 6;
    y *= 0x0ca5612fu;
    return y ^ (y >> 16);
}
unsigned f5238(unsigned x)
{
    unsigned y = x * 0xb0894449u + 0x14f032e1u;
    y ^= y >> 7;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x94cc6807u; else y ^= 0x9d5e4ec7u;
    y -= x >> 1;
    y *= 0x32125cf5u;
    return y ^ (y >> 16);
}
unsigned f5239(unsigned x)
{
    unsigned y = x * 0xb14271dfu + 0x27b04fbfu;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xcb18568du; else y ^= 0x6003b1d5u;
    y -= x >> 7;
    y *= 0xa17fcdebu;
    return y ^ (y >> 16);
}
unsigned f5240(unsigned x)
{
    unsigned y = x * 0x1980eb25u + 0x2561468du;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xebf83043u; else y ^= 0x2c6cd853u;
    y -= x >> 3;
    y *= 0x77739591u;
    return y ^ (y >> 16);
}
unsigned f5241(unsigned x)
{
    unsigned y = x * 0x711f859bu + 0x343cfecbu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x6f9c86a9u; else y ^= 0x049cb5c1u;
    y -= x >> 6;
    y *= 0x4a606167u;
    return y ^ (y >> 16);
}
unsigned f5242(unsigned x)
{
    unsigned y = x * 0xa09f82c1u + 0xde415bf9u;
    y ^= y >> 5;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xe770373fu; else y ^= 0x3390999fu;
    y -= x >> 5;
    y *= 0x335a0aedu;
    return y ^ (y >> 16);
}
unsigned f5243(unsigned x)
{
    unsigned y = x * 0x3539f017u + 0x97d61d97u;
    y ^= y >> 10;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x1cf8cb85u; else y ^= 0x10090f6du;
    y -= x >> 7;
    y *= 0x31dcf7a3u;
    return y ^ (y >> 16);
}
unsigned f5244(unsigned x)
{
    unsigned y = x * 0xaf6c071du + 0x36d1bf25u;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x7b29d8fbu; else y ^= 0x7c49beabu;
    y -= x >> 6;
    y *= 0x46c07909u;
    return y ^ (y >> 16);
}
unsigned f5245(unsigned x)
{
    unsigned y = x * 0x97568d53u + 0xee555823u;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x89436121u; else y ^= 0x38084ad9u;
    y -= x >> 7;
    y *= 0x5f2c2c9fu;
    return y ^ (y >> 16);
}
unsigned f5246(unsigned x)
{
    unsigned y = x * 0xe9083439u + 0x53b77c11u;
    y ^= y >> 15;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xd3133177u; else y ^= 0xef823377u;
    y -= x >> 3;
    y *= 0xab285be5u;
    return y ^ (y >> 16);
}
unsigned f5247(unsigned x)
{
    unsigned y = x * 0xd78af94fu + 0xbe761a6fu;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xb531437du; else y ^= 0xd671b405u;
    y -= x >> 6;
    y *= 0x74215c5bu;
    return y ^ (y >> 16);
}
unsigned f5248(unsigned x)
{
    unsigned y = x * 0x984c8615u + 0xf0e75ebdu;
    y ^= y >> 9;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x548f1cb3u; else y ^= 0xff59a403u;
    y -= x >> 6;
    y *= 0xa675ef81u;
    return y ^ (y >> 16);
}
unsigned f5249(unsigned x)
{
    unsigned y = x * 0x1139900bu + 0xd121907bu;
    y ^= y >> 11;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x3f722e99u; else y ^= 0x6f6056f1u;
    y -= x >> 2;
    y *= 0x35e8a2d7u;
    return y ^ (y >> 16);
}
unsigned f5250(unsigned x)
{
    unsigned y = x * 0x92a438b1u + 0x0151f329u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x02b136afu; else y ^= 0x9cb17c4fu;
    y -= x >> 1;
    y *= 0xff8c2fddu;
    return y ^ (y >> 16);
}
unsigned f5251(unsigned x)
{
    unsigned y = x * 0x6acd6d87u + 0xcc7aa647u;
    y ^= y >> 7;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x10cc9e75u; else y ^= 0x811eff9du;
    y -= x >> 6;
    y *= 0xfc82dc13u;
    return y ^ (y >> 16);
}
unsigned f5252(unsigned x)
{
    unsigned y = x * 0xcba9480du + 0x104f8555u;
    y ^= y >> 4;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xe139db6bu; else y ^= 0x2478e85bu;
    y -= x >> 5;
    y *= 0x2fa8d8f9u;
    return y ^ (y >> 16);
}
unsigned f5253(unsigned x)
{
    unsigned y = x * 0x5c366dc3u + 0xfeaa07d3u;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xdcf9cf11u; else y ^= 0x69d43a09u;
    y -= x >> 5;
    y *= 0xe501a40fu;
    return y ^ (y >> 16);
}
unsigned f5254(unsigned x)
{
    unsigned y = x * 0x95807029u + 0xb0cc2141u;
    y ^= y >> 10;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xb25226e7u; else y ^= 0x70b8d427u;
    y -= x >> 4;
    y *= 0x4c8066d5u;
    return y ^ (y >> 16);
}
unsigned f5255(unsigned x)
{
    unsigned y = x * 0xe8252cbfu + 0x046a211fu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0xb441bc6du; else y ^= 0xeeee5235u;
    y -= x >> 1;
    y *= 0x628356cbu;
    return y ^ (y >> 16);
}
unsigned f5256(unsigned x)
{
    unsigned y = x * 0x49f52d05u + 0x063392edu;
    y ^= y >> 3;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x2b07f523u; else y ^= 0xf95febb3u;
    y -= x >> 3;
    y *= 0x271a1571u;
    return y ^ (y >> 16);
}
unsigned f5257(unsigned x)
{
    unsigned y = x * 0x6407067bu + 0xb7531e2bu;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xa1d72289u; else y ^= 0xb24f5421u;
    y -= x >> 3;
    y *= 0x89ef1047u;
    return y ^ (y >> 16);
}
unsigned f5258(unsigned x)
{
    unsigned y = x * 0xd855baa1u + 0x331d6659u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x7a89e21fu; else y ^= 0xb0ce9affu;
    y -= x >> 1;
    y *= 0xdb6be0cdu;
    return y ^ (y >> 16);
}
unsigned f5259(unsigned x)
{
    unsigned y = x * 0x2ac216f7u + 0x8fe6eaf7u;
    y ^= y >> 10;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x12f37d65u; else y ^= 0xa1390bcdu;
    y -= x >> 5;
    y *= 0x3470ac83u;
    return y ^ (y >> 16);
}
unsigned f5260(unsigned x)
{
    unsigned y = x * 0x740f14fdu + 0x39b8e785u;
    y ^= y >> 14;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xc02349dbu; else y ^= 0x08230e0bu;
    y -= x >> 4;
    y *= 0xccb684e9u;
    return y ^ (y >> 16);
}
unsigned f5261(unsigned x)
{
    unsigned y = x * 0x56313a33u + 0x675d3383u;
    y ^= y >> 5;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x82b30901u; else y ^= 0x28f90539u;
    y -= x >> 1;
    y *= 0xd4b4c77fu;
    return y ^ (y >> 16);
}
unsigned f5262(unsigned x)
{
    unsigned y = x * 0x6008f819u + 0x99f92271u;
    y ^= y >> 9;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xcbf84857u; else y ^= 0x474530d7u;
    y -= x >> 1;
    y *= 0xcaa17dc5u;
    return y ^ (y >> 16);
}
unsigned f5263(unsigned x)
{
    unsigned y = x * 0x5b600c2fu + 0x452f63cfu;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xa6b0c15du; else y ^= 0xbd548c65u;
    y -= x >> 2;
    y *= 0x9ae4bd3bu;
    return y ^ (y >> 16);
}
unsigned f5264(unsigned x)
{
    unsigned y = x * 0x92c1dff5u + 0xb980e31du;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x4681b993u; else y ^= 0x24b2af63u;
    y -= x >> 7;
    y *= 0xdb170761u;
    return y ^ (y >> 16);
}
unsigned f5265(unsigned x)
{
    unsigned y = x * 0x2586e8ebu + 0xa464a7dbu;
    y ^= y >> 4;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x18626279u; else y ^= 0xfcb4ad51u;
    y -= x >> 5;
    y *= 0x4362a9b7u;
    return y ^ (y >> 16);
}
unsigned f5266(unsigned x)
{
    unsigned y = x * 0xaf2b0891u + 0xe14eb589u;
    y ^= y >> 15;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x1ac9398fu; else y ^= 0x490af5afu;
    y -= x >> 1;
    y *= 0xe4e01dbdu;
    return y ^ (y >> 16);
}
unsigned f5267(unsigned x)
{
    unsigned y = x * 0x0bc6ec67u + 0x5c9deba7u;
    y ^= y >> 15;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x37346855u; else y ^= 0x7e1233fdu;
    y -= x >> 7;
    y *= 0xac4568f3u;
    return y ^ (y >> 16);
}
unsigned f5268(unsigned x)
{
    unsigned y = x * 0x8e446dedu + 0x5d28e5b5u;
    y ^= y >> 13;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xbf65244bu; else y ^= 0x2a5b2fbbu;
    y -= x >> 1;
    y *= 0x37007cd9u;
    return y ^ (y >> 16);
}
unsigned f5269(unsigned x)
{
    unsigned y = x * 0xbda5f2a3u + 0x1ae1db33u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xbf660ef1u; else y ^= 0x14a1ac69u;
    y -= x >> 4;
    y *= 0x0d9496efu;
    return y ^ (y >> 16);
}
unsigned f5270(unsigned x)
{
    unsigned y = x * 0x5578cc09u + 0x08c97fa1u;
    y ^= y >> 7;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xba3495c7u; else y ^= 0x6b2a4987u;
    y -= x >> 4;
    y *= 0xa8d2a0b5u;
    return y ^ (y >> 16);
}
unsigned f5271(unsigned x)
{
    unsigned y = x * 0x024a979fu + 0x1628e27fu;
    y ^= y >> 10;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x51a5524du; else y ^= 0x153f6295u;
    y -= x >> 6;
    y *= 0x70448fabu;
    return y ^ (y >> 16);
}
unsigned f5272(unsigned x)
{
    unsigned y = x * 0xd5b99ee5u + 0x56ca4f4du;
    y ^= y >> 14;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x7adb6a03u; else y ^= 0xa944ef13u;
    y -= x >> 3;
    y *= 0xcee3c551u;
    return y ^ (y >> 16);
}
unsigned f5273(unsigned x)
{
    unsigned y = x * 0xe678375bu + 0x6ba92d8bu;
    y ^= y >> 7;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xe76aee69u; else y ^= 0xe99b6281u;
    y -= x >> 2;
    y *= 0xbff26f27u;
    return y ^ (y >> 16);
}
unsigned f5274(unsigned x)
{
    unsigned y = x * 0xaf5b2281u + 0x9d50e0b9u;
    y ^= y >> 13;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x67fe3cffu; else y ^= 0x68498c5fu;
    y -= x >> 1;
    y *= 0x808fe6adu;
    return y ^ (y >> 16);
}
unsigned f5275(unsigned x)
{
    unsigned y = x * 0xb54aedd7u + 0x4ee2a857u;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xf0165f45u; else y ^= 0xfd25782du;
    y -= x >> 2;
    y *= 0x93601163u;
    return y ^ (y >> 16);
}
unsigned f5276(unsigned x)
{
    unsigned y = x * 0x76b052ddu + 0x347a7fe5u;
    y ^= y >> 15;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xbb3e6abbu; else y ^= 0x83f44d6bu;
    y -= x >> 6;
    y *= 0xaa5dc0c9u;
    return y ^ (y >> 16);
}
unsigned f5277(unsigned x)
{
    unsigned y = x * 0xd7b39713u + 0xf96afee3u;
    y ^= y >> 5;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x92c9e0e1u; else y ^= 0xcfb92f99u;
    y -= x >> 4;
    y *= 0x87b0125fu;
    return y ^ (y >> 16);
}
unsigned f5278(unsigned x)
{
    unsigned y = x * 0xd566ebf9u + 0xb28838d1u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x87f60f37u; else y ^= 0x562b1e37u;
    y -= x >> 4;
    y *= 0x291acfa5u;
    return y ^ (y >> 16);
}
unsigned f5279(unsigned x)
{
    unsigned y = x * 0x76b3cf0fu + 0x06799d2fu;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x51066f3du; else y ^= 0xba09d4c5u;
    y -= x >> 4;
    y *= 0xca61ce1bu;
    return y ^ (y >> 16);
}
unsigned f5280(unsigned x)
{
    unsigned y = x * 0x64a369d5u + 0x51cad77du;
    y ^= y >> 11;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x08b40673u; else y ^= 0x7cc9aac3u;
    y -= x >> 2;
    y *= 0x29b74f41u;
    return y ^ (y >> 16);
}
unsigned f5281(unsigned x)
{
    unsigned y = x * 0x7c59f1cbu + 0xa633af3bu;
    y ^= y >> 5;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x0607c659u; else y ^= 0xafce73b1u;
    y -= x >> 1;
    y *= 0x2e0d6097u;
    return y ^ (y >> 16);
}
unsigned f5282(unsigned x)
{
    unsigned y = x * 0xbbdd0871u + 0x4c4ee7e9u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x0f77ec6fu; else y ^= 0xeb2d5f0fu;
    y -= x >> 2;
    y *= 0x49e23b9du;
    return y ^ (y >> 16);
}
unsigned f5283(unsigned x)
{
    unsigned y = x * 0x4f7d1b47u + 0xd4b82107u;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xfee06235u; else y ^= 0x0badd85du;
    y -= x >> 1;
    y *= 0xe5dfa5d3u;
    return y ^ (y >> 16);
}
unsigned f5284(unsigned x)
{
    unsigned y = x * 0xf079c3cdu + 0xb948b615u;
    y ^= y >> 5;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x34ae1d2bu; else y ^= 0xb381671bu;
    y -= x >> 7;
    y *= 0x756550b9u;
    return y ^ (y >> 16);
}
unsigned f5285(unsigned x)
{
    unsigned y = x * 0x66392783u + 0x80eb9e93u;
    y ^= y >> 6;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xa7557ed1u; else y ^= 0x30ea8ec9u;
    y -= x >> 1;
    y *= 0xc3d639cfu;
    return y ^ (y >> 16);
}
unsigned f5286(unsigned x)
{
    unsigned y = x * 0x822a57e9u + 0x38404e01u;
    y ^= y >> 3;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x20ebb4a7u; else y ^= 0xb3caaee7u;
    y -= x >> 3;
    y *= 0x3c410a95u;
    return y ^ (y >> 16);
}
unsigned f5287(unsigned x)
{
    unsigned y = x * 0x8b2ab27fu + 0x4f0493dfu;
    y ^= y >> 3;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x077b182du; else y ^= 0x8ecee2f5u;
    y -= x >> 3;
    y *= 0x95bb788bu;
    return y ^ (y >> 16);
}
unsigned f5288(unsigned x)
{
    unsigned y = x * 0x700640c5u + 0x75fd7badu;
    y ^= y >> 7;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x0d6a8ee3u; else y ^= 0x12b3e273u;
    y -= x >> 7;
    y *= 0x1d88a531u;
    return y ^ (y >> 16);
}
unsigned f5289(unsigned x)
{
    unsigned y = x * 0x716b183bu + 0x62d72cebu;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x0e0fea49u; else y ^= 0x51d8e0e1u;
    y -= x >> 2;
    y *= 0xfce27e07u;
    return y ^ (y >> 16);
}
unsigned f5290(unsigned x)
{
    unsigned y = x * 0xf267ba61u + 0x5733cb19u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x574547dfu; else y ^= 0x38196dbfu;
    y -= x >> 6;
    y *= 0x02fe1c8du;
    return y ^ (y >> 16);
}
unsigned f5291(unsigned x)
{
    unsigned y = x * 0xf34c74b7u + 0x5de155b7u;
    y ^= y >> 5;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x63997125u; else y ^= 0xcea6548du;
    y -= x >> 4;
    y *= 0xdca32643u;
    return y ^ (y >> 16);
}
unsigned f5292(unsigned x)
{
    unsigned y = x * 0x1587c0bdu + 0x54ee8845u;
    y ^= y >> 5;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xc1733b9bu; else y ^= 0xad557ccbu;
    y -= x >> 1;
    y *= 0xe96e2ca9u;
    return y ^ (y >> 16);
}
unsigned f5293(unsigned x)
{
    unsigned y = x * 0x17d5a3f3u + 0x7d16ba43u;
    y ^= y >> 3;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x423fe8c1u; else y ^= 0x72a0c9f9u;
    y -= x >> 2;
    y *= 0x3b960d3fu;
    return y ^ (y >> 16);
}
unsigned f5294(unsigned x)
{
    unsigned y = x * 0x30da0fd9u + 0x56bcbf31u;
    y ^= y >> 8;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xc1848617u; else y ^= 0x114bfb97u;
    y -= x >> 2;
    y *= 0x71cc5185u;
    return y ^ (y >> 16);
}
unsigned f5295(unsigned x)
{
    unsigned y = x * 0xbafe41efu + 0x826cc68fu;
    y ^= y >> 13;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x8e6a4d1du; else y ^= 0xc6698d25u;
    y -= x >> 2;
    y *= 0x33908efbu;
    return y ^ (y >> 16);
}
unsigned f5296(unsigned x)
{
    unsigned y = x * 0xf72923b5u + 0x169d3bddu;
    y ^= y >> 4;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xf31e0353u; else y ^= 0x0c369623u;
    y -= x >> 3;
    y *= 0xd70ec721u;
    return y ^ (y >> 16);
}
unsigned f5297(unsigned x)
{
    unsigned y = x * 0x74aaaaabu + 0xd626a69bu;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x2c1a5a39u; else y ^= 0xce05aa11u;
    y -= x >> 2;
    y *= 0x4c60c777u;
    return y ^ (y >> 16);
}
unsigned f5298(unsigned x)
{
    unsigned y = x * 0x9b723851u + 0xdaaa8a49u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x8e354f4fu; else y ^= 0xef30b86fu;
    y -= x >> 1;
    y *= 0x84ca897du;
    return y ^ (y >> 16);
}
unsigned f5299(unsigned x)
{
    unsigned y = x * 0x1a67fa27u + 0x0be14667u;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x4d088c15u; else y ^= 0xd2c9ecbdu;
    y -= x >> 6;
    y *= 0x5d4992b3u;
    return y ^ (y >> 16);
}
unsigned f5300(unsigned x)
{
    unsigned y = x * 0x468149adu + 0x1086f675u;
    y ^= y >> 3;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x7c0cc60bu; else y ^= 0x6b838e7bu;
    y -= x >> 3;
    y *= 0x4a8f5499u;
    return y ^ (y >> 16);
}
unsigned f5301(unsigned x)
{
    unsigned y = x * 0xf7e80c63u + 0xb75f51f3u;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x33801eb1u; else y ^= 0x6306e129u;
    y -= x >> 5;
    y *= 0xd13e8cafu;
    return y ^ (y >> 16);
}
unsigned f5302(unsigned x)
{
    unsigned y = x * 0xd94d13c9u + 0x16888c61u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x66ef8387u; else y ^= 0x8db20447u;
    y -= x >> 7;
    y *= 0xe803a475u;
    return y ^ (y >> 16);
}
unsigned f5303(unsigned x)
{
    unsigned y = x * 0x9a3d7d5fu + 0x3d15353fu;
    y ^= y >> 11;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xa5fb0e0du; else y ^= 0x1374d355u;
    y -= x >> 6;
    y *= 0xe9e0116bu;
    return y ^ (y >> 16);
}
unsigned f5304(unsigned x)
{
    unsigned y = x * 0xb81312a5u + 0x3ea5180du;
    y ^= y >> 6;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xe0ad63c3u; else y ^= 0xe844c5d3u;
    y -= x >> 3;
    y *= 0x6dc0b511u;
    return y ^ (y >> 16);
}
unsigned f5305(unsigned x)
{
    unsigned y = x * 0xc9d7a91bu + 0x0a751c4bu;
    y ^= y >> 15;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x0f7e1629u; else y ^= 0x4e5fcf41u;
    y -= x >> 1;
    y *= 0x5d373ce7u;
    return y ^ (y >> 16);
}
unsigned f5306(unsigned x)
{
    unsigned y = x * 0x1a338241u + 0xd71e2579u;
    y ^= y >> 4;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x7bd702bfu; else y ^= 0x9a563f1fu;
    y -= x >> 2;
    y *= 0xaeee826du;
    return y ^ (y >> 16);
}
unsigned f5307(unsigned x)
{
    unsigned y = x * 0x0f3eab97u + 0x61faf317u;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x08b4b305u; else y ^= 0x3c93a0edu;
    y -= x >> 4;
    y *= 0x6a31eb23u;
    return y ^ (y >> 16);
}
unsigned f5308(unsigned x)
{
    unsigned y = x * 0x1acd5e9du + 0xc4ed00a5u;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x73b9bc7bu; else y ^= 0x9dde9c2bu;
    y -= x >> 6;
    y *= 0xbf9fc889u;
    return y ^ (y >> 16);
}
unsigned f5309(unsigned x)
{
    unsigned y = x * 0xde8f60d3u + 0xa6f865a3u;
    y ^= y >> 4;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xc5cd20a1u; else y ^= 0x9407d459u;
    y -= x >> 7;
    y *= 0x3fdeb81fu;
    return y ^ (y >> 16);
}
unsigned f5310(unsigned x)
{
    unsigned y = x * 0x861a63b9u + 0xfbeeb591u;
    y ^= y >> 9;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x3f1bacf7u; else y ^= 0x89bfc8f7u;
    y -= x >> 2;
    y *= 0x3bee0365u;
    return y ^ (y >> 16);
}
unsigned f5311(unsigned x)
{
    unsigned y = x * 0x45b764cfu + 0xd520dfefu;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xa5145afdu; else y ^= 0xd84bb585u;
    y -= x >> 1;
    y *= 0x5368ffdbu;
    return y ^ (y >> 16);
}
unsigned f5312(unsigned x)
{
    unsigned y = x * 0x1f8b0d95u + 0xe0d0103du;
    y ^= y >> 10;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x29b7b033u; else y ^= 0xb3917183u;
    y -= x >> 1;
    y *= 0xd3d56f01u;
    return y ^ (y >> 16);
}
unsigned f5313(unsigned x)
{
    unsigned y = x * 0xb971138bu + 0x8fd58dfbu;
    y ^= y >> 6;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xda521e19u; else y ^= 0x58b25071u;
    y -= x >> 3;
    y *= 0x00d4de57u;
    return y ^ (y >> 16);
}
unsigned f5314(unsigned x)
{
    unsigned y = x * 0xdca29831u + 0x60b99ca9u;
    y ^= y >> 5;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xd079622fu; else y ^= 0x5d2d01cfu;
    y -= x >> 6;
    y *= 0x57d1075du;
    return y ^ (y >> 16);
}
unsigned f5315(unsigned x)
{
    unsigned y = x * 0x5cff8907u + 0xf5315bc7u;
    y ^= y >> 12;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0xf2e4e5f5u; else y ^= 0xf83e711du;
    y -= x >> 1;
    y *= 0x927b2f93u;
    return y ^ (y >> 16);
}
unsigned f5316(unsigned x)
{
    unsigned y = x * 0x5092ff8du + 0x4abba6d5u;
    y ^= y >> 4;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x1c791eebu; else y ^= 0x59f9a5dbu;
    y -= x >> 3;
    y *= 0x42368879u;
    return y ^ (y >> 16);
}
unsigned f5317(unsigned x)
{
    unsigned y = x * 0xe0aaa143u + 0x20d4f553u;
    y ^= y >> 9;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xae9dee91u; else y ^= 0x8b4ea389u;
    y -= x >> 1;
    y *= 0x8b458f8fu;
    return y ^ (y >> 16);
}
unsigned f5318(unsigned x)
{
    unsigned y = x * 0x4498ffa9u + 0x36fa3ac1u;
    y ^= y >> 12;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x18b80267u; else y ^= 0x57f849a7u;
    y -= x >> 5;
    y *= 0x79526e55u;
    return y ^ (y >> 16);
}
unsigned f5319(unsigned x)
{
    unsigned y = x * 0xd2faf83fu + 0x0a72c69fu;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x695d33edu; else y ^= 0x570933b5u;
    y -= x >> 3;
    y *= 0xcfaa5a4bu;
    return y ^ (y >> 16);
}
unsigned f5320(unsigned x)
{
    unsigned y = x * 0x39181485u + 0x0799246du;
    y ^= y >> 12;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xbe9be8a3u; else y ^= 0xb88f9933u;
    y -= x >> 4;
    y *= 0xc643f4f1u;
    return y ^ (y >> 16);
}
unsigned f5321(unsigned x)
{
    unsigned y = x * 0x00b5e9fbu + 0x2c1afbabu;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x116d7209u; else y ^= 0xfe882da1u;
    y -= x >> 7;
    y *= 0x0968abc7u;
    return y ^ (y >> 16);
}
unsigned f5322(unsigned x)
{
    unsigned y = x * 0x4b767a21u + 0xcf67efd9u;
    y ^= y >> 10;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x952b6d9fu; else y ^= 0xa518007fu;
    y -= x >> 4;
    y *= 0x3c99184du;
    return y ^ (y >> 16);
}
unsigned f5323(unsigned x)
{
    unsigned y = x * 0x3f999277u + 0x1c478077u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x66a024e5u; else y ^= 0xe9c55d4du;
    y -= x >> 1;
    y *= 0x62046003u;
    return y ^ (y >> 16);
}
unsigned f5324(unsigned x)
{
    unsigned y = x * 0xbcb92c7du + 0xaa4de905u;
    y ^= y >> 12;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xbf09ed5bu; else y ^= 0xcb27ab8bu;
    y -= x >> 3;
    y *= 0x8eaa9469u;
    return y ^ (y >> 16);
}
unsigned f5325(unsigned x)
{
    unsigned y = x * 0xbfd8cdb3u + 0x07a80103u;
    y ^= y >> 4;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xfe298881u; else y ^= 0xf2464eb9u;
    y -= x >> 5;
    y *= 0x700212ffu;
    return y ^ (y >> 16);
}
unsigned f5326(unsigned x)
{
    unsigned y = x * 0x14dfe799u + 0xd3761bf1u;
    y ^= y >> 14;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xd33383d7u; else y ^= 0xec9e8657u;
    y -= x >> 7;
    y *= 0x0ab7e545u;
    return y ^ (y >> 16);
}
unsigned f5327(unsigned x)
{
    unsigned y = x * 0xc05737afu + 0xb6ade94fu;
    y ^= y >> 9;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x473c98ddu; else y ^= 0xe1884de5u;
    y -= x >> 5;
    y *= 0xf2e320bbu;
    return y ^ (y >> 16);
}
unsigned f5328(unsigned x)
{
    unsigned y = x * 0x9f012775u + 0x053b549du;
    y ^= y >> 14;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x9c790d13u; else y ^= 0x2f723ce3u;
    y -= x >> 4;
    y *= 0xbcc346e1u;
    return y ^ (y >> 16);
}
unsigned f5329(unsigned x)
{
    unsigned y = x * 0x41a52c6bu + 0x8ad8655bu;
    y ^= y >> 12;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x8c6711f9u; else y ^= 0x0d2c66d1u;
    y -= x >> 6;
    y *= 0xb9e1a537u;
    return y ^ (y >> 16);
}
unsigned f5330(unsigned x)
{
    unsigned y = x * 0xba262811u + 0xeed41f09u;
    y ^= y >> 14;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x9bbc250fu; else y ^= 0xd93a3b2fu;
    y -= x >> 4;
    y *= 0xf12db53du;
    return y ^ (y >> 16);
}
unsigned f5331(unsigned x)
{
    unsigned y = x * 0x13bbc7e7u + 0x9fc06127u;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xadad6fd5u; else y ^= 0x1ce3657du;
    y -= x >> 7;
    y *= 0xd16c7c73u;
    return y ^ (y >> 16);
}
unsigned f5332(unsigned x)
{
    unsigned y = x * 0x3ae6e56du + 0x4bbec735u;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xe8eb27cbu; else y ^= 0xe27bad3bu;
    y -= x >> 4;
    y *= 0x1412ec59u;
    return y ^ (y >> 16);
}
unsigned f5333(unsigned x)
{
    unsigned y = x * 0x5a78e623u + 0xfbe488b3u;
    y ^= y >> 8;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x0f66ee71u; else y ^= 0xc619d5e9u;
    y -= x >> 7;
    y *= 0xd363426fu;
    return y ^ (y >> 16);
}
unsigned f5334(unsigned x)
{
    unsigned y = x * 0xd9c61b89u + 0xe8ed5921u;
    y ^= y >> 9;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xcebd3147u; else y ^= 0x8db57f07u;
    y -= x >> 7;
    y *= 0xa9656835u;
    return y ^ (y >> 16);
}
unsigned f5335(unsigned x)
{
    unsigned y = x * 0x64db231fu + 0x7d3547ffu;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xf9d989cdu; else y ^= 0x09640415u;
    y -= x >> 1;
    y *= 0xf612532bu;
    return y ^ (y >> 16);
}
unsigned f5336(unsigned x)
{
    unsigned y = x * 0x6a4d4665u + 0xa3b1a0cdu;
    y ^= y >> 4;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x3d2e1d83u; else y ^= 0xee2c5c93u;
    y -= x >> 3;
    y *= 0xd9ca64d1u;
    return y ^ (y >> 16);
}
unsigned f5337(unsigned x)
{
    unsigned y = x * 0x72fddadbu + 0xed60cb0bu;
    y ^= y >> 12;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x6595fde9u; else y ^= 0x3da9fc01u;
    y -= x >> 5;
    y *= 0x35eecaa7u;
    return y ^ (y >> 16);
}
unsigned f5338(unsigned x)
{
    unsigned y = x * 0x56e8a201u + 0x2e692a39u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xeeba887fu; else y ^= 0x0a76b1dfu;
    y -= x >> 7;
    y *= 0xd035de2du;
    return y ^ (y >> 16);
}
unsigned f5339(unsigned x)
{
    unsigned y = x * 0xc6d52957u + 0x69defdd7u;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0xf093c6c5u; else y ^= 0xf51389adu;
    y -= x >> 1;
    y *= 0xb61284e3u;
    return y ^ (y >> 16);
}
unsigned f5340(unsigned x)
{
    unsigned y = x * 0x9d832a5du + 0x26e94165u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xdc5bce3bu; else y ^= 0x06c8aaebu;
    y -= x >> 2;
    y *= 0xe4469049u;
    return y ^ (y >> 16);
}
unsigned f5341(unsigned x)
{
    unsigned y = x * 0x1ba9ea93u + 0x0bbd8c63u;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x780d2061u; else y ^= 0x87b43919u;
    y -= x >> 6;
    y *= 0x33781ddfu;
    return y ^ (y >> 16);
}
unsigned f5342(unsigned x)
{
    unsigned y = x * 0x48e29b79u + 0xcaaaf251u;
    y ^= y >> 14;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x5c440ab7u; else y ^= 0x830033b7u;
    y -= x >> 1;
    y *= 0x4d61f725u;
    return y ^ (y >> 16);
}
unsigned f5343(unsigned x)
{
    unsigned y = x * 0x6055ba8fu + 0x7b2be2afu;
    y ^= y >> 7;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x931b06bdu; else y ^= 0xcff75645u;
    y -= x >> 1;
    y *= 0x26f6f19bu;
    return y ^ (y >> 16);
}
unsigned f5344(unsigned x)
{
    unsigned y = x * 0x22c37155u + 0x54b708fdu;
    y ^= y >> 4;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x075a19f3u; else y ^= 0x1870f843u;
    y -= x >> 5;
    y *= 0xda904ec1u;
    return y ^ (y >> 16);
}
unsigned f5345(unsigned x)
{
    unsigned y = x * 0x503ef54bu + 0xdac72cbbu;
    y ^= y >> 11;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xea1135d9u; else y ^= 0x64cbed31u;
    y -= x >> 1;
    y *= 0xf1ff1c17u;
    return y ^ (y >> 16);
}
unsigned f5346(unsigned x)
{
    unsigned y = x * 0x1ab4e7f1u + 0xd1521169u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x417597efu; else y ^= 0xa370648fu;
    y -= x >> 3;
    y *= 0xeb18931du;
    return y ^ (y >> 16);
}
unsigned f5347(unsigned x)
{
    unsigned y = x * 0x4714b6c7u + 0x36a65687u;
    y ^= y >> 14;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x269a29b5u; else y ^= 0x5d90c9ddu;
    y -= x >> 3;
    y *= 0x32157953u;
    return y ^ (y >> 16);
}
unsigned f5348(unsigned x)
{
    unsigned y = x * 0x9db4fb4du + 0xf3685795u;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x005ae0abu; else y ^= 0xc4a1a49bu;
    y -= x >> 6;
    y *= 0xa3dc8039u;
    return y ^ (y >> 16);
}
unsigned f5349(unsigned x)
{
    unsigned y = x * 0x6b4adb03u + 0x63260c13u;
    y ^= y >> 14;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xf8931e51u; else y ^= 0x6bc07849u;
    y -= x >> 5;
    y *= 0x170fa54fu;
    return y ^ (y >> 16);
}
unsigned f5350(unsigned x)
{
    unsigned y = x * 0xda8c6769u + 0x37b9e781u;
    y ^= y >> 7;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x2d771027u; else y ^= 0xc601a467u;
    y -= x >> 6;
    y *= 0x1d749215u;
    return y ^ (y >> 16);
}
unsigned f5351(unsigned x)
{
    unsigned y = x * 0x0b55fdffu + 0xf774b95fu;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x6ba80fadu; else y ^= 0xd65d4475u;
    y -= x >> 1;
    y *= 0x580ffc0bu;
    return y ^ (y >> 16);
}
unsigned f5352(unsigned x)
{
    unsigned y = x * 0xaeeaa845u + 0x61c68d2du;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xbe5c0263u; else y ^= 0xcfb30ff3u;
    y -= x >> 2;
    y *= 0x070c04b1u;
    return y ^ (y >> 16);
}
unsigned f5353(unsigned x)
{
    unsigned y = x * 0xc9a77bbbu + 0xcfde8a6bu;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x89afb9c9u; else y ^= 0xa31d3a61u;
    y -= x >> 4;
    y *= 0x23419987u;
    return y ^ (y >> 16);
}
unsigned f5354(unsigned x)
{
    unsigned y = x * 0xb941f9e1u + 0x1e79d499u;
    y ^= y >> 10;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x5ffc535fu; else y ^= 0x188a533fu;
    y -= x >> 4;
    y *= 0xf9fcd40du;
    return y ^ (y >> 16);
}
unsigned f5355(unsigned x)
{
    unsigned y = x * 0xf3697037u + 0x43d96b37u;
    y ^= y >> 14;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x05c798a5u; else y ^= 0xf956260du;
    y -= x >> 3;
    y *= 0x245459c3u;
    return y ^ (y >> 16);
}
unsigned f5356(unsigned x)
{
    unsigned y = x * 0xcb63583du + 0x589709c5u;
    y ^= y >> 8;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x50a75f1bu; else y ^= 0x7e599a4bu;
    y -= x >> 5;
    y *= 0x7a2bbc29u;
    return y ^ (y >> 16);
}
unsigned f5357(unsigned x)
{
    unsigned y = x * 0x1dfab773u + 0xfbd107c3u;
    y ^= y >> 5;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x6c2fe841u; else y ^= 0x8aa99379u;
    y -= x >> 1;
    y *= 0x7db8d8bfu;
    return y ^ (y >> 16);
}
unsigned f5358(unsigned x)
{
    unsigned y = x * 0xb9da7f59u + 0x8ae538b1u;
    y ^= y >> 3;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xc4c54197u; else y ^= 0xb1fcd117u;
    y -= x >> 1;
    y *= 0x5f243905u;
    return y ^ (y >> 16);
}
unsigned f5359(unsigned x)
{
    unsigned y = x * 0xe72aed6fu + 0x12b2cc0fu;
    y ^= y >> 10;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x12e7a49du; else y ^= 0x8d70cea5u;
    y -= x >> 2;
    y *= 0x509c727bu;
    return y ^ (y >> 16);
}
unsigned f5360(unsigned x)
{
    unsigned y = x * 0x4409eb35u + 0x1c1b2d5du;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xf252d6d3u; else y ^= 0xe325a3a3u;
    y -= x >> 3;
    y *= 0x21f486a1u;
    return y ^ (y >> 16);
}
unsigned f5361(unsigned x)
{
    unsigned y = x * 0x74366e2bu + 0xef39e41bu;
    y ^= y >> 7;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xc70889b9u; else y ^= 0x94e8e391u;
    y -= x >> 5;
    y *= 0x2fa542f7u;
    return y ^ (y >> 16);
}
unsigned f5362(unsigned x)
{
    unsigned y = x * 0x9106d7d1u + 0x908b73c9u;
    y ^= y >> 7;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x9f1dbacfu; else y ^= 0x97e77defu;
    y -= x >> 1;
    y *= 0x4bc9a0fdu;
    return y ^ (y >> 16);
}
unsigned f5363(unsigned x)
{
    unsigned y = x * 0x0b8255a7u + 0x00fb3be7u;
    y ^= y >> 6;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xf2e31395u; else y ^= 0x531e9e3du;
    y -= x >> 2;
    y *= 0x986e2633u;
    return y ^ (y >> 16);
}
unsigned f5364(unsigned x)
{
    unsigned y = x * 0x7d35412du + 0x1d9057f5u;
    y ^= y >> 12;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xcdc0498bu; else y ^= 0x1c038bfbu;
    y -= x >> 2;
    y *= 0x014b4419u;
    return y ^ (y >> 16);
}
unsigned f5365(unsigned x)
{
    unsigned y = x * 0xe5187fe3u + 0x4d317f73u;
    y ^= y >> 13;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xb8da7e31u; else y ^= 0x109a8aa9u;
    y -= x >> 1;
    y *= 0x4fc2b82fu;
    return y ^ (y >> 16);
}
unsigned f5366(unsigned x)
{
    unsigned y = x * 0xb4a3e349u + 0xeab7e5e1u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xe55d9f07u; else y ^= 0xb3f4b9c7u;
    y -= x >> 1;
    y *= 0x66b7ebf5u;
    return y ^ (y >> 16);
}
unsigned f5367(unsigned x)
{
    unsigned y = x * 0x0de388dfu + 0x77491abfu;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x3f00c58du; else y ^= 0x65ccf4d5u;
    y -= x >> 5;
    y *= 0x3c9b54ebu;
    return y ^ (y >> 16);
}
unsigned f5368(unsigned x)
{
    unsigned y = x * 0x56283a25u + 0x0cafe98du;
    y ^= y >> 6;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x701d9743u; else y ^= 0x7fbbb353u;
    y -= x >> 3;
    y *= 0x58c0d491u;
    return y ^ (y >> 16);
}
unsigned f5369(unsigned x)
{
    unsigned y = x * 0xf9aacc9bu + 0xb12c39cbu;
    y ^= y >> 9;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x2772a5a9u; else y ^= 0x8239e8c1u;
    y -= x >> 4;
    y *= 0x1dd91867u;
    return y ^ (y >> 16);
}
unsigned f5370(unsigned x)
{
    unsigned y = x * 0x9b3a81c1u + 0x05f1eef9u;
    y ^= y >> 4;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x4c68ce3fu; else y ^= 0xb96ae49fu;
    y -= x >> 7;
    y *= 0xb625f9edu;
    return y ^ (y >> 16);
}
unsigned f5371(unsigned x)
{
    unsigned y = x * 0x1fce6717u + 0xbf4ec897u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xf1739a85u; else y ^= 0x0d65326du;
    y -= x >> 5;
    y *= 0x36c1dea3u;
    return y ^ (y >> 16);
}
unsigned f5372(unsigned x)
{
    unsigned y = x * 0xc091b61du + 0x592f4225u;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xece49ffbu; else y ^= 0xbb7279abu;
    y -= x >> 2;
    y *= 0x36121809u;
    return y ^ (y >> 16);
}
unsigned f5373(unsigned x)
{
    unsigned y = x * 0xbec33453u + 0xfc7a7323u;
    y ^= y >> 10;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xbf49e021u; else y ^= 0x6d7e5dd9u;
    y -= x >> 5;
    y *= 0xce3c439fu;
    return y ^ (y >> 16);
}
unsigned f5374(unsigned x)
{
    unsigned y = x * 0x2b7f9339u + 0x797cef11u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x032f2877u; else y ^= 0xfaac5e77u;
    y -= x >> 2;
    y *= 0x8736aae5u;
    return y ^ (y >> 16);
}
unsigned f5375(unsigned x)
{
    unsigned y = x * 0xa24ed04fu + 0x095aa56fu;
    y ^= y >> 3;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xbcda727du; else y ^= 0xffccb705u;
    y -= x >> 5;
    y *= 0x1ccba35bu;
    return y ^ (y >> 16);
}
unsigned f5376(unsigned x)
{
    unsigned y = x * 0x880c9515u + 0x243fc1bdu;
    y ^= y >> 13;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xb15b43b3u; else y ^= 0xe0283f03u;
    y -= x >> 7;
    y *= 0x33a7ee81u;
    return y ^ (y >> 16);
}
unsigned f5377(unsigned x)
{
    unsigned y = x * 0x8883970bu + 0x93c88b7bu;
    y ^= y >> 9;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x23050d99u; else y ^= 0x8edb49f1u;
    y -= x >> 2;
    y *= 0x054c19d7u;
    return y ^ (y >> 16);
}
unsigned f5378(unsigned x)
{
    unsigned y = x * 0x5bd3f7b1u + 0xf0d84629u;
    y ^= y >> 11;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x1e2c8dafu; else y ^= 0x2eb7874fu;
    y -= x >> 6;
    y *= 0x8578deddu;
    return y ^ (y >> 16);
}
unsigned f5379(unsigned x)
{
    unsigned y = x * 0x817ca487u + 0x61d71147u;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x93c02d75u; else y ^= 0x1264e29du;
    y -= x >> 3;
    y *= 0xb46e8313u;
    return y ^ (y >> 16);
}
unsigned f5380(unsigned x)
{
    unsigned y = x * 0x499fb70du + 0xa20ec855u;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x0813626bu; else y ^= 0x6039635bu;
    y -= x >> 2;
    y *= 0x681737f9u;
    return y ^ (y >> 16);
}
unsigned f5381(unsigned x)
{
    unsigned y = x * 0x65d9d4c3u + 0x8c9ee2d3u;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x4af50e11u; else y ^= 0x85000d09u;
    y -= x >> 2;
    y *= 0x02f47b0fu;
    return y ^ (y >> 16);
}
unsigned f5382(unsigned x)
{
    unsigned y = x * 0x01c48f29u + 0x853f5441u;
    y ^= y >> 3;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xb2e8dde7u; else y ^= 0x26a6bf27u;
    y -= x >> 3;
    y *= 0x026775d5u;
    return y ^ (y >> 16);
}
unsigned f5383(unsigned x)
{
    unsigned y = x * 0x3ffbc3bfu + 0x96ca6c1fu;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x601bab6du; else y ^= 0x5b8b1535u;
    y -= x >> 4;
    y *= 0x36ac5dcbu;
    return y ^ (y >> 16);
}
unsigned f5384(unsigned x)
{
    unsigned y = x * 0x9b3dfc05u + 0xeb45b5edu;
    y ^= y >> 9;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x4c6adc23u; else y ^= 0xfcde46b3u;
    y -= x >> 3;
    y *= 0x85a0d471u;
    return y ^ (y >> 16);
}
unsigned f5385(unsigned x)
{
    unsigned y = x * 0x43ffcd7bu + 0xcae1d92bu;
    y ^= y >> 11;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x1496c189u; else y ^= 0xea580721u;
    y -= x >> 5;
    y *= 0x7e2d4747u;
    return y ^ (y >> 16);
}
unsigned f5386(unsigned x)
{
    unsigned y = x * 0xd18a39a1u + 0x87297959u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xa377f91fu; else y ^= 0x733065ffu;
    y -= x >> 4;
    y *= 0x6ce94fcdu;
    return y ^ (y >> 16);
}
unsigned f5387(unsigned x)
{
    unsigned y = x * 0xb27c0df7u + 0x0d5715f7u;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xeacfcc65u; else y ^= 0xc418aecdu;
    y -= x >> 2;
    y *= 0x43531383u;
    return y ^ (y >> 16);
}
unsigned f5388(unsigned x)
{
    unsigned y = x * 0x634643fdu + 0x3e89ea85u;
    y ^= y >> 8;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xce0b90dbu; else y ^= 0xa3ab490bu;
    y -= x >> 1;
    y *= 0x29b1a3e9u;
    return y ^ (y >> 16);
}
unsigned f5389(unsigned x)
{
    unsigned y = x * 0xc1fb6133u + 0x0e51ce83u;
    y ^= y >> 13;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x02130801u; else y ^= 0xde8a9839u;
    y -= x >> 6;
    y *= 0x307a5e7fu;
    return y ^ (y >> 16);
}
unsigned f5390(unsigned x)
{
    unsigned y = x * 0x8d89d719u + 0xb7ca1571u;
    y ^= y >> 8;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x19f9bf57u; else y ^= 0xfa26dbd7u;
    y -= x >> 7;
    y *= 0xf8d14cc5u;
    return y ^ (y >> 16);
}
unsigned f5391(unsigned x)
{
    unsigned y = x * 0x6b39632fu + 0x873b6ecfu;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xf32b705du; else y ^= 0x08e30f65u;
    y -= x >> 6;
    y *= 0x847c843bu;
    return y ^ (y >> 16);
}
unsigned f5392(unsigned x)
{
    unsigned y = x * 0x60036ef5u + 0xb1fcc61du;
    y ^= y >> 14;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x646b6093u; else y ^= 0x3c10ca63u;
    y -= x >> 1;
    y *= 0x5c628661u;
    return y ^ (y >> 16);
}
unsigned f5393(unsigned x)
{
    unsigned y = x * 0xb41e6febu + 0xf00b22dbu;
    y ^= y >> 3;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x29bec179u; else y ^= 0xfffb2051u;
    y -= x >> 7;
    y *= 0x116ba0b7u;
    return y ^ (y >> 16);
}
unsigned f5394(unsigned x)
{
    unsigned y = x * 0x65d44791u + 0xf2908889u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xb41a108fu; else y ^= 0x7bf880afu;
    y -= x >> 2;
    y *= 0x765e4cbdu;
    return y ^ (y >> 16);
}
unsigned f5395(unsigned x)
{
    unsigned y = x * 0xd57ba367u + 0xd851d6a7u;
    y ^= y >> 15;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x76697755u; else y ^= 0x2c3b96fdu;
    y -= x >> 2;
    y *= 0x020e8ff3u;
    return y ^ (y >> 16);
}
unsigned f5396(unsigned x)
{
    unsigned y = x * 0xdf2c5cedu + 0x54bba8b5u;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xb24c2b4bu; else y ^= 0x64db2abbu;
    y -= x >> 7;
    y *= 0x3ff85bd9u;
    return y ^ (y >> 16);
}
unsigned f5397(unsigned x)
{
    unsigned y = x * 0x5786d9a3u + 0xd0063633u;
    y ^= y >> 5;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x559acdf1u; else y ^= 0xd548ff69u;
    y -= x >> 5;
    y *= 0x421cedefu;
    return y ^ (y >> 16);
}
unsigned f5398(unsigned x)
{
    unsigned y = x * 0x87a66b09u + 0x46a832a1u;
    y ^= y >> 9;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x5e90ccc7u; else y ^= 0x092fb487u;
    y -= x >> 5;
    y *= 0x59bb2fb5u;
    return y ^ (y >> 16);
}
unsigned f5399(unsigned x)
{
    unsigned y = x * 0x0116ae9fu + 0x8c10ad7fu;
    y ^= y >> 5;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x2730c14du; else y ^= 0x576fa595u;
    y -= x >> 6;
    y *= 0x253b16abu;
    return y ^ (y >> 16);
}
unsigned f5400(unsigned x)
{
    unsigned y = x * 0xa563ede5u + 0xc05ff24du;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x193bd103u; else y ^= 0x21b2ca13u;
    y -= x >> 2;
    y *= 0xf0640451u;
    return y ^ (y >> 16);
}
unsigned f5401(unsigned x)
{
    unsigned y = x * 0x359e7e5bu + 0xb297688bu;
    y ^= y >> 10;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x52d40d69u; else y ^= 0xa6cf9581u;
    y -= x >> 5;
    y *= 0xa8b62627u;
    return y ^ (y >> 16);
}
unsigned f5402(unsigned x)
{
    unsigned y = x * 0xdce92181u + 0x807873b9u;
    y ^= y >> 9;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xe0a1d3ffu; else y ^= 0x67f2d75fu;
    y -= x >> 4;
    y *= 0xf27ed5adu;
    return y ^ (y >> 16);
}
unsigned f5403(unsigned x)
{
    unsigned y = x * 0x1dea64d7u + 0x7b0a5357u;
    y ^= y >> 14;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x15142e45u; else y ^= 0x2c489b2du;
    y -= x >> 2;
    y *= 0x6bfff863u;
    return y ^ (y >> 16);
}
unsigned f5404(unsigned x)
{
    unsigned y = x * 0x05b901ddu + 0x1a7f02e5u;
    y ^= y >> 9;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x5d1431bbu; else y ^= 0x789c086bu;
    y -= x >> 1;
    y *= 0x92c25fc9u;
    return y ^ (y >> 16);
}
unsigned f5405(unsigned x)
{
    unsigned y = x * 0xb79b3e13u + 0x0def19e3u;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x71435fe1u; else y ^= 0xc8264299u;
    y -= x >> 7;
    y *= 0x3beb295fu;
    return y ^ (y >> 16);
}
unsigned f5406(unsigned x)
{
    unsigned y = x * 0xfbb14af9u + 0x2324abd1u;
    y ^= y >> 11;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x179d0637u; else y ^= 0x69844937u;
    y -= x >> 1;
    y *= 0xd32c1ea5u;
    return y ^ (y >> 16);
}
unsigned f5407(unsigned x)
{
    unsigned y = x * 0xa762a60fu + 0x506d282fu;
    y ^= y >> 10;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x84129e3du; else y ^= 0x868bd7c5u;
    y -= x >> 5;
    y *= 0xcca7151bu;
    return y ^ (y >> 16);
}
unsigned f5408(unsigned x)
{
    unsigned y = x * 0x292678d5u + 0x862a3a7du;
    y ^= y >> 3;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xf77b2d73u; else y ^= 0xff7745c3u;
    y -= x >> 3;
    y *= 0x94dc4e41u;
    return y ^ (y >> 16);
}
unsigned f5409(unsigned x)
{
    unsigned y = x * 0x69fef8cbu + 0x8799aa3bu;
    y ^= y >> 7;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x32eda559u; else y ^= 0x51a066b1u;
    y -= x >> 5;
    y *= 0xfe7bd797u;
    return y ^ (y >> 16);
}
unsigned f5410(unsigned x)
{
    unsigned y = x * 0x45bfc771u + 0xd20c3ae9u;
    y ^= y >> 3;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xe25e436fu; else y ^= 0x2fc26a0fu;
    y -= x >> 6;
    y *= 0x68b1ea9du;
    return y ^ (y >> 16);
}
unsigned f5411(unsigned x)
{
    unsigned y = x * 0x3ff75247u + 0xff838c07u;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xf416f135u; else y ^= 0xad7abb5du;
    y -= x >> 4;
    y *= 0xc9464cd3u;
    return y ^ (y >> 16);
}
unsigned f5412(unsigned x)
{
    unsigned y = x * 0x861332cdu + 0x056ef915u;
    y ^= y >> 11;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x1b62a42bu; else y ^= 0x5980e21bu;
    y -= x >> 5;
    y *= 0x1ca6afb9u;
    return y ^ (y >> 16);
}
unsigned f5413(unsigned x)
{
    unsigned y = x * 0xf0178e83u + 0xa1ff7993u;
    y ^= y >> 12;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x2b83bdd1u; else y ^= 0x49cd61c9u;
    y -= x >> 1;
    y *= 0xaab410cfu;
    return y ^ (y >> 16);
}
unsigned f5414(unsigned x)
{
    unsigned y = x * 0x380176e9u + 0x2a4a8101u;
    y ^= y >> 11;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xbccd6ba7u; else y ^= 0x62a799e7u;
    y -= x >> 4;
    y *= 0xc1eb1995u;
    return y ^ (y >> 16);
}
unsigned f5415(unsigned x)
{
    unsigned y = x * 0x3cac497fu + 0x2933dedfu;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x5878072du; else y ^= 0xf552a5f5u;
    y -= x >> 5;
    y *= 0x333f7f8bu;
    return y ^ (y >> 16);
}
unsigned f5416(unsigned x)
{
    unsigned y = x * 0x87d20fc5u + 0xcad69eadu;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x688875e3u; else y ^= 0xa4d13d73u;
    y -= x >> 6;
    y *= 0xa7c26431u;
    return y ^ (y >> 16);
}
unsigned f5417(unsigned x)
{
    unsigned y = x * 0xa77edf3bu + 0x59e4e7ebu;
    y ^= y >> 15;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x0fe28949u; else y ^= 0x3ef893e1u;
    y -= x >> 5;
    y *= 0x0debb507u;
    return y ^ (y >> 16);
}
unsigned f5418(unsigned x)
{
    unsigned y = x * 0xea0f3961u + 0x0c36de19u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x0b5e5edfu; else y ^= 0x55ca38bfu;
    y -= x >> 4;
    y *= 0x871e8b8du;
    return y ^ (y >> 16);
}
unsigned f5419(unsigned x)
{
    unsigned y = x * 0xe0916bb7u + 0x718080b7u;
    y ^= y >> 5;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x7f78c025u; else y ^= 0xd0ccf78du;
    y -= x >> 6;
    y *= 0x9ec08d43u;
    return y ^ (y >> 16);
}
unsigned f5420(unsigned x)
{
    unsigned y = x * 0x6621efbdu + 0xfae68b45u;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x4ef6829bu; else y ^= 0xd7dcb7cbu;
    y -= x >> 2;
    y *= 0xdafc4ba9u;
    return y ^ (y >> 16);
}
unsigned f5421(unsigned x)
{
    unsigned y = x * 0xfb9acaf3u + 0xb3ea5543u;
    y ^= y >> 11;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xf592e7c1u; else y ^= 0x50a95cf9u;
    y -= x >> 4;
    y *= 0x1406a43fu;
    return y ^ (y >> 16);
}
unsigned f5422(unsigned x)
{
    unsigned y = x * 0xbdadeed9u + 0x54e4b231u;
    y ^= y >> 7;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x1690fd17u; else y ^= 0x1ddca697u;
    y -= x >> 5;
    y *= 0x217f2085u;
    return y ^ (y >> 16);
}
unsigned f5423(unsigned x)
{
    unsigned y = x * 0x484298efu + 0xc507d18fu;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xa9c7fc1du; else y ^= 0x529f1025u;
    y -= x >> 3;
    y *= 0x864355fbu;
    return y ^ (y >> 16);
}
unsigned f5424(unsigned x)
{
    unsigned y = x * 0x2cadb2b5u + 0xdda01eddu;
    y ^= y >> 4;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x2282aa53u; else y ^= 0x0ef3b123u;
    y -= x >> 6;
    y *= 0x81cd4621u;
    return y ^ (y >> 16);
}
unsigned f5425(unsigned x)
{
    unsigned y = x * 0x691d31abu + 0x3a0c219bu;
    y ^= y >> 6;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xc249b939u; else y ^= 0xa9231d11u;
    y -= x >> 5;
    y *= 0x82f4be77u;
    return y ^ (y >> 16);
}
unsigned f5426(unsigned x)
{
    unsigned y = x * 0x3e4e7751u + 0x07a35d49u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xb671264fu; else y ^= 0x962d436fu;
    y -= x >> 1;
    y *= 0x12abb87du;
    return y ^ (y >> 16);
}
unsigned f5427(unsigned x)
{
    unsigned y = x * 0x0567b127u + 0x8e843167u;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x52009b15u; else y ^= 0x1efa4fbdu;
    y -= x >> 1;
    y *= 0x1e0db9b3u;
    return y ^ (y >> 16);
}
unsigned f5428(unsigned x)
{
    unsigned y = x * 0xf28c38adu + 0x8000b975u;
    y ^= y >> 4;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xde4ecd0bu; else y ^= 0xc9c2897bu;
    y -= x >> 2;
    y *= 0xbdda3399u;
    return y ^ (y >> 16);
}
unsigned f5429(unsigned x)
{
    unsigned y = x * 0x3183f363u + 0x6922acf3u;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xcb67ddb1u; else y ^= 0x66e53429u;
    y -= x >> 5;
    y *= 0x6631e3afu;
    return y ^ (y >> 16);
}
unsigned f5430(unsigned x)
{
    unsigned y = x * 0x308db2c9u + 0xe77e3f61u;
    y ^= y >> 11;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xae16ba87u; else y ^= 0x56266f47u;
    y -= x >> 7;
    y *= 0x7c2f3375u;
    return y ^ (y >> 16);
}
unsigned f5431(unsigned x)
{
    unsigned y = x * 0x6a34945fu + 0xdc4c003fu;
    y ^= y >> 5;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x24297d0du; else y ^= 0xcd0c1655u;
    y -= x >> 6;
    y *= 0xd7b1986bu;
    return y ^ (y >> 16);
}
unsigned f5432(unsigned x)
{
    unsigned y = x * 0x41c061a5u + 0xc581bb0du;
    y ^= y >> 4;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x9848cac3u; else y ^= 0x18d1a0d3u;
    y -= x >> 4;
    y *= 0x6673f411u;
    return y ^ (y >> 16);
}
unsigned f5433(unsigned x)
{
    unsigned y = x * 0xbe98f01bu + 0x0e62574bu;
    y ^= y >> 7;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xa57a3529u; else y ^= 0xf62b0241u;
    y -= x >> 4;
    y *= 0x2a45f3e7u;
    return y ^ (y >> 16);
}
unsigned f5434(unsigned x)
{
    unsigned y = x * 0xd1b48141u + 0x80bcb879u;
    y ^= y >> 6;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xb72599bfu; else y ^= 0x96ce8a1fu;
    y -= x >> 4;
    y *= 0xd700716du;
    return y ^ (y >> 16);
}
unsigned f5435(unsigned x)
{
    unsigned y = x * 0x84e92297u + 0x75d19e17u;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x25358205u; else y ^= 0xb87dc3edu;
    y -= x >> 1;
    y *= 0x958cd223u;
    return y ^ (y >> 16);
}
unsigned f5436(unsigned x)
{
    unsigned y = x * 0xaeb90d9du + 0xe99883a5u;
    y ^= y >> 11;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xa4aa837bu; else y ^= 0xbb05572bu;
    y -= x >> 1;
    y *= 0x98176789u;
    return y ^ (y >> 16);
}
unsigned f5437(unsigned x)
{
    unsigned y = x * 0xb5f207d3u + 0x94db80a3u;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x23b99fa1u; else y ^= 0xda6be759u;
    y -= x >> 7;
    y *= 0x6844cf1fu;
    return y ^ (y >> 16);
}
unsigned f5438(unsigned x)
{
    unsigned y = x * 0x4737c2b9u + 0xa2622891u;
    y ^= y >> 15;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x3d4da3f7u; else y ^= 0x0847f3f7u;
    y -= x >> 7;
    y *= 0xdb025265u;
    return y ^ (y >> 16);
}
unsigned f5439(unsigned x)
{
    unsigned y = x * 0xcb513bcfu + 0xe1236aefu;
    y ^= y >> 4;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x0a8389fdu; else y ^= 0x42f4b885u;
    y -= x >> 4;
    y *= 0x8e4946dbu;
    return y ^ (y >> 16);
}
unsigned f5440(unsigned x)
{
    unsigned y = x * 0x9fd11c95u + 0x7136733du;
    y ^= y >> 14;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x6979d733u; else y ^= 0x2b1e0c83u;
    y -= x >> 2;
    y *= 0x73ed6e01u;
    return y ^ (y >> 16);
}
unsigned f5441(unsigned x)
{
    unsigned y = x * 0xbc711a8bu + 0x42fa88fbu;
    y ^= y >> 9;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x878afd19u; else y ^= 0xe7db4371u;
    y -= x >> 4;
    y *= 0x614e5557u;
    return y ^ (y >> 16);
}
unsigned f5442(unsigned x)
{
    unsigned y = x * 0x3e385731u + 0x47adefa9u;
    y ^= y >> 3;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xc9cab92fu; else y ^= 0x97510ccfu;
    y -= x >> 4;
    y *= 0x9683b65du;
    return y ^ (y >> 16);
}
unsigned f5443(unsigned x)
{
    unsigned y = x * 0x7644c007u + 0x586bc6c7u;
    y ^= y >> 11;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xc15e74f5u; else y ^= 0x8592541du;
    y -= x >> 1;
    y *= 0xe05cd693u;
    return y ^ (y >> 16);
}
unsigned f5444(unsigned x)
{
    unsigned y = x * 0x44cf6e8du + 0x8c48e9d5u;
    y ^= y >> 5;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xe208a5ebu; else y ^= 0x9d3820dbu;
    y -= x >> 6;
    y *= 0x0f4ae779u;
    return y ^ (y >> 16);
}
unsigned f5445(unsigned x)
{
    unsigned y = x * 0xe9c40843u + 0x6807d053u;
    y ^= y >> 11;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xdfff2d91u; else y ^= 0xece87689u;
    y -= x >> 6;
    y *= 0x2a0e668fu;
    return y ^ (y >> 16);
}
unsigned f5446(unsigned x)
{
    unsigned y = x * 0xbb031ea9u + 0xf19b6dc1u;
    y ^= y >> 9;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x1ee4b967u; else y ^= 0x22c434a7u;
    y -= x >> 1;
    y *= 0xb5bf7d55u;
    return y ^ (y >> 16);
}
unsigned f5447(unsigned x)
{
    unsigned y = x * 0x8d278f3fu + 0xaf71119fu;
    y ^= y >> 3;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x267d22edu; else y ^= 0x7273f6b5u;
    y -= x >> 1;
    y *= 0xd589614bu;
    return y ^ (y >> 16);
}
unsigned f5448(unsigned x)
{
    unsigned y = x * 0xbe66e385u + 0xe739476du;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xd274cfa3u; else y ^= 0xec4bf433u;
    y -= x >> 7;
    y *= 0x9330b3f1u;
    return y ^ (y >> 16);
}
unsigned f5449(unsigned x)
{
    unsigned y = x * 0xebe4b0fbu + 0x79a7b6abu;
    y ^= y >> 12;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x99531109u; else y ^= 0xcbbee0a1u;
    y -= x >> 4;
    y *= 0x863ce2c7u;
    return y ^ (y >> 16);
}
unsigned f5450(unsigned x)
{
    unsigned y = x * 0x1890f921u + 0x706202d9u;
    y ^= y >> 11;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x036f849fu; else y ^= 0x2117cb7fu;
    y -= x >> 5;
    y *= 0xfa5c874du;
    return y ^ (y >> 16);
}
unsigned f5451(unsigned x)
{
    unsigned y = x * 0xa1698977u + 0x2915ab77u;
    y ^= y >> 3;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xed8273e5u; else y ^= 0x6633004du;
    y -= x >> 2;
    y *= 0xd65cc703u;
    return y ^ (y >> 16);
}
unsigned f5452(unsigned x)
{
    unsigned y = x * 0x75b65b7du + 0xec6cec05u;
    y ^= y >> 6;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xab28345bu; else y ^= 0x77ade68bu;
    y -= x >> 7;
    y *= 0x8bcbb369u;
    return y ^ (y >> 16);
}
unsigned f5453(unsigned x)
{
    unsigned y = x * 0xda98f4b3u + 0x215a9c03u;
    y ^= y >> 8;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x3c6f8781u; else y ^= 0x03c5e1b9u;
    y -= x >> 4;
    y *= 0x741da9ffu;
    return y ^ (y >> 16);
}
unsigned f5454(unsigned x)
{
    unsigned y = x * 0x3806c699u + 0x1cf50ef1u;
    y ^= y >> 14;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xbe4afad7u; else y ^= 0x35de3157u;
    y -= x >> 5;
    y *= 0xe2edb445u;
    return y ^ (y >> 16);
}
unsigned f5455(unsigned x)
{
    unsigned y = x * 0x3a068eafu + 0x3cd7f44fu;
    y ^= y >> 15;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xb87d47ddu; else y ^= 0x2964d0e5u;
    y -= x >> 5;
    y *= 0x0db0e7bbu;
    return y ^ (y >> 16);
}
unsigned f5456(unsigned x)
{
    unsigned y = x * 0xa3c8b675u + 0x75c5379du;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x1c58b413u; else y ^= 0xf08e57e3u;
    y -= x >> 3;
    y *= 0x67f4c5e1u;
    return y ^ (y >> 16);
}
unsigned f5457(unsigned x)
{
    unsigned y = x * 0xbaf2b36bu + 0x39fce05bu;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x5e6970f9u; else y ^= 0xab20d9d1u;
    y -= x >> 6;
    y *= 0x68009c37u;
    return y ^ (y >> 16);
}
unsigned f5458(unsigned x)
{
    unsigned y = x * 0xe0356711u + 0x8283f209u;
    y ^= y >> 6;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x41e2fc0fu; else y ^= 0xb745c62fu;
    y -= x >> 2;
    y *= 0x8271e43du;
    return y ^ (y >> 16);
}
unsigned f5459(unsigned x)
{
    unsigned y = x * 0xef067ee7u + 0x4c524c27u;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x5f687ed5u; else y ^= 0x621ac87du;
    y -= x >> 2;
    y *= 0xbc2ba373u;
    return y ^ (y >> 16);
}
unsigned f5460(unsigned x)
{
    unsigned y = x * 0x0914d46du + 0xee1f8a35u;
    y ^= y >> 7;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x59882ecbu; else y ^= 0x1779a83bu;
    y -= x >> 5;
    y *= 0x28b0cb59u;
    return y ^ (y >> 16);
}
unsigned f5461(unsigned x)
{
    unsigned y = x * 0xb2cfcd23u + 0xbd46e3b3u;
    y ^= y >> 7;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xc001ad71u; else y ^= 0xd82f28e9u;
    y -= x >> 3;
    y *= 0x37c1996fu;
    return y ^ (y >> 16);
}
unsigned f5462(unsigned x)
{
    unsigned y = x * 0x4d19ba89u + 0x77fa0c21u;
    y ^= y >> 7;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x07af6847u; else y ^= 0x2398ea07u;
    y -= x >> 7;
    y *= 0x87d3f735u;
    return y ^ (y >> 16);
}
unsigned f5463(unsigned x)
{
    unsigned y = x * 0x34fd3a1fu + 0x48bb12ffu;
    y ^= y >> 7;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x67aaf8cdu; else y ^= 0x75624715u;
    y -= x >> 2;
    y *= 0x3bbeda2bu;
    return y ^ (y >> 16);
}
unsigned f5464(unsigned x)
{
    unsigned y = x * 0xd4fd9565u + 0xe2d543cdu;
    y ^= y >> 5;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x0d048483u; else y ^= 0x69d83793u;
    y -= x >> 3;
    y *= 0x40b0a3d1u;
    return y ^ (y >> 16);
}
unsigned f5465(unsigned x)
{
    unsigned y = x * 0xec5a21dbu + 0xa14d060bu;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x9d251ce9u; else y ^= 0x7b0c2f01u;
    y -= x >> 2;
    y *= 0xb64881a7u;
    return y ^ (y >> 16);
}
unsigned f5466(unsigned x)
{
    unsigned y = x * 0xef5ca101u + 0xa97ebd39u;
    y ^= y >> 13;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x9bb41f7fu; else y ^= 0x86bdfcdfu;
    y -= x >> 7;
    y *= 0x756acd2du;
    return y ^ (y >> 16);
}
unsigned f5467(unsigned x)
{
    unsigned y = x * 0xd88aa057u + 0x4864a8d7u;
    y ^= y >> 10;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xab9795c5u; else y ^= 0xd8c4acadu;
    y -= x >> 5;
    y *= 0xb3286be3u;
    return y ^ (y >> 16);
}
unsigned f5468(unsigned x)
{
    unsigned y = x * 0xbd51d95du + 0x053bc465u;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xfb67953bu; else y ^= 0xbf6e65ebu;
    y -= x >> 6;
    y *= 0xa3d12f49u;
    return y ^ (y >> 16);
}
unsigned f5469(unsigned x)
{
    unsigned y = x * 0x29879193u + 0xa5ffa763u;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x2c6c9f61u; else y ^= 0xa70f4c19u;
    y -= x >> 3;
    y *= 0xff0934dfu;
    return y ^ (y >> 16);
}
unsigned f5470(unsigned x)
{
    unsigned y = x * 0x5bd2fa79u + 0x91f56551u;
    y ^= y >> 6;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xd80101b7u; else y ^= 0xcfb75eb7u;
    y -= x >> 1;
    y *= 0x08794625u;
    return y ^ (y >> 16);
}
unsigned f5471(unsigned x)
{
    unsigned y = x * 0x29da918fu + 0x0c3d6dafu;
    y ^= y >> 7;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x31ed35bdu; else y ^= 0xd3c75945u;
    y -= x >> 5;
    y *= 0x7972389bu;
    return y ^ (y >> 16);
}
unsigned f5472(unsigned x)
{
    unsigned y = x * 0x45cc8055u + 0x9c246bfdu;
    y ^= y >> 13;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x571740f3u; else y ^= 0xd7dc9343u;
    y -= x >> 1;
    y *= 0x069b4dc1u;
    return y ^ (y >> 16);
}
unsigned f5473(unsigned x)
{
    unsigned y = x * 0x0799fc4bu + 0x12ab27bbu;
    y ^= y >> 8;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x4e9d14d9u; else y ^= 0x4c4be031u;
    y -= x >> 4;
    y *= 0x71839317u;
    return y ^ (y >> 16);
}
unsigned f5474(unsigned x)
{
    unsigned y = x * 0x6afda6f1u + 0xe47d6469u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0xd031eeefu; else y ^= 0x16236f8fu;
    y -= x >> 3;
    y *= 0xd0ae421du;
    return y ^ (y >> 16);
}
unsigned f5475(unsigned x)
{
    unsigned y = x * 0xd824edc7u + 0x754fc187u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x3556b8b5u; else y ^= 0xb16bacddu;
    y -= x >> 1;
    y *= 0x29722053u;
    return y ^ (y >> 16);
}
unsigned f5476(unsigned x)
{
    unsigned y = x * 0x37946a4du + 0x655c9a95u;
    y ^= y >> 13;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xc3c567abu; else y ^= 0xd81f1f9bu;
    y -= x >> 4;
    y *= 0x4dc3df39u;
    return y ^ (y >> 16);
}
unsigned f5477(unsigned x)
{
    unsigned y = x * 0xf29f4203u + 0x6377e713u;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x6e275d51u; else y ^= 0x61114b49u;
    y -= x >> 7;
    y *= 0x5cc37c4fu;
    return y ^ (y >> 16);
}
unsigned f5478(unsigned x)
{
    unsigned y = x * 0x88898669u + 0x65f21a81u;
    y ^= y >> 10;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x6ceec727u; else y ^= 0xcfbc8f67u;
    y -= x >> 6;
    y *= 0xf7a4a115u;
    return y ^ (y >> 16);
}
unsigned f5479(unsigned x)
{
    unsigned y = x * 0x7d2d94ffu + 0xea42045fu;
    y ^= y >> 6;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x5beafeadu; else y ^= 0x61af0775u;
    y -= x >> 4;
    y *= 0x654a030bu;
    return y ^ (y >> 16);
}
unsigned f5480(unsigned x)
{
    unsigned y = x * 0x48bc7745u + 0xe72db02du;
    y ^= y >> 15;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x09efe963u; else y ^= 0xb80e6af3u;
    y -= x >> 1;
    y *= 0x2dabc3b1u;
    return y ^ (y >> 16);
}
unsigned f5481(unsigned x)
{
    unsigned y = x * 0xc8f142bbu + 0xe6ea456bu;
    y ^= y >> 15;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x8ea858c9u; else y ^= 0x7b6aed61u;
    y -= x >> 2;
    y *= 0x5ae0d087u;
    return y ^ (y >> 16);
}
unsigned f5482(unsigned x)
{
    unsigned y = x * 0x32cf78e1u + 0x366ae799u;
    y ^= y >> 6;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xb76b6a5fu; else y ^= 0xf5d91e3fu;
    y -= x >> 1;
    y *= 0x3863430du;
    return y ^ (y >> 16);
}
unsigned f5483(unsigned x)
{
    unsigned y = x * 0xd8c46737u + 0xacd69637u;
    y ^= y >> 8;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x1eace7a5u; else y ^= 0x8b0ac90du;
    y -= x >> 7;
    y *= 0x49e7c0c3u;
    return y ^ (y >> 16);
}
unsigned f5484(unsigned x)
{
    unsigned y = x * 0xf3c3873du + 0x31dd0cc5u;
    y ^= y >> 7;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x7a60a61bu; else y ^= 0x9fded54bu;
    y -= x >> 5;
    y *= 0xf9dfdb29u;
    return y ^ (y >> 16);
}
unsigned f5485(unsigned x)
{
    unsigned y = x * 0x2eb5de73u + 0x4b62a2c3u;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x8c68e741u; else y ^= 0xdaa02679u;
    y -= x >> 6;
    y *= 0x5c7f6fbfu;
    return y ^ (y >> 16);
}
unsigned f5486(unsigned x)
{
    unsigned y = x * 0xaa545e59u + 0x8abb2bb1u;
    y ^= y >> 9;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xd4e7b897u; else y ^= 0x1aeb7c17u;
    y -= x >> 7;
    y *= 0x06dd0805u;
    return y ^ (y >> 16);
}
unsigned f5487(unsigned x)
{
    unsigned y = x * 0xbc45446fu + 0x1f6bd70fu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x610b539du; else y ^= 0x0bf451a5u;
    y -= x >> 2;
    y *= 0x9285397bu;
    return y ^ (y >> 16);
}
unsigned f5488(unsigned x)
{
    unsigned y = x * 0x7f147a35u + 0x112c105du;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x01ad7dd3u; else y ^= 0x35a0bea3u;
    y -= x >> 6;
    y *= 0xa49905a1u;
    return y ^ (y >> 16);
}
unsigned f5489(unsigned x)
{
    unsigned y = x * 0x915ef52bu + 0x1c9d5f1bu;
    y ^= y >> 5;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x8bdde8b9u; else y ^= 0xe0b45691u;
    y -= x >> 4;
    y *= 0x644f39f7u;
    return y ^ (y >> 16);
}
unsigned f5490(unsigned x)
{
    unsigned y = x * 0xd14916d1u + 0xd5f246c9u;
    y ^= y >> 6;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xb22f91cfu; else y ^= 0x700208efu;
    y -= x >> 4;
    y *= 0xe770cffdu;
    return y ^ (y >> 16);
}
unsigned f5491(unsigned x)
{
    unsigned y = x * 0xa6180ca7u + 0xfa7c26e7u;
    y ^= y >> 9;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x38612295u; else y ^= 0xec5d013du;
    y -= x >> 3;
    y *= 0x6c284d33u;
    return y ^ (y >> 16);
}
unsigned f5492(unsigned x)
{
    unsigned y = x * 0x3486302du + 0xadd81af5u;
    y ^= y >> 6;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xebb8508bu; else y ^= 0xdac086fbu;
    y -= x >> 4;
    y *= 0xee3c2319u;
    return y ^ (y >> 16);
}
unsigned f5493(unsigned x)
{
    unsigned y = x * 0xdb2a66e3u + 0x3132da73u;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x99283d31u; else y ^= 0xfbe6dda9u;
    y -= x >> 4;
    y *= 0xf28c0f2fu;
    return y ^ (y >> 16);
}
unsigned f5494(unsigned x)
{
    unsigned y = x * 0x3b0a8249u + 0x62db98e1u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x5f1ad607u; else y ^= 0xba4724c7u;
    y -= x >> 2;
    y *= 0xf6697af5u;
    return y ^ (y >> 16);
}
unsigned f5495(unsigned x)
{
    unsigned y = x * 0x0d309fdfu + 0x721de5bfu;
    y ^= y >> 12;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xe375348du; else y ^= 0xbf3237d5u;
    y -= x >> 4;
    y *= 0xf922dbebu;
    return y ^ (y >> 16);
}
unsigned f5496(unsigned x)
{
    unsigned y = x * 0xc8db8925u + 0x9f1a8c8du;
    y ^= y >> 11;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x572efe43u; else y ^= 0xd9868e53u;
    y -= x >> 5;
    y *= 0xc4da1391u;
    return y ^ (y >> 16);
}
unsigned f5497(unsigned x)
{
    unsigned y = x * 0xd6a2139bu + 0x081774cbu;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x7794c4a9u; else y ^= 0x00331bc1u;
    y -= x >> 4;
    y *= 0x207dcf67u;
    return y ^ (y >> 16);
}
unsigned f5498(unsigned x)
{
    unsigned y = x * 0x6ba180c1u + 0x5d7e81f9u;
    y ^= y >> 6;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x1a0d653fu; else y ^= 0x38812f9fu;
    y -= x >> 1;
    y *= 0x9f7de8edu;
    return y ^ (y >> 16);
}
unsigned f5499(unsigned x)
{
    unsigned y = x * 0x5c8ede17u + 0x4b837397u;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xf1fa6985u; else y ^= 0x73dd556du;
    y -= x >> 4;
    y *= 0x8492c5a3u;
    return y ^ (y >> 16);
}
