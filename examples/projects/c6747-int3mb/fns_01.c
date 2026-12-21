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
unsigned f500(unsigned x)
{
    unsigned y = x * 0x2e6dc72du + 0x6f7565f5u;
    y ^= y >> 7;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x4a8b3f8bu; else y ^= 0x596249fbu;
    y -= x >> 7;
    y *= 0xf4862a19u;
    return y ^ (y >> 16);
}
unsigned f501(unsigned x)
{
    unsigned y = x * 0x258c35e3u + 0xc3e9fd73u;
    y ^= y >> 12;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xefcc2431u; else y ^= 0x7a1238a9u;
    y -= x >> 1;
    y *= 0x42bbce2fu;
    return y ^ (y >> 16);
}
unsigned f502(unsigned x)
{
    unsigned y = x * 0x97644949u + 0xf9b753e1u;
    y ^= y >> 8;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x2fa37507u; else y ^= 0x1ee4d7c7u;
    y -= x >> 1;
    y *= 0x4c18b1f5u;
    return y ^ (y >> 16);
}
unsigned f503(unsigned x)
{
    unsigned y = x * 0x344e1edfu + 0x505ef8bfu;
    y ^= y >> 12;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x0af44b8du; else y ^= 0x135102d5u;
    y -= x >> 6;
    y *= 0x2e194aebu;
    return y ^ (y >> 16);
}
unsigned f504(unsigned x)
{
    unsigned y = x * 0x70468025u + 0x88e7b78du;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xa8a44d43u; else y ^= 0x608b3153u;
    y -= x >> 1;
    y *= 0xbd7d7a91u;
    return y ^ (y >> 16);
}
unsigned f505(unsigned x)
{
    unsigned y = x * 0xb992429bu + 0x30ad77cbu;
    y ^= y >> 3;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xc65e0ba9u; else y ^= 0xc98856c1u;
    y -= x >> 6;
    y *= 0x73c1ee67u;
    return y ^ (y >> 16);
}
unsigned f506(unsigned x)
{
    unsigned y = x * 0x336ca7c1u + 0x7ee01cf9u;
    y ^= y >> 11;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xefd6643fu; else y ^= 0xb6c7c29fu;
    y -= x >> 3;
    y *= 0x96547fedu;
    return y ^ (y >> 16);
}
unsigned f507(unsigned x)
{
    unsigned y = x * 0x2498bd17u + 0xf3a96697u;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x0c2ce085u; else y ^= 0x059c006du;
    y -= x >> 1;
    y *= 0xecdb94a3u;
    return y ^ (y >> 16);
}
unsigned f508(unsigned x)
{
    unsigned y = x * 0x046dbc1du + 0xebb1d025u;
    y ^= y >> 10;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xe9bf15fbu; else y ^= 0x386ab7abu;
    y -= x >> 5;
    y *= 0x02a87e09u;
    return y ^ (y >> 16);
}
unsigned f509(unsigned x)
{
    unsigned y = x * 0x81b66a53u + 0xdc7c7123u;
    y ^= y >> 12;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x2f870621u; else y ^= 0x3d1b8bd9u;
    y -= x >> 1;
    y *= 0xac2cd99fu;
    return y ^ (y >> 16);
}
unsigned f510(unsigned x)
{
    unsigned y = x * 0xb57b7939u + 0xddd1dd11u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xafdc7e77u; else y ^= 0xd4adfc77u;
    y -= x >> 4;
    y *= 0x0c0af0e5u;
    return y ^ (y >> 16);
}
unsigned f511(unsigned x)
{
    unsigned y = x * 0x2090e64fu + 0xf232036fu;
    y ^= y >> 7;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x3331787du; else y ^= 0x8aae4505u;
    y -= x >> 4;
    y *= 0xcc19195bu;
    return y ^ (y >> 16);
}
unsigned f512(unsigned x)
{
    unsigned y = x * 0xc57e5b15u + 0x1c050fbdu;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xa22179b3u; else y ^= 0x8d013d03u;
    y -= x >> 2;
    y *= 0x5d701481u;
    return y ^ (y >> 16);
}
unsigned f513(unsigned x)
{
    unsigned y = x * 0xd91a8d0bu + 0x2703497bu;
    y ^= y >> 12;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xacebf399u; else y ^= 0x843f37f1u;
    y -= x >> 1;
    y *= 0x075c6fd7u;
    return y ^ (y >> 16);
}
unsigned f514(unsigned x)
{
    unsigned y = x * 0xd2f19db1u + 0x150bf429u;
    y ^= y >> 14;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xdb31a3afu; else y ^= 0x3a95e54fu;
    y -= x >> 5;
    y *= 0x07cae4ddu;
    return y ^ (y >> 16);
}
unsigned f515(unsigned x)
{
    unsigned y = x * 0x4b4e7a87u + 0xc3632f47u;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x018cf375u; else y ^= 0x5ae9309du;
    y -= x >> 5;
    y *= 0x3887b913u;
    return y ^ (y >> 16);
}
unsigned f516(unsigned x)
{
    unsigned y = x * 0xbf7f3d0du + 0x910ed655u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xa35d586bu; else y ^= 0x4bab215bu;
    y -= x >> 7;
    y *= 0x43691df9u;
    return y ^ (y >> 16);
}
unsigned f517(unsigned x)
{
    unsigned y = x * 0x35ac8ac3u + 0x00ca60d3u;
    y ^= y >> 14;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x75ddb411u; else y ^= 0x10a2bb09u;
    y -= x >> 3;
    y *= 0x9c3c910fu;
    return y ^ (y >> 16);
}
unsigned f518(unsigned x)
{
    unsigned y = x * 0x805bf529u + 0x70c9c241u;
    y ^= y >> 14;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x3e5db3e7u; else y ^= 0xa499dd27u;
    y -= x >> 2;
    y *= 0xea0f3bd5u;
    return y ^ (y >> 16);
}
unsigned f519(unsigned x)
{
    unsigned y = x * 0xbe7559bfu + 0x80434a1fu;
    y ^= y >> 6;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x5036316du; else y ^= 0x4faa2335u;
    y -= x >> 4;
    y *= 0x722953cbu;
    return y ^ (y >> 16);
}
unsigned f520(unsigned x)
{
    unsigned y = x * 0x57634205u + 0x867883edu;
    y ^= y >> 3;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x2fd09223u; else y ^= 0x90a0c4b3u;
    y -= x >> 3;
    y *= 0x25d47a71u;
    return y ^ (y >> 16);
}
unsigned f521(unsigned x)
{
    unsigned y = x * 0x4ba6437bu + 0x08b6172bu;
    y ^= y >> 12;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x06d92789u; else y ^= 0x2fb17521u;
    y -= x >> 2;
    y *= 0x58c51d47u;
    return y ^ (y >> 16);
}
unsigned f522(unsigned x)
{
    unsigned y = x * 0xf0f35fa1u + 0x5482a759u;
    y ^= y >> 13;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xd2748f1fu; else y ^= 0x6e7043ffu;
    y -= x >> 7;
    y *= 0x90bed5cdu;
    return y ^ (y >> 16);
}
unsigned f523(unsigned x)
{
    unsigned y = x * 0x45b563f7u + 0xb8f4b3f7u;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x37101265u; else y ^= 0xf4ca7ccdu;
    y -= x >> 4;
    y *= 0x7fcbc983u;
    return y ^ (y >> 16);
}
unsigned f524(unsigned x)
{
    unsigned y = x * 0xa28949fdu + 0x3de77885u;
    y ^= y >> 7;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xde2506dbu; else y ^= 0x8476870bu;
    y -= x >> 4;
    y *= 0xc11f09e9u;
    return y ^ (y >> 16);
}
unsigned f525(unsigned x)
{
    unsigned y = x * 0xe10d9733u + 0x9986cc83u;
    y ^= y >> 15;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xe1072e01u; else y ^= 0x9412c639u;
    y -= x >> 1;
    y *= 0x8d79f47fu;
    return y ^ (y >> 16);
}
unsigned f526(unsigned x)
{
    unsigned y = x * 0xc61cbd19u + 0x746a0371u;
    y ^= y >> 11;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x38961557u; else y ^= 0x28eb79d7u;
    y -= x >> 5;
    y *= 0xfeac92c5u;
    return y ^ (y >> 16);
}
unsigned f527(unsigned x)
{
    unsigned y = x * 0xca4a792fu + 0x3a35cccfu;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x2469765du; else y ^= 0x8a1f9d65u;
    y -= x >> 3;
    y *= 0xd288fa3bu;
    return y ^ (y >> 16);
}
unsigned f528(unsigned x)
{
    unsigned y = x * 0xee3c34f5u + 0xb07d141du;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x2cd09693u; else y ^= 0x299cc863u;
    y -= x >> 6;
    y *= 0x9c61ac61u;
    return y ^ (y >> 16);
}
unsigned f529(unsigned x)
{
    unsigned y = x * 0x513465ebu + 0xc758e0dbu;
    y ^= y >> 11;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x79bca779u; else y ^= 0x4f2a0e51u;
    y -= x >> 2;
    y *= 0x28eaf6b7u;
    return y ^ (y >> 16);
}
unsigned f530(unsigned x)
{
    unsigned y = x * 0x6ee8ed91u + 0x7eef3689u;
    y ^= y >> 4;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xe56e268fu; else y ^= 0x1f79deafu;
    y -= x >> 4;
    y *= 0x331752bdu;
    return y ^ (y >> 16);
}
unsigned f531(unsigned x)
{
    unsigned y = x * 0x6e7c7967u + 0xc2e0f4a7u;
    y ^= y >> 14;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x247d3d55u; else y ^= 0x74fae4fdu;
    y -= x >> 7;
    y *= 0x9946c5f3u;
    return y ^ (y >> 16);
}
unsigned f532(unsigned x)
{
    unsigned y = x * 0x7732e2edu + 0xb056b6b5u;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xc595214bu; else y ^= 0x19dfe8bbu;
    y -= x >> 6;
    y *= 0xb8e141d9u;
    return y ^ (y >> 16);
}
unsigned f533(unsigned x)
{
    unsigned y = x * 0xc0388fa3u + 0x4d24b433u;
    y ^= y >> 6;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x59fa73f1u; else y ^= 0x3a96ad69u;
    y -= x >> 6;
    y *= 0xa33403efu;
    return y ^ (y >> 16);
}
unsigned f534(unsigned x)
{
    unsigned y = x * 0xb794d109u + 0x363da0a1u;
    y ^= y >> 3;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xfcb4a2c7u; else y ^= 0xcda5d287u;
    y -= x >> 2;
    y *= 0x3129f5b5u;
    return y ^ (y >> 16);
}
unsigned f535(unsigned x)
{
    unsigned y = x * 0x591f449fu + 0xa96c8b7fu;
    y ^= y >> 15;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x58f2474du; else y ^= 0x21a9b395u;
    y -= x >> 6;
    y *= 0xc4370cabu;
    return y ^ (y >> 16);
}
unsigned f536(unsigned x)
{
    unsigned y = x * 0x511033e5u + 0x7a0dc04du;
    y ^= y >> 10;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x71008703u; else y ^= 0x33e84813u;
    y -= x >> 3;
    y *= 0x718eaa51u;
    return y ^ (y >> 16);
}
unsigned f537(unsigned x)
{
    unsigned y = x * 0xfe83f45bu + 0x6a3ea68bu;
    y ^= y >> 12;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x6ded7369u; else y ^= 0xd1b40381u;
    y -= x >> 3;
    y *= 0x997cfc27u;
    return y ^ (y >> 16);
}
unsigned f538(unsigned x)
{
    unsigned y = x * 0x89094781u + 0xf9bca1b9u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xdcad69ffu; else y ^= 0x4495b55fu;
    y -= x >> 4;
    y *= 0x377b5badu;
    return y ^ (y >> 16);
}
unsigned f539(unsigned x)
{
    unsigned y = x * 0x3112bad7u + 0x716af157u;
    y ^= y >> 3;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xa05b7445u; else y ^= 0x54f5692du;
    y -= x >> 4;
    y *= 0xb857ae63u;
    return y ^ (y >> 16);
}
unsigned f540(unsigned x)
{
    unsigned y = x * 0x7de307ddu + 0xb63790e5u;
    y ^= y >> 7;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xb9eca7bbu; else y ^= 0x38ba466bu;
    y -= x >> 1;
    y *= 0x8a86c5c9u;
    return y ^ (y >> 16);
}
unsigned f541(unsigned x)
{
    unsigned y = x * 0x1c4c7413u + 0xafd717e3u;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x846e85e1u; else y ^= 0x7b197099u;
    y -= x >> 3;
    y *= 0x1979bf5fu;
    return y ^ (y >> 16);
}
unsigned f542(unsigned x)
{
    unsigned y = x * 0xd85b30f9u + 0xbf8f99d1u;
    y ^= y >> 8;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x59a85c37u; else y ^= 0x808be737u;
    y -= x >> 1;
    y *= 0x278e64a5u;
    return y ^ (y >> 16);
}
unsigned f543(unsigned x)
{
    unsigned y = x * 0x48c2bc0fu + 0x510a862fu;
    y ^= y >> 13;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x6db7a43du; else y ^= 0xeda365c5u;
    y -= x >> 3;
    y *= 0xb2f28b1bu;
    return y ^ (y >> 16);
}
unsigned f544(unsigned x)
{
    unsigned y = x * 0x35a63ed5u + 0xeae5887du;
    y ^= y >> 7;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x40ff6373u; else y ^= 0x593643c3u;
    y -= x >> 2;
    y *= 0x70927441u;
    return y ^ (y >> 16);
}
unsigned f545(unsigned x)
{
    unsigned y = x * 0xad13eecbu + 0xbe7a683bu;
    y ^= y >> 6;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xfe828b59u; else y ^= 0x421a54b1u;
    y -= x >> 6;
    y *= 0x9cea2d97u;
    return y ^ (y >> 16);
}
unsigned f546(unsigned x)
{
    unsigned y = x * 0xc64b6d71u + 0x7e15e8e9u;
    y ^= y >> 7;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xa981596fu; else y ^= 0xae66c80fu;
    y -= x >> 4;
    y *= 0x1d51f09du;
    return y ^ (y >> 16);
}
unsigned f547(unsigned x)
{
    unsigned y = x * 0x79a72847u + 0xa695aa07u;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xcff1b735u; else y ^= 0x15f5095du;
    y -= x >> 5;
    y *= 0xdd1d82d3u;
    return y ^ (y >> 16);
}
unsigned f548(unsigned x)
{
    unsigned y = x * 0x5dc0b8cdu + 0x5d250715u;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xc02a9a2bu; else y ^= 0xb398a01bu;
    y -= x >> 2;
    y *= 0xa8a695b9u;
    return y ^ (y >> 16);
}
unsigned f549(unsigned x)
{
    unsigned y = x * 0xbb284483u + 0xf390f793u;
    y ^= y >> 13;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xaeda63d1u; else y ^= 0x00460fc9u;
    y -= x >> 4;
    y *= 0xb51a26cfu;
    return y ^ (y >> 16);
}
unsigned f550(unsigned x)
{
    unsigned y = x * 0xeec6dce9u + 0x056aef01u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xff2041a7u; else y ^= 0x6120b7e7u;
    y -= x >> 1;
    y *= 0x36a0df95u;
    return y ^ (y >> 16);
}
unsigned f551(unsigned x)
{
    unsigned y = x * 0xafc3df7fu + 0x5df2bcdfu;
    y ^= y >> 4;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xa9608d2du; else y ^= 0xe527b3f5u;
    y -= x >> 1;
    y *= 0x0f3a758bu;
    return y ^ (y >> 16);
}
unsigned f552(unsigned x)
{
    unsigned y = x * 0x308555c5u + 0x627f6cadu;
    y ^= y >> 5;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xbe2c2be3u; else y ^= 0xc0f9bb73u;
    y -= x >> 7;
    y *= 0x6f640a31u;
    return y ^ (y >> 16);
}
unsigned f553(unsigned x)
{
    unsigned y = x * 0x6b23553bu + 0x06df25ebu;
    y ^= y >> 9;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xe952ef49u; else y ^= 0xf6e801e1u;
    y -= x >> 3;
    y *= 0x66618b07u;
    return y ^ (y >> 16);
}
unsigned f554(unsigned x)
{
    unsigned y = x * 0xe8665f61u + 0x48e60c19u;
    y ^= y >> 9;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xd5f8f4dfu; else y ^= 0xb75016bfu;
    y -= x >> 5;
    y *= 0x8ac2118du;
    return y ^ (y >> 16);
}
unsigned f555(unsigned x)
{
    unsigned y = x * 0x2528c1b7u + 0x46241eb7u;
    y ^= y >> 13;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x17470625u; else y ^= 0x70f4c58du;
    y -= x >> 7;
    y *= 0x44774343u;
    return y ^ (y >> 16);
}
unsigned f556(unsigned x)
{
    unsigned y = x * 0x14b2f5bdu + 0x227a1945u;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xf20df89bu; else y ^= 0xb2cdf5cbu;
    y -= x >> 6;
    y *= 0x8897b1a9u;
    return y ^ (y >> 16);
}
unsigned f557(unsigned x)
{
    unsigned y = x * 0x4f6b00f3u + 0x98055343u;
    y ^= y >> 3;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xc2750dc1u; else y ^= 0xd8878af9u;
    y -= x >> 3;
    y *= 0x33a43a3fu;
    return y ^ (y >> 16);
}
unsigned f558(unsigned x)
{
    unsigned y = x * 0xf3eed4d9u + 0x189aa031u;
    y ^= y >> 7;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xed8b5317u; else y ^= 0x70a74497u;
    y -= x >> 5;
    y *= 0x51e86685u;
    return y ^ (y >> 16);
}
unsigned f559(unsigned x)
{
    unsigned y = x * 0x4d71aeefu + 0x56c82f8fu;
    y ^= y >> 7;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x0954021du; else y ^= 0x4f119e25u;
    y -= x >> 5;
    y *= 0xbe4dcbfbu;
    return y ^ (y >> 16);
}
unsigned f560(unsigned x)
{
    unsigned y = x * 0xa4f478b5u + 0xc8166cddu;
    y ^= y >> 5;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x56a5e053u; else y ^= 0xc065af23u;
    y -= x >> 1;
    y *= 0x3eba6c21u;
    return y ^ (y >> 16);
}
unsigned f561(unsigned x)
{
    unsigned y = x * 0x6bb127abu + 0xabffdf9bu;
    y ^= y >> 9;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x7ef59f39u; else y ^= 0x42680b11u;
    y -= x >> 3;
    y *= 0xd9d21477u;
    return y ^ (y >> 16);
}
unsigned f562(unsigned x)
{
    unsigned y = x * 0xdbd11d51u + 0x4ad80b49u;
    y ^= y >> 14;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xf4e33c4fu; else y ^= 0xf374a16fu;
    y -= x >> 2;
    y *= 0x3cb2be7du;
    return y ^ (y >> 16);
}
unsigned f563(unsigned x)
{
    unsigned y = x * 0x71468727u + 0xe5994f67u;
    y ^= y >> 12;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x09226115u; else y ^= 0x86af9dbdu;
    y -= x >> 7;
    y *= 0xd803efb3u;
    return y ^ (y >> 16);
}
unsigned f564(unsigned x)
{
    unsigned y = x * 0xe760beadu + 0x2351c775u;
    y ^= y >> 14;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xee15c30bu; else y ^= 0x646d477bu;
    y -= x >> 4;
    y *= 0x92711999u;
    return y ^ (y >> 16);
}
unsigned f565(unsigned x)
{
    unsigned y = x * 0xe873a963u + 0x1aa72af3u;
    y ^= y >> 4;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x333583b1u; else y ^= 0xa608e229u;
    y -= x >> 5;
    y *= 0xbb66f9afu;
    return y ^ (y >> 16);
}
unsigned f566(unsigned x)
{
    unsigned y = x * 0x03aa18c9u + 0x55a9ad61u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xe6189087u; else y ^= 0x42228d47u;
    y -= x >> 2;
    y *= 0xfbabf975u;
    return y ^ (y >> 16);
}
unsigned f567(unsigned x)
{
    unsigned y = x * 0xf9db2a5fu + 0xcbedde3fu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x31b9030du; else y ^= 0xf1fc2455u;
    y -= x >> 3;
    y *= 0x8a2b8e6bu;
    return y ^ (y >> 16);
}
unsigned f568(unsigned x)
{
    unsigned y = x * 0xb4faa7a5u + 0xbaa5890du;
    y ^= y >> 11;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x354b80c3u; else y ^= 0x8a6d1ed3u;
    y -= x >> 2;
    y *= 0x9a0c9a11u;
    return y ^ (y >> 16);
}
unsigned f569(unsigned x)
{
    unsigned y = x * 0x767c661bu + 0xec2f954bu;
    y ^= y >> 15;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x92c19b29u; else y ^= 0xa2a57041u;
    y -= x >> 6;
    y *= 0xfbeac9e7u;
    return y ^ (y >> 16);
}
unsigned f570(unsigned x)
{
    unsigned y = x * 0xa7c2a741u + 0x5856e679u;
    y ^= y >> 4;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x11cf2fbfu; else y ^= 0xe0b7681fu;
    y -= x >> 1;
    y *= 0xf6caf76du;
    return y ^ (y >> 16);
}
unsigned f571(unsigned x)
{
    unsigned y = x * 0x6c6f7897u + 0x7c383c17u;
    y ^= y >> 5;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x570ac805u; else y ^= 0x0fa091edu;
    y -= x >> 3;
    y *= 0x9e228823u;
    return y ^ (y >> 16);
}
unsigned f572(unsigned x)
{
    unsigned y = x * 0x5131139du + 0x4c8711a5u;
    y ^= y >> 8;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x4780f97bu; else y ^= 0xac49952bu;
    y -= x >> 1;
    y *= 0x1109cd89u;
    return y ^ (y >> 16);
}
unsigned f573(unsigned x)
{
    unsigned y = x * 0x62613dd3u + 0xa6a97ea3u;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xefd2c5a1u; else y ^= 0xceb51559u;
    y -= x >> 3;
    y *= 0x4b71651fu;
    return y ^ (y >> 16);
}
unsigned f574(unsigned x)
{
    unsigned y = x * 0x4c8fa8b9u + 0x94e31691u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xdab6f9f7u; else y ^= 0xaa5591f7u;
    y -= x >> 4;
    y *= 0x34f29865u;
    return y ^ (y >> 16);
}
unsigned f575(unsigned x)
{
    unsigned y = x * 0x15cf51cfu + 0x0786c8efu;
    y ^= y >> 10;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x5d768ffdu; else y ^= 0x44424685u;
    y -= x >> 1;
    y *= 0x9192bcdbu;
    return y ^ (y >> 16);
}
unsigned f576(unsigned x)
{
    unsigned y = x * 0x315ee295u + 0xc0e7c13du;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0xb1bc0d33u; else y ^= 0xdfc30a83u;
    y -= x >> 7;
    y *= 0x17919401u;
    return y ^ (y >> 16);
}
unsigned f577(unsigned x)
{
    unsigned y = x * 0x5804108bu + 0x8b8146fbu;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x6acde319u; else y ^= 0xf16b3171u;
    y -= x >> 3;
    y *= 0x621aab57u;
    return y ^ (y >> 16);
}
unsigned f578(unsigned x)
{
    unsigned y = x * 0x5e31fd31u + 0x598d9da9u;
    y ^= y >> 3;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x210bcf2fu; else y ^= 0x96bb6acfu;
    y -= x >> 7;
    y *= 0x7371bc5du;
    return y ^ (y >> 16);
}
unsigned f579(unsigned x)
{
    unsigned y = x * 0x65d29607u + 0x1303e4c7u;
    y ^= y >> 11;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xc1473af5u; else y ^= 0x8c02a21du;
    y -= x >> 7;
    y *= 0x29f20c93u;
    return y ^ (y >> 16);
}
unsigned f580(unsigned x)
{
    unsigned y = x * 0xf44af48du + 0x8ab4f7d5u;
    y ^= y >> 9;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xf64e9bebu; else y ^= 0xd3f5dedbu;
    y -= x >> 1;
    y *= 0x21f8cd79u;
    return y ^ (y >> 16);
}
unsigned f581(unsigned x)
{
    unsigned y = x * 0xd612be43u + 0xc4ff4e53u;
    y ^= y >> 8;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x51c3d391u; else y ^= 0xac372489u;
    y -= x >> 3;
    y *= 0x2b927c8fu;
    return y ^ (y >> 16);
}
unsigned f582(unsigned x)
{
    unsigned y = x * 0xfff684a9u + 0x5a51dbc1u;
    y ^= y >> 13;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x5e158f67u; else y ^= 0x6fc352a7u;
    y -= x >> 1;
    y *= 0x6d834355u;
    return y ^ (y >> 16);
}
unsigned f583(unsigned x)
{
    unsigned y = x * 0xfadd253fu + 0xbd75ef9fu;
    y ^= y >> 8;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x4e33a8edu; else y ^= 0x9bff04b5u;
    y -= x >> 4;
    y *= 0xb802574bu;
    return y ^ (y >> 16);
}
unsigned f584(unsigned x)
{
    unsigned y = x * 0x89a82985u + 0x7958156du;
    y ^= y >> 3;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xc05685a3u; else y ^= 0xbeda7233u;
    y -= x >> 6;
    y *= 0x184059f1u;
    return y ^ (y >> 16);
}
unsigned f585(unsigned x)
{
    unsigned y = x * 0x518726fbu + 0x83c7f4abu;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xaff17709u; else y ^= 0x94444ea1u;
    y -= x >> 4;
    y *= 0xa290b8c7u;
    return y ^ (y >> 16);
}
unsigned f586(unsigned x)
{
    unsigned y = x * 0x0bd61f21u + 0x7a6730d9u;
    y ^= y >> 9;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x6fa81a9fu; else y ^= 0x76e3a97fu;
    y -= x >> 4;
    y *= 0x53ce0d4du;
    return y ^ (y >> 16);
}
unsigned f587(unsigned x)
{
    unsigned y = x * 0x5d5edf77u + 0x74bf4977u;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x06deb9e5u; else y ^= 0x73d0ce4du;
    y -= x >> 6;
    y *= 0x0b517d03u;
    return y ^ (y >> 16);
}
unsigned f588(unsigned x)
{
    unsigned y = x * 0x8995617du + 0xfa367a05u;
    y ^= y >> 14;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xc73daa5bu; else y ^= 0x3ac5248bu;
    y -= x >> 5;
    y *= 0xa5951969u;
    return y ^ (y >> 16);
}
unsigned f589(unsigned x)
{
    unsigned y = x * 0x09272ab3u + 0x0c5b9a03u;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x0d3fad81u; else y ^= 0xbbfa0fb9u;
    y -= x >> 1;
    y *= 0x5c593fffu;
    return y ^ (y >> 16);
}
unsigned f590(unsigned x)
{
    unsigned y = x * 0x41f5ac99u + 0x05c0fcf1u;
    y ^= y >> 9;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x13a350d7u; else y ^= 0xfaaecf57u;
    y -= x >> 6;
    y *= 0x73e4fa45u;
    return y ^ (y >> 16);
}
unsigned f591(unsigned x)
{
    unsigned y = x * 0x6b53a4afu + 0xbb5e524fu;
    y ^= y >> 13;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x3c574dddu; else y ^= 0x5f0d5ee5u;
    y -= x >> 5;
    y *= 0x15b95dbbu;
    return y ^ (y >> 16);
}
unsigned f592(unsigned x)
{
    unsigned y = x * 0xbc1d7c75u + 0xca31859du;
    y ^= y >> 12;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x6239ea13u; else y ^= 0x13e655e3u;
    y -= x >> 5;
    y *= 0xb7cfebe1u;
    return y ^ (y >> 16);
}
unsigned f593(unsigned x)
{
    unsigned y = x * 0x8904a96bu + 0xb4969e5bu;
    y ^= y >> 12;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x5dc356f9u; else y ^= 0xac7bc7d1u;
    y -= x >> 2;
    y *= 0xc43bf237u;
    return y ^ (y >> 16);
}
unsigned f594(unsigned x)
{
    unsigned y = x * 0xa8260d11u + 0x5a8ea009u;
    y ^= y >> 8;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x1373120fu; else y ^= 0xdc53242fu;
    y -= x >> 5;
    y *= 0x0fc6ea3du;
    return y ^ (y >> 16);
}
unsigned f595(unsigned x)
{
    unsigned y = x * 0x73c354e7u + 0xdded6a27u;
    y ^= y >> 11;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xd59844d5u; else y ^= 0x66c6167du;
    y -= x >> 1;
    y *= 0x3edfd973u;
    return y ^ (y >> 16);
}
unsigned f596(unsigned x)
{
    unsigned y = x * 0xd0b75a6du + 0x17269835u;
    y ^= y >> 9;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xcbcd24cbu; else y ^= 0x05ca663bu;
    y -= x >> 4;
    y *= 0x2ef5b159u;
    return y ^ (y >> 16);
}
unsigned f597(unsigned x)
{
    unsigned y = x * 0xddfd8323u + 0xd13161b3u;
    y ^= y >> 15;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x213d5371u; else y ^= 0xcf28d6e9u;
    y -= x >> 4;
    y *= 0x0714af6fu;
    return y ^ (y >> 16);
}
unsigned f598(unsigned x)
{
    unsigned y = x * 0x19642089u + 0x02bb7a21u;
    y ^= y >> 14;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x1f8f3e47u; else y ^= 0x051b0807u;
    y -= x >> 1;
    y *= 0x655ebd35u;
    return y ^ (y >> 16);
}
unsigned f599(unsigned x)
{
    unsigned y = x * 0x0241d01fu + 0x98a2f0ffu;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xc7087ecdu; else y ^= 0x33085515u;
    y -= x >> 1;
    y *= 0x67b6d02bu;
    return y ^ (y >> 16);
}
unsigned f600(unsigned x)
{
    unsigned y = x * 0x45c5db65u + 0x116f11cdu;
    y ^= y >> 7;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x15453a83u; else y ^= 0x68d9b593u;
    y -= x >> 5;
    y *= 0xbcb749d1u;
    return y ^ (y >> 16);
}
unsigned f601(unsigned x)
{
    unsigned y = x * 0x793b97dbu + 0x9340440bu;
    y ^= y >> 9;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xb29a82e9u; else y ^= 0x471c9d01u;
    y -= x >> 6;
    y *= 0xaecb57a7u;
    return y ^ (y >> 16);
}
unsigned f602(unsigned x)
{
    unsigned y = x * 0x0558c701u + 0x3d6eeb39u;
    y ^= y >> 15;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x5afbb57fu; else y ^= 0xcbecdadfu;
    y -= x >> 5;
    y *= 0xe603532du;
    return y ^ (y >> 16);
}
unsigned f603(unsigned x)
{
    unsigned y = x * 0x5a6ef657u + 0xacd146d7u;
    y ^= y >> 14;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xb9fadbc5u; else y ^= 0x5c5d7aadu;
    y -= x >> 4;
    y *= 0x9dfc21e3u;
    return y ^ (y >> 16);
}
unsigned f604(unsigned x)
{
    unsigned y = x * 0x8017df5du + 0xed605265u;
    y ^= y >> 10;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xca3c0b3bu; else y ^= 0xcfd8a3ebu;
    y -= x >> 6;
    y *= 0xf3f19549u;
    return y ^ (y >> 16);
}
unsigned f605(unsigned x)
{
    unsigned y = x * 0xc3b4c793u + 0xd5b3a563u;
    y ^= y >> 13;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xc773c561u; else y ^= 0x3aae7a19u;
    y -= x >> 3;
    y *= 0xedd3cadfu;
    return y ^ (y >> 16);
}
unsigned f606(unsigned x)
{
    unsigned y = x * 0x5fd8e079u + 0xf88c5351u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x96c857b7u; else y ^= 0x4acafcb7u;
    y -= x >> 5;
    y *= 0x9df78c25u;
    return y ^ (y >> 16);
}
unsigned f607(unsigned x)
{
    unsigned y = x * 0xa376a78fu + 0x6666cbafu;
    y ^= y >> 15;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xe42e3bbdu; else y ^= 0x2d4ae745u;
    y -= x >> 5;
    y *= 0x7fb9ae9bu;
    return y ^ (y >> 16);
}
unsigned f608(unsigned x)
{
    unsigned y = x * 0x12684655u + 0x54cbb9fdu;
    y ^= y >> 14;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x441776f3u; else y ^= 0x95679143u;
    y -= x >> 1;
    y *= 0x882d73c1u;
    return y ^ (y >> 16);
}
unsigned f609(unsigned x)
{
    unsigned y = x * 0x61aaf24bu + 0xdad7e5bbu;
    y ^= y >> 3;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x1f8dfad9u; else y ^= 0x8cf1ce31u;
    y -= x >> 7;
    y *= 0x9aade917u;
    return y ^ (y >> 16);
}
unsigned f610(unsigned x)
{
    unsigned y = x * 0xc0654cf1u + 0x3a331269u;
    y ^= y >> 12;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x3d9104efu; else y ^= 0xa453cd8fu;
    y -= x >> 2;
    y *= 0xcbea481du;
    return y ^ (y >> 16);
}
unsigned f611(unsigned x)
{
    unsigned y = x * 0xc390c3c7u + 0x116ddf87u;
    y ^= y >> 9;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x0f4d7eb5u; else y ^= 0xd3d1faddu;
    y -= x >> 4;
    y *= 0x4ec55653u;
    return y ^ (y >> 16);
}
unsigned f612(unsigned x)
{
    unsigned y = x * 0x34ddf04du + 0x487ea895u;
    y ^= y >> 10;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xad895dabu; else y ^= 0x5982dd9bu;
    y -= x >> 1;
    y *= 0xbd1fc539u;
    return y ^ (y >> 16);
}
unsigned f613(unsigned x)
{
    unsigned y = x * 0x262bf803u + 0xf9d56513u;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x645a0351u; else y ^= 0x0735f949u;
    y -= x >> 7;
    y *= 0xdb65924fu;
    return y ^ (y >> 16);
}
unsigned f614(unsigned x)
{
    unsigned y = x * 0xb1aaec69u + 0xfa3e8881u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xeefd9d27u; else y ^= 0x3941ad67u;
    y -= x >> 3;
    y *= 0xa8766715u;
    return y ^ (y >> 16);
}
unsigned f615(unsigned x)
{
    unsigned y = x * 0xeb812affu + 0x5f8ce25fu;
    y ^= y >> 8;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xd06f84adu; else y ^= 0x02f01575u;
    y -= x >> 2;
    y *= 0xb440f90bu;
    return y ^ (y >> 16);
}
unsigned f616(unsigned x)
{
    unsigned y = x * 0x6c8bbd45u + 0x71c27e2du;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xb60f9f63u; else y ^= 0x6f02e8f3u;
    y -= x >> 2;
    y *= 0x062969b1u;
    return y ^ (y >> 16);
}
unsigned f617(unsigned x)
{
    unsigned y = x * 0xb691b8bbu + 0x3c30836bu;
    y ^= y >> 14;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x3874bec9u; else y ^= 0xf2865b61u;
    y -= x >> 1;
    y *= 0x8112a687u;
    return y ^ (y >> 16);
}
unsigned f618(unsigned x)
{
    unsigned y = x * 0x31029ee1u + 0x6bc61599u;
    y ^= y >> 12;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xcb42005fu; else y ^= 0xcdeafc3fu;
    y -= x >> 5;
    y *= 0x5da2c90du;
    return y ^ (y >> 16);
}
unsigned f619(unsigned x)
{
    unsigned y = x * 0xd217bd37u + 0xbd863437u;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xef972da5u; else y ^= 0x041e970du;
    y -= x >> 4;
    y *= 0x341a76c3u;
    return y ^ (y >> 16);
}
unsigned f620(unsigned x)
{
    unsigned y = x * 0x62f08d3du + 0xe3dc9ac5u;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xf5741c1bu; else y ^= 0x391c134bu;
    y -= x >> 7;
    y *= 0xd5d74129u;
    return y ^ (y >> 16);
}
unsigned f621(unsigned x)
{
    unsigned y = x * 0xde021473u + 0xeb49a0c3u;
    y ^= y >> 13;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x77270d41u; else y ^= 0x212a5479u;
    y -= x >> 4;
    y *= 0x135905bfu;
    return y ^ (y >> 16);
}
unsigned f622(unsigned x)
{
    unsigned y = x * 0x5df14459u + 0xb69d19b1u;
    y ^= y >> 14;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x6e9e0e97u; else y ^= 0x9fc21a17u;
    y -= x >> 1;
    y *= 0x2e624e05u;
    return y ^ (y >> 16);
}
unsigned f623(unsigned x)
{
    unsigned y = x * 0x9fb05a6fu + 0x98b8350fu;
    y ^= y >> 4;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xff33599du; else y ^= 0x38d2dfa5u;
    y -= x >> 7;
    y *= 0x508baf7bu;
    return y ^ (y >> 16);
}
unsigned f624(unsigned x)
{
    unsigned y = x * 0xed774035u + 0x4d8e5e5du;
    y ^= y >> 13;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xff4cb3d3u; else y ^= 0x78debca3u;
    y -= x >> 6;
    y *= 0x9d622ba1u;
    return y ^ (y >> 16);
}
unsigned f625(unsigned x)
{
    unsigned y = x * 0x90eeeb2bu + 0x0ddd1d1bu;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xa3e5ceb9u; else y ^= 0x68254491u;
    y -= x >> 5;
    y *= 0x8be88ff7u;
    return y ^ (y >> 16);
}
unsigned f626(unsigned x)
{
    unsigned y = x * 0x59a7bcd1u + 0x20d2f4c9u;
    y ^= y >> 3;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x9cdda7cfu; else y ^= 0x6ad566efu;
    y -= x >> 3;
    y *= 0xce13d5fdu;
    return y ^ (y >> 16);
}
unsigned f627(unsigned x)
{
    unsigned y = x * 0x89b2e2a7u + 0x949d44e7u;
    y ^= y >> 9;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x239ee895u; else y ^= 0x0bfe4f3du;
    y -= x >> 5;
    y *= 0x5d9a8333u;
    return y ^ (y >> 16);
}
unsigned f628(unsigned x)
{
    unsigned y = x * 0x44f6b62du + 0x9a9528f5u;
    y ^= y >> 4;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x267b468bu; else y ^= 0x8ab744fbu;
    y -= x >> 5;
    y *= 0xfc2f0919u;
    return y ^ (y >> 16);
}
unsigned f629(unsigned x)
{
    unsigned y = x * 0xa0961ce3u + 0xd5835873u;
    y ^= y >> 9;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x89d1e331u; else y ^= 0x88b68ba9u;
    y -= x >> 1;
    y *= 0xc1fd252fu;
    return y ^ (y >> 16);
}
unsigned f630(unsigned x)
{
    unsigned y = x * 0x5682e849u + 0xa83306e1u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x9cd8ac07u; else y ^= 0x5f4f42c7u;
    y -= x >> 3;
    y *= 0xe80240f5u;
    return y ^ (y >> 16);
}
unsigned f631(unsigned x)
{
    unsigned y = x * 0x1e1335dfu + 0xb04bc3bfu;
    y ^= y >> 7;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x0aa0ba8du; else y ^= 0x538e45d5u;
    y -= x >> 7;
    y *= 0x0498d1ebu;
    return y ^ (y >> 16);
}
unsigned f632(unsigned x)
{
    unsigned y = x * 0x6d31cf25u + 0x052a5a8du;
    y ^= y >> 9;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xf0adb443u; else y ^= 0x93ee0c53u;
    y -= x >> 5;
    y *= 0x1f4eb991u;
    return y ^ (y >> 16);
}
unsigned f633(unsigned x)
{
    unsigned y = x * 0x1e81899bu + 0xfc30b2cbu;
    y ^= y >> 10;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x0b382aa9u; else y ^= 0x89d989c1u;
    y -= x >> 4;
    y *= 0x85dea567u;
    return y ^ (y >> 16);
}
unsigned f634(unsigned x)
{
    unsigned y = x * 0xd78ba6c1u + 0x0bc4aff9u;
    y ^= y >> 9;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x43f2fb3fu; else y ^= 0x06f60d9fu;
    y -= x >> 3;
    y *= 0xd6e46eedu;
    return y ^ (y >> 16);
}
unsigned f635(unsigned x)
{
    unsigned y = x * 0x3ed13417u + 0x5bf61197u;
    y ^= y >> 5;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x12ebaf85u; else y ^= 0x21ec236du;
    y -= x >> 1;
    y *= 0x77a47ba3u;
    return y ^ (y >> 16);
}
unsigned f636(unsigned x)
{
    unsigned y = x * 0xcc576b1du + 0x97835325u;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x39dddcfbu; else y ^= 0xa02772abu;
    y -= x >> 5;
    y *= 0x50fe1d09u;
    return y ^ (y >> 16);
}
unsigned f637(unsigned x)
{
    unsigned y = x * 0x70071153u + 0x11b58c23u;
    y ^= y >> 14;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x21118521u; else y ^= 0x81c59ed9u;
    y -= x >> 6;
    y *= 0x6c60f09fu;
    return y ^ (y >> 16);
}
unsigned f638(unsigned x)
{
    unsigned y = x * 0x1ff6d839u + 0x454b5011u;
    y ^= y >> 15;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xb19c7577u; else y ^= 0x1aac2777u;
    y -= x >> 7;
    y *= 0x8c5d3fe5u;
    return y ^ (y >> 16);
}
unsigned f639(unsigned x)
{
    unsigned y = x * 0xcd78bd4fu + 0x7e6a8e6fu;
    y ^= y >> 7;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xa39ea77du; else y ^= 0x077d4805u;
    y -= x >> 3;
    y *= 0x5527605bu;
    return y ^ (y >> 16);
}
unsigned f640(unsigned x)
{
    unsigned y = x * 0xf2826a15u + 0x1d5172bdu;
    y ^= y >> 8;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x07d1a0b3u; else y ^= 0xaee3d803u;
    y -= x >> 1;
    y *= 0xb8261381u;
    return y ^ (y >> 16);
}
unsigned f641(unsigned x)
{
    unsigned y = x * 0x11c8940bu + 0xb93e447bu;
    y ^= y >> 9;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x0a82d299u; else y ^= 0xcf6e2af1u;
    y -= x >> 4;
    y *= 0x4a63e6d7u;
    return y ^ (y >> 16);
}
unsigned f642(unsigned x)
{
    unsigned y = x * 0xd2a55cb1u + 0x72c64729u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xbad0faafu; else y ^= 0x47eff04fu;
    y -= x >> 3;
    y *= 0xa87b93ddu;
    return y ^ (y >> 16);
}
unsigned f643(unsigned x)
{
    unsigned y = x * 0x06a1b187u + 0x6a939a47u;
    y ^= y >> 10;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xb3c48275u; else y ^= 0xc423139du;
    y -= x >> 7;
    y *= 0x3b576013u;
    return y ^ (y >> 16);
}
unsigned f644(unsigned x)
{
    unsigned y = x * 0x9139ac0du + 0x85421955u;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x0d9adf6bu; else y ^= 0xb0ff9c5bu;
    y -= x >> 3;
    y *= 0x47db7cf9u;
    return y ^ (y >> 16);
}
unsigned f645(unsigned x)
{
    unsigned y = x * 0x0b33f1c3u + 0xd6d33bd3u;
    y ^= y >> 10;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xac5cf311u; else y ^= 0xc4028e09u;
    y -= x >> 4;
    y *= 0x6053680fu;
    return y ^ (y >> 16);
}
unsigned f646(unsigned x)
{
    unsigned y = x * 0xc1a41429u + 0x2ff0f541u;
    y ^= y >> 6;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x05986ae7u; else y ^= 0xe65bc827u;
    y -= x >> 5;
    y *= 0xc13a4ad5u;
    return y ^ (y >> 16);
}
unsigned f647(unsigned x)
{
    unsigned y = x * 0x8d6ff0bfu + 0xc4f7951fu;
    y ^= y >> 12;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x81d4206du; else y ^= 0x68bae635u;
    y -= x >> 6;
    y *= 0x0bb65acbu;
    return y ^ (y >> 16);
}
unsigned f648(unsigned x)
{
    unsigned y = x * 0xa2f01105u + 0xb27ea6edu;
    y ^= y >> 12;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xdf177923u; else y ^= 0x76331fb3u;
    y -= x >> 6;
    y *= 0xdedf3971u;
    return y ^ (y >> 16);
}
unsigned f649(unsigned x)
{
    unsigned y = x * 0x12030a7bu + 0xacd8d22bu;
    y ^= y >> 6;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x209cc689u; else y ^= 0xbc6e2821u;
    y -= x >> 4;
    y *= 0x35a75447u;
    return y ^ (y >> 16);
}
unsigned f650(unsigned x)
{
    unsigned y = x * 0xedabdea1u + 0x5fc2ba59u;
    y ^= y >> 14;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xd486a61fu; else y ^= 0x9d260effu;
    y -= x >> 4;
    y *= 0xda0044cdu;
    return y ^ (y >> 16);
}
unsigned f651(unsigned x)
{
    unsigned y = x * 0x27135af7u + 0x5938def7u;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x7b306165u; else y ^= 0xe89e1fcdu;
    y -= x >> 7;
    y *= 0xde923083u;
    return y ^ (y >> 16);
}
unsigned f652(unsigned x)
{
    unsigned y = x * 0xc28478fdu + 0xbe2c7b85u;
    y ^= y >> 7;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xd4714ddbu; else y ^= 0x8a92c20bu;
    y -= x >> 2;
    y *= 0x971e28e9u;
    return y ^ (y >> 16);
}
unsigned f653(unsigned x)
{
    unsigned y = x * 0x5dbbbe33u + 0xe98f6783u;
    y ^= y >> 10;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x75eb2d01u; else y ^= 0xaad85939u;
    y -= x >> 4;
    y *= 0x24638b7fu;
    return y ^ (y >> 16);
}
unsigned f654(unsigned x)
{
    unsigned y = x * 0xb5a19c19u + 0x65eef671u;
    y ^= y >> 13;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x823b8c57u; else y ^= 0xf8a124d7u;
    y -= x >> 2;
    y *= 0x0b2061c5u;
    return y ^ (y >> 16);
}
unsigned f655(unsigned x)
{
    unsigned y = x * 0x2647d02fu + 0xdf95d7cfu;
    y ^= y >> 9;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x53a8255du; else y ^= 0x1b222065u;
    y -= x >> 1;
    y *= 0xa684c13bu;
    return y ^ (y >> 16);
}
unsigned f656(unsigned x)
{
    unsigned y = x * 0xb2c1c3f5u + 0xa8ecf71du;
    y ^= y >> 6;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x9d9e3d93u; else y ^= 0x040ee363u;
    y -= x >> 2;
    y *= 0x45312b61u;
    return y ^ (y >> 16);
}
unsigned f657(unsigned x)
{
    unsigned y = x * 0x2b2fecebu + 0xa4935bdbu;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x9f1d0679u; else y ^= 0x10248151u;
    y -= x >> 6;
    y *= 0x9497edb7u;
    return y ^ (y >> 16);
}
unsigned f658(unsigned x)
{
    unsigned y = x * 0x36162c91u + 0xd0650989u;
    y ^= y >> 14;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0xace2fd8fu; else y ^= 0xefbb69afu;
    y -= x >> 4;
    y *= 0x595981bdu;
    return y ^ (y >> 16);
}
unsigned f659(unsigned x)
{
    unsigned y = x * 0x86d53067u + 0xb268dfa7u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x4cf64c55u; else y ^= 0x2d1847fdu;
    y -= x >> 6;
    y *= 0x83f3ecf3u;
    return y ^ (y >> 16);
}
unsigned f660(unsigned x)
{
    unsigned y = x * 0x15ded1edu + 0x7c5d79b5u;
    y ^= y >> 14;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x85e0284bu; else y ^= 0x3ff3e3bbu;
    y -= x >> 6;
    y *= 0x27dd20d9u;
    return y ^ (y >> 16);
}
unsigned f661(unsigned x)
{
    unsigned y = x * 0xeffd76a3u + 0x4c5d0f33u;
    y ^= y >> 15;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x92b332f1u; else y ^= 0x65720069u;
    y -= x >> 7;
    y *= 0xe7e05aefu;
    return y ^ (y >> 16);
}
unsigned f662(unsigned x)
{
    unsigned y = x * 0xd8c67009u + 0x70d053a1u;
    y ^= y >> 6;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x11b4d9c7u; else y ^= 0x597f3d87u;
    y -= x >> 3;
    y *= 0xbd5684b5u;
    return y ^ (y >> 16);
}
unsigned f663(unsigned x)
{
    unsigned y = x * 0xb90f5b9fu + 0x73a8567fu;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xae41b64du; else y ^= 0x824df695u;
    y -= x >> 6;
    y *= 0xc89193abu;
    return y ^ (y >> 16);
}
unsigned f664(unsigned x)
{
    unsigned y = x * 0x54fe82e5u + 0xdc97634du;
    y ^= y >> 11;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x6744ee03u; else y ^= 0x906a2313u;
    y -= x >> 1;
    y *= 0xc792e951u;
    return y ^ (y >> 16);
}
unsigned f665(unsigned x)
{
    unsigned y = x * 0x3e0e3b5bu + 0x83c0e18bu;
    y ^= y >> 13;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x9a5a9269u; else y ^= 0xf59c3681u;
    y -= x >> 3;
    y *= 0x14e4b327u;
    return y ^ (y >> 16);
}
unsigned f666(unsigned x)
{
    unsigned y = x * 0x141b4681u + 0xe61834b9u;
    y ^= y >> 10;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x187500ffu; else y ^= 0x5293005fu;
    y -= x >> 7;
    y *= 0x5b2e4aadu;
    return y ^ (y >> 16);
}
unsigned f667(unsigned x)
{
    unsigned y = x * 0x1d5631d7u + 0xa2669c57u;
    y ^= y >> 10;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x6b9d4345u; else y ^= 0x070c8c2du;
    y -= x >> 4;
    y *= 0xaadb9563u;
    return y ^ (y >> 16);
}
unsigned f668(unsigned x)
{
    unsigned y = x * 0xb7afb6ddu + 0x09b013e5u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x4e266ebbu; else y ^= 0xd9f6016bu;
    y -= x >> 4;
    y *= 0x05ef64c9u;
    return y ^ (y >> 16);
}
unsigned f669(unsigned x)
{
    unsigned y = x * 0x57181b13u + 0xef6f32e3u;
    y ^= y >> 13;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xd26c04e1u; else y ^= 0x26ba8399u;
    y -= x >> 5;
    y *= 0xf2d8d65fu;
    return y ^ (y >> 16);
}
unsigned f670(unsigned x)
{
    unsigned y = x * 0x5aa98ff9u + 0x95e00cd1u;
    y ^= y >> 4;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x0ef35337u; else y ^= 0x92b91237u;
    y -= x >> 6;
    y *= 0xe9e3b3a5u;
    return y ^ (y >> 16);
}
unsigned f671(unsigned x)
{
    unsigned y = x * 0x2f95930fu + 0x2052112fu;
    y ^= y >> 9;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xfd87d33du; else y ^= 0xf19968c5u;
    y -= x >> 3;
    y *= 0xa99bd21bu;
    return y ^ (y >> 16);
}
unsigned f672(unsigned x)
{
    unsigned y = x * 0xab6d4dd5u + 0x5138eb7du;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0xccaa8a73u; else y ^= 0x20f7dec3u;
    y -= x >> 7;
    y *= 0x5d3b7341u;
    return y ^ (y >> 16);
}
unsigned f673(unsigned x)
{
    unsigned y = x * 0x701cf5cbu + 0xf374633bu;
    y ^= y >> 12;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xd96c6a59u; else y ^= 0x33a047b1u;
    y -= x >> 6;
    y *= 0x34fca497u;
    return y ^ (y >> 16);
}
unsigned f674(unsigned x)
{
    unsigned y = x * 0x3ab22c71u + 0x16073be9u;
    y ^= y >> 11;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x148bb06fu; else y ^= 0xb24fd30fu;
    y -= x >> 1;
    y *= 0x4ae59f9du;
    return y ^ (y >> 16);
}
unsigned f675(unsigned x)
{
    unsigned y = x * 0x62c55f47u + 0xa7351507u;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x686c4635u; else y ^= 0xf3b5ec5du;
    y -= x >> 1;
    y *= 0x9f6829d3u;
    return y ^ (y >> 16);
}
unsigned f676(unsigned x)
{
    unsigned y = x * 0x3b1e27cdu + 0xefbf4a15u;
    y ^= y >> 5;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xfe43212bu; else y ^= 0x072c1b1bu;
    y -= x >> 3;
    y *= 0x4febf4b9u;
    return y ^ (y >> 16);
}
unsigned f677(unsigned x)
{
    unsigned y = x * 0xa4eaab83u + 0x60b8d293u;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0xaf8ca2d1u; else y ^= 0x555ce2c9u;
    y -= x >> 4;
    y *= 0x161bfdcfu;
    return y ^ (y >> 16);
}
unsigned f678(unsigned x)
{
    unsigned y = x * 0xada1fbe9u + 0x06292201u;
    y ^= y >> 4;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xb5a5f8a7u; else y ^= 0x5fd1a2e7u;
    y -= x >> 4;
    y *= 0x518eee95u;
    return y ^ (y >> 16);
}
unsigned f679(unsigned x)
{
    unsigned y = x * 0xac69767fu + 0x2e7607dfu;
    y ^= y >> 13;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x74217c2du; else y ^= 0xdc1f76f5u;
    y -= x >> 6;
    y *= 0x86227c8bu;
    return y ^ (y >> 16);
}
unsigned f680(unsigned x)
{
    unsigned y = x * 0xb69524c5u + 0x624c8fadu;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x3b2e12e3u; else y ^= 0x392b1673u;
    y -= x >> 4;
    y *= 0x0821c931u;
    return y ^ (y >> 16);
}
unsigned f681(unsigned x)
{
    unsigned y = x * 0x9b9b1c3bu + 0x1280e0ebu;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xc6298e49u; else y ^= 0x5cbbb4e1u;
    y -= x >> 3;
    y *= 0xb40ec207u;
    return y ^ (y >> 16);
}
unsigned f682(unsigned x)
{
    unsigned y = x * 0x9791de61u + 0x591d1f19u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x37360bdfu; else y ^= 0x8554e1bfu;
    y -= x >> 3;
    y *= 0xbaa6808du;
    return y ^ (y >> 16);
}
unsigned f683(unsigned x)
{
    unsigned y = x * 0xc011b8b7u + 0x409749b7u;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x136a5525u; else y ^= 0xa80f688du;
    y -= x >> 3;
    y *= 0xea78aa43u;
    return y ^ (y >> 16);
}
unsigned f684(unsigned x)
{
    unsigned y = x * 0x8a1124bdu + 0x27e61c45u;
    y ^= y >> 10;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x7bf53f9bu; else y ^= 0xcbe930cbu;
    y -= x >> 1;
    y *= 0x2729d0a9u;
    return y ^ (y >> 16);
}
unsigned f685(unsigned x)
{
    unsigned y = x * 0xd81427f3u + 0x7becee43u;
    y ^= y >> 9;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x3f4c0cc1u; else y ^= 0xbbc41df9u;
    y -= x >> 5;
    y *= 0x1b38d13fu;
    return y ^ (y >> 16);
}
unsigned f686(unsigned x)
{
    unsigned y = x * 0x76c6b3d9u + 0x0e769331u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x923bca17u; else y ^= 0x5e0bef97u;
    y -= x >> 3;
    y *= 0x53df3585u;
    return y ^ (y >> 16);
}
unsigned f687(unsigned x)
{
    unsigned y = x * 0xfada05efu + 0x40b73a8fu;
    y ^= y >> 15;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xfb75b11du; else y ^= 0x04bb2125u;
    y -= x >> 7;
    y *= 0x0f6492fbu;
    return y ^ (y >> 16);
}
unsigned f688(unsigned x)
{
    unsigned y = x * 0x45bd07b5u + 0xf30d4fddu;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x6cee8753u; else y ^= 0x8a36ca23u;
    y -= x >> 5;
    y *= 0xc4fceb21u;
    return y ^ (y >> 16);
}
unsigned f689(unsigned x)
{
    unsigned y = x * 0xbf87aeabu + 0x25795a9bu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x5d28fe39u; else y ^= 0xff397e11u;
    y -= x >> 5;
    y *= 0x020a0b77u;
    return y ^ (y >> 16);
}
unsigned f690(unsigned x)
{
    unsigned y = x * 0x43315c51u + 0x5c04de49u;
    y ^= y >> 13;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x1f43134fu; else y ^= 0x7bc52c6fu;
    y -= x >> 7;
    y *= 0x5357ed7du;
    return y ^ (y >> 16);
}
unsigned f691(unsigned x)
{
    unsigned y = x * 0xfeea3e27u + 0xa0103a67u;
    y ^= y >> 14;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x6b5e7015u; else y ^= 0x40d400bdu;
    y -= x >> 1;
    y *= 0xc1ac16b3u;
    return y ^ (y >> 16);
}
unsigned f692(unsigned x)
{
    unsigned y = x * 0xd52fadadu + 0x4b3f8a75u;
    y ^= y >> 8;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x31bbca0bu; else y ^= 0x3240427bu;
    y -= x >> 4;
    y *= 0x9fbff899u;
    return y ^ (y >> 16);
}
unsigned f693(unsigned x)
{
    unsigned y = x * 0x4bf39063u + 0x1a7e85f3u;
    y ^= y >> 5;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x21a142b1u; else y ^= 0xb81b3529u;
    y -= x >> 4;
    y *= 0x347e50afu;
    return y ^ (y >> 16);
}
unsigned f694(unsigned x)
{
    unsigned y = x * 0x7deeb7c9u + 0x47536061u;
    y ^= y >> 14;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xf1e3c787u; else y ^= 0xbc6af847u;
    y -= x >> 6;
    y *= 0xdf1b8875u;
    return y ^ (y >> 16);
}
unsigned f695(unsigned x)
{
    unsigned y = x * 0xfef6415fu + 0x0378a93fu;
    y ^= y >> 10;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x23ab720du; else y ^= 0xae076755u;
    y -= x >> 6;
    y *= 0xdb61156bu;
    return y ^ (y >> 16);
}
unsigned f696(unsigned x)
{
    unsigned y = x * 0xe6ebf6a5u + 0x9e762c0du;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xd8cae7c3u; else y ^= 0xa30df9d3u;
    y -= x >> 4;
    y *= 0x7b43d911u;
    return y ^ (y >> 16);
}
unsigned f697(unsigned x)
{
    unsigned y = x * 0x6fa1ad1bu + 0x46b0d04bu;
    y ^= y >> 10;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x1dc1ba29u; else y ^= 0xd524a341u;
    y -= x >> 3;
    y *= 0xaf9d80e7u;
    return y ^ (y >> 16);
}
unsigned f698(unsigned x)
{
    unsigned y = x * 0x70c7a641u + 0xaf297979u;
    y ^= y >> 5;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xe441c6bfu; else y ^= 0x2f83b31fu;
    y -= x >> 3;
    y *= 0xc4a0e66du;
    return y ^ (y >> 16);
}
unsigned f699(unsigned x)
{
    unsigned y = x * 0xb9bdef97u + 0x58e2e717u;
    y ^= y >> 11;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x8dcf9705u; else y ^= 0x727eb4edu;
    y -= x >> 2;
    y *= 0x77616f23u;
    return y ^ (y >> 16);
}
unsigned f700(unsigned x)
{
    unsigned y = x * 0x83e0c29du + 0xc2a694a5u;
    y ^= y >> 3;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x7ed5c07bu; else y ^= 0xfa04502bu;
    y -= x >> 5;
    y *= 0xb0856c89u;
    return y ^ (y >> 16);
}
unsigned f701(unsigned x)
{
    unsigned y = x * 0x28a7e4d3u + 0xc3a099a3u;
    y ^= y >> 9;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x714344a1u; else y ^= 0x6c4d2859u;
    y -= x >> 5;
    y *= 0x6cfb7c1fu;
    return y ^ (y >> 16);
}
unsigned f702(unsigned x)
{
    unsigned y = x * 0x9db107b9u + 0xc50a8991u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x528cf0f7u; else y ^= 0xebb1bcf7u;
    y -= x >> 2;
    y *= 0x604ae765u;
    return y ^ (y >> 16);
}
unsigned f703(unsigned x)
{
    unsigned y = x * 0x258d28cfu + 0xdcdd53efu;
    y ^= y >> 15;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x13a9befdu; else y ^= 0xca5f4985u;
    y -= x >> 6;
    y *= 0xd4d703dbu;
    return y ^ (y >> 16);
}
unsigned f704(unsigned x)
{
    unsigned y = x * 0xd6e8f195u + 0xe742243du;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x22623433u; else y ^= 0xa063a583u;
    y -= x >> 3;
    y *= 0xed2d9301u;
    return y ^ (y >> 16);
}
unsigned f705(unsigned x)
{
    unsigned y = x * 0x4468178bu + 0x163a41fbu;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xfa0ac219u; else y ^= 0xf4482471u;
    y -= x >> 5;
    y *= 0xde382257u;
    return y ^ (y >> 16);
}
unsigned f706(unsigned x)
{
    unsigned y = x * 0x5e4bbc31u + 0xf6b5f0a9u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x8681262fu; else y ^= 0xd43375cfu;
    y -= x >> 7;
    y *= 0xb4e86b5du;
    return y ^ (y >> 16);
}
unsigned f707(unsigned x)
{
    unsigned y = x * 0xcbbbcd07u + 0x10124fc7u;
    y ^= y >> 13;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xa704c9f5u; else y ^= 0xb94a851du;
    y -= x >> 5;
    y *= 0xeab7b393u;
    return y ^ (y >> 16);
}
unsigned f708(unsigned x)
{
    unsigned y = x * 0x244b638du + 0xf6b63ad5u;
    y ^= y >> 10;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x274222ebu; else y ^= 0x48c859dbu;
    y -= x >> 3;
    y *= 0x23112c79u;
    return y ^ (y >> 16);
}
unsigned f709(unsigned x)
{
    unsigned y = x * 0xd3102543u + 0x5c462953u;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xb3a91291u; else y ^= 0xee04f789u;
    y -= x >> 7;
    y *= 0x187f538fu;
    return y ^ (y >> 16);
}
unsigned f710(unsigned x)
{
    unsigned y = x * 0xb364a3a9u + 0x47a70ec1u;
    y ^= y >> 5;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xd2e64667u; else y ^= 0x4e633da7u;
    y -= x >> 3;
    y *= 0xb3345255u;
    return y ^ (y >> 16);
}
unsigned f711(unsigned x)
{
    unsigned y = x * 0xd42dbc3fu + 0x9cc83a9fu;
    y ^= y >> 12;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x791797edu; else y ^= 0x2bddc7b5u;
    y -= x >> 5;
    y *= 0xab455e4bu;
    return y ^ (y >> 16);
}
unsigned f712(unsigned x)
{
    unsigned y = x * 0xf13af885u + 0x67ec386du;
    y ^= y >> 6;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x8a136ca3u; else y ^= 0xdcaacd33u;
    y -= x >> 6;
    y *= 0xa7b118f1u;
    return y ^ (y >> 16);
}
unsigned f713(unsigned x)
{
    unsigned y = x * 0x4b19edfbu + 0x69e8afabu;
    y ^= y >> 10;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x46db1609u; else y ^= 0xfe2f01a1u;
    y -= x >> 6;
    y *= 0xb008efc7u;
    return y ^ (y >> 16);
}
unsigned f714(unsigned x)
{
    unsigned y = x * 0x44749e21u + 0x1a9543d9u;
    y ^= y >> 15;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x5f10319fu; else y ^= 0xe737747fu;
    y -= x >> 1;
    y *= 0xb1557c4du;
    return y ^ (y >> 16);
}
unsigned f715(unsigned x)
{
    unsigned y = x * 0xc0d2d677u + 0x2c617477u;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xe20508e5u; else y ^= 0x8932714du;
    y -= x >> 6;
    y *= 0xf78de403u;
    return y ^ (y >> 16);
}
unsigned f716(unsigned x)
{
    unsigned y = x * 0x5b56907du + 0x7fc97d05u;
    y ^= y >> 8;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xc3bff15bu; else y ^= 0x59df5f8bu;
    y -= x >> 4;
    y *= 0x83ba3869u;
    return y ^ (y >> 16);
}
unsigned f717(unsigned x)
{
    unsigned y = x * 0x5ccb51b3u + 0xd7223503u;
    y ^= y >> 11;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xc909ac81u; else y ^= 0x76ada2b9u;
    y -= x >> 3;
    y *= 0x4398d6ffu;
    return y ^ (y >> 16);
}
unsigned f718(unsigned x)
{
    unsigned y = x * 0x8f208b99u + 0x6af3eff1u;
    y ^= y >> 12;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xa25ec7d7u; else y ^= 0xe8c27a57u;
    y -= x >> 4;
    y *= 0x125ec945u;
    return y ^ (y >> 16);
}
unsigned f719(unsigned x)
{
    unsigned y = x * 0xd926fbafu + 0x2cdc5d4fu;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x785bfcddu; else y ^= 0xb45de1e5u;
    y -= x >> 2;
    y *= 0x42eb24bbu;
    return y ^ (y >> 16);
}
unsigned f720(unsigned x)
{
    unsigned y = x * 0xa0290b75u + 0x02af689du;
    y ^= y >> 14;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x5cfd9113u; else y ^= 0xa01670e3u;
    y -= x >> 7;
    y *= 0xf2856ae1u;
    return y ^ (y >> 16);
}
unsigned f721(unsigned x)
{
    unsigned y = x * 0x75b6306bu + 0xfd4f195bu;
    y ^= y >> 6;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xabc9b5f9u; else y ^= 0x50243ad1u;
    y -= x >> 1;
    y *= 0xb7fee937u;
    return y ^ (y >> 16);
}
unsigned f722(unsigned x)
{
    unsigned y = x * 0x46b94c11u + 0x76727309u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x8fbde90fu; else y ^= 0xdfb2af2fu;
    y -= x >> 4;
    y *= 0x1dcf193du;
    return y ^ (y >> 16);
}
unsigned f723(unsigned x)
{
    unsigned y = x * 0x45b20be7u + 0x86535527u;
    y ^= y >> 8;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x589753d5u; else y ^= 0x7df1797du;
    y -= x >> 7;
    y *= 0xe6830073u;
    return y ^ (y >> 16);
}
unsigned f724(unsigned x)
{
    unsigned y = x * 0xd4a9496du + 0x55fb5b35u;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x31ce2bcbu; else y ^= 0x2e5c613bu;
    y -= x >> 6;
    y *= 0x11979059u;
    return y ^ (y >> 16);
}
unsigned f725(unsigned x)
{
    unsigned y = x * 0xf4386a23u + 0xe4a7bcb3u;
    y ^= y >> 14;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xdc5c1271u; else y ^= 0x937229e9u;
    y -= x >> 5;
    y *= 0x2397066fu;
    return y ^ (y >> 16);
}
unsigned f726(unsigned x)
{
    unsigned y = x * 0xe3bbbf89u + 0xd67c2d21u;
    y ^= y >> 5;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x71257547u; else y ^= 0x10d27307u;
    y -= x >> 6;
    y *= 0x07114c35u;
    return y ^ (y >> 16);
}
unsigned f727(unsigned x)
{
    unsigned y = x * 0xdb87e71fu + 0x407cbbffu;
    y ^= y >> 15;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x9c9dedcdu; else y ^= 0x857a9815u;
    y -= x >> 1;
    y *= 0x24c7572bu;
    return y ^ (y >> 16);
}
unsigned f728(unsigned x)
{
    unsigned y = x * 0xccba2a65u + 0x1186b4cdu;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x64ffa183u; else y ^= 0xd0999093u;
    y -= x >> 1;
    y *= 0xc02188d1u;
    return y ^ (y >> 16);
}
unsigned f729(unsigned x)
{
    unsigned y = x * 0x0afbdedbu + 0x21c07f0bu;
    y ^= y >> 7;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x132da1e9u; else y ^= 0x3332d001u;
    y -= x >> 5;
    y *= 0x69c90ea7u;
    return y ^ (y >> 16);
}
unsigned f730(unsigned x)
{
    unsigned y = x * 0x6350c601u + 0x09b87e39u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x73194c7fu; else y ^= 0xde8825dfu;
    y -= x >> 1;
    y *= 0x24fc422du;
    return y ^ (y >> 16);
}
unsigned f731(unsigned x)
{
    unsigned y = x * 0x97c86d57u + 0x182af1d7u;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x0342aac5u; else y ^= 0x8b029dadu;
    y -= x >> 1;
    y *= 0xdcf608e3u;
    return y ^ (y >> 16);
}
unsigned f732(unsigned x)
{
    unsigned y = x * 0x32aa8e5du + 0x0126d565u;
    y ^= y >> 12;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x03abd23bu; else y ^= 0x3d125eebu;
    y -= x >> 1;
    y *= 0xae803449u;
    return y ^ (y >> 16);
}
unsigned f733(unsigned x)
{
    unsigned y = x * 0x54766e93u + 0xa309c063u;
    y ^= y >> 9;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x53574461u; else y ^= 0x553d8d19u;
    y -= x >> 4;
    y *= 0x8688e1dfu;
    return y ^ (y >> 16);
}
unsigned f734(unsigned x)
{
    unsigned y = x * 0x36cd3f79u + 0x6d8ac651u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xe0294eb7u; else y ^= 0x1e5627b7u;
    y -= x >> 2;
    y *= 0x5952db25u;
    return y ^ (y >> 16);
}
unsigned f735(unsigned x)
{
    unsigned y = x * 0xcb1f7e8fu + 0x04cc56afu;
    y ^= y >> 3;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xc7c46abdu; else y ^= 0x308eea45u;
    y -= x >> 1;
    y *= 0xee98f59bu;
    return y ^ (y >> 16);
}
unsigned f736(unsigned x)
{
    unsigned y = x * 0xceb55555u + 0x962d1cfdu;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x58b89df3u; else y ^= 0xa1e72c43u;
    y -= x >> 1;
    y *= 0x9dbc72c1u;
    return y ^ (y >> 16);
}
unsigned f737(unsigned x)
{
    unsigned y = x * 0x1669f94bu + 0x6e4fe0bbu;
    y ^= y >> 14;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x9a1dd9d9u; else y ^= 0x0c25c131u;
    y -= x >> 1;
    y *= 0x89d66017u;
    return y ^ (y >> 16);
}
unsigned f738(unsigned x)
{
    unsigned y = x * 0x63320bf1u + 0xa7926569u;
    y ^= y >> 15;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x0c715befu; else y ^= 0x5e5ad88fu;
    y -= x >> 4;
    y *= 0xa843f71du;
    return y ^ (y >> 16);
}
unsigned f739(unsigned x)
{
    unsigned y = x * 0xf544fac7u + 0xadeb4a87u;
    y ^= y >> 12;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xa94e0db5u; else y ^= 0x2ba0ddddu;
    y -= x >> 2;
    y *= 0x4d05fd53u;
    return y ^ (y >> 16);
}
unsigned f740(unsigned x)
{
    unsigned y = x * 0xfe815f4du + 0xc8e6eb95u;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xf057e4abu; else y ^= 0x2294589bu;
    y -= x >> 5;
    y *= 0xcf0b2439u;
    return y ^ (y >> 16);
}
unsigned f741(unsigned x)
{
    unsigned y = x * 0x35645f03u + 0x4e3b4013u;
    y ^= y >> 3;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xbe724251u; else y ^= 0x80bacc49u;
    y -= x >> 3;
    y *= 0x433d694fu;
    return y ^ (y >> 16);
}
unsigned f742(unsigned x)
{
    unsigned y = x * 0xd0ac0b69u + 0x7f2abb81u;
    y ^= y >> 14;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xf1195427u; else y ^= 0x1ad09867u;
    y -= x >> 7;
    y *= 0xffea7615u;
    return y ^ (y >> 16);
}
unsigned f743(unsigned x)
{
    unsigned y = x * 0x507cc1ffu + 0xd0ae2d5fu;
    y ^= y >> 8;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x227673adu; else y ^= 0xe6b5d875u;
    y -= x >> 1;
    y *= 0xc2df000bu;
    return y ^ (y >> 16);
}
unsigned f744(unsigned x)
{
    unsigned y = x * 0x5ca18c45u + 0x6a1da12du;
    y ^= y >> 8;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x4b878663u; else y ^= 0x457243f3u;
    y -= x >> 3;
    y *= 0xa34d28b1u;
    return y ^ (y >> 16);
}
unsigned f745(unsigned x)
{
    unsigned y = x * 0xd83f7fbbu + 0x6fd03e6bu;
    y ^= y >> 4;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x80715dc9u; else y ^= 0x8b880e61u;
    y -= x >> 5;
    y *= 0x9d55dd87u;
    return y ^ (y >> 16);
}
unsigned f746(unsigned x)
{
    unsigned y = x * 0xca141de1u + 0x26eb2899u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x77d5175fu; else y ^= 0xe38dc73fu;
    y -= x >> 1;
    y *= 0x2fcd380du;
    return y ^ (y >> 16);
}
unsigned f747(unsigned x)
{
    unsigned y = x * 0x0d16b437u + 0x95575f37u;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xd0c07ca5u; else y ^= 0x92c73a0du;
    y -= x >> 5;
    y *= 0x6591ddc3u;
    return y ^ (y >> 16);
}
unsigned f748(unsigned x)
{
    unsigned y = x * 0x9814bc3du + 0xe4969dc5u;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x4391631bu; else y ^= 0x51354e4bu;
    y -= x >> 5;
    y *= 0x6a8f6029u;
    return y ^ (y >> 16);
}
unsigned f749(unsigned x)
{
    unsigned y = x * 0xbba13b73u + 0xefef3bc3u;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xc8e40c41u; else y ^= 0xbe54e779u;
    y -= x >> 1;
    y *= 0xa9439cbfu;
    return y ^ (y >> 16);
}
unsigned f750(unsigned x)
{
    unsigned y = x * 0xac6f2359u + 0xf6270cb1u;
    y ^= y >> 15;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x76648597u; else y ^= 0x7184c517u;
    y -= x >> 1;
    y *= 0x105f1d05u;
    return y ^ (y >> 16);
}
unsigned f751(unsigned x)
{
    unsigned y = x * 0x3ceeb16fu + 0xd4c5400fu;
    y ^= y >> 14;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x0c1b089du; else y ^= 0xa8ca62a5u;
    y -= x >> 1;
    y *= 0xb8d8767bu;
    return y ^ (y >> 16);
}
unsigned f752(unsigned x)
{
    unsigned y = x * 0x7bc5cf35u + 0x6e93415du;
    y ^= y >> 3;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x1d8b5ad3u; else y ^= 0x9a6dd7a3u;
    y -= x >> 7;
    y *= 0x638aaaa1u;
    return y ^ (y >> 16);
}
unsigned f753(unsigned x)
{
    unsigned y = x * 0x357b722bu + 0x58d4981bu;
    y ^= y >> 6;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x18bf2db9u; else y ^= 0xdda4b791u;
    y -= x >> 4;
    y *= 0x5a3686f7u;
    return y ^ (y >> 16);
}
unsigned f754(unsigned x)
{
    unsigned y = x * 0xc66dfbd1u + 0x926dc7c9u;
    y ^= y >> 8;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x5a137ecfu; else y ^= 0xac43f1efu;
    y -= x >> 3;
    y *= 0xda7f04fdu;
    return y ^ (y >> 16);
}
unsigned f755(unsigned x)
{
    unsigned y = x * 0x6eec99a7u + 0x4df22fe7u;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xae60f795u; else y ^= 0xdb30b23du;
    y -= x >> 5;
    y *= 0x8238aa33u;
    return y ^ (y >> 16);
}
unsigned f756(unsigned x)
{
    unsigned y = x * 0x260ba52du + 0xab50ebf5u;
    y ^= y >> 15;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x4dd74d8bu; else y ^= 0xc1083ffbu;
    y -= x >> 1;
    y *= 0xeb23e819u;
    return y ^ (y >> 16);
}
unsigned f757(unsigned x)
{
    unsigned y = x * 0xe88c03e3u + 0x0f98b373u;
    y ^= y >> 13;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x28a3a231u; else y ^= 0xca36dea9u;
    y -= x >> 1;
    y *= 0xf0ea7c2fu;
    return y ^ (y >> 16);
}
unsigned f758(unsigned x)
{
    unsigned y = x * 0x67ed8749u + 0x890ab9e1u;
    y ^= y >> 4;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x8339e307u; else y ^= 0x9f75adc7u;
    y -= x >> 3;
    y *= 0xaef7cff5u;
    return y ^ (y >> 16);
}
unsigned f759(unsigned x)
{
    unsigned y = x * 0xfa844cdfu + 0xcb748ebfu;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x0ad9298du; else y ^= 0x776788d5u;
    y -= x >> 5;
    y *= 0x4c8458ebu;
    return y ^ (y >> 16);
}
unsigned f760(unsigned x)
{
    unsigned y = x * 0x70291e25u + 0xbc88fd8du;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xeba31b43u; else y ^= 0xddcce753u;
    y -= x >> 5;
    y *= 0xdbebf891u;
    return y ^ (y >> 16);
}
unsigned f761(unsigned x)
{
    unsigned y = x * 0x27dcd09bu + 0xb1afedcbu;
    y ^= y >> 11;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xb85e49a9u; else y ^= 0xda86bcc1u;
    y -= x >> 7;
    y *= 0x17275c67u;
    return y ^ (y >> 16);
}
unsigned f762(unsigned x)
{
    unsigned y = x * 0x2176a5c1u + 0x588542f9u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x50bb923fu; else y ^= 0x6060589fu;
    y -= x >> 6;
    y *= 0x4e005dedu;
    return y ^ (y >> 16);
}
unsigned f763(unsigned x)
{
    unsigned y = x * 0xfb35ab17u + 0x38febc97u;
    y ^= y >> 14;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x15b67e85u; else y ^= 0x3758466du;
    y -= x >> 1;
    y *= 0x9b5962a3u;
    return y ^ (y >> 16);
}
unsigned f764(unsigned x)
{
    unsigned y = x * 0x85cd1a1du + 0xc3f0d625u;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xd468a3fbu; else y ^= 0x9fe02dabu;
    y -= x >> 7;
    y *= 0x1d9fbc09u;
    return y ^ (y >> 16);
}
unsigned f765(unsigned x)
{
    unsigned y = x * 0x0a43b853u + 0x626aa723u;
    y ^= y >> 14;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x8e680421u; else y ^= 0xa44bb1d9u;
    y -= x >> 6;
    y *= 0xab41079fu;
    return y ^ (y >> 16);
}
unsigned f766(unsigned x)
{
    unsigned y = x * 0x33be3739u + 0xea20c311u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xdb886c77u; else y ^= 0xe3665277u;
    y -= x >> 7;
    y *= 0xfebb8ee5u;
    return y ^ (y >> 16);
}
unsigned f767(unsigned x)
{
    unsigned y = x * 0xfc0c944fu + 0xa8df196fu;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xbb97d67du; else y ^= 0x82e84b05u;
    y -= x >> 4;
    y *= 0xcea1a75bu;
    return y ^ (y >> 16);
}
unsigned f768(unsigned x)
{
    unsigned y = x * 0xac927915u + 0xd4b9d5bdu;
    y ^= y >> 7;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x7f6dc7b3u; else y ^= 0x5a427303u;
    y -= x >> 4;
    y *= 0x64a81281u;
    return y ^ (y >> 16);
}
unsigned f769(unsigned x)
{
    unsigned y = x * 0x2de29b0bu + 0x08753f7bu;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xa765b199u; else y ^= 0x35f91df1u;
    y -= x >> 1;
    y *= 0x3b975dd7u;
    return y ^ (y >> 16);
}
unsigned f770(unsigned x)
{
    unsigned y = x * 0x2f251bb1u + 0x7b5c9a29u;
    y ^= y >> 8;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x621c51afu; else y ^= 0xc185fb4fu;
    y -= x >> 1;
    y *= 0xa6b842ddu;
    return y ^ (y >> 16);
}
unsigned f771(unsigned x)
{
    unsigned y = x * 0x5320e887u + 0x49800547u;
    y ^= y >> 8;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x69081175u; else y ^= 0x2178f69du;
    y -= x >> 3;
    y *= 0xb6130713u;
    return y ^ (y >> 16);
}
unsigned f772(unsigned x)
{
    unsigned y = x * 0x3b801b0du + 0x55115c55u;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x8144666bu; else y ^= 0x0150175bu;
    y -= x >> 6;
    y *= 0x2199dbf9u;
    return y ^ (y >> 16);
}
unsigned f773(unsigned x)
{
    unsigned y = x * 0x2ba758c3u + 0x7b5816d3u;
    y ^= y >> 10;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x95a83211u; else y ^= 0xc03e6109u;
    y -= x >> 5;
    y *= 0x32163f0fu;
    return y ^ (y >> 16);
}
unsigned f774(unsigned x)
{
    unsigned y = x * 0xc3383329u + 0xf7742841u;
    y ^= y >> 6;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x63ff21e7u; else y ^= 0xedd9b327u;
    y -= x >> 7;
    y *= 0x117159d5u;
    return y ^ (y >> 16);
}
unsigned f775(unsigned x)
{
    unsigned y = x * 0x2d1687bfu + 0x4ae7e01fu;
    y ^= y >> 14;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xc1fe0f6du; else y ^= 0x5b67a935u;
    y -= x >> 2;
    y *= 0xd4af61cbu;
    return y ^ (y >> 16);
}
unsigned f776(unsigned x)
{
    unsigned y = x * 0xc288e005u + 0xcfa0c9edu;
    y ^= y >> 5;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xbf4a6023u; else y ^= 0x18417ab3u;
    y -= x >> 3;
    y *= 0xa0b5f871u;
    return y ^ (y >> 16);
}
unsigned f777(unsigned x)
{
    unsigned y = x * 0xbacbd17bu + 0xa0f78d2bu;
    y ^= y >> 14;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x10ac6589u; else y ^= 0xaf86db21u;
    y -= x >> 6;
    y *= 0xafb58b47u;
    return y ^ (y >> 16);
}
unsigned f778(unsigned x)
{
    unsigned y = x * 0xbe305da1u + 0xc0decd59u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x6d44bd1fu; else y ^= 0x5b17d9ffu;
    y -= x >> 7;
    y *= 0x67cdb3cdu;
    return y ^ (y >> 16);
}
unsigned f779(unsigned x)
{
    unsigned y = x * 0x489d51f7u + 0xb43909f7u;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x895cb065u; else y ^= 0x8b8dc2cdu;
    y -= x >> 3;
    y *= 0x54449783u;
    return y ^ (y >> 16);
}
unsigned f780(unsigned x)
{
    unsigned y = x * 0x620ba7fdu + 0x350d7e85u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x532994dbu; else y ^= 0x8eaafd0bu;
    y -= x >> 6;
    y *= 0x596947e9u;
    return y ^ (y >> 16);
}
unsigned f781(unsigned x)
{
    unsigned y = x * 0x8455e533u + 0x7b140283u;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xb49b2c01u; else y ^= 0x3579ec39u;
    y -= x >> 7;
    y *= 0x17f9227fu;
    return y ^ (y >> 16);
}
unsigned f782(unsigned x)
{
    unsigned y = x * 0x3c727b19u + 0xeacfe971u;
    y ^= y >> 8;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x920d0357u; else y ^= 0x9112cfd7u;
    y -= x >> 6;
    y *= 0xd7a030c5u;
    return y ^ (y >> 16);
}
unsigned f783(unsigned x)
{
    unsigned y = x * 0x61f1272fu + 0x2931e2cfu;
    y ^= y >> 8;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xb872d45du; else y ^= 0x20c0a365u;
    y -= x >> 4;
    y *= 0xa8ec883bu;
    return y ^ (y >> 16);
}
unsigned f784(unsigned x)
{
    unsigned y = x * 0x525352f5u + 0x8d78da1du;
    y ^= y >> 10;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x1e57e493u; else y ^= 0x8dfcfe63u;
    y -= x >> 3;
    y *= 0x6dccaa61u;
    return y ^ (y >> 16);
}
unsigned f785(unsigned x)
{
    unsigned y = x * 0xa69773ebu + 0x24c9d6dbu;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0xf1c96579u; else y ^= 0x427af451u;
    y -= x >> 7;
    y *= 0x4c70e4b7u;
    return y ^ (y >> 16);
}
unsigned f786(unsigned x)
{
    unsigned y = x * 0x080f6b91u + 0xe2b6dc89u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x9a03d48fu; else y ^= 0x3238f4afu;
    y -= x >> 1;
    y *= 0x6b27b0bdu;
    return y ^ (y >> 16);
}
unsigned f787(unsigned x)
{
    unsigned y = x * 0x4e59e767u + 0x9faccaa7u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xc67b5b55u; else y ^= 0x0f51aafdu;
    y -= x >> 7;
    y *= 0xe48d13f3u;
    return y ^ (y >> 16);
}
unsigned f788(unsigned x)
{
    unsigned y = x * 0x9b16c0edu + 0x1a003cb5u;
    y ^= y >> 14;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x0d972f4bu; else y ^= 0x3703debbu;
    y -= x >> 2;
    y *= 0x5a24ffd9u;
    return y ^ (y >> 16);
}
unsigned f789(unsigned x)
{
    unsigned y = x * 0xe8ae5da3u + 0xc0116a33u;
    y ^= y >> 12;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x2c37f1f1u; else y ^= 0xef295369u;
    y -= x >> 6;
    y *= 0x9838b1efu;
    return y ^ (y >> 16);
}
unsigned f790(unsigned x)
{
    unsigned y = x * 0x28440f09u + 0x89bf06a1u;
    y ^= y >> 15;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xdbe110c7u; else y ^= 0x7114a887u;
    y -= x >> 3;
    y *= 0x108f13b5u;
    return y ^ (y >> 16);
}
unsigned f791(unsigned x)
{
    unsigned y = x * 0xc7ab729fu + 0x0520217fu;
    y ^= y >> 13;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x201d254du; else y ^= 0xb28e3995u;
    y -= x >> 3;
    y *= 0xba581aabu;
    return y ^ (y >> 16);
}
unsigned f792(unsigned x)
{
    unsigned y = x * 0xfaf8d1e5u + 0xe63d064du;
    y ^= y >> 5;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x0c755503u; else y ^= 0x4f67fe13u;
    y -= x >> 5;
    y *= 0xd4632851u;
    return y ^ (y >> 16);
}
unsigned f793(unsigned x)
{
    unsigned y = x * 0x9e04825bu + 0x533f1c8bu;
    y ^= y >> 9;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x0b13b169u; else y ^= 0x55e06981u;
    y -= x >> 1;
    y *= 0x4b786a27u;
    return y ^ (y >> 16);
}
unsigned f794(unsigned x)
{
    unsigned y = x * 0xa0f94581u + 0xbe4fc7b9u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xc8e897ffu; else y ^= 0x75cc4b5fu;
    y -= x >> 5;
    y *= 0xd16d39adu;
    return y ^ (y >> 16);
}
unsigned f795(unsigned x)
{
    unsigned y = x * 0xe7c5a8d7u + 0xd41e4757u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xceeb1245u; else y ^= 0x1e3faf2du;
    y -= x >> 3;
    y *= 0x324b7c63u;
    return y ^ (y >> 16);
}
unsigned f796(unsigned x)
{
    unsigned y = x * 0xff0865ddu + 0xc9c496e5u;
    y ^= y >> 5;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xa8cc35bbu; else y ^= 0xdf2dbc6bu;
    y -= x >> 7;
    y *= 0xdba403c9u;
    return y ^ (y >> 16);
}
unsigned f797(unsigned x)
{
    unsigned y = x * 0x39cfc213u + 0x96834de3u;
    y ^= y >> 3;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xf83583e1u; else y ^= 0xdc379699u;
    y -= x >> 3;
    y *= 0x06e3ed5fu;
    return y ^ (y >> 16);
}
unsigned f798(unsigned x)
{
    unsigned y = x * 0x6243eef9u + 0x558c7fd1u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x286a4a37u; else y ^= 0xb3a23d37u;
    y -= x >> 3;
    y *= 0x3a4502a5u;
    return y ^ (y >> 16);
}
unsigned f799(unsigned x)
{
    unsigned y = x * 0x54146a0fu + 0x99d59c2fu;
    y ^= y >> 15;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x50e4023du; else y ^= 0xe02b6bc5u;
    y -= x >> 6;
    y *= 0x0cb1191bu;
    return y ^ (y >> 16);
}
unsigned f800(unsigned x)
{
    unsigned y = x * 0x4a405cd5u + 0xd9a84e7du;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x6641b173u; else y ^= 0xbe3579c3u;
    y -= x >> 2;
    y *= 0xf7b07241u;
    return y ^ (y >> 16);
}
unsigned f801(unsigned x)
{
    unsigned y = x * 0x9291fccbu + 0xb16a5e3bu;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0xcfa24959u; else y ^= 0xec823ab1u;
    y -= x >> 4;
    y *= 0xb73b1b97u;
    return y ^ (y >> 16);
}
unsigned f802(unsigned x)
{
    unsigned y = x * 0x67e4eb71u + 0x84d48ee9u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x0342076fu; else y ^= 0x2e74de0fu;
    y -= x >> 7;
    y *= 0xf2054e9du;
    return y ^ (y >> 16);
}
unsigned f803(unsigned x)
{
    unsigned y = x * 0x190f9647u + 0x6b908007u;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x9ff2d535u; else y ^= 0x3192cf5du;
    y -= x >> 7;
    y *= 0xd59ed0d3u;
    return y ^ (y >> 16);
}
unsigned f804(unsigned x)
{
    unsigned y = x * 0x0d0796cdu + 0x49f58d15u;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0xc1c7a82bu; else y ^= 0x11bb961bu;
    y -= x >> 2;
    y *= 0xa87d53b9u;
    return y ^ (y >> 16);
}
unsigned f805(unsigned x)
{
    unsigned y = x * 0xd5991283u + 0xe85cad93u;
    y ^= y >> 11;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xbf0ae1d1u; else y ^= 0x1f4fb5c9u;
    y -= x >> 1;
    y *= 0x40c9d4cfu;
    return y ^ (y >> 16);
}
unsigned f806(unsigned x)
{
    unsigned y = x * 0x08c91ae9u + 0xbb435501u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x3f57afa7u; else y ^= 0xb03e8de7u;
    y -= x >> 7;
    y *= 0x8188fd95u;
    return y ^ (y >> 16);
}
unsigned f807(unsigned x)
{
    unsigned y = x * 0x35bb0d7fu + 0x4c3552dfu;
    y ^= y >> 13;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x696e6b2du; else y ^= 0x98b339f5u;
    y -= x >> 2;
    y *= 0xa876838bu;
    return y ^ (y >> 16);
}
unsigned f808(unsigned x)
{
    unsigned y = x * 0xacb0f3c5u + 0xbf35b2adu;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xe51bf9e3u; else y ^= 0xb9d87173u;
    y -= x >> 2;
    y *= 0x05ab8831u;
    return y ^ (y >> 16);
}
unsigned f809(unsigned x)
{
    unsigned y = x * 0x2a7ee33bu + 0x3a1e9bebu;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x554c2d49u; else y ^= 0xd4eb67e1u;
    y -= x >> 3;
    y *= 0xdae7f907u;
    return y ^ (y >> 16);
}
unsigned f810(unsigned x)
{
    unsigned y = x * 0x76895d61u + 0xeb303219u;
    y ^= y >> 13;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xeb1f22dfu; else y ^= 0xee95acbfu;
    y -= x >> 7;
    y *= 0x4b16ef8du;
    return y ^ (y >> 16);
}
unsigned f811(unsigned x)
{
    unsigned y = x * 0xd726afb7u + 0x81c674b7u;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x7599a425u; else y ^= 0xfa460b8du;
    y -= x >> 4;
    y *= 0xa3661143u;
    return y ^ (y >> 16);
}
unsigned f812(unsigned x)
{
    unsigned y = x * 0x9afb53bdu + 0x0fee1f45u;
    y ^= y >> 15;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x0a48869bu; else y ^= 0xaf006bcbu;
    y -= x >> 7;
    y *= 0x8e07efa9u;
    return y ^ (y >> 16);
}
unsigned f813(unsigned x)
{
    unsigned y = x * 0x06a94ef3u + 0xed508943u;
    y ^= y >> 3;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xc1ef0bc1u; else y ^= 0x3edcb0f9u;
    y -= x >> 1;
    y *= 0x1b79683fu;
    return y ^ (y >> 16);
}
unsigned f814(unsigned x)
{
    unsigned y = x * 0x6cea92d9u + 0x43ae8631u;
    y ^= y >> 4;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x39184117u; else y ^= 0xa02c9a97u;
    y -= x >> 2;
    y *= 0xb1e20485u;
    return y ^ (y >> 16);
}
unsigned f815(unsigned x)
{
    unsigned y = x * 0x43ee5cefu + 0xdae2458fu;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x3f23601du; else y ^= 0x1b00a425u;
    y -= x >> 7;
    y *= 0x0ae759fbu;
    return y ^ (y >> 16);
}
unsigned f816(unsigned x)
{
    unsigned y = x * 0x5d9196b5u + 0x762032ddu;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x8f232e53u; else y ^= 0x4f83e523u;
    y -= x >> 6;
    y *= 0x270b6a21u;
    return y ^ (y >> 16);
}
unsigned f817(unsigned x)
{
    unsigned y = x * 0x30ca35abu + 0x0deed59bu;
    y ^= y >> 14;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x44a85d39u; else y ^= 0xd966f111u;
    y -= x >> 7;
    y *= 0xb26e0277u;
    return y ^ (y >> 16);
}
unsigned f818(unsigned x)
{
    unsigned y = x * 0x115d9b51u + 0x5a0db149u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x2b4eea4fu; else y ^= 0x8251b76fu;
    y -= x >> 1;
    y *= 0x71891c7du;
    return y ^ (y >> 16);
}
unsigned f819(unsigned x)
{
    unsigned y = x * 0x77b9f527u + 0xe4432567u;
    y ^= y >> 12;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xbaa67f15u; else y ^= 0x911463bdu;
    y -= x >> 6;
    y *= 0x1d403db3u;
    return y ^ (y >> 16);
}
unsigned f820(unsigned x)
{
    unsigned y = x * 0xc58a9cadu + 0x30c94d75u;
    y ^= y >> 13;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xb8cdd10bu; else y ^= 0x9d0f3d7bu;
    y -= x >> 5;
    y *= 0x4c5ad799u;
    return y ^ (y >> 16);
}
unsigned f821(unsigned x)
{
    unsigned y = x * 0x745f7763u + 0xdad1e0f3u;
    y ^= y >> 15;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xccd901b1u; else y ^= 0x55098829u;
    y -= x >> 6;
    y *= 0xd541a7afu;
    return y ^ (y >> 16);
}
unsigned f822(unsigned x)
{
    unsigned y = x * 0x027f56c9u + 0xc3591361u;
    y ^= y >> 9;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xeedafe87u; else y ^= 0x4e6f6347u;
    y -= x >> 7;
    y *= 0x25971775u;
    return y ^ (y >> 16);
}
unsigned f823(unsigned x)
{
    unsigned y = x * 0x6ebd585fu + 0x0e3f743fu;
    y ^= y >> 3;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x4e29e10du; else y ^= 0x25aeaa55u;
    y -= x >> 3;
    y *= 0x96029c6bu;
    return y ^ (y >> 16);
}
unsigned f824(unsigned x)
{
    unsigned y = x * 0x56e945a5u + 0x9562cf0du;
    y ^= y >> 4;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x27364ec3u; else y ^= 0x6a2ad4d3u;
    y -= x >> 2;
    y *= 0x6f471811u;
    return y ^ (y >> 16);
}
unsigned f825(unsigned x)
{
    unsigned y = x * 0x0532f41bu + 0x232e0b4bu;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xc90dd929u; else y ^= 0xefffd641u;
    y -= x >> 1;
    y *= 0x5a7c37e7u;
    return y ^ (y >> 16);
}
unsigned f826(unsigned x)
{
    unsigned y = x * 0x9798a541u + 0x1dd80c79u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xe7605dbfu; else y ^= 0x9f8bfe1fu;
    y -= x >> 6;
    y *= 0x0102d56du;
    return y ^ (y >> 16);
}
unsigned f827(unsigned x)
{
    unsigned y = x * 0x21386697u + 0xc2499217u;
    y ^= y >> 12;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xf8a06605u; else y ^= 0xa678d7edu;
    y -= x >> 2;
    y *= 0xe18c5623u;
    return y ^ (y >> 16);
}
unsigned f828(unsigned x)
{
    unsigned y = x * 0xe01c719du + 0x916217a5u;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xf896877bu; else y ^= 0x77bb0b2bu;
    y -= x >> 3;
    y *= 0x864d0b89u;
    return y ^ (y >> 16);
}
unsigned f829(unsigned x)
{
    unsigned y = x * 0x92da8bd3u + 0x9413b4a3u;
    y ^= y >> 13;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x267fc3a1u; else y ^= 0x3fc13b59u;
    y -= x >> 1;
    y *= 0x8531931fu;
    return y ^ (y >> 16);
}
unsigned f830(unsigned x)
{
    unsigned y = x * 0x501e66b9u + 0x8a8dfc91u;
    y ^= y >> 5;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x6a8ee7f7u; else y ^= 0xc7c9e7f7u;
    y -= x >> 2;
    y *= 0xb5af3665u;
    return y ^ (y >> 16);
}
unsigned f831(unsigned x)
{
    unsigned y = x * 0x2ef6ffcfu + 0x686fdeefu;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xa968edfdu; else y ^= 0x27184c85u;
    y -= x >> 4;
    y *= 0x00874adbu;
    return y ^ (y >> 16);
}
unsigned f832(unsigned x)
{
    unsigned y = x * 0x417f0095u + 0x9bb8873du;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x9cf45b33u; else y ^= 0x82804083u;
    y -= x >> 6;
    y *= 0xcc959201u;
    return y ^ (y >> 16);
}
unsigned f833(unsigned x)
{
    unsigned y = x * 0x0c381e8bu + 0xf5ef3cfbu;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x8093a119u; else y ^= 0x6a811771u;
    y -= x >> 4;
    y *= 0x80819957u;
    return y ^ (y >> 16);
}
unsigned f834(unsigned x)
{
    unsigned y = x * 0x73317b31u + 0x96ba43a9u;
    y ^= y >> 14;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x2ba27d2fu; else y ^= 0x95e780cfu;
    y -= x >> 2;
    y *= 0x8beb1a5du;
    return y ^ (y >> 16);
}
unsigned f835(unsigned x)
{
    unsigned y = x * 0x3ad10407u + 0x5cdcbac7u;
    y ^= y >> 14;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xc7ce58f5u; else y ^= 0xb2ae681du;
    y -= x >> 1;
    y *= 0x1b695a93u;
    return y ^ (y >> 16);
}
unsigned f836(unsigned x)
{
    unsigned y = x * 0x64d7d28du + 0x16537dd5u;
    y ^= y >> 13;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x59a1a9ebu; else y ^= 0x4096d4dbu;
    y -= x >> 6;
    y *= 0xb1758b79u;
    return y ^ (y >> 16);
}
unsigned f837(unsigned x)
{
    unsigned y = x * 0x12f98c43u + 0x5a090453u;
    y ^= y >> 7;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x805a5191u; else y ^= 0xd0aeca89u;
    y -= x >> 2;
    y *= 0x8b182a8fu;
    return y ^ (y >> 16);
}
unsigned f838(unsigned x)
{
    unsigned y = x * 0xdf1ec2a9u + 0x955841c1u;
    y ^= y >> 13;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x56e2fd67u; else y ^= 0x0abf28a7u;
    y -= x >> 2;
    y *= 0xa9f16155u;
    return y ^ (y >> 16);
}
unsigned f839(unsigned x)
{
    unsigned y = x * 0xf62a533fu + 0xd556859fu;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xea8786edu; else y ^= 0x6d588ab5u;
    y -= x >> 7;
    y *= 0xc5f4654bu;
    return y ^ (y >> 16);
}
unsigned f840(unsigned x)
{
    unsigned y = x * 0x64d9c785u + 0x1f9c5b6du;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x7cbc53a3u; else y ^= 0x4ef72833u;
    y -= x >> 7;
    y *= 0xf7edd7f1u;
    return y ^ (y >> 16);
}
unsigned f841(unsigned x)
{
    unsigned y = x * 0x1f18b4fbu + 0x38056aabu;
    y ^= y >> 14;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x6c10b509u; else y ^= 0x2675b4a1u;
    y -= x >> 7;
    y *= 0xd2ad26c7u;
    return y ^ (y >> 16);
}
unsigned f842(unsigned x)
{
    unsigned y = x * 0x08df1d21u + 0x689f56d9u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x5d24489fu; else y ^= 0xfec73f7fu;
    y -= x >> 2;
    y *= 0x8b68eb4du;
    return y ^ (y >> 16);
}
unsigned f843(unsigned x)
{
    unsigned y = x * 0xdc72cd77u + 0xb6bf9f77u;
    y ^= y >> 10;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xbf3757e5u; else y ^= 0x25b0144du;
    y -= x >> 6;
    y *= 0xf2b64b03u;
    return y ^ (y >> 16);
}
unsigned f844(unsigned x)
{
    unsigned y = x * 0xe4a3bf7du + 0xd3f88005u;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x40ae385bu; else y ^= 0x0ef59a8bu;
    y -= x >> 1;
    y *= 0x062b5769u;
    return y ^ (y >> 16);
}
unsigned f845(unsigned x)
{
    unsigned y = x * 0x525b78b3u + 0x7b64d003u;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xe69fab81u; else y ^= 0xfd3d35b9u;
    y -= x >> 7;
    y *= 0xff846dffu;
    return y ^ (y >> 16);
}
unsigned f846(unsigned x)
{
    unsigned y = x * 0x2b976a99u + 0xbb82e2f1u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x6f463ed7u; else y ^= 0xb7922557u;
    y -= x >> 7;
    y *= 0xa8e49845u;
    return y ^ (y >> 16);
}
unsigned f847(unsigned x)
{
    unsigned y = x * 0x9ea652afu + 0x5a96684fu;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x21ecabddu; else y ^= 0x564a64e5u;
    y -= x >> 4;
    y *= 0x9688ebbbu;
    return y ^ (y >> 16);
}
unsigned f848(unsigned x)
{
    unsigned y = x * 0x97409a75u + 0xff494b9du;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x5fad3813u; else y ^= 0x73c28be3u;
    y -= x >> 6;
    y *= 0x6506e9e1u;
    return y ^ (y >> 16);
}
unsigned f849(unsigned x)
{
    unsigned y = x * 0xfbd3b76bu + 0x8103945bu;
    y ^= y >> 9;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xdf1c14f9u; else y ^= 0xbd28add1u;
    y -= x >> 4;
    y *= 0x6fede037u;
    return y ^ (y >> 16);
}
unsigned f850(unsigned x)
{
    unsigned y = x * 0xa8188b11u + 0xab324609u;
    y ^= y >> 6;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xa9b4c00fu; else y ^= 0x6d4e3a2fu;
    y -= x >> 2;
    y *= 0x4f63483du;
    return y ^ (y >> 16);
}
unsigned f851(unsigned x)
{
    unsigned y = x * 0x3eccc2e7u + 0x44754027u;
    y ^= y >> 3;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x64a262d5u; else y ^= 0x9738dc7du;
    y -= x >> 5;
    y *= 0xfc122773u;
    return y ^ (y >> 16);
}
unsigned f852(unsigned x)
{
    unsigned y = x * 0xf727386du + 0x3e6c1e35u;
    y ^= y >> 12;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x573b32cbu; else y ^= 0xbfea5c3bu;
    y -= x >> 1;
    y *= 0x6f856f59u;
    return y ^ (y >> 16);
}
unsigned f853(unsigned x)
{
    unsigned y = x * 0xcb5f5123u + 0x049a17b3u;
    y ^= y >> 4;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xb046d171u; else y ^= 0x0e977ce9u;
    y -= x >> 7;
    y *= 0x23c55d6fu;
    return y ^ (y >> 16);
}
unsigned f854(unsigned x)
{
    unsigned y = x * 0x945f5e89u + 0xe098e021u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xefe7ac47u; else y ^= 0xc045de07u;
    y -= x >> 2;
    y *= 0xa7cfdb35u;
    return y ^ (y >> 16);
}
unsigned f855(unsigned x)
{
    unsigned y = x * 0xdb79fe1fu + 0xc79286ffu;
    y ^= y >> 3;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0xc6bf5ccdu; else y ^= 0x7f88db15u;
    y -= x >> 3;
    y *= 0xc743de2bu;
    return y ^ (y >> 16);
}
unsigned f856(unsigned x)
{
    unsigned y = x * 0x2dba7965u + 0x90ba57cdu;
    y ^= y >> 9;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x5ba60883u; else y ^= 0x32d56b93u;
    y -= x >> 3;
    y *= 0x3257c7d1u;
    return y ^ (y >> 16);
}
unsigned f857(unsigned x)
{
    unsigned y = x * 0xb52825dbu + 0xfe3cba0bu;
    y ^= y >> 11;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x700cc0e9u; else y ^= 0xb3a50301u;
    y -= x >> 1;
    y *= 0x57f2c5a7u;
    return y ^ (y >> 16);
}
unsigned f858(unsigned x)
{
    unsigned y = x * 0x7b14c501u + 0x19de1139u;
    y ^= y >> 13;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x77e2e37fu; else y ^= 0x1e5f70dfu;
    y -= x >> 4;
    y *= 0xee81312du;
    return y ^ (y >> 16);
}
unsigned f859(unsigned x)
{
    unsigned y = x * 0x2b4de457u + 0x9c409cd7u;
    y ^= y >> 3;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x1c9679c5u; else y ^= 0xf6c3c0adu;
    y -= x >> 1;
    y *= 0xa8dbefe3u;
    return y ^ (y >> 16);
}
unsigned f860(unsigned x)
{
    unsigned y = x * 0x2ac93d5du + 0x59895865u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0xfb87993bu; else y ^= 0xa64819ebu;
    y -= x >> 3;
    y *= 0x7b5ad349u;
    return y ^ (y >> 16);
}
unsigned f861(unsigned x)
{
    unsigned y = x * 0x85241593u + 0x6fdbdb63u;
    y ^= y >> 9;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x6f06c361u; else y ^= 0xd1a8a019u;
    y -= x >> 4;
    y *= 0xd1e9f8dfu;
    return y ^ (y >> 16);
}
unsigned f862(unsigned x)
{
    unsigned y = x * 0x4b0d9e79u + 0x23e53951u;
    y ^= y >> 12;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x05b645b7u; else y ^= 0x189d52b7u;
    y -= x >> 6;
    y *= 0xdaba2a25u;
    return y ^ (y >> 16);
}
unsigned f863(unsigned x)
{
    unsigned y = x * 0xa874558fu + 0x656de1afu;
    y ^= y >> 10;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xa6e699bdu; else y ^= 0xf66eed45u;
    y -= x >> 1;
    y *= 0xc1e43c9bu;
    return y ^ (y >> 16);
}
unsigned f864(unsigned x)
{
    unsigned y = x * 0xec0e6455u + 0xd1aa7ffdu;
    y ^= y >> 5;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x7345c4f3u; else y ^= 0x1be2c743u;
    y -= x >> 1;
    y *= 0x191771c1u;
    return y ^ (y >> 16);
}
unsigned f865(unsigned x)
{
    unsigned y = x * 0x2295004bu + 0x22c3dbbbu;
    y ^= y >> 8;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xe7f9b8d9u; else y ^= 0xaab5b431u;
    y -= x >> 2;
    y *= 0xdb2ad717u;
    return y ^ (y >> 16);
}
unsigned f866(unsigned x)
{
    unsigned y = x * 0x76cacaf1u + 0x43cdb869u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xd6fdb2efu; else y ^= 0xa89de38fu;
    y -= x >> 6;
    y *= 0x3629a61du;
    return y ^ (y >> 16);
}
unsigned f867(unsigned x)
{
    unsigned y = x * 0x6c2531c7u + 0x2624b587u;
    y ^= y >> 12;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x1a5a9cb5u; else y ^= 0xbb8bc0ddu;
    y -= x >> 7;
    y *= 0xb732a453u;
    return y ^ (y >> 16);
}
unsigned f868(unsigned x)
{
    unsigned y = x * 0xf4b0ce4du + 0xe8eb2e95u;
    y ^= y >> 11;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xb0926babu; else y ^= 0x3aa1d39bu;
    y -= x >> 5;
    y *= 0x4a428339u;
    return y ^ (y >> 16);
}
unsigned f869(unsigned x)
{
    unsigned y = x * 0x8388c603u + 0x551d1b13u;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xdf568151u; else y ^= 0xc71b9f49u;
    y -= x >> 2;
    y *= 0xecc1404fu;
    return y ^ (y >> 16);
}
unsigned f870(unsigned x)
{
    unsigned y = x * 0x43f92a69u + 0x1072ee81u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x3e610b27u; else y ^= 0x661b8367u;
    y -= x >> 2;
    y *= 0xa46a8515u;
    return y ^ (y >> 16);
}
unsigned f871(unsigned x)
{
    unsigned y = x * 0xba2458ffu + 0xa70b785fu;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xd70962adu; else y ^= 0x68179b75u;
    y -= x >> 5;
    y *= 0x74e9070bu;
    return y ^ (y >> 16);
}
unsigned f872(unsigned x)
{
    unsigned y = x * 0xf4c35b45u + 0x9794c42du;
    y ^= y >> 14;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x05eb6d63u; else y ^= 0xbc5d9ef3u;
    y -= x >> 5;
    y *= 0x5d3ce7b1u;
    return y ^ (y >> 16);
}
unsigned f873(unsigned x)
{
    unsigned y = x * 0x505946bbu + 0x576bf96bu;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x32b9fcc9u; else y ^= 0x8ee5c161u;
    y -= x >> 7;
    y *= 0x0ac51487u;
    return y ^ (y >> 16);
}
unsigned f874(unsigned x)
{
    unsigned y = x * 0x4af19ce1u + 0xbbec3b99u;
    y ^= y >> 13;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xef142e5fu; else y ^= 0xac6c923fu;
    y -= x >> 4;
    y *= 0x9a83a70du;
    return y ^ (y >> 16);
}
unsigned f875(unsigned x)
{
    unsigned y = x * 0x3c41ab37u + 0xcbe48a37u;
    y ^= y >> 15;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x4ff5cba5u; else y ^= 0x148bdd0du;
    y -= x >> 5;
    y *= 0xa1f544c3u;
    return y ^ (y >> 16);
}
unsigned f876(unsigned x)
{
    unsigned y = x * 0xa0c4eb3du + 0x9feca0c5u;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x8e1aaa1bu; else y ^= 0xcb4a894bu;
    y -= x >> 7;
    y *= 0x7f937f29u;
    return y ^ (y >> 16);
}
unsigned f877(unsigned x)
{
    unsigned y = x * 0x372c6273u + 0x1a10d6c3u;
    y ^= y >> 9;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xd86d0b41u; else y ^= 0x535b7a79u;
    y -= x >> 4;
    y *= 0xcfda33bfu;
    return y ^ (y >> 16);
}
unsigned f878(unsigned x)
{
    unsigned y = x * 0x26390259u + 0xcd0cffb1u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xf856fc97u; else y ^= 0xb0037017u;
    y -= x >> 3;
    y *= 0x8667ec05u;
    return y ^ (y >> 16);
}
unsigned f879(unsigned x)
{
    unsigned y = x * 0xedd9086fu + 0xd90e4b0fu;
    y ^= y >> 15;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xa28eb79du; else y ^= 0x515de5a5u;
    y -= x >> 4;
    y *= 0xc3913d7bu;
    return y ^ (y >> 16);
}
unsigned f880(unsigned x)
{
    unsigned y = x * 0xb9205e35u + 0xbfb4245du;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x3fb601d3u; else y ^= 0x4f78f2a3u;
    y -= x >> 1;
    y *= 0xbd7f29a1u;
    return y ^ (y >> 16);
}
unsigned f881(unsigned x)
{
    unsigned y = x * 0xef73f92bu + 0xaac8131bu;
    y ^= y >> 7;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x4ee48cb9u; else y ^= 0xc8802a91u;
    y -= x >> 6;
    y *= 0x28b07df7u;
    return y ^ (y >> 16);
}
unsigned f882(unsigned x)
{
    unsigned y = x * 0x52003ad1u + 0x48e49ac9u;
    y ^= y >> 4;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x70f555cfu; else y ^= 0x83ee7cefu;
    y -= x >> 1;
    y *= 0x267633fdu;
    return y ^ (y >> 16);
}
unsigned f883(unsigned x)
{
    unsigned y = x * 0xb75250a7u + 0xa9031ae7u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x5e2f0695u; else y ^= 0x187f153du;
    y -= x >> 3;
    y *= 0x10c2d133u;
    return y ^ (y >> 16);
}
unsigned f884(unsigned x)
{
    unsigned y = x * 0x41ac942du + 0x51a8aef5u;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xb09f548bu; else y ^= 0x2c553afbu;
    y -= x >> 2;
    y *= 0x3164c719u;
    return y ^ (y >> 16);
}
unsigned f885(unsigned x)
{
    unsigned y = x * 0xed6deae3u + 0xa22a0e73u;
    y ^= y >> 15;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x3c416131u; else y ^= 0xee9331a9u;
    y -= x >> 3;
    y *= 0xbf83d32fu;
    return y ^ (y >> 16);
}
unsigned f886(unsigned x)
{
    unsigned y = x * 0x3ba42649u + 0x4c3e6ce1u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xd2c71a07u; else y ^= 0x0f5818c7u;
    y -= x >> 2;
    y *= 0x10f95ef5u;
    return y ^ (y >> 16);
}
unsigned f887(unsigned x)
{
    unsigned y = x * 0xb9a163dfu + 0xd1d959bfu;
    y ^= y >> 6;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x7b9d988du; else y ^= 0x2edccbd5u;
    y -= x >> 5;
    y *= 0xf5dbdfebu;
    return y ^ (y >> 16);
}
unsigned f888(unsigned x)
{
    unsigned y = x * 0xe92c6d25u + 0x5f03a08du;
    y ^= y >> 5;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x89848243u; else y ^= 0x6e27c253u;
    y -= x >> 1;
    y *= 0x63553791u;
    return y ^ (y >> 16);
}
unsigned f889(unsigned x)
{
    unsigned y = x * 0xc5a4179bu + 0x812b28cbu;
    y ^= y >> 11;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x3dd068a9u; else y ^= 0x6b8fefc1u;
    y -= x >> 6;
    y *= 0x179c1367u;
    return y ^ (y >> 16);
}
unsigned f890(unsigned x)
{
    unsigned y = x * 0x812da4c1u + 0x1521d5f9u;
    y ^= y >> 14;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x0630293fu; else y ^= 0xf306a39fu;
    y -= x >> 1;
    y *= 0x6ba84cedu;
    return y ^ (y >> 16);
}
unsigned f891(unsigned x)
{
    unsigned y = x * 0x49c62217u + 0xbac36797u;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x848d4d85u; else y ^= 0xf5e0696du;
    y -= x >> 3;
    y *= 0x47fa49a3u;
    return y ^ (y >> 16);
}
unsigned f892(unsigned x)
{
    unsigned y = x * 0xa0cec91du + 0x20fa5925u;
    y ^= y >> 12;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xa95f6afbu; else y ^= 0x6794e8abu;
    y -= x >> 3;
    y *= 0xd88d5b09u;
    return y ^ (y >> 16);
}
unsigned f893(unsigned x)
{
    unsigned y = x * 0x406c5f53u + 0xfe9bc223u;
    y ^= y >> 8;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xe78a8321u; else y ^= 0x54adc4d9u;
    y -= x >> 6;
    y *= 0x58cd1e9fu;
    return y ^ (y >> 16);
}
unsigned f894(unsigned x)
{
    unsigned y = x * 0x60d19639u + 0x7c523611u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x1da06377u; else y ^= 0x5edc7d77u;
    y -= x >> 5;
    y *= 0xd325dde5u;
    return y ^ (y >> 16);
}
unsigned f895(unsigned x)
{
    unsigned y = x * 0x9c4c6b4fu + 0xa18fa46fu;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xeb1d057du; else y ^= 0xacef4e05u;
    y -= x >> 6;
    y *= 0x2887ee5bu;
    return y ^ (y >> 16);
}
unsigned f896(unsigned x)
{
    unsigned y = x * 0x63ae8815u + 0xf23e38bdu;
    y ^= y >> 9;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xf8f5eeb3u; else y ^= 0xbf1d0e03u;
    y -= x >> 4;
    y *= 0xd2f61181u;
    return y ^ (y >> 16);
}
unsigned f897(unsigned x)
{
    unsigned y = x * 0x1d68a20bu + 0x44a83a7bu;
    y ^= y >> 7;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xf3949099u; else y ^= 0x67e010f1u;
    y -= x >> 5;
    y *= 0xcaf6d4d7u;
    return y ^ (y >> 16);
}
unsigned f898(unsigned x)
{
    unsigned y = x * 0x5870dab1u + 0xdeceed29u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xc113a8afu; else y ^= 0xd758064fu;
    y -= x >> 2;
    y *= 0x7280f1ddu;
    return y ^ (y >> 16);
}
unsigned f899(unsigned x)
{
    unsigned y = x * 0x20cc1f87u + 0x90287047u;
    y ^= y >> 14;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x9157a075u; else y ^= 0x22ead99du;
    y -= x >> 1;
    y *= 0x98baae13u;
    return y ^ (y >> 16);
}
unsigned f900(unsigned x)
{
    unsigned y = x * 0x2e528a0du + 0xb07c9f55u;
    y ^= y >> 15;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xee59ed6bu; else y ^= 0x6c9c925bu;
    y -= x >> 3;
    y *= 0x40a43af9u;
    return y ^ (y >> 16);
}
unsigned f901(unsigned x)
{
    unsigned y = x * 0x8706bfc3u + 0x1e58f1d3u;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xa1bf7111u; else y ^= 0xb5563409u;
    y -= x >> 3;
    y *= 0x0185160fu;
    return y ^ (y >> 16);
}
unsigned f902(unsigned x)
{
    unsigned y = x * 0xf5185229u + 0x77535b41u;
    y ^= y >> 4;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x4991d8e7u; else y ^= 0xeb139e27u;
    y -= x >> 1;
    y *= 0x4ab468d5u;
    return y ^ (y >> 16);
}
unsigned f903(unsigned x)
{
    unsigned y = x * 0x8d691ebfu + 0x42142b1fu;
    y ^= y >> 7;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x80b3fe6du; else y ^= 0xd7b06c35u;
    y -= x >> 4;
    y *= 0xbd1468cbu;
    return y ^ (y >> 16);
}
unsigned f904(unsigned x)
{
    unsigned y = x * 0x262daf05u + 0x8ddeecedu;
    y ^= y >> 15;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xc0694723u; else y ^= 0xa6cbd5b3u;
    y -= x >> 1;
    y *= 0xdb58b771u;
    return y ^ (y >> 16);
}
unsigned f905(unsigned x)
{
    unsigned y = x * 0x3600987bu + 0x1512482bu;
    y ^= y >> 15;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x47080489u; else y ^= 0xb8fb8e21u;
    y -= x >> 2;
    y *= 0xb6efc247u;
    return y ^ (y >> 16);
}
unsigned f906(unsigned x)
{
    unsigned y = x * 0xd280dca1u + 0x27d6e059u;
    y ^= y >> 8;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x8caed41fu; else y ^= 0xd845a4ffu;
    y -= x >> 5;
    y *= 0xaa2722cdu;
    return y ^ (y >> 16);
}
unsigned f907(unsigned x)
{
    unsigned y = x * 0x9a5348f7u + 0xf9f534f7u;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xd194ff65u; else y ^= 0x8d9965cdu;
    y -= x >> 3;
    y *= 0xd0e2fe83u;
    return y ^ (y >> 16);
}
unsigned f908(unsigned x)
{
    unsigned y = x * 0xf11ed6fdu + 0x528a8185u;
    y ^= y >> 8;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x4a4ddbdbu; else y ^= 0xc0bf380bu;
    y -= x >> 5;
    y *= 0x780066e9u;
    return y ^ (y >> 16);
}
unsigned f909(unsigned x)
{
    unsigned y = x * 0x44dc0c33u + 0x7e149d83u;
    y ^= y >> 15;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x0d172b01u; else y ^= 0xe3f77f39u;
    y -= x >> 3;
    y *= 0x583ab97fu;
    return y ^ (y >> 16);
}
unsigned f910(unsigned x)
{
    unsigned y = x * 0xca8f5a19u + 0xb30cdc71u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x580a7a57u; else y ^= 0x22407ad7u;
    y -= x >> 2;
    y *= 0xd42bffc5u;
    return y ^ (y >> 16);
}
unsigned f911(unsigned x)
{
    unsigned y = x * 0x6d467e2fu + 0x4709edcfu;
    y ^= y >> 7;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xc2c9835du; else y ^= 0x4afb2665u;
    y -= x >> 6;
    y *= 0xc9c04f3bu;
    return y ^ (y >> 16);
}
unsigned f912(unsigned x)
{
    unsigned y = x * 0x3cf0e1f5u + 0x0e20bd1du;
    y ^= y >> 11;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x9efd8b93u; else y ^= 0xf7671963u;
    y -= x >> 4;
    y *= 0x86342961u;
    return y ^ (y >> 16);
}
unsigned f913(unsigned x)
{
    unsigned y = x * 0xb36afaebu + 0x77fc51dbu;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xe1c1c479u; else y ^= 0x962d6751u;
    y -= x >> 4;
    y *= 0x4075dbb7u;
    return y ^ (y >> 16);
}
unsigned f914(unsigned x)
{
    unsigned y = x * 0x54d4aa91u + 0x65e4af89u;
    y ^= y >> 12;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x9cd0ab8fu; else y ^= 0x16f27fafu;
    y -= x >> 6;
    y *= 0xd881dfbdu;
    return y ^ (y >> 16);
}
unsigned f915(unsigned x)
{
    unsigned y = x * 0xb50a9e67u + 0xbaacb5a7u;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x010c6a55u; else y ^= 0xcba70dfdu;
    y -= x >> 4;
    y *= 0xab123af3u;
    return y ^ (y >> 16);
}
unsigned f916(unsigned x)
{
    unsigned y = x * 0x76daafedu + 0x393effb5u;
    y ^= y >> 3;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x4cba364bu; else y ^= 0x2f0fd9bbu;
    y -= x >> 4;
    y *= 0xbfb8ded9u;
    return y ^ (y >> 16);
}
unsigned f917(unsigned x)
{
    unsigned y = x * 0x9a4b44a3u + 0xd841c533u;
    y ^= y >> 11;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x9688b0f1u; else y ^= 0x87bca669u;
    y -= x >> 5;
    y *= 0xa43d08efu;
    return y ^ (y >> 16);
}
unsigned f918(unsigned x)
{
    unsigned y = x * 0x160dae09u + 0x3109b9a1u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x4b3947c7u; else y ^= 0x44661387u;
    y -= x >> 2;
    y *= 0x9ad3a2b5u;
    return y ^ (y >> 16);
}
unsigned f919(unsigned x)
{
    unsigned y = x * 0x74f3899fu + 0x8dd3ec7fu;
    y ^= y >> 14;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x1e84944du; else y ^= 0x626a7c95u;
    y -= x >> 6;
    y *= 0x898aa1abu;
    return y ^ (y >> 16);
}
unsigned f920(unsigned x)
{
    unsigned y = x * 0xb2ff20e5u + 0x46fea94du;
    y ^= y >> 12;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x5091bc03u; else y ^= 0xa0e1d913u;
    y -= x >> 5;
    y *= 0x07ff6751u;
    return y ^ (y >> 16);
}
unsigned f921(unsigned x)
{
    unsigned y = x * 0x0e66c95bu + 0x08b9578bu;
    y ^= y >> 5;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x3018d069u; else y ^= 0xa2809c81u;
    y -= x >> 2;
    y *= 0x2d382127u;
    return y ^ (y >> 16);
}
unsigned f922(unsigned x)
{
    unsigned y = x * 0x9fa34481u + 0x32635ab9u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0xde082effu; else y ^= 0xde41965fu;
    y -= x >> 5;
    y *= 0x0a3828adu;
    return y ^ (y >> 16);
}
unsigned f923(unsigned x)
{
    unsigned y = x * 0x80611fd7u + 0x3691f257u;
    y ^= y >> 7;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x3a44e145u; else y ^= 0x4a8ed22du;
    y -= x >> 6;
    y *= 0x3ea76363u;
    return y ^ (y >> 16);
}
unsigned f924(unsigned x)
{
    unsigned y = x * 0xc3ed14ddu + 0xa67519e5u;
    y ^= y >> 10;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xb9ddfcbbu; else y ^= 0x7861776bu;
    y -= x >> 2;
    y *= 0x7ba4a2c9u;
    return y ^ (y >> 16);
}
unsigned f925(unsigned x)
{
    unsigned y = x * 0xb4736913u + 0xd51368e3u;
    y ^= y >> 3;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x65cb02e1u; else y ^= 0x4b90a999u;
    y -= x >> 3;
    y *= 0x459b045fu;
    return y ^ (y >> 16);
}
unsigned f926(unsigned x)
{
    unsigned y = x * 0x5f2a4df9u + 0xae94f2d1u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x960d4137u; else y ^= 0x13476837u;
    y -= x >> 5;
    y *= 0x88b251a5u;
    return y ^ (y >> 16);
}
unsigned f927(unsigned x)
{
    unsigned y = x * 0xa63f410fu + 0xed95272fu;
    y ^= y >> 10;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xd7cc313du; else y ^= 0x69596ec5u;
    y -= x >> 7;
    y *= 0xcc32601bu;
    return y ^ (y >> 16);
}
unsigned f928(unsigned x)
{
    unsigned y = x * 0x821f6bd5u + 0x3433b17du;
    y ^= y >> 12;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xfdc4d873u; else y ^= 0x60ef14c3u;
    y -= x >> 4;
    y *= 0xaff17141u;
    return y ^ (y >> 16);
}
unsigned f929(unsigned x)
{
    unsigned y = x * 0x047303cbu + 0x285c593bu;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x51242859u; else y ^= 0x1cc02db1u;
    y -= x >> 4;
    y *= 0x13a59297u;
    return y ^ (y >> 16);
}
unsigned f930(unsigned x)
{
    unsigned y = x * 0xbde3aa71u + 0x7a7de1e9u;
    y ^= y >> 3;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x65a45e6fu; else y ^= 0x52d5e90fu;
    y -= x >> 1;
    y *= 0x82b0fd9du;
    return y ^ (y >> 16);
}
unsigned f931(unsigned x)
{
    unsigned y = x * 0x8c85cd47u + 0x23a7eb07u;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xe6856435u; else y ^= 0x7f8bb25du;
    y -= x >> 6;
    y *= 0x6fc177d3u;
    return y ^ (y >> 16);
}
unsigned f932(unsigned x)
{
    unsigned y = x * 0x437d05cdu + 0x1bc7d015u;
    y ^= y >> 13;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xfab82f2bu; else y ^= 0x0347111bu;
    y -= x >> 7;
    y *= 0x225ab2b9u;
    return y ^ (y >> 16);
}
unsigned f933(unsigned x)
{
    unsigned y = x * 0x3d337983u + 0xba7c8893u;
    y ^= y >> 8;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x4d5520d1u; else y ^= 0x0e1e88c9u;
    y -= x >> 7;
    y *= 0x2523abcfu;
    return y ^ (y >> 16);
}
unsigned f934(unsigned x)
{
    unsigned y = x * 0x703c39e9u + 0xd4b98801u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x8c3566a7u; else y ^= 0x826778e7u;
    y -= x >> 2;
    y *= 0x368f0c95u;
    return y ^ (y >> 16);
}
unsigned f935(unsigned x)
{
    unsigned y = x * 0x3bb8a47fu + 0xe7309ddfu;
    y ^= y >> 9;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xf9475a2du; else y ^= 0xcae2fcf5u;
    y -= x >> 4;
    y *= 0x66368a8bu;
    return y ^ (y >> 16);
}
unsigned f936(unsigned x)
{
    unsigned y = x * 0x82d8c2c5u + 0x293ad5adu;
    y ^= y >> 11;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xabf5e0e3u; else y ^= 0x7301cc73u;
    y -= x >> 1;
    y *= 0xd8014731u;
    return y ^ (y >> 16);
}
unsigned f937(unsigned x)
{
    unsigned y = x * 0x07ceaa3bu + 0xadb856ebu;
    y ^= y >> 4;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x06bacc49u; else y ^= 0x0f771ae1u;
    y -= x >> 7;
    y *= 0xcaed3007u;
    return y ^ (y >> 16);
}
unsigned f938(unsigned x)
{
    unsigned y = x * 0xf54cdc61u + 0xaf1f4519u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xe1b439dfu; else y ^= 0x231277bfu;
    y -= x >> 1;
    y *= 0xac135e8du;
    return y ^ (y >> 16);
}
unsigned f939(unsigned x)
{
    unsigned y = x * 0x5a67a6b7u + 0x39b19fb7u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xadd4f325u; else y ^= 0x1798ae8du;
    y -= x >> 2;
    y *= 0x5f3f7843u;
    return y ^ (y >> 16);
}
unsigned f940(unsigned x)
{
    unsigned y = x * 0xb77182bdu + 0x8a922245u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x8d07cd9bu; else y ^= 0x8c13a6cbu;
    y -= x >> 3;
    y *= 0x2d320ea9u;
    return y ^ (y >> 16);
}
unsigned f941(unsigned x)
{
    unsigned y = x * 0xcb2a75f3u + 0x1c302443u;
    y ^= y >> 3;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xba5e0ac1u; else y ^= 0x11d143f9u;
    y -= x >> 2;
    y *= 0x2465ff3fu;
    return y ^ (y >> 16);
}
unsigned f942(unsigned x)
{
    unsigned y = x * 0x465a71d9u + 0x68427931u;
    y ^= y >> 3;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xd220b817u; else y ^= 0x67094597u;
    y -= x >> 1;
    y *= 0xdbf0d385u;
    return y ^ (y >> 16);
}
unsigned f943(unsigned x)
{
    unsigned y = x * 0x18aeb3efu + 0x5549508fu;
    y ^= y >> 13;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x445d0f1du; else y ^= 0x41e22725u;
    y -= x >> 3;
    y *= 0xa0d620fbu;
    return y ^ (y >> 16);
}
unsigned f944(unsigned x)
{
    unsigned y = x * 0x5c7225b5u + 0x014f15ddu;
    y ^= y >> 10;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xad43d553u; else y ^= 0x404d0023u;
    y -= x >> 4;
    y *= 0xd4e5e921u;
    return y ^ (y >> 16);
}
unsigned f945(unsigned x)
{
    unsigned y = x * 0xaf78bcabu + 0x9560509bu;
    y ^= y >> 13;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xa573bc39u; else y ^= 0x80f06411u;
    y -= x >> 5;
    y *= 0xdafdf977u;
    return y ^ (y >> 16);
}
unsigned f946(unsigned x)
{
    unsigned y = x * 0xb655da51u + 0xf4f28449u;
    y ^= y >> 11;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x0906c14fu; else y ^= 0x371a426fu;
    y -= x >> 2;
    y *= 0x07464b7du;
    return y ^ (y >> 16);
}
unsigned f947(unsigned x)
{
    unsigned y = x * 0xcbb5ac27u + 0xe2321067u;
    y ^= y >> 6;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x66fa8e15u; else y ^= 0x2770c6bdu;
    y -= x >> 2;
    y *= 0xdac064b3u;
    return y ^ (y >> 16);
}
unsigned f948(unsigned x)
{
    unsigned y = x * 0x28718badu + 0x83ef1075u;
    y ^= y >> 14;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x734bd80bu; else y ^= 0xd4da387bu;
    y -= x >> 4;
    y *= 0x0841b699u;
    return y ^ (y >> 16);
}
unsigned f949(unsigned x)
{
    unsigned y = x * 0x51b75e63u + 0x8ba13bf3u;
    y ^= y >> 8;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xa4dcc0b1u; else y ^= 0x2cd3db29u;
    y -= x >> 6;
    y *= 0x8db0feafu;
    return y ^ (y >> 16);
}
unsigned f950(unsigned x)
{
    unsigned y = x * 0x015bf5c9u + 0x79bac661u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xccfe3587u; else y ^= 0x282fce47u;
    y -= x >> 1;
    y *= 0x3f1ea675u;
    return y ^ (y >> 16);
}
unsigned f951(unsigned x)
{
    unsigned y = x * 0x39306f5fu + 0x1c423f3fu;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x2134500du; else y ^= 0x08f1ed55u;
    y -= x >> 3;
    y *= 0xaa10236bu;
    return y ^ (y >> 16);
}
unsigned f952(unsigned x)
{
    unsigned y = x * 0x74f294a5u + 0x4f6b720du;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x108db5c3u; else y ^= 0x0fc3afd3u;
    y -= x >> 2;
    y *= 0xe6165711u;
    return y ^ (y >> 16);
}
unsigned f953(unsigned x)
{
    unsigned y = x * 0x27303b1bu + 0xb1a7464bu;
    y ^= y >> 11;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x04a5f829u; else y ^= 0xa3370941u;
    y -= x >> 5;
    y *= 0xec86eee7u;
    return y ^ (y >> 16);
}
unsigned f954(unsigned x)
{
    unsigned y = x * 0x8c35a441u + 0x54629f79u;
    y ^= y >> 5;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x0b2af4bfu; else y ^= 0x60d0491fu;
    y -= x >> 6;
    y *= 0x1bf0c46du;
    return y ^ (y >> 16);
}
unsigned f955(unsigned x)
{
    unsigned y = x * 0x92dedd97u + 0xe86c3d17u;
    y ^= y >> 4;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x077d3505u; else y ^= 0x5b8efaedu;
    y -= x >> 5;
    y *= 0xcca33d23u;
    return y ^ (y >> 16);
}
unsigned f956(unsigned x)
{
    unsigned y = x * 0xd5e4209du + 0x68b99aa5u;
    y ^= y >> 11;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xa4c34e7bu; else y ^= 0x556dc62bu;
    y -= x >> 2;
    y *= 0x0260aa89u;
    return y ^ (y >> 16);
}
unsigned f957(unsigned x)
{
    unsigned y = x * 0x90f932d3u + 0x4802cfa3u;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x7f8842a1u; else y ^= 0xf9114e59u;
    y -= x >> 3;
    y *= 0x8413aa1fu;
    return y ^ (y >> 16);
}
unsigned f958(unsigned x)
{
    unsigned y = x * 0xd3d7c5b9u + 0x956d6f91u;
    y ^= y >> 11;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x12bcdef7u; else y ^= 0x6e9e12f7u;
    y -= x >> 5;
    y *= 0xa51f8565u;
    return y ^ (y >> 16);
}
unsigned f959(unsigned x)
{
    unsigned y = x * 0x220cd6cfu + 0xda3e69efu;
    y ^= y >> 13;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x8eb41cfdu; else y ^= 0x0a6d4f85u;
    y -= x >> 7;
    y *= 0x04a391dbu;
    return y ^ (y >> 16);
}
unsigned f960(unsigned x)
{
    unsigned y = x * 0xe1210f95u + 0x8e4aea3du;
    y ^= y >> 7;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x11728233u; else y ^= 0xb618db83u;
    y -= x >> 3;
    y *= 0x25c99101u;
    return y ^ (y >> 16);
}
unsigned f961(unsigned x)
{
    unsigned y = x * 0x9f74258bu + 0x5aa037fbu;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x6e688019u; else y ^= 0x04160a71u;
    y -= x >> 5;
    y *= 0x38f71057u;
    return y ^ (y >> 16);
}
unsigned f962(unsigned x)
{
    unsigned y = x * 0x0ce33a31u + 0xe99a96a9u;
    y ^= y >> 9;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x006fd42fu; else y ^= 0x0bd78bcfu;
    y -= x >> 1;
    y *= 0x6879c95du;
    return y ^ (y >> 16);
}
unsigned f963(unsigned x)
{
    unsigned y = x * 0xa3123b07u + 0x296325c7u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x93a3e7f5u; else y ^= 0x282e4b1du;
    y -= x >> 3;
    y *= 0xac070193u;
    return y ^ (y >> 16);
}
unsigned f964(unsigned x)
{
    unsigned y = x * 0x25f0418du + 0x998cc0d5u;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x7d6d30ebu; else y ^= 0xeb614fdbu;
    y -= x >> 2;
    y *= 0x3d25ea79u;
    return y ^ (y >> 16);
}
unsigned f965(unsigned x)
{
    unsigned y = x * 0x85cef343u + 0xee47df53u;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x27d79091u; else y ^= 0x04349d89u;
    y -= x >> 1;
    y *= 0x735d018fu;
    return y ^ (y >> 16);
}
unsigned f966(unsigned x)
{
    unsigned y = x * 0xf324e1a9u + 0xf36574c1u;
    y ^= y >> 9;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xda0bb467u; else y ^= 0xd4d713a7u;
    y -= x >> 2;
    y *= 0xc1ba7055u;
    return y ^ (y >> 16);
}
unsigned f967(unsigned x)
{
    unsigned y = x * 0x50d2ea3fu + 0x9720d09fu;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x128375edu; else y ^= 0x106f4db5u;
    y -= x >> 5;
    y *= 0xf80f6c4bu;
    return y ^ (y >> 16);
}
unsigned f968(unsigned x)
{
    unsigned y = x * 0x54849685u + 0x50687e6du;
    y ^= y >> 9;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x88513aa3u; else y ^= 0x45bf8333u;
    y -= x >> 2;
    y *= 0x78f696f1u;
    return y ^ (y >> 16);
}
unsigned f969(unsigned x)
{
    unsigned y = x * 0xbd837bfbu + 0x1e1e25abu;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x8f925409u; else y ^= 0xbd1867a1u;
    y -= x >> 5;
    y *= 0xfa7d5dc7u;
    return y ^ (y >> 16);
}
unsigned f970(unsigned x)
{
    unsigned y = x * 0xc9159c21u + 0x148569d9u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x59e45f9fu; else y ^= 0xed930a7fu;
    y -= x >> 7;
    y *= 0x52085a4du;
    return y ^ (y >> 16);
}
unsigned f971(unsigned x)
{
    unsigned y = x * 0xa03ec477u + 0x43d9ca77u;
    y ^= y >> 5;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x0e75a6e5u; else y ^= 0xf949b74du;
    y -= x >> 5;
    y *= 0xeccab203u;
    return y ^ (y >> 16);
}
unsigned f972(unsigned x)
{
    unsigned y = x * 0x957cee7du + 0xa6c38305u;
    y ^= y >> 9;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x2e087f5bu; else y ^= 0x8a07d58bu;
    y -= x >> 7;
    y *= 0x9ce87669u;
    return y ^ (y >> 16);
}
unsigned f973(unsigned x)
{
    unsigned y = x * 0xd9d79fb3u + 0x29236b03u;
    y ^= y >> 13;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xd601aa81u; else y ^= 0xffa8c8b9u;
    y -= x >> 4;
    y *= 0x801c04ffu;
    return y ^ (y >> 16);
}
unsigned f974(unsigned x)
{
    unsigned y = x * 0x875a4999u + 0xa76dd5f1u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x6a59b5d7u; else y ^= 0x971dd057u;
    y -= x >> 4;
    y *= 0xa7766745u;
    return y ^ (y >> 16);
}
unsigned f975(unsigned x)
{
    unsigned y = x * 0xabd1a9afu + 0x748c734fu;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xa9095addu; else y ^= 0xf4d2e7e5u;
    y -= x >> 3;
    y *= 0x0092b2bbu;
    return y ^ (y >> 16);
}
unsigned f976(unsigned x)
{
    unsigned y = x * 0x11642975u + 0x6fff2e9du;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x5a48df13u; else y ^= 0xbeeaa6e3u;
    y -= x >> 2;
    y *= 0x7f5468e1u;
    return y ^ (y >> 16);
}
unsigned f977(unsigned x)
{
    unsigned y = x * 0x0b5d3e6bu + 0x6fb40f5bu;
    y ^= y >> 8;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x67ba73f9u; else y ^= 0xa38920d1u;
    y -= x >> 1;
    y *= 0xdc08d737u;
    return y ^ (y >> 16);
}
unsigned f978(unsigned x)
{
    unsigned y = x * 0x3c43ca11u + 0xa8ce1909u;
    y ^= y >> 9;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x5157970fu; else y ^= 0xb525c52fu;
    y -= x >> 6;
    y *= 0x1483773du;
    return y ^ (y >> 16);
}
unsigned f979(unsigned x)
{
    unsigned y = x * 0x4f1379e7u + 0x48532b27u;
    y ^= y >> 5;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x69b971d5u; else y ^= 0x629c3f7du;
    y -= x >> 3;
    y *= 0x6f8d4e73u;
    return y ^ (y >> 16);
}
unsigned f980(unsigned x)
{
    unsigned y = x * 0xa831276du + 0x8078e135u;
    y ^= y >> 15;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x2c1439cbu; else y ^= 0xea74573bu;
    y -= x >> 2;
    y *= 0xb8bf4e59u;
    return y ^ (y >> 16);
}
unsigned f981(unsigned x)
{
    unsigned y = x * 0x53723823u + 0x610872b3u;
    y ^= y >> 15;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x0cfd9071u; else y ^= 0xf098cfe9u;
    y -= x >> 4;
    y *= 0xf79fb46fu;
    return y ^ (y >> 16);
}
unsigned f982(unsigned x)
{
    unsigned y = x * 0x9b4efd89u + 0xd1119321u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x8bd5e347u; else y ^= 0x43754907u;
    y -= x >> 2;
    y *= 0xb79a6a35u;
    return y ^ (y >> 16);
}
unsigned f983(unsigned x)
{
    unsigned y = x * 0xf218151fu + 0x5de451ffu;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xb56ccbcdu; else y ^= 0xd1331e15u;
    y -= x >> 4;
    y *= 0x3f2c652bu;
    return y ^ (y >> 16);
}
unsigned f984(unsigned x)
{
    unsigned y = x * 0xd8c6c865u + 0x3f09facdu;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xe9386f83u; else y ^= 0xbf8d4693u;
    y -= x >> 4;
    y *= 0x835a06d1u;
    return y ^ (y >> 16);
}
unsigned f985(unsigned x)
{
    unsigned y = x * 0x67c06cdbu + 0x58b4f50bu;
    y ^= y >> 13;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x3937dfe9u; else y ^= 0x78733601u;
    y -= x >> 6;
    y *= 0x69487ca7u;
    return y ^ (y >> 16);
}
unsigned f986(unsigned x)
{
    unsigned y = x * 0xbca4c401u + 0x1ddfa439u;
    y ^= y >> 4;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x59587a7fu; else y ^= 0xbb72bbdfu;
    y -= x >> 7;
    y *= 0xb292202du;
    return y ^ (y >> 16);
}
unsigned f987(unsigned x)
{
    unsigned y = x * 0x04ff5b57u + 0x691247d7u;
    y ^= y >> 4;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x75f648c5u; else y ^= 0x4fa0e3adu;
    y -= x >> 2;
    y *= 0xf1add6e3u;
    return y ^ (y >> 16);
}
unsigned f988(unsigned x)
{
    unsigned y = x * 0xd873ec5du + 0xa687db65u;
    y ^= y >> 3;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xa1cf603bu; else y ^= 0x3b79d4ebu;
    y -= x >> 7;
    y *= 0xca817249u;
    return y ^ (y >> 16);
}
unsigned f989(unsigned x)
{
    unsigned y = x * 0x45bdbc93u + 0x6c29f663u;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x8a824261u; else y ^= 0x5fefb319u;
    y -= x >> 5;
    y *= 0xbff70fdfu;
    return y ^ (y >> 16);
}
unsigned f990(unsigned x)
{
    unsigned y = x * 0x0c99fd79u + 0xcb9bac51u;
    y ^= y >> 3;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xf76f3cb7u; else y ^= 0x69a07db7u;
    y -= x >> 3;
    y *= 0x922d7925u;
    return y ^ (y >> 16);
}
unsigned f991(unsigned x)
{
    unsigned y = x * 0x2b752c8fu + 0xb84b6cafu;
    y ^= y >> 15;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xf194c8bdu; else y ^= 0x2eeaf045u;
    y -= x >> 3;
    y *= 0xe99b839bu;
    return y ^ (y >> 16);
}
unsigned f992(unsigned x)
{
    unsigned y = x * 0xda737355u + 0xb743e2fdu;
    y ^= y >> 13;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x83beebf3u; else y ^= 0x335a6243u;
    y -= x >> 5;
    y *= 0x6a3e70c1u;
    return y ^ (y >> 16);
}
unsigned f993(unsigned x)
{
    unsigned y = x * 0x762c074bu + 0x2833d6bbu;
    y ^= y >> 3;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x792197d9u; else y ^= 0x18a1a731u;
    y -= x >> 1;
    y *= 0x7eab4e17u;
    return y ^ (y >> 16);
}
unsigned f994(unsigned x)
{
    unsigned y = x * 0x6b2f89f1u + 0xbee50b69u;
    y ^= y >> 11;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x8d3609efu; else y ^= 0xb31cee8fu;
    y -= x >> 5;
    y *= 0xe59b551du;
    return y ^ (y >> 16);
}
unsigned f995(unsigned x)
{
    unsigned y = x * 0x183168c7u + 0xaa1a2087u;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xd2732bb5u; else y ^= 0x3392a3ddu;
    y -= x >> 3;
    y *= 0x7d4b4b53u;
    return y ^ (y >> 16);
}
unsigned f996(unsigned x)
{
    unsigned y = x * 0x876c3d4du + 0x588b7195u;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xde38f2abu; else y ^= 0xd1ab4e9bu;
    y -= x >> 3;
    y *= 0x9ec5e239u;
    return y ^ (y >> 16);
}
unsigned f997(unsigned x)
{
    unsigned y = x * 0x00992d03u + 0x3e7af613u;
    y ^= y >> 9;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x3706c051u; else y ^= 0x8a587249u;
    y -= x >> 6;
    y *= 0xc7f1174fu;
    return y ^ (y >> 16);
}
unsigned f998(unsigned x)
{
    unsigned y = x * 0x7b924969u + 0x5e172181u;
    y ^= y >> 3;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xc6d4c227u; else y ^= 0x4b226e67u;
    y -= x >> 2;
    y *= 0x05f69415u;
    return y ^ (y >> 16);
}
unsigned f999(unsigned x)
{
    unsigned y = x * 0x1877efffu + 0x12a4c35fu;
    y ^= y >> 9;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x5e2851adu; else y ^= 0x37155e75u;
    y -= x >> 2;
    y *= 0xba5f0e0bu;
    return y ^ (y >> 16);
}
