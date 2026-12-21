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
unsigned f6500(unsigned x)
{
    unsigned y = x * 0xca3fe24du + 0xe6eeb295u;
    y ^= y >> 12;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x02499fabu; else y ^= 0x0f7af79bu;
    y -= x >> 3;
    y *= 0xebaed739u;
    return y ^ (y >> 16);
}
unsigned f6501(unsigned x)
{
    unsigned y = x * 0x86727a03u + 0xff76bf13u;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x8f795551u; else y ^= 0x5a87e349u;
    y -= x >> 6;
    y *= 0x4692344fu;
    return y ^ (y >> 16);
}
unsigned f6502(unsigned x)
{
    unsigned y = x * 0x53227e69u + 0x14a3b281u;
    y ^= y >> 5;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x7adc7f27u; else y ^= 0x7c03e767u;
    y -= x >> 6;
    y *= 0x1ed51915u;
    return y ^ (y >> 16);
}
unsigned f6503(unsigned x)
{
    unsigned y = x * 0x341a4cffu + 0x3d1c5c5fu;
    y ^= y >> 9;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x39b276adu; else y ^= 0x662d1f75u;
    y -= x >> 7;
    y *= 0x4a4a3b0bu;
    return y ^ (y >> 16);
}
unsigned f6504(unsigned x)
{
    unsigned y = x * 0x38faef45u + 0x0a56c82du;
    y ^= y >> 8;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x17bf2163u; else y ^= 0x0c5942f3u;
    y -= x >> 3;
    y *= 0xef59bbb1u;
    return y ^ (y >> 16);
}
unsigned f6505(unsigned x)
{
    unsigned y = x * 0x6a6f7abbu + 0x6eb81d6bu;
    y ^= y >> 8;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x291d50c9u; else y ^= 0xb2c88561u;
    y -= x >> 7;
    y *= 0x020a8887u;
    return y ^ (y >> 16);
}
unsigned f6506(unsigned x)
{
    unsigned y = x * 0x17eb70e1u + 0x18e37f99u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x7314225fu; else y ^= 0x94bf763fu;
    y -= x >> 5;
    y *= 0x1f46bb0du;
    return y ^ (y >> 16);
}
unsigned f6507(unsigned x)
{
    unsigned y = x * 0xd9cc1f37u + 0xc72fee37u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x9f875fa5u; else y ^= 0xc89fe10du;
    y -= x >> 1;
    y *= 0x7fb2f8c3u;
    return y ^ (y >> 16);
}
unsigned f6508(unsigned x)
{
    unsigned y = x * 0x7674ff3du + 0xb9fd24c5u;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xc75ade1bu; else y ^= 0xf378ad4bu;
    y -= x >> 1;
    y *= 0x8230d329u;
    return y ^ (y >> 16);
}
unsigned f6509(unsigned x)
{
    unsigned y = x * 0x69bf1673u + 0x8d5f7ac3u;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xbee0df41u; else y ^= 0xb544be79u;
    y -= x >> 7;
    y *= 0x2ae427bfu;
    return y ^ (y >> 16);
}
unsigned f6510(unsigned x)
{
    unsigned y = x * 0xc4d35659u + 0x525ac3b1u;
    y ^= y >> 5;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x042b7097u; else y ^= 0x2cd0d417u;
    y -= x >> 4;
    y *= 0x96538005u;
    return y ^ (y >> 16);
}
unsigned f6511(unsigned x)
{
    unsigned y = x * 0xa947fc6fu + 0x2da42f0fu;
    y ^= y >> 14;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xa9d8cb9du; else y ^= 0x760069a5u;
    y -= x >> 5;
    y *= 0xf8fb717bu;
    return y ^ (y >> 16);
}
unsigned f6512(unsigned x)
{
    unsigned y = x * 0x7518f235u + 0xfda3285du;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x89b2b5d3u; else y ^= 0x06e996a3u;
    y -= x >> 3;
    y *= 0x026cfda1u;
    return y ^ (y >> 16);
}
unsigned f6513(unsigned x)
{
    unsigned y = x * 0xfdd32d2bu + 0x0329371bu;
    y ^= y >> 14;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x6138e0b9u; else y ^= 0x3fffee91u;
    y -= x >> 1;
    y *= 0x8fcef1f7u;
    return y ^ (y >> 16);
}
unsigned f6514(unsigned x)
{
    unsigned y = x * 0xa80b0ed1u + 0x3018dec9u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x66ee49cfu; else y ^= 0xd14660efu;
    y -= x >> 1;
    y *= 0x345a47fdu;
    return y ^ (y >> 16);
}
unsigned f6515(unsigned x)
{
    unsigned y = x * 0xecf5c4a7u + 0x04f37ee7u;
    y ^= y >> 8;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x1a019a95u; else y ^= 0xb240193du;
    y -= x >> 4;
    y *= 0x6f298533u;
    return y ^ (y >> 16);
}
unsigned f6516(unsigned x)
{
    unsigned y = x * 0xaabda82du + 0xba0632f5u;
    y ^= y >> 8;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xb6a8888bu; else y ^= 0xc4185efbu;
    y -= x >> 2;
    y *= 0x1c731b19u;
    return y ^ (y >> 16);
}
unsigned f6517(unsigned x)
{
    unsigned y = x * 0x9ce99ee3u + 0x42adb273u;
    y ^= y >> 13;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x88463531u; else y ^= 0xbd3975a9u;
    y -= x >> 6;
    y *= 0xfd06c72fu;
    return y ^ (y >> 16);
}
unsigned f6518(unsigned x)
{
    unsigned y = x * 0x40ef7a49u + 0x78e930e1u;
    y ^= y >> 4;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x77348e07u; else y ^= 0x234a7cc7u;
    y -= x >> 6;
    y *= 0xc1a5f2f5u;
    return y ^ (y >> 16);
}
unsigned f6519(unsigned x)
{
    unsigned y = x * 0x67c957dfu + 0xdd343dbfu;
    y ^= y >> 8;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x5ac8ac8du; else y ^= 0xcc4c4fd5u;
    y -= x >> 3;
    y *= 0x108f13ebu;
    return y ^ (y >> 16);
}
unsigned f6520(unsigned x)
{
    unsigned y = x * 0x78260125u + 0xc25fa48du;
    y ^= y >> 13;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xf8ea3643u; else y ^= 0x114d6653u;
    y -= x >> 6;
    y *= 0x2a540b91u;
    return y ^ (y >> 16);
}
unsigned f6521(unsigned x)
{
    unsigned y = x * 0x1d8c4b9bu + 0xe6e14ccbu;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xe355bca9u; else y ^= 0x7cecb3c1u;
    y -= x >> 2;
    y *= 0x57d38767u;
    return y ^ (y >> 16);
}
unsigned f6522(unsigned x)
{
    unsigned y = x * 0x7f8978c1u + 0x54d319f9u;
    y ^= y >> 7;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xbf621d3fu; else y ^= 0xbda3879fu;
    y -= x >> 5;
    y *= 0xd5ed60edu;
    return y ^ (y >> 16);
}
unsigned f6523(unsigned x)
{
    unsigned y = x * 0x50c29617u + 0x5798cb97u;
    y ^= y >> 4;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xa7e0e185u; else y ^= 0xef8e6d6du;
    y -= x >> 6;
    y *= 0xb449fda3u;
    return y ^ (y >> 16);
}
unsigned f6524(unsigned x)
{
    unsigned y = x * 0xc080dd1du + 0x59e4dd25u;
    y ^= y >> 14;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x71719efbu; else y ^= 0x5b2d0cabu;
    y -= x >> 1;
    y *= 0xc34caf09u;
    return y ^ (y >> 16);
}
unsigned f6525(unsigned x)
{
    unsigned y = x * 0xca111353u + 0x00946623u;
    y ^= y >> 13;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x58605721u; else y ^= 0x7e5108d9u;
    y -= x >> 5;
    y *= 0x6a09129fu;
    return y ^ (y >> 16);
}
unsigned f6526(unsigned x)
{
    unsigned y = x * 0x340dea39u + 0xc699fa11u;
    y ^= y >> 5;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x33e6d777u; else y ^= 0x0a33e177u;
    y -= x >> 1;
    y *= 0xbfd371e5u;
    return y ^ (y >> 16);
}
unsigned f6527(unsigned x)
{
    unsigned y = x * 0xfe6d5f4fu + 0x2bef886fu;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x6569197du; else y ^= 0x656bd205u;
    y -= x >> 6;
    y *= 0xbdc4225bu;
    return y ^ (y >> 16);
}
unsigned f6528(unsigned x)
{
    unsigned y = x * 0xb0e91c15u + 0x25473cbdu;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x8b04a2b3u; else y ^= 0xa237b203u;
    y -= x >> 2;
    y *= 0x7b45e581u;
    return y ^ (y >> 16);
}
unsigned f6529(unsigned x)
{
    unsigned y = x * 0x2419d60bu + 0x53f35e7bu;
    y ^= y >> 6;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x338ae499u; else y ^= 0xa959d4f1u;
    y -= x >> 5;
    y *= 0x5d8748d7u;
    return y ^ (y >> 16);
}
unsigned f6530(unsigned x)
{
    unsigned y = x * 0xae5daeb1u + 0x953d3129u;
    y ^= y >> 9;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x9ebe9cafu; else y ^= 0x0779ea4fu;
    y -= x >> 4;
    y *= 0x9c6705ddu;
    return y ^ (y >> 16);
}
unsigned f6531(unsigned x)
{
    unsigned y = x * 0x42619387u + 0x1e22d447u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xa76c3475u; else y ^= 0x46c5dd9du;
    y -= x >> 4;
    y *= 0xb0336213u;
    return y ^ (y >> 16);
}
unsigned f6532(unsigned x)
{
    unsigned y = x * 0xb7e59e0du + 0x8c342355u;
    y ^= y >> 7;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x7db5216bu; else y ^= 0x7849b65bu;
    y -= x >> 7;
    y *= 0xd2548ef9u;
    return y ^ (y >> 16);
}
unsigned f6533(unsigned x)
{
    unsigned y = x * 0x581473c3u + 0x860695d3u;
    y ^= y >> 5;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x86a64511u; else y ^= 0x78367809u;
    y -= x >> 2;
    y *= 0xe7ba0a0fu;
    return y ^ (y >> 16);
}
unsigned f6534(unsigned x)
{
    unsigned y = x * 0x8d85a629u + 0xa5781f41u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xbaf14ce7u; else y ^= 0xfe100227u;
    y -= x >> 3;
    y *= 0x9ea2fcd5u;
    return y ^ (y >> 16);
}
unsigned f6535(unsigned x)
{
    unsigned y = x * 0x74c312bfu + 0xe3b90f1fu;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0xe961126du; else y ^= 0x9d79f035u;
    y -= x >> 4;
    y *= 0x72199ccbu;
    return y ^ (y >> 16);
}
unsigned f6536(unsigned x)
{
    unsigned y = x * 0xace94305u + 0x8ad4f0edu;
    y ^= y >> 12;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x8260fb23u; else y ^= 0xee1b79b3u;
    y -= x >> 6;
    y *= 0x54398b71u;
    return y ^ (y >> 16);
}
unsigned f6537(unsigned x)
{
    unsigned y = x * 0x60bacc7bu + 0x3a326c2bu;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xb8af5889u; else y ^= 0x10d25221u;
    y -= x >> 1;
    y *= 0x25193647u;
    return y ^ (y >> 16);
}
unsigned f6538(unsigned x)
{
    unsigned y = x * 0xbf3eb0a1u + 0xc3422459u;
    y ^= y >> 13;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x0012c81fu; else y ^= 0x262c88ffu;
    y -= x >> 4;
    y *= 0x86ee36cdu;
    return y ^ (y >> 16);
}
unsigned f6539(unsigned x)
{
    unsigned y = x * 0x2fc1bcf7u + 0xf95498f7u;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xf5aa9365u; else y ^= 0xf5e169cdu;
    y -= x >> 7;
    y *= 0x40c4b283u;
    return y ^ (y >> 16);
}
unsigned f6540(unsigned x)
{
    unsigned y = x * 0x27d2eafdu + 0xf34f0585u;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xb6320fdbu; else y ^= 0x70c15c0bu;
    y -= x >> 1;
    y *= 0xe7e1bae9u;
    return y ^ (y >> 16);
}
unsigned f6541(unsigned x)
{
    unsigned y = x * 0xda92c033u + 0x1fb74183u;
    y ^= y >> 9;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x454eff01u; else y ^= 0xce54c339u;
    y -= x >> 5;
    y *= 0x24a8ad7fu;
    return y ^ (y >> 16);
}
unsigned f6542(unsigned x)
{
    unsigned y = x * 0xaf6dae19u + 0xdb4ea071u;
    y ^= y >> 10;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x1dc2ee57u; else y ^= 0x3d21ded7u;
    y -= x >> 3;
    y *= 0x4a9b93c5u;
    return y ^ (y >> 16);
}
unsigned f6543(unsigned x)
{
    unsigned y = x * 0xbb19722fu + 0x6833d1cfu;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xfd17975du; else y ^= 0x6051aa65u;
    y -= x >> 6;
    y *= 0x53ce833bu;
    return y ^ (y >> 16);
}
unsigned f6544(unsigned x)
{
    unsigned y = x * 0x086d75f5u + 0x1f43c11du;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xae1e3f93u; else y ^= 0x972bbd63u;
    y -= x >> 6;
    y *= 0x4ee5fd61u;
    return y ^ (y >> 16);
}
unsigned f6545(unsigned x)
{
    unsigned y = x * 0x876e2eebu + 0xef3175dbu;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xac5a1879u; else y ^= 0x3aa12b51u;
    y -= x >> 3;
    y *= 0x23784fb7u;
    return y ^ (y >> 16);
}
unsigned f6546(unsigned x)
{
    unsigned y = x * 0xa7a37e91u + 0xa48cf389u;
    y ^= y >> 4;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x272d9f8fu; else y ^= 0x0ade63afu;
    y -= x >> 6;
    y *= 0xeb69f3bdu;
    return y ^ (y >> 16);
}
unsigned f6547(unsigned x)
{
    unsigned y = x * 0x27921267u + 0x7bb119a7u;
    y ^= y >> 4;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xde62fe55u; else y ^= 0xe29c11fdu;
    y -= x >> 7;
    y *= 0x309ceef3u;
    return y ^ (y >> 16);
}
unsigned f6548(unsigned x)
{
    unsigned y = x * 0x2defc3edu + 0x115083b5u;
    y ^= y >> 7;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xba676a4bu; else y ^= 0xdfa6fdbbu;
    y -= x >> 3;
    y *= 0xd50b32d9u;
    return y ^ (y >> 16);
}
unsigned f6549(unsigned x)
{
    unsigned y = x * 0x81eaf8a3u + 0x58196933u;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x915184f1u; else y ^= 0x77d6ea69u;
    y -= x >> 5;
    y *= 0x7823fcefu;
    return y ^ (y >> 16);
}
unsigned f6550(unsigned x)
{
    unsigned y = x * 0x5e9d0209u + 0xb9a87da1u;
    y ^= y >> 7;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x6e8abbc7u; else y ^= 0xd76c7787u;
    y -= x >> 6;
    y *= 0x7f0436b5u;
    return y ^ (y >> 16);
}
unsigned f6551(unsigned x)
{
    unsigned y = x * 0x1a7f7d9fu + 0x66c2d07fu;
    y ^= y >> 7;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x9db3a84du; else y ^= 0x598e0095u;
    y -= x >> 7;
    y *= 0xade1d5abu;
    return y ^ (y >> 16);
}
unsigned f6552(unsigned x)
{
    unsigned y = x * 0x5e7cb4e5u + 0x068ead4du;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xda1b7003u; else y ^= 0x5d5b7d13u;
    y -= x >> 1;
    y *= 0x2fc23b51u;
    return y ^ (y >> 16);
}
unsigned f6553(unsigned x)
{
    unsigned y = x * 0x20f2fd5bu + 0xde437b8bu;
    y ^= y >> 9;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x0ae22469u; else y ^= 0x19d16081u;
    y -= x >> 3;
    y *= 0x2e539527u;
    return y ^ (y >> 16);
}
unsigned f6554(unsigned x)
{
    unsigned y = x * 0xb7c31881u + 0x22889eb9u;
    y ^= y >> 12;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x109e22ffu; else y ^= 0xd0727a5fu;
    y -= x >> 5;
    y *= 0x66813cadu;
    return y ^ (y >> 16);
}
unsigned f6555(unsigned x)
{
    unsigned y = x * 0x494193d7u + 0xd97b5657u;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x0c1c7545u; else y ^= 0xca70d62du;
    y -= x >> 2;
    y *= 0xa71b1763u;
    return y ^ (y >> 16);
}
unsigned f6556(unsigned x)
{
    unsigned y = x * 0x5ea328ddu + 0x78139de5u;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x5e9430bbu; else y ^= 0x55cd9b6bu;
    y -= x >> 1;
    y *= 0x8da7f6c9u;
    return y ^ (y >> 16);
}
unsigned f6557(unsigned x)
{
    unsigned y = x * 0x8b3c1d13u + 0xa7600ce3u;
    y ^= y >> 9;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x2264d6e1u; else y ^= 0x6fa7ed99u;
    y -= x >> 4;
    y *= 0x523af85fu;
    return y ^ (y >> 16);
}
unsigned f6558(unsigned x)
{
    unsigned y = x * 0xb2aaa1f9u + 0x4dd0b6d1u;
    y ^= y >> 15;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x3037b537u; else y ^= 0x5eb2cc37u;
    y -= x >> 1;
    y *= 0xb5e3e5a5u;
    return y ^ (y >> 16);
}
unsigned f6559(unsigned x)
{
    unsigned y = x * 0xa4c4350fu + 0x86890b2fu;
    y ^= y >> 5;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x9f1c453du; else y ^= 0x2489f2c5u;
    y -= x >> 2;
    y *= 0x6012941bu;
    return y ^ (y >> 16);
}
unsigned f6560(unsigned x)
{
    unsigned y = x * 0x38ddffd5u + 0x8c70b57du;
    y ^= y >> 6;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x3ef78c73u; else y ^= 0xce5db8c3u;
    y -= x >> 6;
    y *= 0xd6054541u;
    return y ^ (y >> 16);
}
unsigned f6561(unsigned x)
{
    unsigned y = x * 0xfac837cbu + 0x387b7d3bu;
    y ^= y >> 10;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x835e7c59u; else y ^= 0x3d2df1b1u;
    y -= x >> 5;
    y *= 0xec1a0697u;
    return y ^ (y >> 16);
}
unsigned f6562(unsigned x)
{
    unsigned y = x * 0x8a947e71u + 0x7a6025e9u;
    y ^= y >> 14;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xe1b3526fu; else y ^= 0x6b8bcd0fu;
    y -= x >> 7;
    y *= 0xcb9b119du;
    return y ^ (y >> 16);
}
unsigned f6563(unsigned x)
{
    unsigned y = x * 0x34ff4147u + 0x98b64f07u;
    y ^= y >> 14;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x781df835u; else y ^= 0x729ab65du;
    y -= x >> 2;
    y *= 0x985e2bd3u;
    return y ^ (y >> 16);
}
unsigned f6564(unsigned x)
{
    unsigned y = x * 0xb51419cdu + 0xf9335415u;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x1bb7632bu; else y ^= 0x09c8351bu;
    y -= x >> 4;
    y *= 0x184f06b9u;
    return y ^ (y >> 16);
}
unsigned f6565(unsigned x)
{
    unsigned y = x * 0xb0652d83u + 0x237e2c93u;
    y ^= y >> 8;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x5afff4d1u; else y ^= 0xe472ccc9u;
    y -= x >> 4;
    y *= 0xabbc9fcfu;
    return y ^ (y >> 16);
}
unsigned f6566(unsigned x)
{
    unsigned y = x * 0x05ed8de9u + 0x90d24c01u;
    y ^= y >> 4;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xc678daa7u; else y ^= 0x9677dce7u;
    y -= x >> 5;
    y *= 0x1801a095u;
    return y ^ (y >> 16);
}
unsigned f6567(unsigned x)
{
    unsigned y = x * 0xa476987fu + 0x186981dfu;
    y ^= y >> 9;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x9bf86e2du; else y ^= 0x7c6080f5u;
    y -= x >> 3;
    y *= 0x4edfbe8bu;
    return y ^ (y >> 16);
}
unsigned f6568(unsigned x)
{
    unsigned y = x * 0x001856c5u + 0x5464d9adu;
    y ^= y >> 9;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xf21194e3u; else y ^= 0xf5a57073u;
    y -= x >> 6;
    y *= 0x2ba61b31u;
    return y ^ (y >> 16);
}
unsigned f6569(unsigned x)
{
    unsigned y = x * 0x972cde3bu + 0xa4ac7aebu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x67a62049u; else y ^= 0xff41dee1u;
    y -= x >> 7;
    y *= 0x43faa407u;
    return y ^ (y >> 16);
}
unsigned f6570(unsigned x)
{
    unsigned y = x * 0xf5ceb061u + 0x6cfe8919u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x587c2ddfu; else y ^= 0x5a8d5bbfu;
    y -= x >> 1;
    y *= 0x14de728du;
    return y ^ (y >> 16);
}
unsigned f6571(unsigned x)
{
    unsigned y = x * 0x7bba1ab7u + 0x412503b7u;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x5a6e8725u; else y ^= 0xd814b28du;
    y -= x >> 5;
    y *= 0x35452c43u;
    return y ^ (y >> 16);
}
unsigned f6572(unsigned x)
{
    unsigned y = x * 0x832996bdu + 0xd60aa645u;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x7f90019bu; else y ^= 0x87e9cacbu;
    y -= x >> 2;
    y *= 0x7e5762a9u;
    return y ^ (y >> 16);
}
unsigned f6573(unsigned x)
{
    unsigned y = x * 0x980529f3u + 0x3026c843u;
    y ^= y >> 14;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x3859dec1u; else y ^= 0x68a287f9u;
    y -= x >> 3;
    y *= 0x7637f33fu;
    return y ^ (y >> 16);
}
unsigned f6574(unsigned x)
{
    unsigned y = x * 0xe57cc5d9u + 0x97783d31u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xe5bd2c17u; else y ^= 0x23fea997u;
    y -= x >> 1;
    y *= 0x6ce46785u;
    return y ^ (y >> 16);
}
unsigned f6575(unsigned x)
{
    unsigned y = x * 0x0ce5a7efu + 0xc707348fu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xe5af231du; else y ^= 0x6becab25u;
    y -= x >> 2;
    y *= 0xd38854fbu;
    return y ^ (y >> 16);
}
unsigned f6576(unsigned x)
{
    unsigned y = x * 0xeb72b9b5u + 0x89a619ddu;
    y ^= y >> 13;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x55888953u; else y ^= 0x0c65a423u;
    y -= x >> 3;
    y *= 0x155bbd21u;
    return y ^ (y >> 16);
}
unsigned f6577(unsigned x)
{
    unsigned y = x * 0x9d1ff0abu + 0xef69749bu;
    y ^= y >> 9;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x9c501039u; else y ^= 0xb6582811u;
    y -= x >> 2;
    y *= 0xcde46d77u;
    return y ^ (y >> 16);
}
unsigned f6578(unsigned x)
{
    unsigned y = x * 0xf9e8ae51u + 0x6f0ec849u;
    y ^= y >> 10;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x3bc7b54fu; else y ^= 0x559a266fu;
    y -= x >> 6;
    y *= 0x53325f7du;
    return y ^ (y >> 16);
}
unsigned f6579(unsigned x)
{
    unsigned y = x * 0x0f212027u + 0x0c4a7467u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x19d52215u; else y ^= 0x5f99cabdu;
    y -= x >> 2;
    y *= 0x5b6f18b3u;
    return y ^ (y >> 16);
}
unsigned f6580(unsigned x)
{
    unsigned y = x * 0x618a9fadu + 0xefb49475u;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x9c9d0c0bu; else y ^= 0x62455c7bu;
    y -= x >> 3;
    y *= 0xbbd80a99u;
    return y ^ (y >> 16);
}
unsigned f6581(unsigned x)
{
    unsigned y = x * 0x457b1263u + 0x2eccdff3u;
    y ^= y >> 12;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x426994b1u; else y ^= 0x22621f29u;
    y -= x >> 2;
    y *= 0x0bfbf2afu;
    return y ^ (y >> 16);
}
unsigned f6582(unsigned x)
{
    unsigned y = x * 0x012f49c9u + 0xc24d8a61u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x0333a987u; else y ^= 0x3e4a3247u;
    y -= x >> 6;
    y *= 0x0ad33a75u;
    return y ^ (y >> 16);
}
unsigned f6583(unsigned x)
{
    unsigned y = x * 0xea20635fu + 0x46c5233fu;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x7467640du; else y ^= 0x7dc97155u;
    y -= x >> 5;
    y *= 0x2c0b576bu;
    return y ^ (y >> 16);
}
unsigned f6584(unsigned x)
{
    unsigned y = x * 0xf0f428a5u + 0x0f2f760du;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x883b69c3u; else y ^= 0x299153d3u;
    y -= x >> 3;
    y *= 0x629d2b11u;
    return y ^ (y >> 16);
}
unsigned f6585(unsigned x)
{
    unsigned y = x * 0x48606f1bu + 0xbb056a4bu;
    y ^= y >> 15;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x88b34c29u; else y ^= 0xe47bcd41u;
    y -= x >> 6;
    y *= 0x428662e7u;
    return y ^ (y >> 16);
}
unsigned f6586(unsigned x)
{
    unsigned y = x * 0xb2197841u + 0xd8fbe379u;
    y ^= y >> 4;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xcb24e8bfu; else y ^= 0xfe952d1fu;
    y -= x >> 6;
    y *= 0x9e3dd86du;
    return y ^ (y >> 16);
}
unsigned f6587(unsigned x)
{
    unsigned y = x * 0xb1a35197u + 0x9569a117u;
    y ^= y >> 4;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x3bd8c905u; else y ^= 0x05a4feedu;
    y -= x >> 4;
    y *= 0x053af123u;
    return y ^ (y >> 16);
}
unsigned f6588(unsigned x)
{
    unsigned y = x * 0x1f9e349du + 0xf70c1ea5u;
    y ^= y >> 13;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x7a1d827bu; else y ^= 0xe0adea2bu;
    y -= x >> 3;
    y *= 0xafa7fe89u;
    return y ^ (y >> 16);
}
unsigned f6589(unsigned x)
{
    unsigned y = x * 0x88e5e6d3u + 0x2ea373a3u;
    y ^= y >> 9;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x7be616a1u; else y ^= 0xfb9c9259u;
    y -= x >> 3;
    y *= 0xa0179e1fu;
    return y ^ (y >> 16);
}
unsigned f6590(unsigned x)
{
    unsigned y = x * 0x1b9c19b9u + 0xed9d3391u;
    y ^= y >> 6;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xc4cb52f7u; else y ^= 0x5e1d76f7u;
    y -= x >> 6;
    y *= 0xc6d51965u;
    return y ^ (y >> 16);
}
unsigned f6591(unsigned x)
{
    unsigned y = x * 0xd0f5cacfu + 0x05c64defu;
    y ^= y >> 11;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xd70830fdu; else y ^= 0xec51d385u;
    y -= x >> 2;
    y *= 0xeb27c5dbu;
    return y ^ (y >> 16);
}
unsigned f6592(unsigned x)
{
    unsigned y = x * 0xb563a395u + 0xafbbee3du;
    y ^= y >> 3;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xd5c93633u; else y ^= 0xf1db7f83u;
    y -= x >> 1;
    y *= 0xbda16501u;
    return y ^ (y >> 16);
}
unsigned f6593(unsigned x)
{
    unsigned y = x * 0xd96d598bu + 0x2f935bfbu;
    y ^= y >> 9;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x06e6d419u; else y ^= 0x6777ce71u;
    y -= x >> 2;
    y *= 0xeb4f8457u;
    return y ^ (y >> 16);
}
unsigned f6594(unsigned x)
{
    unsigned y = x * 0x44580e31u + 0x16f0daa9u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x2ee2c82fu; else y ^= 0x91216fcfu;
    y -= x >> 7;
    y *= 0x0467dd5du;
    return y ^ (y >> 16);
}
unsigned f6595(unsigned x)
{
    unsigned y = x * 0x666faf07u + 0x898589c7u;
    y ^= y >> 9;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x54c07bf5u; else y ^= 0x8e714f1du;
    y -= x >> 4;
    y *= 0xb9c7b593u;
    return y ^ (y >> 16);
}
unsigned f6596(unsigned x)
{
    unsigned y = x * 0xb38b558du + 0x9cac44d5u;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x841064ebu; else y ^= 0xb0b673dbu;
    y -= x >> 3;
    y *= 0x0b5e3e79u;
    return y ^ (y >> 16);
}
unsigned f6597(unsigned x)
{
    unsigned y = x * 0x6f24a743u + 0x9c9d8353u;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x52466491u; else y ^= 0xd1fce189u;
    y -= x >> 7;
    y *= 0xae59f58fu;
    return y ^ (y >> 16);
}
unsigned f6598(unsigned x)
{
    unsigned y = x * 0xfa1a35a9u + 0xa17238c1u;
    y ^= y >> 11;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x71332867u; else y ^= 0xedfb77a7u;
    y -= x >> 7;
    y *= 0xe4b10455u;
    return y ^ (y >> 16);
}
unsigned f6599(unsigned x)
{
    unsigned y = x * 0x4ef4de3fu + 0xdbedb49fu;
    y ^= y >> 8;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x233889edu; else y ^= 0xd1a0d1b5u;
    y -= x >> 3;
    y *= 0x685ca04bu;
    return y ^ (y >> 16);
}
unsigned f6600(unsigned x)
{
    unsigned y = x * 0x7c482a85u + 0x4dc6826du;
    y ^= y >> 15;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x2690eea3u; else y ^= 0x47b72733u;
    y -= x >> 2;
    y *= 0x9b5f6af1u;
    return y ^ (y >> 16);
}
unsigned f6601(unsigned x)
{
    unsigned y = x * 0x0585affbu + 0xaae649abu;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x53c1a809u; else y ^= 0xa8d72ba1u;
    y -= x >> 4;
    y *= 0x126ed1c7u;
    return y ^ (y >> 16);
}
unsigned f6602(unsigned x)
{
    unsigned y = x * 0xd15b7021u + 0xd8d8add9u;
    y ^= y >> 15;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xe810539fu; else y ^= 0x92a1ee7fu;
    y -= x >> 5;
    y *= 0x7ad76e4du;
    return y ^ (y >> 16);
}
unsigned f6603(unsigned x)
{
    unsigned y = x * 0xe1753877u + 0x57612e77u;
    y ^= y >> 5;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xf7933ae5u; else y ^= 0xb5f9bb4du;
    y -= x >> 7;
    y *= 0xfcf46603u;
    return y ^ (y >> 16);
}
unsigned f6604(unsigned x)
{
    unsigned y = x * 0x2a39027du + 0xc0f00705u;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xfb34b35bu; else y ^= 0x95b1f98bu;
    y -= x >> 7;
    y *= 0x4351ca69u;
    return y ^ (y >> 16);
}
unsigned f6605(unsigned x)
{
    unsigned y = x * 0xb1d653b3u + 0xf36e0f03u;
    y ^= y >> 4;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x8dc17e81u; else y ^= 0xa6ee0cb9u;
    y -= x >> 7;
    y *= 0x6b51f8ffu;
    return y ^ (y >> 16);
}
unsigned f6606(unsigned x)
{
    unsigned y = x * 0x54c09d99u + 0x419799f1u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x5fda29d7u; else y ^= 0xfa273457u;
    y -= x >> 5;
    y *= 0x06edfb45u;
    return y ^ (y >> 16);
}
unsigned f6607(unsigned x)
{
    unsigned y = x * 0x5a6c9dafu + 0xbade574fu;
    y ^= y >> 9;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xe55f6eddu; else y ^= 0x57916be5u;
    y -= x >> 2;
    y *= 0x2fe8e6bbu;
    return y ^ (y >> 16);
}
unsigned f6608(unsigned x)
{
    unsigned y = x * 0x17e8bd75u + 0x138a329du;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x6fb19313u; else y ^= 0xfb574ae3u;
    y -= x >> 7;
    y *= 0x2b8e3ce1u;
    return y ^ (y >> 16);
}
unsigned f6609(unsigned x)
{
    unsigned y = x * 0x66a8726bu + 0x7091335bu;
    y ^= y >> 15;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xfedac7f9u; else y ^= 0xcde4e4d1u;
    y -= x >> 2;
    y *= 0x72d34b37u;
    return y ^ (y >> 16);
}
unsigned f6610(unsigned x)
{
    unsigned y = x * 0x649a9e11u + 0x425e5d09u;
    y ^= y >> 8;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x407c8b0fu; else y ^= 0x8239a92fu;
    y -= x >> 3;
    y *= 0xcd738b3du;
    return y ^ (y >> 16);
}
unsigned f6611(unsigned x)
{
    unsigned y = x * 0xf762ede7u + 0xdf7f8f27u;
    y ^= y >> 8;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xa61805d5u; else y ^= 0x5ff9437du;
    y -= x >> 3;
    y *= 0xbf600273u;
    return y ^ (y >> 16);
}
unsigned f6612(unsigned x)
{
    unsigned y = x * 0x974e3b6du + 0xa3f26535u;
    y ^= y >> 14;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x65096dcbu; else y ^= 0x18b37b3bu;
    y -= x >> 6;
    y *= 0x7e99a259u;
    return y ^ (y >> 16);
}
unsigned f6613(unsigned x)
{
    unsigned y = x * 0x2759ec23u + 0x6b8816b3u;
    y ^= y >> 5;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x414e6471u; else y ^= 0xcf9b13e9u;
    y -= x >> 4;
    y *= 0x344ea86fu;
    return y ^ (y >> 16);
}
unsigned f6614(unsigned x)
{
    unsigned y = x * 0xc6665189u + 0x3d985721u;
    y ^= y >> 11;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x68ef5747u; else y ^= 0xe0a3ad07u;
    y -= x >> 4;
    y *= 0x1ed2fe35u;
    return y ^ (y >> 16);
}
unsigned f6615(unsigned x)
{
    unsigned y = x * 0xc26c091fu + 0x5dfb35ffu;
    y ^= y >> 12;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x10a3dfcdu; else y ^= 0xe7bea215u;
    y -= x >> 7;
    y *= 0x72cb992bu;
    return y ^ (y >> 16);
}
unsigned f6616(unsigned x)
{
    unsigned y = x * 0xd94c5c65u + 0xa301fecdu;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x230a2383u; else y ^= 0x7aaeea93u;
    y -= x >> 2;
    y *= 0x48a4dad1u;
    return y ^ (y >> 16);
}
unsigned f6617(unsigned x)
{
    unsigned y = x * 0xeb94a0dbu + 0x59e7190bu;
    y ^= y >> 4;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0xda8933e9u; else y ^= 0xe7abfa01u;
    y -= x >> 6;
    y *= 0xa82bf0a7u;
    return y ^ (y >> 16);
}
unsigned f6618(unsigned x)
{
    unsigned y = x * 0xe44c9801u + 0x1aece839u;
    y ^= y >> 6;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xbab66e7fu; else y ^= 0x88cb9fdfu;
    y -= x >> 3;
    y *= 0x8ee3342du;
    return y ^ (y >> 16);
}
unsigned f6619(unsigned x)
{
    unsigned y = x * 0x0da7cf57u + 0x2423abd7u;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xc0d5dcc5u; else y ^= 0xc7eae7adu;
    y -= x >> 6;
    y *= 0xce698ae3u;
    return y ^ (y >> 16);
}
unsigned f6620(unsigned x)
{
    unsigned y = x * 0x0532005du + 0x158e5f65u;
    y ^= y >> 12;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xfbcd943bu; else y ^= 0x388df8ebu;
    y -= x >> 1;
    y *= 0x870cc649u;
    return y ^ (y >> 16);
}
unsigned f6621(unsigned x)
{
    unsigned y = x * 0x32ce7093u + 0xab1e9a63u;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xbaa41661u; else y ^= 0x24eef719u;
    y -= x >> 3;
    y *= 0xff5f03dfu;
    return y ^ (y >> 16);
}
unsigned f6622(unsigned x)
{
    unsigned y = x * 0xbca25179u + 0x40bf7051u;
    y ^= y >> 7;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x5561b0b7u; else y ^= 0x0133e1b7u;
    y -= x >> 1;
    y *= 0x5c670d25u;
    return y ^ (y >> 16);
}
unsigned f6623(unsigned x)
{
    unsigned y = x * 0x9ec2208fu + 0xfa6750afu;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xeeecdcbdu; else y ^= 0x5b837445u;
    y -= x >> 5;
    y *= 0x76c3b79bu;
    return y ^ (y >> 16);
}
unsigned f6624(unsigned x)
{
    unsigned y = x * 0x803a0755u + 0x45e8e6fdu;
    y ^= y >> 14;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x9f399ff3u; else y ^= 0x81710643u;
    y -= x >> 2;
    y *= 0x67da44c1u;
    return y ^ (y >> 16);
}
unsigned f6625(unsigned x)
{
    unsigned y = x * 0x47c93b4bu + 0x85fafabbu;
    y ^= y >> 4;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xebe3ebd9u; else y ^= 0x22f76b31u;
    y -= x >> 2;
    y *= 0x9ee7c217u;
    return y ^ (y >> 16);
}
unsigned f6626(unsigned x)
{
    unsigned y = x * 0x01685df1u + 0xfdaf4f69u;
    y ^= y >> 13;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x820cfdefu; else y ^= 0x28fad28fu;
    y -= x >> 1;
    y *= 0x088d691du;
    return y ^ (y >> 16);
}
unsigned f6627(unsigned x)
{
    unsigned y = x * 0x8a72dcc7u + 0xf9508487u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x7713bfb5u; else y ^= 0xb109a7ddu;
    y -= x >> 5;
    y *= 0x442fff53u;
    return y ^ (y >> 16);
}
unsigned f6628(unsigned x)
{
    unsigned y = x * 0x650b514du + 0xa55ef595u;
    y ^= y >> 7;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x1e8026abu; else y ^= 0x19d4729bu;
    y -= x >> 6;
    y *= 0xb9423639u;
    return y ^ (y >> 16);
}
unsigned f6629(unsigned x)
{
    unsigned y = x * 0x3412e103u + 0x76249a13u;
    y ^= y >> 3;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x72399451u; else y ^= 0x3394b649u;
    y -= x >> 3;
    y *= 0xcb520b4fu;
    return y ^ (y >> 16);
}
unsigned f6630(unsigned x)
{
    unsigned y = x * 0x67cb9d69u + 0x6217e581u;
    y ^= y >> 7;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x4ee03627u; else y ^= 0x6d5ad267u;
    y -= x >> 5;
    y *= 0x1e712815u;
    return y ^ (y >> 16);
}
unsigned f6631(unsigned x)
{
    unsigned y = x * 0xbffde3ffu + 0xef05a75fu;
    y ^= y >> 7;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x10e165adu; else y ^= 0x2bfae275u;
    y -= x >> 7;
    y *= 0x0650420bu;
    return y ^ (y >> 16);
}
unsigned f6632(unsigned x)
{
    unsigned y = x * 0x2b38be45u + 0x1db9eb2du;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x9f9f0863u; else y ^= 0xc9109df3u;
    y -= x >> 3;
    y *= 0x89257ab1u;
    return y ^ (y >> 16);
}
unsigned f6633(unsigned x)
{
    unsigned y = x * 0x638541bbu + 0x099fd86bu;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x5ac1efc9u; else y ^= 0xf8523861u;
    y -= x >> 6;
    y *= 0x0435bf87u;
    return y ^ (y >> 16);
}
unsigned f6634(unsigned x)
{
    unsigned y = x * 0x27a4efe1u + 0x89909299u;
    y ^= y >> 4;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xda8f395fu; else y ^= 0xef2a413fu;
    y -= x >> 3;
    y *= 0x2a992a0du;
    return y ^ (y >> 16);
}
unsigned f6635(unsigned x)
{
    unsigned y = x * 0x44b31637u + 0xb4c91937u;
    y ^= y >> 13;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xb6d8aea5u; else y ^= 0x9650840du;
    y -= x >> 2;
    y *= 0xf7925fc3u;
    return y ^ (y >> 16);
}
unsigned f6636(unsigned x)
{
    unsigned y = x * 0x7ec12e3du + 0xd2bf27c5u;
    y ^= y >> 8;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xc0e0251bu; else y ^= 0xb6d9e84bu;
    y -= x >> 4;
    y *= 0xf490f229u;
    return y ^ (y >> 16);
}
unsigned f6637(unsigned x)
{
    unsigned y = x * 0xf7c63d73u + 0x5e4d15c3u;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xfb45de41u; else y ^= 0x6bf75179u;
    y -= x >> 6;
    y *= 0x0fb6bebfu;
    return y ^ (y >> 16);
}
unsigned f6638(unsigned x)
{
    unsigned y = x * 0xaaf93559u + 0x546cb6b1u;
    y ^= y >> 3;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x4fd9e797u; else y ^= 0x985b7f17u;
    y -= x >> 7;
    y *= 0xe2784f05u;
    return y ^ (y >> 16);
}
unsigned f6639(unsigned x)
{
    unsigned y = x * 0x1f6e536fu + 0x74793a0fu;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x3de87a9du; else y ^= 0xa1ffeca5u;
    y -= x >> 7;
    y *= 0xe0b0387bu;
    return y ^ (y >> 16);
}
unsigned f6640(unsigned x)
{
    unsigned y = x * 0x478f8135u + 0x53b00b5du;
    y ^= y >> 4;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xac595cd3u; else y ^= 0xb8c0b1a3u;
    y -= x >> 3;
    y *= 0x273d7ca1u;
    return y ^ (y >> 16);
}
unsigned f6641(unsigned x)
{
    unsigned y = x * 0xcbc7b42bu + 0x9f68b21bu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x61ba3fb9u; else y ^= 0x5c076191u;
    y -= x >> 1;
    y *= 0xb604e8f7u;
    return y ^ (y >> 16);
}
unsigned f6642(unsigned x)
{
    unsigned y = x * 0x6d794dd1u + 0x913bb1c9u;
    y ^= y >> 15;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x910c20cfu; else y ^= 0x217cebefu;
    y -= x >> 2;
    y *= 0x7bed76fdu;
    return y ^ (y >> 16);
}
unsigned f6643(unsigned x)
{
    unsigned y = x * 0xf4177ba7u + 0xde1069e7u;
    y ^= y >> 10;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x1ceba995u; else y ^= 0xda7a7c3du;
    y -= x >> 5;
    y *= 0xec2fac33u;
    return y ^ (y >> 16);
}
unsigned f6644(unsigned x)
{
    unsigned y = x * 0xe0fa972du + 0x3cc9f5f5u;
    y ^= y >> 6;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xdb6c8f8bu; else y ^= 0x8fb159fbu;
    y -= x >> 4;
    y *= 0x8b0ffa19u;
    return y ^ (y >> 16);
}
unsigned f6645(unsigned x)
{
    unsigned y = x * 0x274785e3u + 0x730b0d73u;
    y ^= y >> 15;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xf3bff431u; else y ^= 0x5241c8a9u;
    y -= x >> 1;
    y *= 0x2cdc1e2fu;
    return y ^ (y >> 16);
}
unsigned f6646(unsigned x)
{
    unsigned y = x * 0x0c021949u + 0x9648e3e1u;
    y ^= y >> 13;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x937dc507u; else y ^= 0x0738e7c7u;
    y -= x >> 6;
    y *= 0x34c381f5u;
    return y ^ (y >> 16);
}
unsigned f6647(unsigned x)
{
    unsigned y = x * 0x4f226edfu + 0x4d2508bfu;
    y ^= y >> 11;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x64291b8du; else y ^= 0x062d92d5u;
    y -= x >> 7;
    y *= 0x29e29aebu;
    return y ^ (y >> 16);
}
unsigned f6648(unsigned x)
{
    unsigned y = x * 0x81455025u + 0x48c6478du;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x8a479d43u; else y ^= 0x15744153u;
    y -= x >> 7;
    y *= 0x27994a91u;
    return y ^ (y >> 16);
}
unsigned f6649(unsigned x)
{
    unsigned y = x * 0x224f929bu + 0x57a887cbu;
    y ^= y >> 9;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x3e23dba9u; else y ^= 0xee21e6c1u;
    y -= x >> 3;
    y *= 0x33043e67u;
    return y ^ (y >> 16);
}
unsigned f6650(unsigned x)
{
    unsigned y = x * 0x841c77c1u + 0x4b1bacf9u;
    y ^= y >> 6;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x6b12b43fu; else y ^= 0x6fd5d29fu;
    y -= x >> 2;
    y *= 0x0a314fedu;
    return y ^ (y >> 16);
}
unsigned f6651(unsigned x)
{
    unsigned y = x * 0xa10f0d17u + 0xde697697u;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xe4d3b085u; else y ^= 0xf802906du;
    y -= x >> 3;
    y *= 0xc266e4a3u;
    return y ^ (y >> 16);
}
unsigned f6652(unsigned x)
{
    unsigned y = x * 0xd11e8c1du + 0xd25a6025u;
    y ^= y >> 14;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xdb6465fbu; else y ^= 0x5a2dc7abu;
    y -= x >> 5;
    y *= 0x31964e09u;
    return y ^ (y >> 16);
}
unsigned f6653(unsigned x)
{
    unsigned y = x * 0xb8b5ba53u + 0xf1918123u;
    y ^= y >> 3;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xf45ed621u; else y ^= 0xae5f1bd9u;
    y -= x >> 1;
    y *= 0xdbd1299fu;
    return y ^ (y >> 16);
}
unsigned f6654(unsigned x)
{
    unsigned y = x * 0xa37d4939u + 0xa1f76d11u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x05bace77u; else y ^= 0x00b60c77u;
    y -= x >> 3;
    y *= 0xa059c0e5u;
    return y ^ (y >> 16);
}
unsigned f6655(unsigned x)
{
    unsigned y = x * 0xe9e9364fu + 0x752c136fu;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x888a487du; else y ^= 0xd0ded505u;
    y -= x >> 3;
    y *= 0xdaa6695bu;
    return y ^ (y >> 16);
}
unsigned f6656(unsigned x)
{
    unsigned y = x * 0xb3212b15u + 0xc5b79fbdu;
    y ^= y >> 7;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xab08c9b3u; else y ^= 0xb1de4d03u;
    y -= x >> 3;
    y *= 0xca6fe481u;
    return y ^ (y >> 16);
}
unsigned f6657(unsigned x)
{
    unsigned y = x * 0x8d9bdd0bu + 0x4872597bu;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x2015c399u; else y ^= 0x2a6cc7f1u;
    y -= x >> 6;
    y *= 0x0aa2bfd7u;
    return y ^ (y >> 16);
}
unsigned f6658(unsigned x)
{
    unsigned y = x * 0xa7856db1u + 0x815b8429u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x96f1f3afu; else y ^= 0xa3d7f54fu;
    y -= x >> 6;
    y *= 0x59cbb4ddu;
    return y ^ (y >> 16);
}
unsigned f6659(unsigned x)
{
    unsigned y = x * 0x14c8ca87u + 0xb0d73f47u;
    y ^= y >> 6;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xd8d7c375u; else y ^= 0xb123c09du;
    y -= x >> 1;
    y *= 0x27570913u;
    return y ^ (y >> 16);
}
unsigned f6660(unsigned x)
{
    unsigned y = x * 0x3b540d0du + 0x020b6655u;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x12c6a86bu; else y ^= 0xb1e2315bu;
    y -= x >> 3;
    y *= 0xefbaedf9u;
    return y ^ (y >> 16);
}
unsigned f6661(unsigned x)
{
    unsigned y = x * 0x5eefdac3u + 0xf4d370d3u;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x80998411u; else y ^= 0xbbfa4b09u;
    y -= x >> 2;
    y *= 0x9e64e10fu;
    return y ^ (y >> 16);
}
unsigned f6662(unsigned x)
{
    unsigned y = x * 0x0cc1c529u + 0x1d835241u;
    y ^= y >> 7;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xb34003e7u; else y ^= 0x3d55ed27u;
    y -= x >> 3;
    y *= 0x9f020bd5u;
    return y ^ (y >> 16);
}
unsigned f6663(unsigned x)
{
    unsigned y = x * 0x0351a9bfu + 0xd2715a1fu;
    y ^= y >> 10;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xb6b3016du; else y ^= 0xda2eb335u;
    y -= x >> 1;
    y *= 0x307aa3cbu;
    return y ^ (y >> 16);
}
unsigned f6664(unsigned x)
{
    unsigned y = x * 0xd6aa1205u + 0x2aff13edu;
    y ^= y >> 3;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x9cfbe223u; else y ^= 0x1e71d4b3u;
    y -= x >> 3;
    y *= 0x9ab84a71u;
    return y ^ (y >> 16);
}
unsigned f6665(unsigned x)
{
    unsigned y = x * 0x28eb937bu + 0x3d99272bu;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x1a66f789u; else y ^= 0x98730521u;
    y -= x >> 7;
    y *= 0x4d0f6d47u;
    return y ^ (y >> 16);
}
unsigned f6666(unsigned x)
{
    unsigned y = x * 0x8e6b2fa1u + 0xc1e63759u;
    y ^= y >> 14;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x1bb8df1fu; else y ^= 0x50e653ffu;
    y -= x >> 4;
    y *= 0x55e3a5cdu;
    return y ^ (y >> 16);
}
unsigned f6667(unsigned x)
{
    unsigned y = x * 0x4933b3f7u + 0x921cc3f7u;
    y ^= y >> 10;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x41fee265u; else y ^= 0x3fd90ccdu;
    y -= x >> 6;
    y *= 0x44df1983u;
    return y ^ (y >> 16);
}
unsigned f6668(unsigned x)
{
    unsigned y = x * 0xa28219fdu + 0xea380885u;
    y ^= y >> 4;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x285256dbu; else y ^= 0xc821970bu;
    y -= x >> 4;
    y *= 0x0fd4d9e9u;
    return y ^ (y >> 16);
}
unsigned f6669(unsigned x)
{
    unsigned y = x * 0xf994e733u + 0x2583dc83u;
    y ^= y >> 3;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xf6a6fe01u; else y ^= 0x5a7e5639u;
    y -= x >> 5;
    y *= 0x2f26447fu;
    return y ^ (y >> 16);
}
unsigned f6670(unsigned x)
{
    unsigned y = x * 0x55e68d19u + 0x0ab79371u;
    y ^= y >> 11;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x397c6557u; else y ^= 0x975b89d7u;
    y -= x >> 6;
    y *= 0x894362c5u;
    return y ^ (y >> 16);
}
unsigned f6671(unsigned x)
{
    unsigned y = x * 0x97aac92fu + 0xe497dccfu;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xf10a465du; else y ^= 0x89f82d65u;
    y -= x >> 3;
    y *= 0x1d9e4a3bu;
    return y ^ (y >> 16);
}
unsigned f6672(unsigned x)
{
    unsigned y = x * 0xf42704f5u + 0xa0d7a41du;
    y ^= y >> 10;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x7b3fe693u; else y ^= 0x5961d863u;
    y -= x >> 7;
    y *= 0x5e297c61u;
    return y ^ (y >> 16);
}
unsigned f6673(unsigned x)
{
    unsigned y = x * 0x743db5ebu + 0x68aff0dbu;
    y ^= y >> 11;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x12ae7779u; else y ^= 0xfb7f9e51u;
    y -= x >> 7;
    y *= 0xfb3946b7u;
    return y ^ (y >> 16);
}
unsigned f6674(unsigned x)
{
    unsigned y = x * 0x5a44bd91u + 0x8e66c689u;
    y ^= y >> 7;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x4936768fu; else y ^= 0x8423eeafu;
    y -= x >> 3;
    y *= 0x406022bdu;
    return y ^ (y >> 16);
}
unsigned f6675(unsigned x)
{
    unsigned y = x * 0xd8fec967u + 0xb0bd04a7u;
    y ^= y >> 5;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xd8100d55u; else y ^= 0x85dd74fdu;
    y -= x >> 5;
    y *= 0x319e15f3u;
    return y ^ (y >> 16);
}
unsigned f6676(unsigned x)
{
    unsigned y = x * 0x104fb2edu + 0x88fb46b5u;
    y ^= y >> 9;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x8786714bu; else y ^= 0x13fef8bbu;
    y -= x >> 6;
    y *= 0x0efb11d9u;
    return y ^ (y >> 16);
}
unsigned f6677(unsigned x)
{
    unsigned y = x * 0x0503dfa3u + 0x6a15c433u;
    y ^= y >> 14;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x7f7e43f1u; else y ^= 0x3d163d69u;
    y -= x >> 1;
    y *= 0xf16453efu;
    return y ^ (y >> 16);
}
unsigned f6678(unsigned x)
{
    unsigned y = x * 0xefc2a109u + 0xf71f30a1u;
    y ^= y >> 13;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x369ef2c7u; else y ^= 0xbac9e287u;
    y -= x >> 5;
    y *= 0x8664c5b5u;
    return y ^ (y >> 16);
}
unsigned f6679(unsigned x)
{
    unsigned y = x * 0xfc03949fu + 0x75029b7fu;
    y ^= y >> 15;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x20b7174du; else y ^= 0x07d64395u;
    y -= x >> 7;
    y *= 0xb9105cabu;
    return y ^ (y >> 16);
}
unsigned f6680(unsigned x)
{
    unsigned y = x * 0x129f03e5u + 0x473c504du;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x5db3d703u; else y ^= 0x7ea15813u;
    y -= x >> 4;
    y *= 0x053a7a51u;
    return y ^ (y >> 16);
}
unsigned f6681(unsigned x)
{
    unsigned y = x * 0xc451445bu + 0x1109b68bu;
    y ^= y >> 8;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xb1434369u; else y ^= 0x829d9381u;
    y -= x >> 1;
    y *= 0x76cf4c27u;
    return y ^ (y >> 16);
}
unsigned f6682(unsigned x)
{
    unsigned y = x * 0x87491781u + 0x8c4831b9u;
    y ^= y >> 3;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x27f9b9ffu; else y ^= 0x7473c55fu;
    y -= x >> 4;
    y *= 0xa1e82badu;
    return y ^ (y >> 16);
}
unsigned f6683(unsigned x)
{
    unsigned y = x * 0x6f990ad7u + 0xdcfb0157u;
    y ^= y >> 10;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xb1924445u; else y ^= 0x3cabf92du;
    y -= x >> 5;
    y *= 0x60f2fe63u;
    return y ^ (y >> 16);
}
unsigned f6684(unsigned x)
{
    unsigned y = x * 0x0523d7ddu + 0xec3020e5u;
    y ^= y >> 5;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xd0a1f7bbu; else y ^= 0x024d566bu;
    y -= x >> 7;
    y *= 0x8d0495c9u;
    return y ^ (y >> 16);
}
unsigned f6685(unsigned x)
{
    unsigned y = x * 0x0a5bc413u + 0x96bc27e3u;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xfed655e1u; else y ^= 0x1aad0099u;
    y -= x >> 4;
    y *= 0x612e0f5fu;
    return y ^ (y >> 16);
}
unsigned f6686(unsigned x)
{
    unsigned y = x * 0x9ded00f9u + 0x2c0529d1u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xb996ac37u; else y ^= 0xd563f737u;
    y -= x >> 2;
    y *= 0x7c6d34a5u;
    return y ^ (y >> 16);
}
unsigned f6687(unsigned x)
{
    unsigned y = x * 0x4e2b0c0fu + 0x46d4962fu;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x05a0743du; else y ^= 0x6b23f5c5u;
    y -= x >> 1;
    y *= 0xae8fdb1bu;
    return y ^ (y >> 16);
}
unsigned f6688(unsigned x)
{
    unsigned y = x * 0x27d90ed5u + 0x65e8187du;
    y ^= y >> 4;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xc8f6b373u; else y ^= 0x77e353c3u;
    y -= x >> 3;
    y *= 0x9b224441u;
    return y ^ (y >> 16);
}
unsigned f6689(unsigned x)
{
    unsigned y = x * 0xb2a53ecbu + 0x43b9783bu;
    y ^= y >> 3;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x513c5b59u; else y ^= 0xf897e4b1u;
    y -= x >> 5;
    y *= 0xf2407d97u;
    return y ^ (y >> 16);
}
unsigned f6690(unsigned x)
{
    unsigned y = x * 0xdc6f3d71u + 0xb4b578e9u;
    y ^= y >> 3;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xe951a96fu; else y ^= 0x3278d80fu;
    y -= x >> 2;
    y *= 0x39e2c09du;
    return y ^ (y >> 16);
}
unsigned f6691(unsigned x)
{
    unsigned y = x * 0x39317847u + 0x38d9ba07u;
    y ^= y >> 9;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x33cc8735u; else y ^= 0x257f995du;
    y -= x >> 5;
    y *= 0x12fcd2d3u;
    return y ^ (y >> 16);
}
unsigned f6692(unsigned x)
{
    unsigned y = x * 0x682588cdu + 0x61719715u;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x48a3ea2bu; else y ^= 0xa59fb01bu;
    y -= x >> 4;
    y *= 0x3c8865b9u;
    return y ^ (y >> 16);
}
unsigned f6693(unsigned x)
{
    unsigned y = x * 0x0f7b9483u + 0x1d6a0793u;
    y ^= y >> 8;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x032633d1u; else y ^= 0xdded9fc9u;
    y -= x >> 6;
    y *= 0x835276cfu;
    return y ^ (y >> 16);
}
unsigned f6694(unsigned x)
{
    unsigned y = x * 0x66bcace9u + 0xde747f01u;
    y ^= y >> 5;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xb21291a7u; else y ^= 0x46acc7e7u;
    y -= x >> 1;
    y *= 0x0023af95u;
    return y ^ (y >> 16);
}
unsigned f6695(unsigned x)
{
    unsigned y = x * 0xe4b02f7fu + 0xc6f0ccdfu;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x266d5d2du; else y ^= 0xeafc43f5u;
    y -= x >> 7;
    y *= 0xae9bc58bu;
    return y ^ (y >> 16);
}
unsigned f6696(unsigned x)
{
    unsigned y = x * 0x085c25c5u + 0x9c55fcadu;
    y ^= y >> 9;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x1e677be3u; else y ^= 0xac9acb73u;
    y -= x >> 5;
    y *= 0x35d7da31u;
    return y ^ (y >> 16);
}
unsigned f6697(unsigned x)
{
    unsigned y = x * 0x8d78a53bu + 0x839235ebu;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xf070bf49u; else y ^= 0xf3f991e1u;
    y -= x >> 6;
    y *= 0xe0bbdb07u;
    return y ^ (y >> 16);
}
unsigned f6698(unsigned x)
{
    unsigned y = x * 0x5b6e2f61u + 0x84999c19u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x574d44dfu; else y ^= 0x589626bfu;
    y -= x >> 1;
    y *= 0xee76e18du;
    return y ^ (y >> 16);
}
unsigned f6699(unsigned x)
{
    unsigned y = x * 0x52b711b7u + 0xe81c2eb7u;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x02c5d625u; else y ^= 0x3953558du;
    y -= x >> 3;
    y *= 0xc49a9343u;
    return y ^ (y >> 16);
}
unsigned f6700(unsigned x)
{
    unsigned y = x * 0x773bc5bdu + 0xa61aa945u;
    y ^= y >> 15;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x494b489bu; else y ^= 0x664905cbu;
    y -= x >> 5;
    y *= 0xd2dd81a9u;
    return y ^ (y >> 16);
}
unsigned f6701(unsigned x)
{
    unsigned y = x * 0x070250f3u + 0xbdd26343u;
    y ^= y >> 6;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xb5a4ddc1u; else y ^= 0xd5431af9u;
    y -= x >> 1;
    y *= 0x55608a3fu;
    return y ^ (y >> 16);
}
unsigned f6702(unsigned x)
{
    unsigned y = x * 0x8348a4d9u + 0x5f383031u;
    y ^= y >> 10;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x6081a317u; else y ^= 0x4fe75497u;
    y -= x >> 2;
    y *= 0x450f3685u;
    return y ^ (y >> 16);
}
unsigned f6703(unsigned x)
{
    unsigned y = x * 0xbee1feefu + 0xbbfa3f8fu;
    y ^= y >> 9;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xc084d21du; else y ^= 0x0e3a2e25u;
    y -= x >> 3;
    y *= 0xde731bfbu;
    return y ^ (y >> 16);
}
unsigned f6704(unsigned x)
{
    unsigned y = x * 0x576f48b5u + 0x11c0fcddu;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x0c253053u; else y ^= 0xb1fabf23u;
    y -= x >> 5;
    y *= 0xe6123c21u;
    return y ^ (y >> 16);
}
unsigned f6705(unsigned x)
{
    unsigned y = x * 0xc7ca77abu + 0x7926ef9bu;
    y ^= y >> 7;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x1f776f39u; else y ^= 0x070d9b11u;
    y -= x >> 6;
    y *= 0x66306477u;
    return y ^ (y >> 16);
}
unsigned f6706(unsigned x)
{
    unsigned y = x * 0x30bced51u + 0x2c9f9b49u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x44bb8c4fu; else y ^= 0xbaeeb16fu;
    y -= x >> 6;
    y *= 0xbc8b8e7du;
    return y ^ (y >> 16);
}
unsigned f6707(unsigned x)
{
    unsigned y = x * 0x39d8d727u + 0xc0455f67u;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xf1453115u; else y ^= 0xd8e22dbdu;
    y -= x >> 1;
    y *= 0x9f6b3fb3u;
    return y ^ (y >> 16);
}
unsigned f6708(unsigned x)
{
    unsigned y = x * 0xb70d8eadu + 0x17465775u;
    y ^= y >> 9;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xb117130bu; else y ^= 0xb25c577bu;
    y -= x >> 2;
    y *= 0xf81ae999u;
    return y ^ (y >> 16);
}
unsigned f6709(unsigned x)
{
    unsigned y = x * 0x404ef963u + 0x35683af3u;
    y ^= y >> 9;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xca4953b1u; else y ^= 0xe2d87229u;
    y -= x >> 3;
    y *= 0x3da749afu;
    return y ^ (y >> 16);
}
unsigned f6710(unsigned x)
{
    unsigned y = x * 0x4f67e8c9u + 0x4adb3d61u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xc612e087u; else y ^= 0xc4169d47u;
    y -= x >> 5;
    y *= 0x0d76c975u;
    return y ^ (y >> 16);
}
unsigned f6711(unsigned x)
{
    unsigned y = x * 0xf4cf7a5fu + 0xf653ee3fu;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xb80dd30du; else y ^= 0xdb78b455u;
    y -= x >> 5;
    y *= 0x4814de6bu;
    return y ^ (y >> 16);
}
unsigned f6712(unsigned x)
{
    unsigned y = x * 0x771977a5u + 0xa524190du;
    y ^= y >> 11;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0xfd0ed0c3u; else y ^= 0xfaf62ed3u;
    y -= x >> 4;
    y *= 0xa7486a11u;
    return y ^ (y >> 16);
}
unsigned f6713(unsigned x)
{
    unsigned y = x * 0x6959b61bu + 0xa2caa54bu;
    y ^= y >> 6;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xf1a76b29u; else y ^= 0xefdf0041u;
    y -= x >> 6;
    y *= 0xc74d19e7u;
    return y ^ (y >> 16);
}
unsigned f6714(unsigned x)
{
    unsigned y = x * 0xa3927741u + 0xc1327679u;
    y ^= y >> 14;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xfd2b7fbfu; else y ^= 0x1765781fu;
    y -= x >> 5;
    y *= 0xa7c7c76du;
    return y ^ (y >> 16);
}
unsigned f6715(unsigned x)
{
    unsigned y = x * 0x3d05c897u + 0xf8984c17u;
    y ^= y >> 15;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xf0d19805u; else y ^= 0xfca721edu;
    y -= x >> 4;
    y *= 0xe9cdd823u;
    return y ^ (y >> 16);
}
unsigned f6716(unsigned x)
{
    unsigned y = x * 0xe301e39du + 0xe1cfa1a5u;
    y ^= y >> 3;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x5346497bu; else y ^= 0xadaca52bu;
    y -= x >> 5;
    y *= 0x37179d89u;
    return y ^ (y >> 16);
}
unsigned f6717(unsigned x)
{
    unsigned y = x * 0xd7808dd3u + 0xef5e8ea3u;
    y ^= y >> 5;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x6fca95a1u; else y ^= 0xac98a559u;
    y -= x >> 6;
    y *= 0x7b35b51fu;
    return y ^ (y >> 16);
}
unsigned f6718(unsigned x)
{
    unsigned y = x * 0x39b178b9u + 0xb9a8a691u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x14b549f7u; else y ^= 0xb7fda1f7u;
    y -= x >> 3;
    y *= 0x9a616865u;
    return y ^ (y >> 16);
}
unsigned f6719(unsigned x)
{
    unsigned y = x * 0x2747a1cfu + 0x0020d8efu;
    y ^= y >> 12;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x87ef5ffdu; else y ^= 0x0912d685u;
    y -= x >> 3;
    y *= 0x4a400cdbu;
    return y ^ (y >> 16);
}
unsigned f6720(unsigned x)
{
    unsigned y = x * 0x7821b295u + 0x1d3a513du;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x88c35d33u; else y ^= 0x88401a83u;
    y -= x >> 4;
    y *= 0x4fb16401u;
    return y ^ (y >> 16);
}
unsigned f6721(unsigned x)
{
    unsigned y = x * 0x7ea5608bu + 0x049056fbu;
    y ^= y >> 6;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xed17b319u; else y ^= 0xc838c171u;
    y -= x >> 1;
    y *= 0xd980fb57u;
    return y ^ (y >> 16);
}
unsigned f6722(unsigned x)
{
    unsigned y = x * 0x05e5cd31u + 0x6a7d2da9u;
    y ^= y >> 4;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xb4ec1f2fu; else y ^= 0xc59d7acfu;
    y -= x >> 4;
    y *= 0xaa928c5du;
    return y ^ (y >> 16);
}
unsigned f6723(unsigned x)
{
    unsigned y = x * 0xeb6ce607u + 0xda17f4c7u;
    y ^= y >> 8;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x01b20af5u; else y ^= 0x64dd321du;
    y -= x >> 1;
    y *= 0x76e15c93u;
    return y ^ (y >> 16);
}
unsigned f6724(unsigned x)
{
    unsigned y = x * 0xdd3fc48du + 0x325187d5u;
    y ^= y >> 12;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x67d7ebebu; else y ^= 0xe1cceedbu;
    y -= x >> 4;
    y *= 0xed6a9d79u;
    return y ^ (y >> 16);
}
unsigned f6725(unsigned x)
{
    unsigned y = x * 0x25760e43u + 0xb4a85e53u;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x3f9fa391u; else y ^= 0xcc2eb489u;
    y -= x >> 5;
    y *= 0x95dacc8fu;
    return y ^ (y >> 16);
}
unsigned f6726(unsigned x)
{
    unsigned y = x * 0xb37c54a9u + 0x6fab6bc1u;
    y ^= y >> 9;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x1f17df67u; else y ^= 0x321f62a7u;
    y -= x >> 6;
    y *= 0x9b961355u;
    return y ^ (y >> 16);
}
unsigned f6727(unsigned x)
{
    unsigned y = x * 0xefd9753fu + 0xcd43ff9fu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x31d078edu; else y ^= 0x2d2394b5u;
    y -= x >> 3;
    y *= 0x0873a74bu;
    return y ^ (y >> 16);
}
unsigned f6728(unsigned x)
{
    unsigned y = x * 0x0a0ef985u + 0x587ea56du;
    y ^= y >> 14;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xe3a1d5a3u; else y ^= 0x984b8233u;
    y -= x >> 5;
    y *= 0x804429f1u;
    return y ^ (y >> 16);
}
unsigned f6729(unsigned x)
{
    unsigned y = x * 0x88ec76fbu + 0xd84b04abu;
    y ^= y >> 14;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xfa9f4709u; else y ^= 0x35a5dea1u;
    y -= x >> 6;
    y *= 0x72fb08c7u;
    return y ^ (y >> 16);
}
unsigned f6730(unsigned x)
{
    unsigned y = x * 0xa46def21u + 0x946ac0d9u;
    y ^= y >> 15;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xf90c6a9fu; else y ^= 0x66f9b97fu;
    y -= x >> 2;
    y *= 0xa612dd4du;
    return y ^ (y >> 16);
}
unsigned f6731(unsigned x)
{
    unsigned y = x * 0x84fd2f77u + 0x6f875977u;
    y ^= y >> 13;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x22ed89e5u; else y ^= 0xc97f5e4du;
    y -= x >> 1;
    y *= 0x1684cd03u;
    return y ^ (y >> 16);
}
unsigned f6732(unsigned x)
{
    unsigned y = x * 0x9eae317du + 0x65270a05u;
    y ^= y >> 5;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xfb8afa5bu; else y ^= 0xee10348bu;
    y -= x >> 2;
    y *= 0x3b6ae969u;
    return y ^ (y >> 16);
}
unsigned f6733(unsigned x)
{
    unsigned y = x * 0x2fce7ab3u + 0x5bf8aa03u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x2dff7d81u; else y ^= 0xff059fb9u;
    y -= x >> 5;
    y *= 0xce258fffu;
    return y ^ (y >> 16);
}
unsigned f6734(unsigned x)
{
    unsigned y = x * 0x20df7c99u + 0x0cae8cf1u;
    y ^= y >> 9;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xc8a9a0d7u; else y ^= 0xdabedf57u;
    y -= x >> 2;
    y *= 0x1f9bca45u;
    return y ^ (y >> 16);
}
unsigned f6735(unsigned x)
{
    unsigned y = x * 0x50d3f4afu + 0x6b60624fu;
    y ^= y >> 15;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x2e181dddu; else y ^= 0xed85eee5u;
    y -= x >> 2;
    y *= 0xdaeeadbbu;
    return y ^ (y >> 16);
}
unsigned f6736(unsigned x)
{
    unsigned y = x * 0x6b284c75u + 0x7d2c159du;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x4ec93a13u; else y ^= 0x574b65e3u;
    y -= x >> 1;
    y *= 0x94b7bbe1u;
    return y ^ (y >> 16);
}
unsigned f6737(unsigned x)
{
    unsigned y = x * 0xee2df96bu + 0x3d8dae5bu;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x55d526f9u; else y ^= 0x997157d1u;
    y -= x >> 1;
    y *= 0xdaaa4237u;
    return y ^ (y >> 16);
}
unsigned f6738(unsigned x)
{
    unsigned y = x * 0xb6a1dd11u + 0x1ea63009u;
    y ^= y >> 13;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x1f5b620fu; else y ^= 0x969d342fu;
    y -= x >> 6;
    y *= 0x522fba3du;
    return y ^ (y >> 16);
}
unsigned f6739(unsigned x)
{
    unsigned y = x * 0x6a65a4e7u + 0x35697a27u;
    y ^= y >> 9;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x424b14d5u; else y ^= 0x0a48a67du;
    y -= x >> 2;
    y *= 0x05572973u;
    return y ^ (y >> 16);
}
unsigned f6740(unsigned x)
{
    unsigned y = x * 0x26f42a6du + 0x366b2835u;
    y ^= y >> 11;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x5fde74cbu; else y ^= 0x3789763bu;
    y -= x >> 3;
    y *= 0xf42f8159u;
    return y ^ (y >> 16);
}
unsigned f6741(unsigned x)
{
    unsigned y = x * 0x18e8d323u + 0x79c271b3u;
    y ^= y >> 9;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x79e12371u; else y ^= 0x564866e9u;
    y -= x >> 3;
    y *= 0x8d64ff6fu;
    return y ^ (y >> 16);
}
unsigned f6742(unsigned x)
{
    unsigned y = x * 0xc8b1f089u + 0x3c3d0a21u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x75998e47u; else y ^= 0xabdf1807u;
    y -= x >> 4;
    y *= 0x83b98d35u;
    return y ^ (y >> 16);
}
unsigned f6743(unsigned x)
{
    unsigned y = x * 0x2546201fu + 0xb1d900ffu;
    y ^= y >> 9;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x5bed4ecdu; else y ^= 0x2fd4e515u;
    y -= x >> 5;
    y *= 0xbeb0202bu;
    return y ^ (y >> 16);
}
unsigned f6744(unsigned x)
{
    unsigned y = x * 0x5874ab65u + 0x293da1cdu;
    y ^= y >> 9;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x88188a83u; else y ^= 0x8f32c593u;
    y -= x >> 1;
    y *= 0x938319d1u;
    return y ^ (y >> 16);
}
unsigned f6745(unsigned x)
{
    unsigned y = x * 0x6928e7dbu + 0xe9ab540bu;
    y ^= y >> 13;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x7d1052e9u; else y ^= 0x40a62d01u;
    y -= x >> 2;
    y *= 0x383da7a7u;
    return y ^ (y >> 16);
}
unsigned f6746(unsigned x)
{
    unsigned y = x * 0x4eb89701u + 0x8c9a7b39u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xb668057fu; else y ^= 0x996aeadfu;
    y -= x >> 5;
    y *= 0x2d90232du;
    return y ^ (y >> 16);
}
unsigned f6747(unsigned x)
{
    unsigned y = x * 0x8d154657u + 0xca0156d7u;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x2c51abc5u; else y ^= 0x5eb40aadu;
    y -= x >> 3;
    y *= 0x5cb771e3u;
    return y ^ (y >> 16);
}
unsigned f6748(unsigned x)
{
    unsigned y = x * 0x6c78af5du + 0xf1f8e265u;
    y ^= y >> 14;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x9b115b3bu; else y ^= 0x990bb3ebu;
    y -= x >> 4;
    y *= 0x8d8f6549u;
    return y ^ (y >> 16);
}
unsigned f6749(unsigned x)
{
    unsigned y = x * 0x8fe41793u + 0x1038b563u;
    y ^= y >> 14;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x9cfb9561u; else y ^= 0x66e20a19u;
    y -= x >> 5;
    y *= 0xd5a81adfu;
    return y ^ (y >> 16);
}
unsigned f6750(unsigned x)
{
    unsigned y = x * 0xc48ab079u + 0xe5a1e351u;
    y ^= y >> 15;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x7ad6a7b7u; else y ^= 0xa1430cb7u;
    y -= x >> 4;
    y *= 0x63f65c25u;
    return y ^ (y >> 16);
}
unsigned f6751(unsigned x)
{
    unsigned y = x * 0x90fef78fu + 0xf1d0dbafu;
    y ^= y >> 13;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xf1370bbdu; else y ^= 0x496b7745u;
    y -= x >> 1;
    y *= 0xc576fe9bu;
    return y ^ (y >> 16);
}
unsigned f6752(unsigned x)
{
    unsigned y = x * 0xfdbb1655u + 0xa26e49fdu;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x3a2ec6f3u; else y ^= 0x57b4a143u;
    y -= x >> 7;
    y *= 0x1ddd43c1u;
    return y ^ (y >> 16);
}
unsigned f6753(unsigned x)
{
    unsigned y = x * 0x795c424bu + 0xd7b6f5bbu;
    y ^= y >> 15;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x2167cad9u; else y ^= 0x940f5e31u;
    y -= x >> 2;
    y *= 0x04243917u;
    return y ^ (y >> 16);
}
unsigned f6754(unsigned x)
{
    unsigned y = x * 0x49a91cf1u + 0x3572a269u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xf58154efu; else y ^= 0x0e05dd8fu;
    y -= x >> 5;
    y *= 0x6d9b181du;
    return y ^ (y >> 16);
}
unsigned f6755(unsigned x)
{
    unsigned y = x * 0xdf3b13c7u + 0x9d51ef87u;
    y ^= y >> 10;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x7c484eb5u; else y ^= 0x85fc8addu;
    y -= x >> 4;
    y *= 0x82c4a653u;
    return y ^ (y >> 16);
}
unsigned f6756(unsigned x)
{
    unsigned y = x * 0x4c62c04du + 0xa36b3895u;
    y ^= y >> 6;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xd822adabu; else y ^= 0x1329ed9bu;
    y -= x >> 1;
    y *= 0x10219539u;
    return y ^ (y >> 16);
}
unsigned f6757(unsigned x)
{
    unsigned y = x * 0x409f4803u + 0x3f4e7513u;
    y ^= y >> 5;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x3bc5d351u; else y ^= 0x797d8949u;
    y -= x >> 7;
    y *= 0xb1bde24fu;
    return y ^ (y >> 16);
}
unsigned f6758(unsigned x)
{
    unsigned y = x * 0xf0c0bc69u + 0x5be81881u;
    y ^= y >> 11;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x8e0fed27u; else y ^= 0x686dbd67u;
    y -= x >> 6;
    y *= 0x8b193715u;
    return y ^ (y >> 16);
}
unsigned f6759(unsigned x)
{
    unsigned y = x * 0x708d7affu + 0xa62af25fu;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x6a9c54adu; else y ^= 0x2f64a575u;
    y -= x >> 5;
    y *= 0x85c2490bu;
    return y ^ (y >> 16);
}
unsigned f6760(unsigned x)
{
    unsigned y = x * 0xe5828d45u + 0x06390e2du;
    y ^= y >> 13;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x6c6aef63u; else y ^= 0xc643f8f3u;
    y -= x >> 1;
    y *= 0x5fbd39b1u;
    return y ^ (y >> 16);
}
unsigned f6761(unsigned x)
{
    unsigned y = x * 0xd30708bbu + 0xf883936bu;
    y ^= y >> 8;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x16b28ec9u; else y ^= 0x4837eb61u;
    y -= x >> 7;
    y *= 0x778cf687u;
    return y ^ (y >> 16);
}
unsigned f6762(unsigned x)
{
    unsigned y = x * 0x3f2a6ee1u + 0x7419a599u;
    y ^= y >> 3;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x2cb6505fu; else y ^= 0x9cd10c3fu;
    y -= x >> 1;
    y *= 0xee77990du;
    return y ^ (y >> 16);
}
unsigned f6763(unsigned x)
{
    unsigned y = x * 0xc3c60d37u + 0xa11e4437u;
    y ^= y >> 10;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x8c35fda5u; else y ^= 0xf71d270du;
    y -= x >> 6;
    y *= 0x9a5dc6c3u;
    return y ^ (y >> 16);
}
unsigned f6764(unsigned x)
{
    unsigned y = x * 0x7a995d3du + 0x461d2ac5u;
    y ^= y >> 8;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xd6d16c1bu; else y ^= 0x7c37234bu;
    y -= x >> 4;
    y *= 0x073d1129u;
    return y ^ (y >> 16);
}
unsigned f6765(unsigned x)
{
    unsigned y = x * 0x43b96473u + 0xf4b6b0c3u;
    y ^= y >> 10;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x1576dd41u; else y ^= 0xba85e479u;
    y -= x >> 5;
    y *= 0xa53555bfu;
    return y ^ (y >> 16);
}
unsigned f6766(unsigned x)
{
    unsigned y = x * 0xdc6b1459u + 0x8ddaa9b1u;
    y ^= y >> 10;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x35b45e97u; else y ^= 0x10a22a17u;
    y -= x >> 6;
    y *= 0xe2a91e05u;
    return y ^ (y >> 16);
}
unsigned f6767(unsigned x)
{
    unsigned y = x * 0xc940aa6fu + 0x238a450fu;
    y ^= y >> 11;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x7b84299du; else y ^= 0xa69b6fa5u;
    y -= x >> 4;
    y *= 0x8ad0ff7bu;
    return y ^ (y >> 16);
}
unsigned f6768(unsigned x)
{
    unsigned y = x * 0xe9121035u + 0x79d8ee5du;
    y ^= y >> 7;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xf2ec03d3u; else y ^= 0x9e13cca3u;
    y -= x >> 4;
    y *= 0xffd9fba1u;
    return y ^ (y >> 16);
}
unsigned f6769(unsigned x)
{
    unsigned y = x * 0xcf283b2bu + 0xe2a42d1bu;
    y ^= y >> 11;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x43879eb9u; else y ^= 0x8d6ad491u;
    y -= x >> 1;
    y *= 0xfc66dff7u;
    return y ^ (y >> 16);
}
unsigned f6770(unsigned x)
{
    unsigned y = x * 0x71b38cd1u + 0xd73a84c9u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x34d5f7cfu; else y ^= 0xa7ef76efu;
    y -= x >> 1;
    y *= 0x230ca5fdu;
    return y ^ (y >> 16);
}
unsigned f6771(unsigned x)
{
    unsigned y = x * 0x7e6532a7u + 0xf8e954e7u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x64e1b895u; else y ^= 0x10d0df3du;
    y -= x >> 7;
    y *= 0xf321d333u;
    return y ^ (y >> 16);
}
unsigned f6772(unsigned x)
{
    unsigned y = x * 0x71c3862du + 0xf529b8f5u;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x5b9c968bu; else y ^= 0x304654fbu;
    y -= x >> 1;
    y *= 0x70f8d919u;
    return y ^ (y >> 16);
}
unsigned f6773(unsigned x)
{
    unsigned y = x * 0x8e916ce3u + 0x9be46873u;
    y ^= y >> 15;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xf405b331u; else y ^= 0x6a261ba9u;
    y -= x >> 2;
    y *= 0x1c5d752fu;
    return y ^ (y >> 16);
}
unsigned f6774(unsigned x)
{
    unsigned y = x * 0xb960b849u + 0x360496e1u;
    y ^= y >> 13;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x38f2fc07u; else y ^= 0xbae352c7u;
    y -= x >> 5;
    y *= 0x62ed10f5u;
    return y ^ (y >> 16);
}
unsigned f6775(unsigned x)
{
    unsigned y = x * 0x392785dfu + 0x4851d3bfu;
    y ^= y >> 14;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xfe158a8du; else y ^= 0x73aad5d5u;
    y -= x >> 7;
    y *= 0xc4a221ebu;
    return y ^ (y >> 16);
}
unsigned f6776(unsigned x)
{
    unsigned y = x * 0x20709f25u + 0x5a48ea8du;
    y ^= y >> 7;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xde910443u; else y ^= 0x00171c53u;
    y -= x >> 1;
    y *= 0x0faa8991u;
    return y ^ (y >> 16);
}
unsigned f6777(unsigned x)
{
    unsigned y = x * 0xdb7ed99bu + 0x826bc2cbu;
    y ^= y >> 6;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x913dfaa9u; else y ^= 0x3fb319c1u;
    y -= x >> 1;
    y *= 0x9d60f567u;
    return y ^ (y >> 16);
}
unsigned f6778(unsigned x)
{
    unsigned y = x * 0xbe7b76c1u + 0x51403ff9u;
    y ^= y >> 15;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xdf6f4b3fu; else y ^= 0xfb441d9fu;
    y -= x >> 6;
    y *= 0x05013eedu;
    return y ^ (y >> 16);
}
unsigned f6779(unsigned x)
{
    unsigned y = x * 0xa3878417u + 0xa9f62197u;
    y ^= y >> 11;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xadd27f85u; else y ^= 0x4992b36du;
    y -= x >> 2;
    y *= 0x796fcba3u;
    return y ^ (y >> 16);
}
unsigned f6780(unsigned x)
{
    unsigned y = x * 0x63483b1du + 0x1b6be325u;
    y ^= y >> 10;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x9fc32cfbu; else y ^= 0xc12a82abu;
    y -= x >> 3;
    y *= 0xae2bed09u;
    return y ^ (y >> 16);
}
unsigned f6781(unsigned x)
{
    unsigned y = x * 0x63466153u + 0xce0a9c23u;
    y ^= y >> 4;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x9c295521u; else y ^= 0x0c492ed9u;
    y -= x >> 5;
    y *= 0xdc45409fu;
    return y ^ (y >> 16);
}
unsigned f6782(unsigned x)
{
    unsigned y = x * 0x4c38a839u + 0x0ab0e011u;
    y ^= y >> 11;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x0fbac577u; else y ^= 0x49f43777u;
    y -= x >> 6;
    y *= 0x02ec0fe5u;
    return y ^ (y >> 16);
}
unsigned f6783(unsigned x)
{
    unsigned y = x * 0x67110d4fu + 0x2ca49e6fu;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xe337777du; else y ^= 0x8aedd805u;
    y -= x >> 5;
    y *= 0xf7f4b05bu;
    return y ^ (y >> 16);
}
unsigned f6784(unsigned x)
{
    unsigned y = x * 0xd2653a15u + 0x6c4402bdu;
    y ^= y >> 5;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xecf8f0b3u; else y ^= 0x1b00e803u;
    y -= x >> 5;
    y *= 0xfb65e381u;
    return y ^ (y >> 16);
}
unsigned f6785(unsigned x)
{
    unsigned y = x * 0xea89e40bu + 0xc9ed547bu;
    y ^= y >> 10;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xdbeca299u; else y ^= 0x16dbbaf1u;
    y -= x >> 3;
    y *= 0x75ea36d7u;
    return y ^ (y >> 16);
}
unsigned f6786(unsigned x)
{
    unsigned y = x * 0x8d792cb1u + 0x6855d729u;
    y ^= y >> 11;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x66d14aafu; else y ^= 0x7c72004fu;
    y -= x >> 4;
    y *= 0x04bc63ddu;
    return y ^ (y >> 16);
}
unsigned f6787(unsigned x)
{
    unsigned y = x * 0x885c0187u + 0x4b47aa47u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x9d4f5275u; else y ^= 0x5f9da39du;
    y -= x >> 7;
    y *= 0x2666b013u;
    return y ^ (y >> 16);
}
unsigned f6788(unsigned x)
{
    unsigned y = x * 0x274e7c0du + 0xa37ea955u;
    y ^= y >> 12;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xc1442f6bu; else y ^= 0xa676ac5bu;
    y -= x >> 3;
    y *= 0x726d4cf9u;
    return y ^ (y >> 16);
}
unsigned f6789(unsigned x)
{
    unsigned y = x * 0xc0b741c3u + 0x021c4bd3u;
    y ^= y >> 15;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xbd58c311u; else y ^= 0x989a1e09u;
    y -= x >> 7;
    y *= 0x72bbb80fu;
    return y ^ (y >> 16);
}
unsigned f6790(unsigned x)
{
    unsigned y = x * 0xdc49e429u + 0xedea8541u;
    y ^= y >> 8;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x52babae7u; else y ^= 0x1257d827u;
    y -= x >> 2;
    y *= 0xa86d1ad5u;
    return y ^ (y >> 16);
}
unsigned f6791(unsigned x)
{
    unsigned y = x * 0x728c40bfu + 0xd265a51fu;
    y ^= y >> 8;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x2290f06du; else y ^= 0x407f7635u;
    y -= x >> 4;
    y *= 0x2e47aacbu;
    return y ^ (y >> 16);
}
unsigned f6792(unsigned x)
{
    unsigned y = x * 0x6476e105u + 0x0c4536edu;
    y ^= y >> 15;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xf882c923u; else y ^= 0xdb442fb3u;
    y -= x >> 5;
    y *= 0x7a030971u;
    return y ^ (y >> 16);
}
unsigned f6793(unsigned x)
{
    unsigned y = x * 0xe3885a7bu + 0x60fbe22bu;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xe26a9689u; else y ^= 0xd66fb821u;
    y -= x >> 1;
    y *= 0x2231a447u;
    return y ^ (y >> 16);
}
unsigned f6794(unsigned x)
{
    unsigned y = x * 0xc163aea1u + 0x66664a59u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xde0af61fu; else y ^= 0xdadc1effu;
    y -= x >> 4;
    y *= 0xf96514cdu;
    return y ^ (y >> 16);
}
unsigned f6795(unsigned x)
{
    unsigned y = x * 0xb2d1aaf7u + 0xb5a0eef7u;
    y ^= y >> 13;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xe85f3165u; else y ^= 0x88ecafcdu;
    y -= x >> 7;
    y *= 0x6fe58083u;
    return y ^ (y >> 16);
}
unsigned f6796(unsigned x)
{
    unsigned y = x * 0x2cbd48fdu + 0x27bd0b85u;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x32de9ddbu; else y ^= 0xed7dd20bu;
    y -= x >> 6;
    y *= 0xb413f8e9u;
    return y ^ (y >> 16);
}
unsigned f6797(unsigned x)
{
    unsigned y = x * 0xd2830e33u + 0x3ccc7783u;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xe1cafd01u; else y ^= 0xaa83e939u;
    y -= x >> 6;
    y *= 0xa64fdb7fu;
    return y ^ (y >> 16);
}
unsigned f6798(unsigned x)
{
    unsigned y = x * 0x23ab6c19u + 0x1d7c8671u;
    y ^= y >> 12;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x2b61dc57u; else y ^= 0x8a5134d7u;
    y -= x >> 5;
    y *= 0x17f731c5u;
    return y ^ (y >> 16);
}
unsigned f6799(unsigned x)
{
    unsigned y = x * 0x63e8202fu + 0xd537e7cfu;
    y ^= y >> 9;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xaa88f55du; else y ^= 0x783ab065u;
    y -= x >> 3;
    y *= 0x25da113bu;
    return y ^ (y >> 16);
}
unsigned f6800(unsigned x)
{
    unsigned y = x * 0x4aec93f5u + 0x5e87871du;
    y ^= y >> 8;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x684d8d93u; else y ^= 0x9b13f363u;
    y -= x >> 5;
    y *= 0x7d38fb61u;
    return y ^ (y >> 16);
}
unsigned f6801(unsigned x)
{
    unsigned y = x * 0x12793cebu + 0x552a6bdbu;
    y ^= y >> 6;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x364ed679u; else y ^= 0x7dba1151u;
    y -= x >> 7;
    y *= 0x2f263db7u;
    return y ^ (y >> 16);
}
unsigned f6802(unsigned x)
{
    unsigned y = x * 0xa7b1fc91u + 0x891c9989u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xa0eb4d8fu; else y ^= 0x3fa579afu;
    y -= x >> 5;
    y *= 0x10e251bdu;
    return y ^ (y >> 16);
}
unsigned f6803(unsigned x)
{
    unsigned y = x * 0x49978067u + 0xb384efa7u;
    y ^= y >> 8;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xb2c91c55u; else y ^= 0xa33ad7fdu;
    y -= x >> 7;
    y *= 0xb88b3cf3u;
    return y ^ (y >> 16);
}
unsigned f6804(unsigned x)
{
    unsigned y = x * 0x693ba1edu + 0x224209b5u;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x2c11784bu; else y ^= 0xe952f3bbu;
    y -= x >> 2;
    y *= 0x9c36f0d9u;
    return y ^ (y >> 16);
}
unsigned f6805(unsigned x)
{
    unsigned y = x * 0x6108c6a3u + 0xc08e1f33u;
    y ^= y >> 7;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x5e7702f1u; else y ^= 0xb1319069u;
    y -= x >> 4;
    y *= 0xe650aaefu;
    return y ^ (y >> 16);
}
unsigned f6806(unsigned x)
{
    unsigned y = x * 0x3f344009u + 0x62f1e3a1u;
    y ^= y >> 5;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xc3df29c7u; else y ^= 0xf9e34d87u;
    y -= x >> 7;
    y *= 0xe4d154b5u;
    return y ^ (y >> 16);
}
unsigned f6807(unsigned x)
{
    unsigned y = x * 0x9c33ab9fu + 0x1a7e667fu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x5046864du; else y ^= 0xd5ba8695u;
    y -= x >> 3;
    y *= 0xc1aae3abu;
    return y ^ (y >> 16);
}
unsigned f6808(unsigned x)
{
    unsigned y = x * 0xf8cd52e5u + 0x7f05f34du;
    y ^= y >> 8;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0xa0383e03u; else y ^= 0xd2633313u;
    y -= x >> 3;
    y *= 0x217eb951u;
    return y ^ (y >> 16);
}
unsigned f6809(unsigned x)
{
    unsigned y = x * 0x981b8b5bu + 0xc9cbf18bu;
    y ^= y >> 15;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x2bf06269u; else y ^= 0x77c5c681u;
    y -= x >> 2;
    y *= 0x8a770327u;
    return y ^ (y >> 16);
}
unsigned f6810(unsigned x)
{
    unsigned y = x * 0xe89b1681u + 0x31e3c4b9u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xc40150ffu; else y ^= 0xfdb1105fu;
    y -= x >> 5;
    y *= 0xbfdb1aadu;
    return y ^ (y >> 16);
}
unsigned f6811(unsigned x)
{
    unsigned y = x * 0x841c81d7u + 0xb136ac57u;
    y ^= y >> 9;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x7f141345u; else y ^= 0x64031c2du;
    y -= x >> 5;
    y *= 0xbfb6e563u;
    return y ^ (y >> 16);
}
unsigned f6812(unsigned x)
{
    unsigned y = x * 0x493086ddu + 0x1ce8a3e5u;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x191bbebbu; else y ^= 0xe2c9116bu;
    y -= x >> 2;
    y *= 0x76ad34c9u;
    return y ^ (y >> 16);
}
unsigned f6813(unsigned x)
{
    unsigned y = x * 0x41676b13u + 0xbd9442e3u;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x4313d4e1u; else y ^= 0x1f8e1399u;
    y -= x >> 2;
    y *= 0xbacd265fu;
    return y ^ (y >> 16);
}
unsigned f6814(unsigned x)
{
    unsigned y = x * 0x9e7b5ff9u + 0x43959cd1u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xb721a337u; else y ^= 0x2ad12237u;
    y -= x >> 1;
    y *= 0x610283a5u;
    return y ^ (y >> 16);
}
unsigned f6815(unsigned x)
{
    unsigned y = x * 0x453de30fu + 0x815c212fu;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xbfb0a33du; else y ^= 0xec59f8c5u;
    y -= x >> 2;
    y *= 0x7979221bu;
    return y ^ (y >> 16);
}
unsigned f6816(unsigned x)
{
    unsigned y = x * 0xcfe01dd5u + 0xb17b7b7du;
    y ^= y >> 14;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x70e1da73u; else y ^= 0xc6e4eec3u;
    y -= x >> 5;
    y *= 0x9e0b4341u;
    return y ^ (y >> 16);
}
unsigned f6817(unsigned x)
{
    unsigned y = x * 0xd9ee45cbu + 0xa7f3733bu;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xca663a59u; else y ^= 0xcb5dd7b1u;
    y -= x >> 4;
    y *= 0xf292f497u;
    return y ^ (y >> 16);
}
unsigned f6818(unsigned x)
{
    unsigned y = x * 0x7715fc71u + 0x15e6cbe9u;
    y ^= y >> 11;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x849c006fu; else y ^= 0x41a1e30fu;
    y -= x >> 3;
    y *= 0xb1b66f9du;
    return y ^ (y >> 16);
}
unsigned f6819(unsigned x)
{
    unsigned y = x * 0x1a8faf47u + 0x6cb92507u;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x1e871635u; else y ^= 0x88807c5du;
    y -= x >> 2;
    y *= 0x118779d3u;
    return y ^ (y >> 16);
}
unsigned f6820(unsigned x)
{
    unsigned y = x * 0x9fc2f7cdu + 0xe14bda15u;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x0afc712bu; else y ^= 0xc8732b1bu;
    y -= x >> 6;
    y *= 0xa20dc4b9u;
    return y ^ (y >> 16);
}
unsigned f6821(unsigned x)
{
    unsigned y = x * 0xc57dfb83u + 0x01d1e293u;
    y ^= y >> 15;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x4a1872d1u; else y ^= 0x9c4472c9u;
    y -= x >> 3;
    y *= 0x34944dcfu;
    return y ^ (y >> 16);
}
unsigned f6822(unsigned x)
{
    unsigned y = x * 0xf3d7cbe9u + 0x3072b201u;
    y ^= y >> 7;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x80d848a7u; else y ^= 0x189db2e7u;
    y -= x >> 1;
    y *= 0x8d51be95u;
    return y ^ (y >> 16);
}
unsigned f6823(unsigned x)
{
    unsigned y = x * 0xc195c67fu + 0x92b417dfu;
    y ^= y >> 13;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x6b6e4c2du; else y ^= 0x6f3406f5u;
    y -= x >> 7;
    y *= 0xc9c3cc8bu;
    return y ^ (y >> 16);
}
unsigned f6824(unsigned x)
{
    unsigned y = x * 0x10abf4c5u + 0x91631fadu;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x87a962e3u; else y ^= 0x3c0c2673u;
    y -= x >> 2;
    y *= 0x34d59931u;
    return y ^ (y >> 16);
}
unsigned f6825(unsigned x)
{
    unsigned y = x * 0xf2306c3bu + 0x4e73f0ebu;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xbb875e49u; else y ^= 0x4b0d44e1u;
    y -= x >> 6;
    y *= 0x66a91207u;
    return y ^ (y >> 16);
}
unsigned f6826(unsigned x)
{
    unsigned y = x * 0x80d9ae61u + 0x6e10af19u;
    y ^= y >> 3;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xb8ca5bdfu; else y ^= 0xc1daf1bfu;
    y -= x >> 3;
    y *= 0xb89b508du;
    return y ^ (y >> 16);
}
unsigned f6827(unsigned x)
{
    unsigned y = x * 0xb5e008b7u + 0xa5cf59b7u;
    y ^= y >> 9;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xa1292525u; else y ^= 0x05adf88du;
    y -= x >> 1;
    y *= 0x76dbfa43u;
    return y ^ (y >> 16);
}
unsigned f6828(unsigned x)
{
    unsigned y = x * 0x96d9f4bdu + 0xa8c6ac45u;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x27728f9bu; else y ^= 0xdea440cbu;
    y -= x >> 1;
    y *= 0x7fafa0a9u;
    return y ^ (y >> 16);
}
unsigned f6829(unsigned x)
{
    unsigned y = x * 0x2beb77f3u + 0xa8f9fe43u;
    y ^= y >> 3;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xc8bbdcc1u; else y ^= 0x31bfadf9u;
    y -= x >> 2;
    y *= 0x5d35213fu;
    return y ^ (y >> 16);
}
unsigned f6830(unsigned x)
{
    unsigned y = x * 0x246083d9u + 0xb6542331u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xed721a17u; else y ^= 0xa08bff97u;
    y -= x >> 3;
    y *= 0x09460585u;
    return y ^ (y >> 16);
}
unsigned f6831(unsigned x)
{
    unsigned y = x * 0x1c8a55efu + 0x31294a8fu;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x7ce6811du; else y ^= 0x6123b125u;
    y -= x >> 4;
    y *= 0xa3c9e2fbu;
    return y ^ (y >> 16);
}
unsigned f6832(unsigned x)
{
    unsigned y = x * 0xca77d7b5u + 0x41f7dfddu;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xdeadd753u; else y ^= 0x230bda23u;
    y -= x >> 1;
    y *= 0x2294bb21u;
    return y ^ (y >> 16);
}
unsigned f6833(unsigned x)
{
    unsigned y = x * 0x1fe0feabu + 0x41e06a9bu;
    y ^= y >> 12;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x3beace39u; else y ^= 0xc51f0e11u;
    y -= x >> 5;
    y *= 0x96a85b77u;
    return y ^ (y >> 16);
}
unsigned f6834(unsigned x)
{
    unsigned y = x * 0x5e5d2c51u + 0x270c6e49u;
    y ^= y >> 4;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x3f5b634fu; else y ^= 0x6e7f3c6fu;
    y -= x >> 3;
    y *= 0xbd70bd7du;
    return y ^ (y >> 16);
}
unsigned f6835(unsigned x)
{
    unsigned y = x * 0x5fbc8e27u + 0xcdfc4a67u;
    y ^= y >> 15;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x45c14015u; else y ^= 0x384690bdu;
    y -= x >> 2;
    y *= 0x655366b3u;
    return y ^ (y >> 16);
}
unsigned f6836(unsigned x)
{
    unsigned y = x * 0x9f1c7dadu + 0x4c741a75u;
    y ^= y >> 5;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x18fd1a0bu; else y ^= 0x6f6f527bu;
    y -= x >> 6;
    y *= 0x63a9c899u;
    return y ^ (y >> 16);
}
unsigned f6837(unsigned x)
{
    unsigned y = x * 0x100ee063u + 0xcc7f95f3u;
    y ^= y >> 6;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x9ef512b1u; else y ^= 0x7e2ac529u;
    y -= x >> 2;
    y *= 0xa6fea0afu;
    return y ^ (y >> 16);
}
unsigned f6838(unsigned x)
{
    unsigned y = x * 0x37ec87c9u + 0xadc4f061u;
    y ^= y >> 7;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x8a1e1787u; else y ^= 0x319f0847u;
    y -= x >> 5;
    y *= 0x03265875u;
    return y ^ (y >> 16);
}
unsigned f6839(unsigned x)
{
    unsigned y = x * 0x7a2a915fu + 0x491eb93fu;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xc440420du; else y ^= 0x44c3f755u;
    y -= x >> 1;
    y *= 0xdd8a656bu;
    return y ^ (y >> 16);
}
unsigned f6840(unsigned x)
{
    unsigned y = x * 0xcb4ac6a5u + 0x9e34bc0du;
    y ^= y >> 12;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x2cce37c3u; else y ^= 0x4ad709d3u;
    y -= x >> 1;
    y *= 0x8ebfa911u;
    return y ^ (y >> 16);
}
unsigned f6841(unsigned x)
{
    unsigned y = x * 0x36befd1bu + 0xdc8be04bu;
    y ^= y >> 6;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x0ae78a29u; else y ^= 0x339e3341u;
    y -= x >> 5;
    y *= 0x533fd0e7u;
    return y ^ (y >> 16);
}
unsigned f6842(unsigned x)
{
    unsigned y = x * 0x82d77641u + 0x11450979u;
    y ^= y >> 11;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x6fde16bfu; else y ^= 0x2171c31fu;
    y -= x >> 2;
    y *= 0xafddb66du;
    return y ^ (y >> 16);
}
unsigned f6843(unsigned x)
{
    unsigned y = x * 0xf2943f97u + 0xb882f717u;
    y ^= y >> 12;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x69d66705u; else y ^= 0x14c544edu;
    y -= x >> 4;
    y *= 0x6f4cbf23u;
    return y ^ (y >> 16);
}
unsigned f6844(unsigned x)
{
    unsigned y = x * 0x5ff1929du + 0x752f24a5u;
    y ^= y >> 3;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x7edb107bu; else y ^= 0x7aa7602bu;
    y -= x >> 5;
    y *= 0x84d33c89u;
    return y ^ (y >> 16);
}
unsigned f6845(unsigned x)
{
    unsigned y = x * 0xda0734d3u + 0x3395a9a3u;
    y ^= y >> 14;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x277b14a1u; else y ^= 0xe370b859u;
    y -= x >> 5;
    y *= 0x5cffcc1fu;
    return y ^ (y >> 16);
}
unsigned f6846(unsigned x)
{
    unsigned y = x * 0x4912d7b9u + 0x6b101991u;
    y ^= y >> 7;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x14cb40f7u; else y ^= 0x7c99ccf7u;
    y -= x >> 6;
    y *= 0x27f9b765u;
    return y ^ (y >> 16);
}
unsigned f6847(unsigned x)
{
    unsigned y = x * 0x874578cfu + 0x80b763efu;
    y ^= y >> 6;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xa8628efdu; else y ^= 0x4c6fd985u;
    y -= x >> 6;
    y *= 0xa1c453dbu;
    return y ^ (y >> 16);
}
unsigned f6848(unsigned x)
{
    unsigned y = x * 0x8febc195u + 0x68d4b43du;
    y ^= y >> 4;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x55a98433u; else y ^= 0x1020b583u;
    y -= x >> 1;
    y *= 0x7b8d6301u;
    return y ^ (y >> 16);
}
unsigned f6849(unsigned x)
{
    unsigned y = x * 0x0f49678bu + 0xfe8951fbu;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x5a949219u; else y ^= 0xec55b471u;
    y -= x >> 3;
    y *= 0xfdde7257u;
    return y ^ (y >> 16);
}
unsigned f6850(unsigned x)
{
    unsigned y = x * 0x6c3f8c31u + 0x10e580a9u;
    y ^= y >> 10;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x8aa1762fu; else y ^= 0x4e5585cfu;
    y -= x >> 6;
    y *= 0x76493b5du;
    return y ^ (y >> 16);
}
unsigned f6851(unsigned x)
{
    unsigned y = x * 0x89961d07u + 0x4a665fc7u;
    y ^= y >> 10;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x79af99f5u; else y ^= 0x5765151du;
    y -= x >> 1;
    y *= 0xb3e70393u;
    return y ^ (y >> 16);
}
unsigned f6852(unsigned x)
{
    unsigned y = x * 0xa780338du + 0xcb92cad5u;
    y ^= y >> 8;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x5d0b72ebu; else y ^= 0x65df69dbu;
    y -= x >> 2;
    y *= 0xecc2fc79u;
    return y ^ (y >> 16);
}
unsigned f6853(unsigned x)
{
    unsigned y = x * 0x2eb37543u + 0x032f3953u;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x27c4e291u; else y ^= 0xb73c8789u;
    y -= x >> 4;
    y *= 0x1307a38fu;
    return y ^ (y >> 16);
}
unsigned f6854(unsigned x)
{
    unsigned y = x * 0x752a73a9u + 0xee409ec1u;
    y ^= y >> 8;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xec289667u; else y ^= 0x23ff4da7u;
    y -= x >> 6;
    y *= 0x93872255u;
    return y ^ (y >> 16);
}
unsigned f6855(unsigned x)
{
    unsigned y = x * 0xe96a0c3fu + 0xe7d64a9fu;
    y ^= y >> 4;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x16f467edu; else y ^= 0x8a4257b5u;
    y -= x >> 3;
    y *= 0xdff6ae4bu;
    return y ^ (y >> 16);
}
unsigned f6856(unsigned x)
{
    unsigned y = x * 0x33e1c885u + 0x7c52c86du;
    y ^= y >> 13;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xd99ebca3u; else y ^= 0x0d5bdd33u;
    y -= x >> 2;
    y *= 0xb5f4e8f1u;
    return y ^ (y >> 16);
}
unsigned f6857(unsigned x)
{
    unsigned y = x * 0xf6bf3dfbu + 0xbdabbfabu;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xbfc8e609u; else y ^= 0xd0d091a1u;
    y -= x >> 2;
    y *= 0xf8b33fc7u;
    return y ^ (y >> 16);
}
unsigned f6858(unsigned x)
{
    unsigned y = x * 0x934c6e21u + 0x4dd8d3d9u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x28b4819fu; else y ^= 0xb28d847fu;
    y -= x >> 7;
    y *= 0xddda4c4du;
    return y ^ (y >> 16);
}
unsigned f6859(unsigned x)
{
    unsigned y = x * 0xf0b12677u + 0x2a698477u;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xe053d8e5u; else y ^= 0xb421014du;
    y -= x >> 4;
    y *= 0x4f013403u;
    return y ^ (y >> 16);
}
unsigned f6860(unsigned x)
{
    unsigned y = x * 0x5aaf607du + 0x27fa0d05u;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x8c4d415bu; else y ^= 0xac6a6f8bu;
    y -= x >> 6;
    y *= 0x67d00869u;
    return y ^ (y >> 16);
}
unsigned f6861(unsigned x)
{
    unsigned y = x * 0x5fb2a1b3u + 0x6dff4503u;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xc0097c81u; else y ^= 0x72f932b9u;
    y -= x >> 3;
    y *= 0x15a526ffu;
    return y ^ (y >> 16);
}
unsigned f6862(unsigned x)
{
    unsigned y = x * 0xcc4a5b99u + 0x13217ff1u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x7fa517d7u; else y ^= 0x6c128a57u;
    y -= x >> 1;
    y *= 0xc0559945u;
    return y ^ (y >> 16);
}
unsigned f6863(unsigned x)
{
    unsigned y = x * 0xaee74bafu + 0xa81e6d4fu;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x745cccddu; else y ^= 0x201671e5u;
    y -= x >> 6;
    y *= 0xbc6074bbu;
    return y ^ (y >> 16);
}
unsigned f6864(unsigned x)
{
    unsigned y = x * 0x6173db75u + 0xfae9f89du;
    y ^= y >> 15;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x45cce113u; else y ^= 0xcabb80e3u;
    y -= x >> 3;
    y *= 0xc5ad3ae1u;
    return y ^ (y >> 16);
}
unsigned f6865(unsigned x)
{
    unsigned y = x * 0x1f1f806bu + 0x1586295bu;
    y ^= y >> 6;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x221b85f9u; else y ^= 0x7e59cad1u;
    y -= x >> 2;
    y *= 0x16ad3937u;
    return y ^ (y >> 16);
}
unsigned f6866(unsigned x)
{
    unsigned y = x * 0x5b751c11u + 0x63ca0309u;
    y ^= y >> 9;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xabe6390fu; else y ^= 0x053cbf2fu;
    y -= x >> 2;
    y *= 0x8a77e93du;
    return y ^ (y >> 16);
}
unsigned f6867(unsigned x)
{
    unsigned y = x * 0x14945be7u + 0x710f6527u;
    y ^= y >> 12;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xf78a23d5u; else y ^= 0x06b4097du;
    y -= x >> 2;
    y *= 0xc93a5073u;
    return y ^ (y >> 16);
}
unsigned f6868(unsigned x)
{
    unsigned y = x * 0x6526196du + 0xc27feb35u;
    y ^= y >> 15;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x2a1f7bcbu; else y ^= 0x8f5b713bu;
    y -= x >> 3;
    y *= 0x75116059u;
    return y ^ (y >> 16);
}
unsigned f6869(unsigned x)
{
    unsigned y = x * 0xdb63ba23u + 0x6478ccb3u;
    y ^= y >> 12;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x5b3fe271u; else y ^= 0xe3d1b9e9u;
    y -= x >> 1;
    y *= 0xda27566fu;
    return y ^ (y >> 16);
}
unsigned f6870(unsigned x)
{
    unsigned y = x * 0x41498f89u + 0xc13dbd21u;
    y ^= y >> 12;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xbf6fc547u; else y ^= 0xead68307u;
    y -= x >> 2;
    y *= 0x77ac1c35u;
    return y ^ (y >> 16);
}
unsigned f6871(unsigned x)
{
    unsigned y = x * 0xbecc371fu + 0xb4f2cbffu;
    y ^= y >> 10;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x8bc2bdcdu; else y ^= 0x6f872815u;
    y -= x >> 6;
    y *= 0x0000a72bu;
    return y ^ (y >> 16);
}
unsigned f6872(unsigned x)
{
    unsigned y = x * 0x41a8fa65u + 0x7e9544cdu;
    y ^= y >> 15;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xa412f183u; else y ^= 0x6e32a093u;
    y -= x >> 3;
    y *= 0xdd2d58d1u;
    return y ^ (y >> 16);
}
unsigned f6873(unsigned x)
{
    unsigned y = x * 0x0f292edbu + 0x976b8f0bu;
    y ^= y >> 15;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xabe371e9u; else y ^= 0x7dfc6001u;
    y -= x >> 4;
    y *= 0x0b7b5ea7u;
    return y ^ (y >> 16);
}
unsigned f6874(unsigned x)
{
    unsigned y = x * 0x02f09601u + 0x92240e39u;
    y ^= y >> 9;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xaec59c7fu; else y ^= 0xa74635dfu;
    y -= x >> 4;
    y *= 0xe6c9122du;
    return y ^ (y >> 16);
}
unsigned f6875(unsigned x)
{
    unsigned y = x * 0x72aebd57u + 0x589b01d7u;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xf7d97ac5u; else y ^= 0x82992dadu;
    y -= x >> 5;
    y *= 0x87f158e3u;
    return y ^ (y >> 16);
}
unsigned f6876(unsigned x)
{
    unsigned y = x * 0xa94b5e5du + 0x62ff6565u;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x08c1223bu; else y ^= 0xc5856eebu;
    y -= x >> 3;
    y *= 0x365e0449u;
    return y ^ (y >> 16);
}
unsigned f6877(unsigned x)
{
    unsigned y = x * 0x9ce5be93u + 0x44ced063u;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x9f1f1461u; else y ^= 0x5ab11d19u;
    y -= x >> 1;
    y *= 0x6e9d31dfu;
    return y ^ (y >> 16);
}
unsigned f6878(unsigned x)
{
    unsigned y = x * 0x99bf0f79u + 0x1be05651u;
    y ^= y >> 13;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x8c779eb7u; else y ^= 0x380e37b7u;
    y -= x >> 4;
    y *= 0xc191ab25u;
    return y ^ (y >> 16);
}
unsigned f6879(unsigned x)
{
    unsigned y = x * 0x48e7ce8fu + 0x7b7666afu;
    y ^= y >> 15;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x7f0d3abdu; else y ^= 0x49ef7a45u;
    y -= x >> 3;
    y *= 0x8896459bu;
    return y ^ (y >> 16);
}
unsigned f6880(unsigned x)
{
    unsigned y = x * 0x6c482555u + 0x490facfdu;
    y ^= y >> 4;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xeb0fedf3u; else y ^= 0x6b743c43u;
    y -= x >> 2;
    y *= 0xc9ac42c1u;
    return y ^ (y >> 16);
}
unsigned f6881(unsigned x)
{
    unsigned y = x * 0x125b494bu + 0x1a6ef0bbu;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xba37a9d9u; else y ^= 0x74835131u;
    y -= x >> 7;
    y *= 0xdb8cb017u;
    return y ^ (y >> 16);
}
unsigned f6882(unsigned x)
{
    unsigned y = x * 0x92b5dbf1u + 0xec11f569u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x74a1abefu; else y ^= 0x534ce88fu;
    y -= x >> 2;
    y *= 0x1434c71du;
    return y ^ (y >> 16);
}
unsigned f6883(unsigned x)
{
    unsigned y = x * 0x892f4ac7u + 0xed0f5a87u;
    y ^= y >> 8;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xe888ddb5u; else y ^= 0xe30b6dddu;
    y -= x >> 5;
    y *= 0x3d454d53u;
    return y ^ (y >> 16);
}
unsigned f6884(unsigned x)
{
    unsigned y = x * 0xf0462f4du + 0x91137b95u;
    y ^= y >> 11;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x1f3134abu; else y ^= 0x2b7b689bu;
    y -= x >> 2;
    y *= 0x604cf439u;
    return y ^ (y >> 16);
}
unsigned f6885(unsigned x)
{
    unsigned y = x * 0x9c17af03u + 0x8af45013u;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x5c1e1251u; else y ^= 0xdc425c49u;
    y -= x >> 2;
    y *= 0xe9d5b94fu;
    return y ^ (y >> 16);
}
unsigned f6886(unsigned x)
{
    unsigned y = x * 0x5e01db69u + 0xb2144b81u;
    y ^= y >> 15;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x286ba427u; else y ^= 0x9d3ca867u;
    y -= x >> 5;
    y *= 0xd4cd4615u;
    return y ^ (y >> 16);
}
unsigned f6887(unsigned x)
{
    unsigned y = x * 0x35c911ffu + 0x928c3d5fu;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xb6e343adu; else y ^= 0x206a6875u;
    y -= x >> 4;
    y *= 0xb8a0500bu;
    return y ^ (y >> 16);
}
unsigned f6888(unsigned x)
{
    unsigned y = x * 0xd7d85c45u + 0x73d4312du;
    y ^= y >> 11;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x6e22d663u; else y ^= 0x33f353f3u;
    y -= x >> 4;
    y *= 0xe320f8b1u;
    return y ^ (y >> 16);
}
unsigned f6889(unsigned x)
{
    unsigned y = x * 0xa8f4cfbbu + 0x6b634e6bu;
    y ^= y >> 8;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xccef2dc9u; else y ^= 0x52799e61u;
    y -= x >> 2;
    y *= 0x4c102d87u;
    return y ^ (y >> 16);
}
unsigned f6890(unsigned x)
{
    unsigned y = x * 0xce7bede1u + 0x887eb899u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x5989675fu; else y ^= 0xcdb3d73fu;
    y -= x >> 6;
    y *= 0xdae2080du;
    return y ^ (y >> 16);
}
unsigned f6891(unsigned x)
{
    unsigned y = x * 0x47050437u + 0xbc2f6f37u;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x8f9f4ca5u; else y ^= 0x9b05ca0du;
    y -= x >> 4;
    y *= 0x58152dc3u;
    return y ^ (y >> 16);
}
unsigned f6892(unsigned x)
{
    unsigned y = x * 0xd9fd8c3du + 0xc4172dc5u;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xf92eb31bu; else y ^= 0x73905e4bu;
    y -= x >> 5;
    y *= 0x2a353029u;
    return y ^ (y >> 16);
}
unsigned f6893(unsigned x)
{
    unsigned y = x * 0x3d988b73u + 0x809c4bc3u;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x7d73dc41u; else y ^= 0x50f07779u;
    y -= x >> 5;
    y *= 0xdb5fecbfu;
    return y ^ (y >> 16);
}
unsigned f6894(unsigned x)
{
    unsigned y = x * 0xc928f359u + 0xaea49cb1u;
    y ^= y >> 11;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xa5bad597u; else y ^= 0xc5a4d517u;
    y -= x >> 4;
    y *= 0x06e5ed05u;
    return y ^ (y >> 16);
}
unsigned f6895(unsigned x)
{
    unsigned y = x * 0x96bf016fu + 0x6ad7500fu;
    y ^= y >> 15;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xd2abd89du; else y ^= 0x33d2f2a5u;
    y -= x >> 6;
    y *= 0xe75dc67bu;
    return y ^ (y >> 16);
}
unsigned f6896(unsigned x)
{
    unsigned y = x * 0xc9a09f35u + 0x201dd15du;
    y ^= y >> 8;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x4d6aaad3u; else y ^= 0xe6e2e7a3u;
    y -= x >> 2;
    y *= 0xfc427aa1u;
    return y ^ (y >> 16);
}
unsigned f6897(unsigned x)
{
    unsigned y = x * 0xf7f4c22bu + 0xfcdba81bu;
    y ^= y >> 13;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x76a0fdb9u; else y ^= 0x842a4791u;
    y -= x >> 6;
    y *= 0x52f4d6f7u;
    return y ^ (y >> 16);
}
unsigned f6898(unsigned x)
{
    unsigned y = x * 0x24b9cbd1u + 0xb21557c9u;
    y ^= y >> 9;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x424bcecfu; else y ^= 0x949e01efu;
    y -= x >> 2;
    y *= 0x99b7d4fdu;
    return y ^ (y >> 16);
}
unsigned f6899(unsigned x)
{
    unsigned y = x * 0x7bdee9a7u + 0x857e3fe7u;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x61e3c795u; else y ^= 0x0543423du;
    y -= x >> 2;
    y *= 0x73fffa33u;
    return y ^ (y >> 16);
}
unsigned f6900(unsigned x)
{
    unsigned y = x * 0xcd18752du + 0x93257bf5u;
    y ^= y >> 9;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x27389d8bu; else y ^= 0xd5d74ffbu;
    y -= x >> 3;
    y *= 0x3e2db819u;
    return y ^ (y >> 16);
}
unsigned f6901(unsigned x)
{
    unsigned y = x * 0xc2c753e3u + 0xed39c373u;
    y ^= y >> 4;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xf9177231u; else y ^= 0xb4e66ea9u;
    y -= x >> 7;
    y *= 0xbb8acc2fu;
    return y ^ (y >> 16);
}
unsigned f6902(unsigned x)
{
    unsigned y = x * 0xb90b5749u + 0x081c49e1u;
    y ^= y >> 15;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x57943307u; else y ^= 0x6e49bdc7u;
    y -= x >> 6;
    y *= 0xbc229ff5u;
    return y ^ (y >> 16);
}
unsigned f6903(unsigned x)
{
    unsigned y = x * 0x15d89cdfu + 0xfeba9ebfu;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x988df98du; else y ^= 0xc4c418d5u;
    y -= x >> 7;
    y *= 0xd0cda8ebu;
    return y ^ (y >> 16);
}
unsigned f6904(unsigned x)
{
    unsigned y = x * 0xc5a7ee25u + 0xa6e78d8du;
    y ^= y >> 15;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xe5c66b43u; else y ^= 0x0135f753u;
    y -= x >> 1;
    y *= 0x5287c891u;
    return y ^ (y >> 16);
}
unsigned f6905(unsigned x)
{
    unsigned y = x * 0x391a209bu + 0x972afdcbu;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x4ca419a9u; else y ^= 0x21a04cc1u;
    y -= x >> 4;
    y *= 0x86e9ac67u;
    return y ^ (y >> 16);
}
unsigned f6906(unsigned x)
{
    unsigned y = x * 0x9ea675c1u + 0x1740d2f9u;
    y ^= y >> 15;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x0c77e23fu; else y ^= 0x8fee689fu;
    y -= x >> 2;
    y *= 0x365d2dedu;
    return y ^ (y >> 16);
}
unsigned f6907(unsigned x)
{
    unsigned y = x * 0x482bfb17u + 0xea3ecc97u;
    y ^= y >> 13;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x72dd4e85u; else y ^= 0x943ed66du;
    y -= x >> 5;
    y *= 0xc964b2a3u;
    return y ^ (y >> 16);
}
unsigned f6908(unsigned x)
{
    unsigned y = x * 0xe6fdea1du + 0xe5196625u;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xae8df3fbu; else y ^= 0xc0233dabu;
    y -= x >> 3;
    y *= 0xa90d8c09u;
    return y ^ (y >> 16);
}
unsigned f6909(unsigned x)
{
    unsigned y = x * 0xb9c30853u + 0xc5ffb723u;
    y ^= y >> 3;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xbfbfd421u; else y ^= 0x480f41d9u;
    y -= x >> 4;
    y *= 0x5b65579fu;
    return y ^ (y >> 16);
}
unsigned f6910(unsigned x)
{
    unsigned y = x * 0x9e400739u + 0xb0c65311u;
    y ^= y >> 10;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x41e6bc77u; else y ^= 0x15ee6277u;
    y -= x >> 3;
    y *= 0x578a5ee5u;
    return y ^ (y >> 16);
}
unsigned f6911(unsigned x)
{
    unsigned y = x * 0x65e4e44fu + 0x8259296fu;
    y ^= y >> 3;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xe570a67du; else y ^= 0x4398db05u;
    y -= x >> 6;
    y *= 0x05aef75bu;
    return y ^ (y >> 16);
}
unsigned f6912(unsigned x)
{
    unsigned y = x * 0x7eb54915u + 0xc8ec65bdu;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x40d517b3u; else y ^= 0x0d9f8303u;
    y -= x >> 4;
    y *= 0x7e27e281u;
    return y ^ (y >> 16);
}
unsigned f6913(unsigned x)
{
    unsigned y = x * 0x2ae3eb0bu + 0x08644f7bu;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xd70f8199u; else y ^= 0x1ea6adf1u;
    y -= x >> 2;
    y *= 0x8f5dadd7u;
    return y ^ (y >> 16);
}
unsigned f6914(unsigned x)
{
    unsigned y = x * 0xd038ebb1u + 0xfa2c2a29u;
    y ^= y >> 8;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xfe5ca1afu; else y ^= 0xc1480b4fu;
    y -= x >> 5;
    y *= 0x0d3912ddu;
    return y ^ (y >> 16);
}
unsigned f6915(unsigned x)
{
    unsigned y = x * 0x8d1b3887u + 0x1d741547u;
    y ^= y >> 8;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x64d2e175u; else y ^= 0x0233869du;
    y -= x >> 7;
    y *= 0x9d625713u;
    return y ^ (y >> 16);
}
unsigned f6916(unsigned x)
{
    unsigned y = x * 0xebd4eb0du + 0x208dec55u;
    y ^= y >> 14;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x792db66bu; else y ^= 0x8607275bu;
    y -= x >> 4;
    y *= 0xca6babf9u;
    return y ^ (y >> 16);
}
unsigned f6917(unsigned x)
{
    unsigned y = x * 0x6d6aa8c3u + 0xdde126d3u;
    y ^= y >> 6;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xace40211u; else y ^= 0xbe15f109u;
    y -= x >> 4;
    y *= 0x54be8f0fu;
    return y ^ (y >> 16);
}
unsigned f6918(unsigned x)
{
    unsigned y = x * 0x6c1e0329u + 0xc6adb841u;
    y ^= y >> 13;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x896171e7u; else y ^= 0xad15c327u;
    y -= x >> 7;
    y *= 0x2ae429d5u;
    return y ^ (y >> 16);
}
unsigned f6919(unsigned x)
{
    unsigned y = x * 0xb272d7bfu + 0x1395f01fu;
    y ^= y >> 6;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x9cfadf6du; else y ^= 0x806c3935u;
    y -= x >> 1;
    y *= 0x5b80b1cbu;
    return y ^ (y >> 16);
}
unsigned f6920(unsigned x)
{
    unsigned y = x * 0xc64fb005u + 0xdea759edu;
    y ^= y >> 15;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x84f5b023u; else y ^= 0x54928ab3u;
    y -= x >> 1;
    y *= 0x6219c871u;
    return y ^ (y >> 16);
}
unsigned f6921(unsigned x)
{
    unsigned y = x * 0x8091217bu + 0xd45a9d2bu;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x80ba3589u; else y ^= 0x7ac86b21u;
    y -= x >> 5;
    y *= 0x947fdb47u;
    return y ^ (y >> 16);
}
unsigned f6922(unsigned x)
{
    unsigned y = x * 0xc8282da1u + 0x60c25d59u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x37090d1fu; else y ^= 0xf40de9ffu;
    y -= x >> 6;
    y *= 0xe17283cdu;
    return y ^ (y >> 16);
}
unsigned f6923(unsigned x)
{
    unsigned y = x * 0x5c9ba1f7u + 0x93e119f7u;
    y ^= y >> 7;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x58cb8065u; else y ^= 0x811c52cdu;
    y -= x >> 7;
    y *= 0xb1d7e783u;
    return y ^ (y >> 16);
}
unsigned f6924(unsigned x)
{
    unsigned y = x * 0x368477fdu + 0x5bde0e85u;
    y ^= y >> 12;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xc5d6e4dbu; else y ^= 0x10d60d0bu;
    y -= x >> 7;
    y *= 0x449f17e9u;
    return y ^ (y >> 16);
}
unsigned f6925(unsigned x)
{
    unsigned y = x * 0x555d3533u + 0x95911283u;
    y ^= y >> 5;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x76bafc01u; else y ^= 0x6e657c39u;
    y -= x >> 6;
    y *= 0x7a25727fu;
    return y ^ (y >> 16);
}
unsigned f6926(unsigned x)
{
    unsigned y = x * 0x88bc4b19u + 0xc39d7971u;
    y ^= y >> 15;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xe3735357u; else y ^= 0x4602dfd7u;
    y -= x >> 4;
    y *= 0x66b700c5u;
    return y ^ (y >> 16);
}
unsigned f6927(unsigned x)
{
    unsigned y = x * 0x0fd1772fu + 0x6a13f2cfu;
    y ^= y >> 14;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x9993a45du; else y ^= 0xdb193365u;
    y -= x >> 4;
    y *= 0x5c81d83bu;
    return y ^ (y >> 16);
}
unsigned f6928(unsigned x)
{
    unsigned y = x * 0x7cbe22f5u + 0x08536a1du;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x65473493u; else y ^= 0x8c420e63u;
    y -= x >> 4;
    y *= 0x1c147a61u;
    return y ^ (y >> 16);
}
unsigned f6929(unsigned x)
{
    unsigned y = x * 0x5220c3ebu + 0xe4a0e6dbu;
    y ^= y >> 3;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x873b3579u; else y ^= 0x71508451u;
    y -= x >> 1;
    y *= 0xaf3f34b7u;
    return y ^ (y >> 16);
}
unsigned f6930(unsigned x)
{
    unsigned y = x * 0xffeb3b91u + 0x44ae6c89u;
    y ^= y >> 10;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x1e4c248fu; else y ^= 0x6d6304afu;
    y -= x >> 4;
    y *= 0xccf080bdu;
    return y ^ (y >> 16);
}
unsigned f6931(unsigned x)
{
    unsigned y = x * 0x695c3767u + 0xb408daa7u;
    y ^= y >> 9;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xde8e2b55u; else y ^= 0xeab43afdu;
    y -= x >> 3;
    y *= 0xb56463f3u;
    return y ^ (y >> 16);
}
unsigned f6932(unsigned x)
{
    unsigned y = x * 0xa8b390edu + 0x8d24ccb5u;
    y ^= y >> 11;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x98087f4bu; else y ^= 0x8fa2eebbu;
    y -= x >> 1;
    y *= 0xecbecfd9u;
    return y ^ (y >> 16);
}
unsigned f6933(unsigned x)
{
    unsigned y = x * 0x85f9ada3u + 0x8b827a33u;
    y ^= y >> 10;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x9e3bc1f1u; else y ^= 0x8428e369u;
    y -= x >> 2;
    y *= 0x46e901efu;
    return y ^ (y >> 16);
}
unsigned f6934(unsigned x)
{
    unsigned y = x * 0xbcf1df09u + 0xad2096a1u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x064b60c7u; else y ^= 0xc4b8b887u;
    y -= x >> 2;
    y *= 0x0a49e3b5u;
    return y ^ (y >> 16);
}
unsigned f6935(unsigned x)
{
    unsigned y = x * 0xeb0fc29fu + 0x8736317fu;
    y ^= y >> 13;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x9c61f54du; else y ^= 0x733ac995u;
    y -= x >> 3;
    y *= 0xb7b16aabu;
    return y ^ (y >> 16);
}
unsigned f6936(unsigned x)
{
    unsigned y = x * 0x8107a1e5u + 0x5deb964du;
    y ^= y >> 15;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x91a8a503u; else y ^= 0x88a10e13u;
    y -= x >> 1;
    y *= 0xf48ef851u;
    return y ^ (y >> 16);
}
unsigned f6937(unsigned x)
{
    unsigned y = x * 0x8c51d25bu + 0x388a2c8bu;
    y ^= y >> 13;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xeae98169u; else y ^= 0xa949f981u;
    y -= x >> 1;
    y *= 0x594aba27u;
    return y ^ (y >> 16);
}
unsigned f6938(unsigned x)
{
    unsigned y = x * 0x4bb91581u + 0xc35b57b9u;
    y ^= y >> 14;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xd4b4e7ffu; else y ^= 0x9c2a5b5fu;
    y -= x >> 1;
    y *= 0x305a09adu;
    return y ^ (y >> 16);
}
unsigned f6939(unsigned x)
{
    unsigned y = x * 0x76cbf8d7u + 0x862e5757u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xe4a1e245u; else y ^= 0xf0763f2du;
    y -= x >> 4;
    y *= 0xb366cc63u;
    return y ^ (y >> 16);
}
unsigned f6940(unsigned x)
{
    unsigned y = x * 0x9ac935ddu + 0xba3d26e5u;
    y ^= y >> 15;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x280185bbu; else y ^= 0x2740cc6bu;
    y -= x >> 7;
    y *= 0xbaa1d3c9u;
    return y ^ (y >> 16);
}
unsigned f6941(unsigned x)
{
    unsigned y = x * 0x205f1213u + 0x4be85de3u;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x5f1d53e1u; else y ^= 0x2e4b2699u;
    y -= x >> 4;
    y *= 0x4f183d5fu;
    return y ^ (y >> 16);
}
unsigned f6942(unsigned x)
{
    unsigned y = x * 0x2455bef9u + 0x44820fd1u;
    y ^= y >> 12;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x18d89a37u; else y ^= 0x8efa4d37u;
    y -= x >> 6;
    y *= 0xd3a3d2a5u;
    return y ^ (y >> 16);
}
unsigned f6943(unsigned x)
{
    unsigned y = x * 0x79fcba0fu + 0x661fac2fu;
    y ^= y >> 6;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x3d4cd23du; else y ^= 0x582bfbc5u;
    y -= x >> 2;
    y *= 0xb0ce691bu;
    return y ^ (y >> 16);
}
unsigned f6944(unsigned x)
{
    unsigned y = x * 0xa0f32cd5u + 0x1f2ade7du;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x26b90173u; else y ^= 0xeb6289c3u;
    y -= x >> 7;
    y *= 0x4ec04241u;
    return y ^ (y >> 16);
}
unsigned f6945(unsigned x)
{
    unsigned y = x * 0x60a34ccbu + 0x95296e3bu;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x5edc1959u; else y ^= 0x657fcab1u;
    y -= x >> 4;
    y *= 0xdd116b97u;
    return y ^ (y >> 16);
}
unsigned f6946(unsigned x)
{
    unsigned y = x * 0xca88bb71u + 0x4df41ee9u;
    y ^= y >> 6;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xa392576fu; else y ^= 0xc906ee0fu;
    y -= x >> 6;
    y *= 0xa3161e9du;
    return y ^ (y >> 16);
}
unsigned f6947(unsigned x)
{
    unsigned y = x * 0xc919e647u + 0x64549007u;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xa84da535u; else y ^= 0x4b9d5f5du;
    y -= x >> 2;
    y *= 0x83fe20d3u;
    return y ^ (y >> 16);
}
unsigned f6948(unsigned x)
{
    unsigned y = x * 0xcbec66cdu + 0x28c21d15u;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x52c0f82bu; else y ^= 0xa242a61bu;
    y -= x >> 4;
    y *= 0xb8df23b9u;
    return y ^ (y >> 16);
}
unsigned f6949(unsigned x)
{
    unsigned y = x * 0xc26c6283u + 0x00b5bd93u;
    y ^= y >> 12;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x9fd6b1d1u; else y ^= 0xcf7745c9u;
    y -= x >> 1;
    y *= 0xaf8224cfu;
    return y ^ (y >> 16);
}
unsigned f6950(unsigned x)
{
    unsigned y = x * 0x1d3eeae9u + 0x36cce501u;
    y ^= y >> 4;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x22c9ffa7u; else y ^= 0x3c4a9de7u;
    y -= x >> 4;
    y *= 0x2f8bcd95u;
    return y ^ (y >> 16);
}
unsigned f6951(unsigned x)
{
    unsigned y = x * 0x2b275d7fu + 0xabb362dfu;
    y ^= y >> 4;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xdafb3b2du; else y ^= 0xb907c9f5u;
    y -= x >> 1;
    y *= 0x9057d38bu;
    return y ^ (y >> 16);
}
unsigned f6952(unsigned x)
{
    unsigned y = x * 0x8907c3c5u + 0xe38c42adu;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x1dd749e3u; else y ^= 0xd3f98173u;
    y -= x >> 7;
    y *= 0x989f5831u;
    return y ^ (y >> 16);
}
unsigned f6953(unsigned x)
{
    unsigned y = x * 0xb554333bu + 0x3551abebu;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x38e9fd49u; else y ^= 0xb47cf7e1u;
    y -= x >> 2;
    y *= 0xc5c24907u;
    return y ^ (y >> 16);
}
unsigned f6954(unsigned x)
{
    unsigned y = x * 0xd6112d61u + 0xd963c219u;
    y ^= y >> 12;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x6cf372dfu; else y ^= 0xc65bbcbfu;
    y -= x >> 3;
    y *= 0xe34bbf8du;
    return y ^ (y >> 16);
}
unsigned f6955(unsigned x)
{
    unsigned y = x * 0x9534ffb7u + 0xaa3e84b7u;
    y ^= y >> 6;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xa5987425u; else y ^= 0xed249b8du;
    y -= x >> 1;
    y *= 0x3c096143u;
    return y ^ (y >> 16);
}
unsigned f6956(unsigned x)
{
    unsigned y = x * 0x520423bdu + 0x8e0eaf45u;
    y ^= y >> 3;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x0a05d69bu; else y ^= 0x20fb7bcbu;
    y -= x >> 5;
    y *= 0xf4cdbfa9u;
    return y ^ (y >> 16);
}
unsigned f6957(unsigned x)
{
    unsigned y = x * 0xf6c09ef3u + 0x219d9943u;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xe19edbc1u; else y ^= 0x2e1840f9u;
    y -= x >> 3;
    y *= 0x7db5b83fu;
    return y ^ (y >> 16);
}
unsigned f6958(unsigned x)
{
    unsigned y = x * 0x38c462d9u + 0x4ccc1631u;
    y ^= y >> 7;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x7c8e9117u; else y ^= 0x45ecaa97u;
    y -= x >> 5;
    y *= 0x2988d485u;
    return y ^ (y >> 16);
}
unsigned f6959(unsigned x)
{
    unsigned y = x * 0x15deacefu + 0x5694558fu;
    y ^= y >> 8;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x8ad4301du; else y ^= 0x14a93425u;
    y -= x >> 3;
    y *= 0x138ca9fbu;
    return y ^ (y >> 16);
}
unsigned f6960(unsigned x)
{
    unsigned y = x * 0xb48c66b5u + 0xca4ac2ddu;
    y ^= y >> 12;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xbd227e53u; else y ^= 0x8f98f523u;
    y -= x >> 5;
    y *= 0x3ae33a21u;
    return y ^ (y >> 16);
}
unsigned f6961(unsigned x)
{
    unsigned y = x * 0x956385abu + 0x7995e59bu;
    y ^= y >> 12;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x61aa2d39u; else y ^= 0xa08c8111u;
    y -= x >> 5;
    y *= 0x4f4c5277u;
    return y ^ (y >> 16);
}
unsigned f6962(unsigned x)
{
    unsigned y = x * 0xf2c96b51u + 0x0e554149u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x1ba73a4fu; else y ^= 0xa04bc76fu;
    y -= x >> 4;
    y *= 0xc5e1ec7du;
    return y ^ (y >> 16);
}
unsigned f6963(unsigned x)
{
    unsigned y = x * 0x70cc4527u + 0x656f3567u;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x87494f15u; else y ^= 0x2dc6f3bdu;
    y -= x >> 3;
    y *= 0x9d278db3u;
    return y ^ (y >> 16);
}
unsigned f6964(unsigned x)
{
    unsigned y = x * 0x89b76cadu + 0x3f3ddd75u;
    y ^= y >> 3;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xc44f210bu; else y ^= 0xc97e4d7bu;
    y -= x >> 4;
    y *= 0x6e84a799u;
    return y ^ (y >> 16);
}
unsigned f6965(unsigned x)
{
    unsigned y = x * 0xa4bac763u + 0x2412f0f3u;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x306cd1b1u; else y ^= 0xa4591829u;
    y -= x >> 7;
    y *= 0x3801f7afu;
    return y ^ (y >> 16);
}
unsigned f6966(unsigned x)
{
    unsigned y = x * 0x2abd26c9u + 0x9b0aa361u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x3f554e87u; else y ^= 0xb6e37347u;
    y -= x >> 1;
    y *= 0x5be1e775u;
    return y ^ (y >> 16);
}
unsigned f6967(unsigned x)
{
    unsigned y = x * 0x6a31a85fu + 0x6f25843fu;
    y ^= y >> 11;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x08feb10du; else y ^= 0x69ab3a55u;
    y -= x >> 2;
    y *= 0xdc6bec6bu;
    return y ^ (y >> 16);
}
unsigned f6968(unsigned x)
{
    unsigned y = x * 0x5d8815a5u + 0xaa615f0du;
    y ^= y >> 15;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x07799ec3u; else y ^= 0x4933e4d3u;
    y -= x >> 1;
    y *= 0x8902e811u;
    return y ^ (y >> 16);
}
unsigned f6969(unsigned x)
{
    unsigned y = x * 0xa090441bu + 0x98491b4bu;
    y ^= y >> 11;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x4473a929u; else y ^= 0x5fb96641u;
    y -= x >> 5;
    y *= 0xd65e87e7u;
    return y ^ (y >> 16);
}
unsigned f6970(unsigned x)
{
    unsigned y = x * 0xbfe87541u + 0x79339c79u;
    y ^= y >> 15;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x133cadbfu; else y ^= 0x4cba0e1fu;
    y -= x >> 7;
    y *= 0x267fa56du;
    return y ^ (y >> 16);
}
unsigned f6971(unsigned x)
{
    unsigned y = x * 0xc24eb697u + 0x0529a217u;
    y ^= y >> 8;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x16e73605u; else y ^= 0xfdff67edu;
    y -= x >> 5;
    y *= 0x85b7a623u;
    return y ^ (y >> 16);
}
unsigned f6972(unsigned x)
{
    unsigned y = x * 0x066d419du + 0x612aa7a5u;
    y ^= y >> 11;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xecdbd77bu; else y ^= 0x779e1b2bu;
    y -= x >> 3;
    y *= 0x08dadb89u;
    return y ^ (y >> 16);
}
unsigned f6973(unsigned x)
{
    unsigned y = x * 0x8079dbd3u + 0x2b48c4a3u;
    y ^= y >> 11;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x12f793a1u; else y ^= 0x5024cb59u;
    y -= x >> 5;
    y *= 0x3575e31fu;
    return y ^ (y >> 16);
}
unsigned f6974(unsigned x)
{
    unsigned y = x * 0xb9c036b9u + 0xb1d38c91u;
    y ^= y >> 13;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xb50d37f7u; else y ^= 0xdbf1f7f7u;
    y -= x >> 1;
    y *= 0xdf9e0665u;
    return y ^ (y >> 16);
}
unsigned f6975(unsigned x)
{
    unsigned y = x * 0xe0ef4fcfu + 0xb789eeefu;
    y ^= y >> 10;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xa861bdfdu; else y ^= 0x6668dc85u;
    y -= x >> 2;
    y *= 0xe1b49adbu;
    return y ^ (y >> 16);
}
unsigned f6976(unsigned x)
{
    unsigned y = x * 0x6cc1d095u + 0x428b173du;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x2c7bab33u; else y ^= 0xb97d5083u;
    y -= x >> 2;
    y *= 0xb1356201u;
    return y ^ (y >> 16);
}
unsigned f6977(unsigned x)
{
    unsigned y = x * 0x7b596e8bu + 0x4d7e4cfbu;
    y ^= y >> 7;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xbf5d7119u; else y ^= 0x83cea771u;
    y -= x >> 5;
    y *= 0x4867e957u;
    return y ^ (y >> 16);
}
unsigned f6978(unsigned x)
{
    unsigned y = x * 0xe7654b31u + 0xba29d3a9u;
    y ^= y >> 4;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xa002cd2fu; else y ^= 0x5b4990cfu;
    y -= x >> 2;
    y *= 0xd78bea5du;
    return y ^ (y >> 16);
}
unsigned f6979(unsigned x)
{
    unsigned y = x * 0x30eb5407u + 0x0a70cac7u;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x2cb928f5u; else y ^= 0x1608f81du;
    y -= x >> 6;
    y *= 0x60d8aa93u;
    return y ^ (y >> 16);
}
unsigned f6980(unsigned x)
{
    unsigned y = x * 0x824ca28du + 0x18700dd5u;
    y ^= y >> 14;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x53aaf9ebu; else y ^= 0x6cede4dbu;
    y -= x >> 4;
    y *= 0x79675b79u;
    return y ^ (y >> 16);
}
unsigned f6981(unsigned x)
{
    unsigned y = x * 0x7adcdc43u + 0xb8321453u;
    y ^= y >> 10;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x7ab62191u; else y ^= 0x43265a89u;
    y -= x >> 1;
    y *= 0x15e07a8fu;
    return y ^ (y >> 16);
}
unsigned f6982(unsigned x)
{
    unsigned y = x * 0xaf2492a9u + 0xcd31d1c1u;
    y ^= y >> 14;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xc8654d67u; else y ^= 0xf39b38a7u;
    y -= x >> 3;
    y *= 0x3c843155u;
    return y ^ (y >> 16);
}
unsigned f6983(unsigned x)
{
    unsigned y = x * 0x2ba6a33fu + 0x5ba4959fu;
    y ^= y >> 11;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x42a456edu; else y ^= 0x98fd1ab5u;
    y -= x >> 4;
    y *= 0xdee5b54bu;
    return y ^ (y >> 16);
}
unsigned f6984(unsigned x)
{
    unsigned y = x * 0x69c09785u + 0x6942eb6du;
    y ^= y >> 15;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0xf887a3a3u; else y ^= 0xd6e83833u;
    y -= x >> 4;
    y *= 0xac71a7f1u;
    return y ^ (y >> 16);
}
unsigned f6985(unsigned x)
{
    unsigned y = x * 0x3efe04fbu + 0x8b087aabu;
    y ^= y >> 10;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x133e8509u; else y ^= 0x2a5744a1u;
    y -= x >> 7;
    y *= 0x939776c7u;
    return y ^ (y >> 16);
}
unsigned f6986(unsigned x)
{
    unsigned y = x * 0x0df6ed21u + 0xb522e6d9u;
    y ^= y >> 14;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x6708989fu; else y ^= 0xa55d4f7fu;
    y -= x >> 2;
    y *= 0x922dbb4du;
    return y ^ (y >> 16);
}
unsigned f6987(unsigned x)
{
    unsigned y = x * 0x14911d77u + 0xb807af77u;
    y ^= y >> 8;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x9fc627e5u; else y ^= 0x25dea44du;
    y -= x >> 4;
    y *= 0x96699b03u;
    return y ^ (y >> 16);
}
unsigned f6988(unsigned x)
{
    unsigned y = x * 0xce3c8f7du + 0xb9691005u;
    y ^= y >> 15;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x9d7b885bu; else y ^= 0x00c0aa8bu;
    y -= x >> 5;
    y *= 0x38812769u;
    return y ^ (y >> 16);
}
unsigned f6989(unsigned x)
{
    unsigned y = x * 0x3182c8b3u + 0x5981e003u;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xb3df7b81u; else y ^= 0xb2c8c5b9u;
    y -= x >> 3;
    y *= 0x31d0bdffu;
    return y ^ (y >> 16);
}
unsigned f6990(unsigned x)
{
    unsigned y = x * 0xc7013a99u + 0x04f072f1u;
    y ^= y >> 10;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x74cc8ed7u; else y ^= 0xde223557u;
    y -= x >> 4;
    y *= 0x591b6845u;
    return y ^ (y >> 16);
}
unsigned f6991(unsigned x)
{
    unsigned y = x * 0x64a6a2afu + 0xa118784fu;
    y ^= y >> 12;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x282d7bddu; else y ^= 0x9f42f4e5u;
    y -= x >> 1;
    y *= 0xc43e3bbbu;
    return y ^ (y >> 16);
}
unsigned f6992(unsigned x)
{
    unsigned y = x * 0x6acb6a75u + 0x3cc3db9du;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x44bc8813u; else y ^= 0x85a79be3u;
    y -= x >> 2;
    y *= 0x2e6eb9e1u;
    return y ^ (y >> 16);
}
unsigned f6993(unsigned x)
{
    unsigned y = x * 0xe97d076bu + 0x287aa45bu;
    y ^= y >> 8;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xd3ade4f9u; else y ^= 0x2c9e3dd1u;
    y -= x >> 3;
    y *= 0x16dc3037u;
    return y ^ (y >> 16);
}
unsigned f6994(unsigned x)
{
    unsigned y = x * 0xc3145b11u + 0xc1c9d609u;
    y ^= y >> 12;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xd61d100fu; else y ^= 0xfe184a2fu;
    y -= x >> 7;
    y *= 0xe64c183du;
    return y ^ (y >> 16);
}
unsigned f6995(unsigned x)
{
    unsigned y = x * 0xe5ef12e7u + 0xc2715027u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x35d532d5u; else y ^= 0x053b6c7du;
    y -= x >> 4;
    y *= 0xfb097773u;
    return y ^ (y >> 16);
}
unsigned f6996(unsigned x)
{
    unsigned y = x * 0xc1e4086du + 0xf830ae35u;
    y ^= y >> 11;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xb3cc82cbu; else y ^= 0x50296c3bu;
    y -= x >> 6;
    y *= 0x713f3f59u;
    return y ^ (y >> 16);
}
unsigned f6997(unsigned x)
{
    unsigned y = x * 0x5ecaa123u + 0x5bab27b3u;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x556aa171u; else y ^= 0x28370ce9u;
    y -= x >> 7;
    y *= 0x0a95ad6fu;
    return y ^ (y >> 16);
}
unsigned f6998(unsigned x)
{
    unsigned y = x * 0xa02d2e89u + 0x7c9a7021u;
    y ^= y >> 12;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x3671fc47u; else y ^= 0xcd89ee07u;
    y -= x >> 5;
    y *= 0x6aaaab35u;
    return y ^ (y >> 16);
}
unsigned f6999(unsigned x)
{
    unsigned y = x * 0x7efe4e1fu + 0x974896ffu;
    y ^= y >> 7;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x10242ccdu; else y ^= 0x56d56b15u;
    y -= x >> 2;
    y *= 0x26bd2e2bu;
    return y ^ (y >> 16);
}
