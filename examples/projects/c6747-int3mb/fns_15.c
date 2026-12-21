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
unsigned f7500(unsigned x)
{
    unsigned y = x * 0x87e94b7du + 0xd13d1c05u;
    y ^= y >> 5;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xa66ca45bu; else y ^= 0xedf1968bu;
    y -= x >> 6;
    y *= 0xa63da369u;
    return y ^ (y >> 16);
}
unsigned f7501(unsigned x)
{
    unsigned y = x * 0x8bfb64b3u + 0x46644c03u;
    y ^= y >> 5;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x152f7781u; else y ^= 0x689f11b9u;
    y -= x >> 6;
    y *= 0xb13719ffu;
    return y ^ (y >> 16);
}
unsigned f7502(unsigned x)
{
    unsigned y = x * 0x8ad4b699u + 0xbdc43ef1u;
    y ^= y >> 11;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x77226ad7u; else y ^= 0x2db8e157u;
    y -= x >> 2;
    y *= 0x2caaa445u;
    return y ^ (y >> 16);
}
unsigned f7503(unsigned x)
{
    unsigned y = x * 0x685bfeafu + 0x9f58a44fu;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xfee837ddu; else y ^= 0x5a0d00e5u;
    y -= x >> 5;
    y *= 0x23ed57bbu;
    return y ^ (y >> 16);
}
unsigned f7504(unsigned x)
{
    unsigned y = x * 0x0ea1a675u + 0xad43679du;
    y ^= y >> 6;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x4fb32413u; else y ^= 0xfc3007e3u;
    y -= x >> 3;
    y *= 0xbf6cb5e1u;
    return y ^ (y >> 16);
}
unsigned f7505(unsigned x)
{
    unsigned y = x * 0xd12b236bu + 0x8224905bu;
    y ^= y >> 8;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x4eef60f9u; else y ^= 0x834809d1u;
    y -= x >> 3;
    y *= 0x81500c37u;
    return y ^ (y >> 16);
}
unsigned f7506(unsigned x)
{
    unsigned y = x * 0xbd895711u + 0xf2612209u;
    y ^= y >> 10;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x67b06c0fu; else y ^= 0x07de762fu;
    y -= x >> 1;
    y *= 0x7914d43du;
    return y ^ (y >> 16);
}
unsigned f7507(unsigned x)
{
    unsigned y = x * 0x7311eee7u + 0xa150fc27u;
    y ^= y >> 13;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x49796ed5u; else y ^= 0xd470f87du;
    y -= x >> 6;
    y *= 0xcd7e1373u;
    return y ^ (y >> 16);
}
unsigned f7508(unsigned x)
{
    unsigned y = x * 0x2653c46du + 0x2f0bba35u;
    y ^= y >> 4;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x14b89ecbu; else y ^= 0x2d39583bu;
    y -= x >> 3;
    y *= 0xf2eebb59u;
    return y ^ (y >> 16);
}
unsigned f7509(unsigned x)
{
    unsigned y = x * 0xb59e3d23u + 0x754c93b3u;
    y ^= y >> 3;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xf60d9d71u; else y ^= 0x1e6458e9u;
    y -= x >> 3;
    y *= 0x7107096fu;
    return y ^ (y >> 16);
}
unsigned f7510(unsigned x)
{
    unsigned y = x * 0xdab3aa89u + 0x49a53c21u;
    y ^= y >> 11;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x9632d847u; else y ^= 0x7daf9a07u;
    y -= x >> 4;
    y *= 0xed1ce735u;
    return y ^ (y >> 16);
}
unsigned f7511(unsigned x)
{
    unsigned y = x * 0xc27eaa1fu + 0x98f7c2ffu;
    y ^= y >> 10;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x2f21e8cdu; else y ^= 0x40267715u;
    y -= x >> 4;
    y *= 0x77e74a2bu;
    return y ^ (y >> 16);
}
unsigned f7512(unsigned x)
{
    unsigned y = x * 0x56628565u + 0x5bef73cdu;
    y ^= y >> 7;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xb7caf483u; else y ^= 0x3675e793u;
    y -= x >> 1;
    y *= 0x8b7493d1u;
    return y ^ (y >> 16);
}
unsigned f7513(unsigned x)
{
    unsigned y = x * 0x7b7e91dbu + 0x4df0b60bu;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x1e770ce9u; else y ^= 0x220f5f01u;
    y -= x >> 5;
    y *= 0xeb43f1a7u;
    return y ^ (y >> 16);
}
unsigned f7514(unsigned x)
{
    unsigned y = x * 0x2afc9101u + 0x67b7ed39u;
    y ^= y >> 9;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x26ad8f7fu; else y ^= 0x5312acdfu;
    y -= x >> 4;
    y *= 0x6319bd2du;
    return y ^ (y >> 16);
}
unsigned f7515(unsigned x)
{
    unsigned y = x * 0xbb421057u + 0x549f58d7u;
    y ^= y >> 11;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xe23485c5u; else y ^= 0x8ab6dcadu;
    y -= x >> 7;
    y *= 0x61e6dbe3u;
    return y ^ (y >> 16);
}
unsigned f7516(unsigned x)
{
    unsigned y = x * 0xac9cc95du + 0x5d43f465u;
    y ^= y >> 6;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x1584053bu; else y ^= 0x27aa15ebu;
    y -= x >> 6;
    y *= 0x54db1f49u;
    return y ^ (y >> 16);
}
unsigned f7517(unsigned x)
{
    unsigned y = x * 0xfcc20193u + 0x04015763u;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xd6c48f61u; else y ^= 0x99a07c19u;
    y -= x >> 5;
    y *= 0xa37aa4dfu;
    return y ^ (y >> 16);
}
unsigned f7518(unsigned x)
{
    unsigned y = x * 0x1b38ea79u + 0xbf7c9551u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x8b3071b7u; else y ^= 0x2f0a0eb7u;
    y -= x >> 2;
    y *= 0xf04e3625u;
    return y ^ (y >> 16);
}
unsigned f7519(unsigned x)
{
    unsigned y = x * 0x4588018fu + 0x4d361dafu;
    y ^= y >> 4;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xc17025bdu; else y ^= 0x73a78945u;
    y -= x >> 7;
    y *= 0xfa86a89bu;
    return y ^ (y >> 16);
}
unsigned f7520(unsigned x)
{
    unsigned y = x * 0x04bd7055u + 0xf1da9bfdu;
    y ^= y >> 11;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x7849b0f3u; else y ^= 0xf8764343u;
    y -= x >> 1;
    y *= 0xdbab3dc1u;
    return y ^ (y >> 16);
}
unsigned f7521(unsigned x)
{
    unsigned y = x * 0xeeaa6c4bu + 0x16cad7bbu;
    y ^= y >> 3;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xd7bb04d9u; else y ^= 0x6d2b1031u;
    y -= x >> 4;
    y *= 0x912b0317u;
    return y ^ (y >> 16);
}
unsigned f7522(unsigned x)
{
    unsigned y = x * 0x5be996f1u + 0xfc129469u;
    y ^= y >> 6;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x6f575eefu; else y ^= 0xe1341f8fu;
    y -= x >> 4;
    y *= 0x7c69321du;
    return y ^ (y >> 16);
}
unsigned f7523(unsigned x)
{
    unsigned y = x * 0xa8885dc7u + 0x1bc67187u;
    y ^= y >> 14;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x5f7fa8b5u; else y ^= 0xbdf9dcddu;
    y -= x >> 7;
    y *= 0xf49c9053u;
    return y ^ (y >> 16);
}
unsigned f7524(unsigned x)
{
    unsigned y = x * 0x7feb5a4du + 0x4f80ca95u;
    y ^= y >> 7;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x9bcdd7abu; else y ^= 0x05d6cf9bu;
    y -= x >> 7;
    y *= 0xdc99cf39u;
    return y ^ (y >> 16);
}
unsigned f7525(unsigned x)
{
    unsigned y = x * 0xd545b203u + 0x3a759713u;
    y ^= y >> 4;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x63cb4d51u; else y ^= 0x8afe7b49u;
    y -= x >> 7;
    y *= 0x9b60ec4fu;
    return y ^ (y >> 16);
}
unsigned f7526(unsigned x)
{
    unsigned y = x * 0x30bb7669u + 0xda554a81u;
    y ^= y >> 9;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x53ca3727u; else y ^= 0x974b3f67u;
    y -= x >> 5;
    y *= 0x89059115u;
    return y ^ (y >> 16);
}
unsigned f7527(unsigned x)
{
    unsigned y = x * 0x160704ffu + 0xdef6b45fu;
    y ^= y >> 10;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xba79eeadu; else y ^= 0xd1ab3775u;
    y -= x >> 2;
    y *= 0x0a4a730bu;
    return y ^ (y >> 16);
}
unsigned f7528(unsigned x)
{
    unsigned y = x * 0x2c396745u + 0x747fe02du;
    y ^= y >> 15;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x608e5963u; else y ^= 0x7fa41af3u;
    y -= x >> 6;
    y *= 0xe407b3b1u;
    return y ^ (y >> 16);
}
unsigned f7529(unsigned x)
{
    unsigned y = x * 0xa6edb2bbu + 0xf585f56bu;
    y ^= y >> 10;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x569248c9u; else y ^= 0x81261d61u;
    y -= x >> 3;
    y *= 0xf4344087u;
    return y ^ (y >> 16);
}
unsigned f7530(unsigned x)
{
    unsigned y = x * 0xf00768e1u + 0x725c1799u;
    y ^= y >> 6;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xd9bcda5fu; else y ^= 0x02a5ce3fu;
    y -= x >> 1;
    y *= 0x292a330du;
    return y ^ (y >> 16);
}
unsigned f7531(unsigned x)
{
    unsigned y = x * 0xe5d3d737u + 0x90894637u;
    y ^= y >> 9;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xa361d7a5u; else y ^= 0xcd34f90du;
    y -= x >> 4;
    y *= 0x707e30c3u;
    return y ^ (y >> 16);
}
unsigned f7532(unsigned x)
{
    unsigned y = x * 0xdc26773du + 0xe91d3cc5u;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x2f55161bu; else y ^= 0xc612854bu;
    y -= x >> 4;
    y *= 0x1d81cb29u;
    return y ^ (y >> 16);
}
unsigned f7533(unsigned x)
{
    unsigned y = x * 0x1fc84e73u + 0x2e5c52c3u;
    y ^= y >> 15;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x6458d741u; else y ^= 0x86e95679u;
    y -= x >> 6;
    y *= 0x2448dfbfu;
    return y ^ (y >> 16);
}
unsigned f7534(unsigned x)
{
    unsigned y = x * 0xb2524e59u + 0xf0fa5bb1u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xbe6f2897u; else y ^= 0x6db62c17u;
    y -= x >> 6;
    y *= 0x28c9f805u;
    return y ^ (y >> 16);
}
unsigned f7535(unsigned x)
{
    unsigned y = x * 0x814ab46fu + 0x4adc870fu;
    y ^= y >> 13;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x55a6439du; else y ^= 0x070c81a5u;
    y -= x >> 6;
    y *= 0xfa71a97bu;
    return y ^ (y >> 16);
}
unsigned f7536(unsigned x)
{
    unsigned y = x * 0x2e1d6a35u + 0xf11a405du;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x0cb7edd3u; else y ^= 0xb7326ea3u;
    y -= x >> 3;
    y *= 0x5340f5a1u;
    return y ^ (y >> 16);
}
unsigned f7537(unsigned x)
{
    unsigned y = x * 0xc547652bu + 0xa8b50f1bu;
    y ^= y >> 11;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x8993d8b9u; else y ^= 0xf64b8691u;
    y -= x >> 3;
    y *= 0xc64ea9f7u;
    return y ^ (y >> 16);
}
unsigned f7538(unsigned x)
{
    unsigned y = x * 0x31cd06d1u + 0xc13f76c9u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x86ad01cfu; else y ^= 0xc18ab8efu;
    y -= x >> 7;
    y *= 0x6443bffdu;
    return y ^ (y >> 16);
}
unsigned f7539(unsigned x)
{
    unsigned y = x * 0xfed37ca7u + 0x7e6ad6e7u;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x3ea21295u; else y ^= 0xff23313du;
    y -= x >> 6;
    y *= 0xed2abd33u;
    return y ^ (y >> 16);
}
unsigned f7540(unsigned x)
{
    unsigned y = x * 0xc3f5202du + 0x2d344af5u;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x5c98c08bu; else y ^= 0xec7036fbu;
    y -= x >> 3;
    y *= 0x1daa1319u;
    return y ^ (y >> 16);
}
unsigned f7541(unsigned x)
{
    unsigned y = x * 0x99a8d6e3u + 0x73288a73u;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xaa642d31u; else y ^= 0x358c0da9u;
    y -= x >> 2;
    y *= 0xf2817f2fu;
    return y ^ (y >> 16);
}
unsigned f7542(unsigned x)
{
    unsigned y = x * 0xd9d47249u + 0x25f6c8e1u;
    y ^= y >> 15;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xda4e4607u; else y ^= 0x7b4dd4c7u;
    y -= x >> 4;
    y *= 0x4fe26af5u;
    return y ^ (y >> 16);
}
unsigned f7543(unsigned x)
{
    unsigned y = x * 0x6d620fdfu + 0x174a95bfu;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xf51c248du; else y ^= 0xc06667d5u;
    y -= x >> 2;
    y *= 0x82fb4bebu;
    return y ^ (y >> 16);
}
unsigned f7544(unsigned x)
{
    unsigned y = x * 0xaa707925u + 0xaca4bc8du;
    y ^= y >> 14;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x55a56e43u; else y ^= 0xe8143e53u;
    y -= x >> 6;
    y *= 0x42ce0391u;
    return y ^ (y >> 16);
}
unsigned f7545(unsigned x)
{
    unsigned y = x * 0x7f76839bu + 0x44ab24cbu;
    y ^= y >> 9;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x6216b4a9u; else y ^= 0x10a64bc1u;
    y -= x >> 7;
    y *= 0x5a293f67u;
    return y ^ (y >> 16);
}
unsigned f7546(unsigned x)
{
    unsigned y = x * 0x067170c1u + 0x4327b1f9u;
    y ^= y >> 7;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x8fb6d53fu; else y ^= 0x91c5df9fu;
    y -= x >> 6;
    y *= 0xaf5cd8edu;
    return y ^ (y >> 16);
}
unsigned f7547(unsigned x)
{
    unsigned y = x * 0xcff64e17u + 0x92ae2397u;
    y ^= y >> 8;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x60c75985u; else y ^= 0xb23f856du;
    y -= x >> 5;
    y *= 0x1f0135a3u;
    return y ^ (y >> 16);
}
unsigned f7548(unsigned x)
{
    unsigned y = x * 0xf0be551du + 0x6ea0f525u;
    y ^= y >> 11;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x24d7d6fbu; else y ^= 0x32c2e4abu;
    y -= x >> 6;
    y *= 0x45e9a709u;
    return y ^ (y >> 16);
}
unsigned f7549(unsigned x)
{
    unsigned y = x * 0x4d064b53u + 0xca0d3e23u;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x02a44f21u; else y ^= 0x82d1a0d9u;
    y -= x >> 1;
    y *= 0x1319ca9fu;
    return y ^ (y >> 16);
}
unsigned f7550(unsigned x)
{
    unsigned y = x * 0x73d8e239u + 0x97959211u;
    y ^= y >> 9;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x67568f77u; else y ^= 0x4ad53977u;
    y -= x >> 2;
    y *= 0x7d55e9e5u;
    return y ^ (y >> 16);
}
unsigned f7551(unsigned x)
{
    unsigned y = x * 0xc91c174fu + 0x0463e06fu;
    y ^= y >> 7;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x11c2917du; else y ^= 0xda13ea05u;
    y -= x >> 4;
    y *= 0x30a65a5bu;
    return y ^ (y >> 16);
}
unsigned f7552(unsigned x)
{
    unsigned y = x * 0x6ff99415u + 0x53da54bdu;
    y ^= y >> 10;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xc0f5dab3u; else y ^= 0x68fc8a03u;
    y -= x >> 2;
    y *= 0x26e5dd81u;
    return y ^ (y >> 16);
}
unsigned f7553(unsigned x)
{
    unsigned y = x * 0x8ffa0e0bu + 0xe37b367bu;
    y ^= y >> 6;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xc431dc99u; else y ^= 0xf0016cf1u;
    y -= x >> 5;
    y *= 0x133300d7u;
    return y ^ (y >> 16);
}
unsigned f7554(unsigned x)
{
    unsigned y = x * 0xddeba6b1u + 0xe63fc929u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x772954afu; else y ^= 0x00fa424fu;
    y -= x >> 6;
    y *= 0x02dc7dddu;
    return y ^ (y >> 16);
}
unsigned f7555(unsigned x)
{
    unsigned y = x * 0xf66b4b87u + 0x0c562c47u;
    y ^= y >> 5;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xc818ac75u; else y ^= 0x8cc4f59du;
    y -= x >> 3;
    y *= 0xc7209a13u;
    return y ^ (y >> 16);
}
unsigned f7556(unsigned x)
{
    unsigned y = x * 0xc2a9160du + 0x7ffe3b55u;
    y ^= y >> 14;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x6e11596bu; else y ^= 0x389d8e5bu;
    y -= x >> 6;
    y *= 0x51d786f9u;
    return y ^ (y >> 16);
}
unsigned f7557(unsigned x)
{
    unsigned y = x * 0x00bfabc3u + 0xd1fd6dd3u;
    y ^= y >> 13;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x24903d11u; else y ^= 0xce651009u;
    y -= x >> 3;
    y *= 0x5be0c20fu;
    return y ^ (y >> 16);
}
unsigned f7558(unsigned x)
{
    unsigned y = x * 0xcfb69e29u + 0x8fe1b741u;
    y ^= y >> 8;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x463704e7u; else y ^= 0xd8cf5a27u;
    y -= x >> 2;
    y *= 0x1eeb74d5u;
    return y ^ (y >> 16);
}
unsigned f7559(unsigned x)
{
    unsigned y = x * 0xfc07cabfu + 0xbc0b671fu;
    y ^= y >> 9;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x2b408a6du; else y ^= 0x90300835u;
    y -= x >> 6;
    y *= 0xd4f1d4cbu;
    return y ^ (y >> 16);
}
unsigned f7560(unsigned x)
{
    unsigned y = x * 0x6c3fbb05u + 0x2b3608edu;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xf1083323u; else y ^= 0x4e5e51b3u;
    y -= x >> 7;
    y *= 0xbe7f8371u;
    return y ^ (y >> 16);
}
unsigned f7561(unsigned x)
{
    unsigned y = x * 0xa611047bu + 0x54f8442bu;
    y ^= y >> 3;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x76bc5089u; else y ^= 0xbfe7ea21u;
    y -= x >> 4;
    y *= 0xd59aee47u;
    return y ^ (y >> 16);
}
unsigned f7562(unsigned x)
{
    unsigned y = x * 0xa2f2a8a1u + 0x5c72bc59u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x9813801fu; else y ^= 0x668ae0ffu;
    y -= x >> 1;
    y *= 0xbde9aecdu;
    return y ^ (y >> 16);
}
unsigned f7563(unsigned x)
{
    unsigned y = x * 0x402174f7u + 0x6c25f0f7u;
    y ^= y >> 6;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xb19d0b65u; else y ^= 0xacae81cdu;
    y -= x >> 6;
    y *= 0x2367ea83u;
    return y ^ (y >> 16);
}
unsigned f7564(unsigned x)
{
    unsigned y = x * 0x309c62fdu + 0xe3a71d85u;
    y ^= y >> 3;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x730447dbu; else y ^= 0x3353340bu;
    y -= x >> 3;
    y *= 0x3fcab2e9u;
    return y ^ (y >> 16);
}
unsigned f7565(unsigned x)
{
    unsigned y = x * 0xa873f833u + 0xb7ac1983u;
    y ^= y >> 3;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xa25ef701u; else y ^= 0x1bb15b39u;
    y -= x >> 4;
    y *= 0xdb65657fu;
    return y ^ (y >> 16);
}
unsigned f7566(unsigned x)
{
    unsigned y = x * 0xaf84a619u + 0xb4a63871u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xe85ea657u; else y ^= 0x437f36d7u;
    y -= x >> 3;
    y *= 0x812a0bc5u;
    return y ^ (y >> 16);
}
unsigned f7567(unsigned x)
{
    unsigned y = x * 0x56742a2fu + 0x81e429cfu;
    y ^= y >> 9;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xb7fd0f5du; else y ^= 0xae95c265u;
    y -= x >> 1;
    y *= 0xf61cbb3bu;
    return y ^ (y >> 16);
}
unsigned f7568(unsigned x)
{
    unsigned y = x * 0x9b89edf5u + 0x3ef2d91du;
    y ^= y >> 4;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x14fb7793u; else y ^= 0x1a6c9563u;
    y -= x >> 7;
    y *= 0x0351f561u;
    return y ^ (y >> 16);
}
unsigned f7569(unsigned x)
{
    unsigned y = x * 0xd5ba66ebu + 0xceb54ddbu;
    y ^= y >> 15;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x134d1079u; else y ^= 0xe7a4c351u;
    y -= x >> 3;
    y *= 0x765007b7u;
    return y ^ (y >> 16);
}
unsigned f7570(unsigned x)
{
    unsigned y = x * 0xaafd7691u + 0x4b6b8b89u;
    y ^= y >> 5;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x9644578fu; else y ^= 0x939abbafu;
    y -= x >> 3;
    y *= 0x966b6bbdu;
    return y ^ (y >> 16);
}
unsigned f7571(unsigned x)
{
    unsigned y = x * 0x1bc7ca67u + 0x24a071a7u;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xc91b7655u; else y ^= 0xd7b729fdu;
    y -= x >> 2;
    y *= 0x5e7626f3u;
    return y ^ (y >> 16);
}
unsigned f7572(unsigned x)
{
    unsigned y = x * 0xb83f3bedu + 0xfbb69bb5u;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x332fa24bu; else y ^= 0x9df6d5bbu;
    y -= x >> 4;
    y *= 0x40da2ad9u;
    return y ^ (y >> 16);
}
unsigned f7573(unsigned x)
{
    unsigned y = x * 0xd48230a3u + 0xe58c4133u;
    y ^= y >> 6;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xd9077cf1u; else y ^= 0x41e18269u;
    y -= x >> 2;
    y *= 0x48f6b4efu;
    return y ^ (y >> 16);
}
unsigned f7574(unsigned x)
{
    unsigned y = x * 0x3819fa09u + 0x376e15a1u;
    y ^= y >> 14;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xbffc73c7u; else y ^= 0x7ae7cf87u;
    y -= x >> 1;
    y *= 0xbf58aeb5u;
    return y ^ (y >> 16);
}
unsigned f7575(unsigned x)
{
    unsigned y = x * 0x8170359fu + 0xe351287fu;
    y ^= y >> 4;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x151f204du; else y ^= 0xc0e01895u;
    y -= x >> 3;
    y *= 0x3f260dabu;
    return y ^ (y >> 16);
}
unsigned f7576(unsigned x)
{
    unsigned y = x * 0xf8df2ce5u + 0x930bc54du;
    y ^= y >> 14;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x58aea803u; else y ^= 0x6d1a5513u;
    y -= x >> 6;
    y *= 0x19d43351u;
    return y ^ (y >> 16);
}
unsigned f7577(unsigned x)
{
    unsigned y = x * 0x07b5355bu + 0x9c05538bu;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xf63b1c69u; else y ^= 0x3a42f881u;
    y -= x >> 7;
    y *= 0x2b014d27u;
    return y ^ (y >> 16);
}
unsigned f7578(unsigned x)
{
    unsigned y = x * 0xa6431081u + 0x7c9536b9u;
    y ^= y >> 9;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xce4adaffu; else y ^= 0x830cd25fu;
    y -= x >> 7;
    y *= 0x8908b4adu;
    return y ^ (y >> 16);
}
unsigned f7579(unsigned x)
{
    unsigned y = x * 0x08cd4bd7u + 0x4a08ae57u;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x191aed45u; else y ^= 0xab59ee2du;
    y -= x >> 3;
    y *= 0xffaa4f63u;
    return y ^ (y >> 16);
}
unsigned f7580(unsigned x)
{
    unsigned y = x * 0x4df8a0ddu + 0x3a07b5e5u;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xe2d268bbu; else y ^= 0xe95b736bu;
    y -= x >> 6;
    y *= 0xa8dceec9u;
    return y ^ (y >> 16);
}
unsigned f7581(unsigned x)
{
    unsigned y = x * 0x22095513u + 0xb3d0e4e3u;
    y ^= y >> 4;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xe040cee1u; else y ^= 0x1be08599u;
    y -= x >> 1;
    y *= 0x74a3b05fu;
    return y ^ (y >> 16);
}
unsigned f7582(unsigned x)
{
    unsigned y = x * 0xe10d99f9u + 0x05844ed1u;
    y ^= y >> 3;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xafff6d37u; else y ^= 0xf0cc2437u;
    y -= x >> 7;
    y *= 0xb37e5da5u;
    return y ^ (y >> 16);
}
unsigned f7583(unsigned x)
{
    unsigned y = x * 0xeecaed0fu + 0x6775632fu;
    y ^= y >> 4;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x768dbd3du; else y ^= 0x426a0ac5u;
    y -= x >> 5;
    y *= 0xefcccc1bu;
    return y ^ (y >> 16);
}
unsigned f7584(unsigned x)
{
    unsigned y = x * 0x6e0677d5u + 0x533bcd7du;
    y ^= y >> 3;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x54c0c473u; else y ^= 0xb41a90c3u;
    y -= x >> 6;
    y *= 0x413d3d41u;
    return y ^ (y >> 16);
}
unsigned f7585(unsigned x)
{
    unsigned y = x * 0x69806fcbu + 0xcdfb553bu;
    y ^= y >> 15;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x2e9d7459u; else y ^= 0x268d89b1u;
    y -= x >> 3;
    y *= 0xfa1dbe97u;
    return y ^ (y >> 16);
}
unsigned f7586(unsigned x)
{
    unsigned y = x * 0x8fba7671u + 0x0d1abde9u;
    y ^= y >> 3;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xc5760a6fu; else y ^= 0x0984250fu;
    y -= x >> 6;
    y *= 0xc928899du;
    return y ^ (y >> 16);
}
unsigned f7587(unsigned x)
{
    unsigned y = x * 0x0760f947u + 0x4261a707u;
    y ^= y >> 4;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0xfae27035u; else y ^= 0xccd1ce5du;
    y -= x >> 6;
    y *= 0x5b2363d3u;
    return y ^ (y >> 16);
}
unsigned f7588(unsigned x)
{
    unsigned y = x * 0x4cef91cdu + 0x50356c15u;
    y ^= y >> 3;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x5aeb9b2bu; else y ^= 0x2c140d1bu;
    y -= x >> 1;
    y *= 0xde69feb9u;
    return y ^ (y >> 16);
}
unsigned f7589(unsigned x)
{
    unsigned y = x * 0xaae86583u + 0x186d0493u;
    y ^= y >> 11;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x7a81ecd1u; else y ^= 0xb85964c9u;
    y -= x >> 1;
    y *= 0xb73b57cfu;
    return y ^ (y >> 16);
}
unsigned f7590(unsigned x)
{
    unsigned y = x * 0x64b685e9u + 0xf7f3e401u;
    y ^= y >> 13;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x7c1692a7u; else y ^= 0x48af34e7u;
    y -= x >> 2;
    y *= 0xe6621895u;
    return y ^ (y >> 16);
}
unsigned f7591(unsigned x)
{
    unsigned y = x * 0x4913507fu + 0x3f33d9dfu;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xd6efe62du; else y ^= 0xce4e98f5u;
    y -= x >> 2;
    y *= 0x4c8ff68bu;
    return y ^ (y >> 16);
}
unsigned f7592(unsigned x)
{
    unsigned y = x * 0xc386cec5u + 0x02fdf1adu;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x7e90cce3u; else y ^= 0xdae04873u;
    y -= x >> 1;
    y *= 0xc3841331u;
    return y ^ (y >> 16);
}
unsigned f7593(unsigned x)
{
    unsigned y = x * 0xdd5b163bu + 0xeb6a52ebu;
    y ^= y >> 6;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x6e4b1849u; else y ^= 0xe70f76e1u;
    y -= x >> 5;
    y *= 0x2ad45c07u;
    return y ^ (y >> 16);
}
unsigned f7594(unsigned x)
{
    unsigned y = x * 0x9d1aa861u + 0x9de72119u;
    y ^= y >> 13;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x99d4e5dfu; else y ^= 0x8563b3bfu;
    y -= x >> 5;
    y *= 0xb0f1ea8du;
    return y ^ (y >> 16);
}
unsigned f7595(unsigned x)
{
    unsigned y = x * 0x0871d2b7u + 0x756e5bb7u;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x0678ff25u; else y ^= 0x1919ca8du;
    y -= x >> 5;
    y *= 0x01c06443u;
    return y ^ (y >> 16);
}
unsigned f7596(unsigned x)
{
    unsigned y = x * 0x670b0ebdu + 0x5f9abe45u;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x893a399bu; else y ^= 0xd273a2cbu;
    y -= x >> 6;
    y *= 0x4ad85aa9u;
    return y ^ (y >> 16);
}
unsigned f7597(unsigned x)
{
    unsigned y = x * 0x75be61f3u + 0x5713a043u;
    y ^= y >> 12;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x0501d6c1u; else y ^= 0x89b71ff9u;
    y -= x >> 4;
    y *= 0x624cab3fu;
    return y ^ (y >> 16);
}
unsigned f7598(unsigned x)
{
    unsigned y = x * 0xb02bbdd9u + 0x0387d531u;
    y ^= y >> 9;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x38b0e417u; else y ^= 0x07d40197u;
    y -= x >> 7;
    y *= 0x7f8adf85u;
    return y ^ (y >> 16);
}
unsigned f7599(unsigned x)
{
    unsigned y = x * 0xe3985fefu + 0xf52f8c8fu;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xe7ac9b1du; else y ^= 0x4f68c325u;
    y -= x >> 2;
    y *= 0x0eae8cfbu;
    return y ^ (y >> 16);
}
unsigned f7600(unsigned x)
{
    unsigned y = x * 0x90a731b5u + 0xad8d31ddu;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x983dc153u; else y ^= 0xfa9e7c23u;
    y -= x >> 4;
    y *= 0xe55fb521u;
    return y ^ (y >> 16);
}
unsigned f7601(unsigned x)
{
    unsigned y = x * 0x6a4428abu + 0xa0e54c9bu;
    y ^= y >> 12;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xf9db0839u; else y ^= 0xb213c011u;
    y -= x >> 3;
    y *= 0xb5142577u;
    return y ^ (y >> 16);
}
unsigned f7602(unsigned x)
{
    unsigned y = x * 0x2edaa651u + 0x83a56049u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x72366d4fu; else y ^= 0x8ece7e6fu;
    y -= x >> 3;
    y *= 0xb14bd77du;
    return y ^ (y >> 16);
}
unsigned f7603(unsigned x)
{
    unsigned y = x * 0x5daed827u + 0xfcb1cc67u;
    y ^= y >> 15;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x02a59a15u; else y ^= 0xd4ece2bdu;
    y -= x >> 5;
    y *= 0x312050b3u;
    return y ^ (y >> 16);
}
unsigned f7604(unsigned x)
{
    unsigned y = x * 0x94f217adu + 0x2952ac75u;
    y ^= y >> 14;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xe03d440bu; else y ^= 0x4e8d347bu;
    y -= x >> 1;
    y *= 0x4a3f0299u;
    return y ^ (y >> 16);
}
unsigned f7605(unsigned x)
{
    unsigned y = x * 0xe5ea4a63u + 0xb137b7f3u;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x67b78cb1u; else y ^= 0x9624b729u;
    y -= x >> 7;
    y *= 0x3026aaafu;
    return y ^ (y >> 16);
}
unsigned f7606(unsigned x)
{
    unsigned y = x * 0xd34441c9u + 0x68cb2261u;
    y ^= y >> 5;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xbafd6187u; else y ^= 0x453d8a47u;
    y -= x >> 7;
    y *= 0x353fb275u;
    return y ^ (y >> 16);
}
unsigned f7607(unsigned x)
{
    unsigned y = x * 0x2a691b5fu + 0x1dcb7b3fu;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x00eadc0du; else y ^= 0x30538955u;
    y -= x >> 2;
    y *= 0xd4278f6bu;
    return y ^ (y >> 16);
}
unsigned f7608(unsigned x)
{
    unsigned y = x * 0x2b6ea0a5u + 0x15e48e0du;
    y ^= y >> 11;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x20a6a1c3u; else y ^= 0x0a482bd3u;
    y -= x >> 2;
    y *= 0xd6472311u;
    return y ^ (y >> 16);
}
unsigned f7609(unsigned x)
{
    unsigned y = x * 0xabfaa71bu + 0x70bf424bu;
    y ^= y >> 10;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x98a44429u; else y ^= 0xe9a56541u;
    y -= x >> 1;
    y *= 0xb18c1ae7u;
    return y ^ (y >> 16);
}
unsigned f7610(unsigned x)
{
    unsigned y = x * 0xc0317041u + 0xf6c07b79u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xee29a0bfu; else y ^= 0xa7a7851fu;
    y -= x >> 3;
    y *= 0x41dd506du;
    return y ^ (y >> 16);
}
unsigned f7611(unsigned x)
{
    unsigned y = x * 0x29870997u + 0x536ef917u;
    y ^= y >> 11;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xd4ef4105u; else y ^= 0xdcc616edu;
    y -= x >> 4;
    y *= 0x43a22923u;
    return y ^ (y >> 16);
}
unsigned f7612(unsigned x)
{
    unsigned y = x * 0x060bac9du + 0x3e3836a5u;
    y ^= y >> 7;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xc733ba7bu; else y ^= 0xc833c22bu;
    y -= x >> 5;
    y *= 0x1b74f689u;
    return y ^ (y >> 16);
}
unsigned f7613(unsigned x)
{
    unsigned y = x * 0x2b8b1ed3u + 0x160c4ba3u;
    y ^= y >> 3;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x055a0ea1u; else y ^= 0xa78d2a59u;
    y -= x >> 7;
    y *= 0xb3d8561fu;
    return y ^ (y >> 16);
}
unsigned f7614(unsigned x)
{
    unsigned y = x * 0xf09711b9u + 0xe408cb91u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x08eb0af7u; else y ^= 0x59aecef7u;
    y -= x >> 2;
    y *= 0x3c879165u;
    return y ^ (y >> 16);
}
unsigned f7615(unsigned x)
{
    unsigned y = x * 0x125482cfu + 0x072aa5efu;
    y ^= y >> 10;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x1191a8fdu; else y ^= 0x8b69eb85u;
    y -= x >> 7;
    y *= 0x8fb9fddbu;
    return y ^ (y >> 16);
}
unsigned f7616(unsigned x)
{
    unsigned y = x * 0x98a41b95u + 0xe6bf063du;
    y ^= y >> 9;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xc36a6e33u; else y ^= 0x8e905783u;
    y -= x >> 5;
    y *= 0xa0715d01u;
    return y ^ (y >> 16);
}
unsigned f7617(unsigned x)
{
    unsigned y = x * 0x42fd918bu + 0x630b33fbu;
    y ^= y >> 13;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x84bdcc19u; else y ^= 0x4b8f6671u;
    y -= x >> 7;
    y *= 0xc9ab3c57u;
    return y ^ (y >> 16);
}
unsigned f7618(unsigned x)
{
    unsigned y = x * 0xd7160631u + 0x436372a9u;
    y ^= y >> 15;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x95fd802fu; else y ^= 0xeb91c7cfu;
    y -= x >> 2;
    y *= 0xd10d555du;
    return y ^ (y >> 16);
}
unsigned f7619(unsigned x)
{
    unsigned y = x * 0xcf296707u + 0x06a8e1c7u;
    y ^= y >> 5;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x719cf3f5u; else y ^= 0xd4e0671du;
    y -= x >> 1;
    y *= 0x2064ed93u;
    return y ^ (y >> 16);
}
unsigned f7620(unsigned x)
{
    unsigned y = x * 0x107ecd8du + 0x2ee65cd5u;
    y ^= y >> 15;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x0a1c9cebu; else y ^= 0xccfa4bdbu;
    y -= x >> 2;
    y *= 0xd0113679u;
    return y ^ (y >> 16);
}
unsigned f7621(unsigned x)
{
    unsigned y = x * 0xb37fdf43u + 0xd2845b53u;
    y ^= y >> 4;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xab605c91u; else y ^= 0x7b9b7989u;
    y -= x >> 2;
    y *= 0xc930ad8fu;
    return y ^ (y >> 16);
}
unsigned f7622(unsigned x)
{
    unsigned y = x * 0x2d7b2da9u + 0xdd4bd0c1u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xc928e067u; else y ^= 0x8faacfa7u;
    y -= x >> 7;
    y *= 0x39297c55u;
    return y ^ (y >> 16);
}
unsigned f7623(unsigned x)
{
    unsigned y = x * 0x88e9963fu + 0x69300c9fu;
    y ^= y >> 8;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x8f4801edu; else y ^= 0x5ac6e9b5u;
    y -= x >> 4;
    y *= 0xf8e4d84bu;
    return y ^ (y >> 16);
}
unsigned f7624(unsigned x)
{
    unsigned y = x * 0x7bcea285u + 0xe2979a6du;
    y ^= y >> 9;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xc8e826a3u; else y ^= 0x49e9ff33u;
    y -= x >> 2;
    y *= 0x18d562f1u;
    return y ^ (y >> 16);
}
unsigned f7625(unsigned x)
{
    unsigned y = x * 0x448be7fbu + 0xb59c21abu;
    y ^= y >> 13;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x5afea009u; else y ^= 0x215cc3a1u;
    y -= x >> 3;
    y *= 0xa7a089c7u;
    return y ^ (y >> 16);
}
unsigned f7626(unsigned x)
{
    unsigned y = x * 0xf43f6821u + 0xf97945d9u;
    y ^= y >> 10;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x4ac10b9fu; else y ^= 0xbff0467fu;
    y -= x >> 7;
    y *= 0xb402e64du;
    return y ^ (y >> 16);
}
unsigned f7627(unsigned x)
{
    unsigned y = x * 0x6284f077u + 0x65228677u;
    y ^= y >> 11;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xcbb5b2e5u; else y ^= 0x5936d34du;
    y -= x >> 5;
    y *= 0xab479e03u;
    return y ^ (y >> 16);
}
unsigned f7628(unsigned x)
{
    unsigned y = x * 0x21327a7du + 0xbbb81f05u;
    y ^= y >> 11;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x49b6eb5bu; else y ^= 0x0033d18bu;
    y -= x >> 2;
    y *= 0x3c6ac269u;
    return y ^ (y >> 16);
}
unsigned f7629(unsigned x)
{
    unsigned y = x * 0x97678bb3u + 0x4152e703u;
    y ^= y >> 4;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x82017681u; else y ^= 0xf3baa4b9u;
    y -= x >> 6;
    y *= 0x04beb0ffu;
    return y ^ (y >> 16);
}
unsigned f7630(unsigned x)
{
    unsigned y = x * 0xa2079599u + 0x985f31f1u;
    y ^= y >> 3;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xb325e1d7u; else y ^= 0xd3748c57u;
    y -= x >> 5;
    y *= 0x2dac7345u;
    return y ^ (y >> 16);
}
unsigned f7631(unsigned x)
{
    unsigned y = x * 0xe47755afu + 0x157eaf4fu;
    y ^= y >> 4;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x6674e6ddu; else y ^= 0xa84583e5u;
    y -= x >> 5;
    y *= 0xfbe71ebbu;
    return y ^ (y >> 16);
}
unsigned f7632(unsigned x)
{
    unsigned y = x * 0x07353575u + 0x13a94a9du;
    y ^= y >> 14;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x863ecb13u; else y ^= 0xec8822e3u;
    y -= x >> 1;
    y *= 0xcf2a34e1u;
    return y ^ (y >> 16);
}
unsigned f7633(unsigned x)
{
    unsigned y = x * 0xaaa4aa6bu + 0x8c050b5bu;
    y ^= y >> 14;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x0afdbff9u; else y ^= 0x70587cd1u;
    y -= x >> 6;
    y *= 0x665b0337u;
    return y ^ (y >> 16);
}
unsigned f7634(unsigned x)
{
    unsigned y = x * 0x83249611u + 0x1cacf509u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xb643430fu; else y ^= 0x83e6012fu;
    y -= x >> 5;
    y *= 0x16a5033du;
    return y ^ (y >> 16);
}
unsigned f7635(unsigned x)
{
    unsigned y = x * 0x1848a5e7u + 0x2f5ee727u;
    y ^= y >> 13;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xc5007dd5u; else y ^= 0x2d845b7du;
    y -= x >> 4;
    y *= 0x34e93a73u;
    return y ^ (y >> 16);
}
unsigned f7636(unsigned x)
{
    unsigned y = x * 0xabcdb36du + 0x04c87d35u;
    y ^= y >> 6;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x6b81a5cbu; else y ^= 0xcaf3533bu;
    y -= x >> 4;
    y *= 0xe7989a59u;
    return y ^ (y >> 16);
}
unsigned f7637(unsigned x)
{
    unsigned y = x * 0x0da12423u + 0x7aeaeeb3u;
    y ^= y >> 14;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xfc345c71u; else y ^= 0x4515abe9u;
    y -= x >> 1;
    y *= 0x23d1606fu;
    return y ^ (y >> 16);
}
unsigned f7638(unsigned x)
{
    unsigned y = x * 0x49134989u + 0x64cdef21u;
    y ^= y >> 3;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xff110f47u; else y ^= 0x630f0507u;
    y -= x >> 5;
    y *= 0x6b577635u;
    return y ^ (y >> 16);
}
unsigned f7639(unsigned x)
{
    unsigned y = x * 0x540cc11fu + 0xa7798dffu;
    y ^= y >> 3;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xea3f57cdu; else y ^= 0xbd80ba15u;
    y -= x >> 3;
    y *= 0x29bfd12bu;
    return y ^ (y >> 16);
}
unsigned f7640(unsigned x)
{
    unsigned y = x * 0xebded465u + 0xfbef16cdu;
    y ^= y >> 15;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xcd4d5b83u; else y ^= 0xc45dc293u;
    y -= x >> 2;
    y *= 0xfde6d2d1u;
    return y ^ (y >> 16);
}
unsigned f7641(unsigned x)
{
    unsigned y = x * 0xc406d8dbu + 0x9f98f10bu;
    y ^= y >> 7;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xc7122be9u; else y ^= 0x298d9201u;
    y -= x >> 1;
    y *= 0x0189a8a7u;
    return y ^ (y >> 16);
}
unsigned f7642(unsigned x)
{
    unsigned y = x * 0xc9fc9001u + 0x54698039u;
    y ^= y >> 12;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xbb13267fu; else y ^= 0x4055f7dfu;
    y -= x >> 4;
    y *= 0xeb9aac2du;
    return y ^ (y >> 16);
}
unsigned f7643(unsigned x)
{
    unsigned y = x * 0xb5e38757u + 0x47a103d7u;
    y ^= y >> 11;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x1e0454c5u; else y ^= 0x6d43ffadu;
    y -= x >> 3;
    y *= 0xeaa8c2e3u;
    return y ^ (y >> 16);
}
unsigned f7644(unsigned x)
{
    unsigned y = x * 0x1ab7785du + 0xb9f27765u;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x09bbcc3bu; else y ^= 0x0c0bd0ebu;
    y -= x >> 6;
    y *= 0xfb71be49u;
    return y ^ (y >> 16);
}
unsigned f7645(unsigned x)
{
    unsigned y = x * 0xd94ba893u + 0x057f7263u;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xc7b00e61u; else y ^= 0x28978f19u;
    y -= x >> 3;
    y *= 0x7c77bbdfu;
    return y ^ (y >> 16);
}
unsigned f7646(unsigned x)
{
    unsigned y = x * 0xf0354979u + 0xcde30851u;
    y ^= y >> 3;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xd5d968b7u; else y ^= 0x7e3d39b7u;
    y -= x >> 2;
    y *= 0x82318525u;
    return y ^ (y >> 16);
}
unsigned f7647(unsigned x)
{
    unsigned y = x * 0x4f78d88fu + 0x3443a8afu;
    y ^= y >> 12;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xc48e54bdu; else y ^= 0x53d38c45u;
    y -= x >> 6;
    y *= 0x282def9bu;
    return y ^ (y >> 16);
}
unsigned f7648(unsigned x)
{
    unsigned y = x * 0x49927f55u + 0xc523fefdu;
    y ^= y >> 8;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x5cb2d7f3u; else y ^= 0x6d1dde43u;
    y -= x >> 3;
    y *= 0x7a423cc1u;
    return y ^ (y >> 16);
}
unsigned f7649(unsigned x)
{
    unsigned y = x * 0xa431734bu + 0xef6ad2bbu;
    y ^= y >> 9;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xf452e3d9u; else y ^= 0x59c70331u;
    y -= x >> 3;
    y *= 0xc59b7a17u;
    return y ^ (y >> 16);
}
unsigned f7650(unsigned x)
{
    unsigned y = x * 0xd9be55f1u + 0x1bd9e769u;
    y ^= y >> 15;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xe47fb5efu; else y ^= 0x57e32a8fu;
    y -= x >> 4;
    y *= 0xdc4ae11du;
    return y ^ (y >> 16);
}
unsigned f7651(unsigned x)
{
    unsigned y = x * 0x018494c7u + 0x61ebdc87u;
    y ^= y >> 11;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x660837b5u; else y ^= 0xbbb0bfddu;
    y -= x >> 2;
    y *= 0x46a53753u;
    return y ^ (y >> 16);
}
unsigned f7652(unsigned x)
{
    unsigned y = x * 0xbf16c94du + 0x4ad10d95u;
    y ^= y >> 14;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xe3645eabu; else y ^= 0xc8104a9bu;
    y -= x >> 7;
    y *= 0x348d2e39u;
    return y ^ (y >> 16);
}
unsigned f7653(unsigned x)
{
    unsigned y = x * 0xba461903u + 0x85037213u;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0xbceb8c51u; else y ^= 0x0aeb4e49u;
    y -= x >> 2;
    y *= 0x6d80c34fu;
    return y ^ (y >> 16);
}
unsigned f7654(unsigned x)
{
    unsigned y = x * 0x27c49569u + 0xcaa97d81u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xc12dee27u; else y ^= 0x16822a67u;
    y -= x >> 6;
    y *= 0x3101a015u;
    return y ^ (y >> 16);
}
unsigned f7655(unsigned x)
{
    unsigned y = x * 0x074a9bffu + 0xfabfff5fu;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xe608ddadu; else y ^= 0xc458fa75u;
    y -= x >> 3;
    y *= 0x21b07a0bu;
    return y ^ (y >> 16);
}
unsigned f7656(unsigned x)
{
    unsigned y = x * 0x9ed73645u + 0x70c3032du;
    y ^= y >> 4;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x4fce4063u; else y ^= 0x803b75f3u;
    y -= x >> 4;
    y *= 0xa43372b1u;
    return y ^ (y >> 16);
}
unsigned f7657(unsigned x)
{
    unsigned y = x * 0x936379bbu + 0x704db06bu;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x1a96e7c9u; else y ^= 0x598fd061u;
    y -= x >> 1;
    y *= 0xbfbf7787u;
    return y ^ (y >> 16);
}
unsigned f7658(unsigned x)
{
    unsigned y = x * 0x7e20e7e1u + 0xf1e92a99u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xd697f15fu; else y ^= 0x36f0993fu;
    y -= x >> 4;
    y *= 0x38dca20du;
    return y ^ (y >> 16);
}
unsigned f7659(unsigned x)
{
    unsigned y = x * 0x321ace37u + 0xb4027137u;
    y ^= y >> 10;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xeb1326a5u; else y ^= 0x73c59c0du;
    y -= x >> 2;
    y *= 0x7fbd97c3u;
    return y ^ (y >> 16);
}
unsigned f7660(unsigned x)
{
    unsigned y = x * 0xc0d2a63du + 0x16bf3fc5u;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x4c3a5d1bu; else y ^= 0xd953c04bu;
    y -= x >> 4;
    y *= 0xd241ea29u;
    return y ^ (y >> 16);
}
unsigned f7661(unsigned x)
{
    unsigned y = x * 0xdd2f7573u + 0x6b29edc3u;
    y ^= y >> 11;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xcf1dd641u; else y ^= 0x3c7be979u;
    y -= x >> 2;
    y *= 0xce7b76bfu;
    return y ^ (y >> 16);
}
unsigned f7662(unsigned x)
{
    unsigned y = x * 0x32d82d59u + 0xedec4eb1u;
    y ^= y >> 10;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x1b7d9f97u; else y ^= 0x7f20d717u;
    y -= x >> 3;
    y *= 0x554ec705u;
    return y ^ (y >> 16);
}
unsigned f7663(unsigned x)
{
    unsigned y = x * 0xd4d10b6fu + 0x1391920fu;
    y ^= y >> 6;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x7615f29du; else y ^= 0x37ec04a5u;
    y -= x >> 6;
    y *= 0x3586707bu;
    return y ^ (y >> 16);
}
unsigned f7664(unsigned x)
{
    unsigned y = x * 0xb8f3f935u + 0x0807235du;
    y ^= y >> 14;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x8ebe94d3u; else y ^= 0x44e989a3u;
    y -= x >> 1;
    y *= 0x567174a1u;
    return y ^ (y >> 16);
}
unsigned f7665(unsigned x)
{
    unsigned y = x * 0x7e9bec2bu + 0xbcd48a1bu;
    y ^= y >> 11;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xd47537b9u; else y ^= 0xfd32f991u;
    y -= x >> 4;
    y *= 0x2de4a0f7u;
    return y ^ (y >> 16);
}
unsigned f7666(unsigned x)
{
    unsigned y = x * 0x2d9b45d1u + 0x894249c9u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xbe2ad8cfu; else y ^= 0x03a143efu;
    y -= x >> 4;
    y *= 0xe836eefdu;
    return y ^ (y >> 16);
}
unsigned f7667(unsigned x)
{
    unsigned y = x * 0x5f5533a7u + 0xa567c1e7u;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0xa9ec2195u; else y ^= 0xd83d943du;
    y -= x >> 1;
    y *= 0xf990e433u;
    return y ^ (y >> 16);
}
unsigned f7668(unsigned x)
{
    unsigned y = x * 0x0e920f2du + 0x9cd80df5u;
    y ^= y >> 12;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x9cbcc78bu; else y ^= 0x9fe931fbu;
    y -= x >> 2;
    y *= 0x86a6f219u;
    return y ^ (y >> 16);
}
unsigned f7669(unsigned x)
{
    unsigned y = x * 0x4b66bde3u + 0xa765e573u;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xfc3dec31u; else y ^= 0x217460a9u;
    y -= x >> 7;
    y *= 0x5fb6d62fu;
    return y ^ (y >> 16);
}
unsigned f7670(unsigned x)
{
    unsigned y = x * 0xf7471149u + 0x96367be1u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x7ff77d07u; else y ^= 0x1d1c3fc7u;
    y -= x >> 6;
    y *= 0xdb5ff9f5u;
    return y ^ (y >> 16);
}
unsigned f7671(unsigned x)
{
    unsigned y = x * 0xaa1b26dfu + 0x211b60bfu;
    y ^= y >> 12;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xc2dc938du; else y ^= 0xd727aad5u;
    y -= x >> 2;
    y *= 0xe7aed2ebu;
    return y ^ (y >> 16);
}
unsigned f7672(unsigned x)
{
    unsigned y = x * 0xa3efc825u + 0xcbeb5f8du;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x3e62d543u; else y ^= 0x601b1953u;
    y -= x >> 5;
    y *= 0xd6734291u;
    return y ^ (y >> 16);
}
unsigned f7673(unsigned x)
{
    unsigned y = x * 0x6799ca9bu + 0xc5525fcbu;
    y ^= y >> 14;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xbf44d3a9u; else y ^= 0xc4bb7ec1u;
    y -= x >> 1;
    y *= 0xeeb9f667u;
    return y ^ (y >> 16);
}
unsigned f7674(unsigned x)
{
    unsigned y = x * 0xf9646fc1u + 0xf85044f9u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xc0c76c3fu; else y ^= 0x4dd82a9fu;
    y -= x >> 5;
    y *= 0x5800c7edu;
    return y ^ (y >> 16);
}
unsigned f7675(unsigned x)
{
    unsigned y = x * 0xf1a2c517u + 0x7f5ece97u;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x3e1a2885u; else y ^= 0x4393a86du;
    y -= x >> 4;
    y *= 0xb47e1ca3u;
    return y ^ (y >> 16);
}
unsigned f7676(unsigned x)
{
    unsigned y = x * 0x4dbc041du + 0xabf67825u;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xa22a9dfbu; else y ^= 0xb1a39fabu;
    y -= x >> 3;
    y *= 0x66934609u;
    return y ^ (y >> 16);
}
unsigned f7677(unsigned x)
{
    unsigned y = x * 0x5b0af253u + 0x56ea5923u;
    y ^= y >> 10;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x3d02ce21u; else y ^= 0x61bfb3d9u;
    y -= x >> 3;
    y *= 0x3a41e19fu;
    return y ^ (y >> 16);
}
unsigned f7678(unsigned x)
{
    unsigned y = x * 0xeda84139u + 0x1dd30511u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x3a8a8677u; else y ^= 0x17376477u;
    y -= x >> 4;
    y *= 0xae3c38e5u;
    return y ^ (y >> 16);
}
unsigned f7679(unsigned x)
{
    unsigned y = x * 0x81f7ee4fu + 0xff806b6fu;
    y ^= y >> 6;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x3143c07du; else y ^= 0xfa66ed05u;
    y -= x >> 1;
    y *= 0x90e8a15bu;
    return y ^ (y >> 16);
}
unsigned f7680(unsigned x)
{
    unsigned y = x * 0x9a91a315u + 0x652ab7bdu;
    y ^= y >> 12;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x305a01b3u; else y ^= 0x84832503u;
    y -= x >> 4;
    y *= 0xc46fdc81u;
    return y ^ (y >> 16);
}
unsigned f7681(unsigned x)
{
    unsigned y = x * 0xd4dc150bu + 0x7fda317bu;
    y ^= y >> 5;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x6b1cbb99u; else y ^= 0x0bf45ff1u;
    y -= x >> 5;
    y *= 0xf1ae77d7u;
    return y ^ (y >> 16);
}
unsigned f7682(unsigned x)
{
    unsigned y = x * 0x7d7365b1u + 0xe93e1c29u;
    y ^= y >> 6;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x6cbcabafu; else y ^= 0xbf384d4fu;
    y -= x >> 4;
    y *= 0x6ca12cddu;
    return y ^ (y >> 16);
}
unsigned f7683(unsigned x)
{
    unsigned y = x * 0x12328287u + 0x1cea9747u;
    y ^= y >> 14;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xd1e43b75u; else y ^= 0x5802d89du;
    y -= x >> 6;
    y *= 0xbda44113u;
    return y ^ (y >> 16);
}
unsigned f7684(unsigned x)
{
    unsigned y = x * 0xca77850du + 0x92b57e55u;
    y ^= y >> 4;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x0e82e06bu; else y ^= 0x8a16095bu;
    y -= x >> 2;
    y *= 0xd99de5f9u;
    return y ^ (y >> 16);
}
unsigned f7685(unsigned x)
{
    unsigned y = x * 0x1efb12c3u + 0x74aa48d3u;
    y ^= y >> 12;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x74e37c11u; else y ^= 0x1908e309u;
    y -= x >> 1;
    y *= 0x3feb990fu;
    return y ^ (y >> 16);
}
unsigned f7686(unsigned x)
{
    unsigned y = x * 0x1152bd29u + 0x0accea41u;
    y ^= y >> 14;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xb7e5bbe7u; else y ^= 0x05f54527u;
    y -= x >> 7;
    y *= 0xa7aa83d5u;
    return y ^ (y >> 16);
}
unsigned f7687(unsigned x)
{
    unsigned y = x * 0xcff661bfu + 0x74a3b21fu;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x2cf2796du; else y ^= 0x59c4cb35u;
    y -= x >> 7;
    y *= 0xceb2dbcbu;
    return y ^ (y >> 16);
}
unsigned f7688(unsigned x)
{
    unsigned y = x * 0xf6608a05u + 0x14402bedu;
    y ^= y >> 8;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x53031a23u; else y ^= 0x2294acb3u;
    y -= x >> 1;
    y *= 0x0b5e4271u;
    return y ^ (y >> 16);
}
unsigned f7689(unsigned x)
{
    unsigned y = x * 0x41a1cb7bu + 0x983eff2bu;
    y ^= y >> 7;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x4ad3ef89u; else y ^= 0x3a689d21u;
    y -= x >> 1;
    y *= 0xa6f12547u;
    return y ^ (y >> 16);
}
unsigned f7690(unsigned x)
{
    unsigned y = x * 0xd07f27a1u + 0xc9f6cf59u;
    y ^= y >> 6;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x2919971fu; else y ^= 0xcb24abffu;
    y -= x >> 3;
    y *= 0x713f1dcdu;
    return y ^ (y >> 16);
}
unsigned f7691(unsigned x)
{
    unsigned y = x * 0x1af36bf7u + 0x9ace1bf7u;
    y ^= y >> 11;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x0e515a65u; else y ^= 0x2f8624cdu;
    y -= x >> 2;
    y *= 0x9ee25183u;
    return y ^ (y >> 16);
}
unsigned f7692(unsigned x)
{
    unsigned y = x * 0x67ab91fdu + 0x4f702085u;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xe8848edbu; else y ^= 0x3a936f0bu;
    y -= x >> 6;
    y *= 0x8a1dd1e9u;
    return y ^ (y >> 16);
}
unsigned f7693(unsigned x)
{
    unsigned y = x * 0xd6d61f33u + 0x8958b483u;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x6216f601u; else y ^= 0x06baee39u;
    y -= x >> 4;
    y *= 0x8b42fc7fu;
    return y ^ (y >> 16);
}
unsigned f7694(unsigned x)
{
    unsigned y = x * 0xd05d8519u + 0x3eef2b71u;
    y ^= y >> 3;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xf5781d57u; else y ^= 0xa398e1d7u;
    y -= x >> 2;
    y *= 0x8031dac5u;
    return y ^ (y >> 16);
}
unsigned f7695(unsigned x)
{
    unsigned y = x * 0xf065812fu + 0xe02834cfu;
    y ^= y >> 12;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x184fbe5du; else y ^= 0x3d1c4565u;
    y -= x >> 3;
    y *= 0xf34c823bu;
    return y ^ (y >> 16);
}
unsigned f7696(unsigned x)
{
    unsigned y = x * 0x1fa37cf5u + 0xe166bc1du;
    y ^= y >> 10;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x217d1e93u; else y ^= 0x1882b063u;
    y -= x >> 5;
    y *= 0xd0f57461u;
    return y ^ (y >> 16);
}
unsigned f7697(unsigned x)
{
    unsigned y = x * 0x8de9edebu + 0x2013c8dbu;
    y ^= y >> 8;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xa4016f79u; else y ^= 0xf3633651u;
    y -= x >> 4;
    y *= 0x6f70feb7u;
    return y ^ (y >> 16);
}
unsigned f7698(unsigned x)
{
    unsigned y = x * 0x73feb591u + 0xfc255e89u;
    y ^= y >> 10;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xa5ad2e8fu; else y ^= 0x5ec046afu;
    y -= x >> 7;
    y *= 0x07c19abdu;
    return y ^ (y >> 16);
}
unsigned f7699(unsigned x)
{
    unsigned y = x * 0x06948167u + 0x078c5ca7u;
    y ^= y >> 9;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x0b288555u; else y ^= 0x8bd88cfdu;
    y -= x >> 1;
    y *= 0xced74df3u;
    return y ^ (y >> 16);
}
unsigned f7700(unsigned x)
{
    unsigned y = x * 0x8eff2aedu + 0xc0415eb5u;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xfbaea94bu; else y ^= 0x1a2ed0bbu;
    y -= x >> 7;
    y *= 0x552a09d9u;
    return y ^ (y >> 16);
}
unsigned f7701(unsigned x)
{
    unsigned y = x * 0x5efb17a3u + 0x5b689c33u;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x8d943bf1u; else y ^= 0xbe00d569u;
    y -= x >> 4;
    y *= 0xdf970befu;
    return y ^ (y >> 16);
}
unsigned f7702(unsigned x)
{
    unsigned y = x * 0xfb9f9909u + 0x27c4c8a1u;
    y ^= y >> 3;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xf170aac7u; else y ^= 0x7c253a87u;
    y -= x >> 5;
    y *= 0xbf193db5u;
    return y ^ (y >> 16);
}
unsigned f7703(unsigned x)
{
    unsigned y = x * 0x98544c9fu + 0xeb70f37fu;
    y ^= y >> 13;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x3c828f4du; else y ^= 0xac085b95u;
    y -= x >> 2;
    y *= 0x75b494abu;
    return y ^ (y >> 16);
}
unsigned f7704(unsigned x)
{
    unsigned y = x * 0x7d617be5u + 0xcc99684du;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x13a70f03u; else y ^= 0x62403013u;
    y -= x >> 6;
    y *= 0x65ac7251u;
    return y ^ (y >> 16);
}
unsigned f7705(unsigned x)
{
    unsigned y = x * 0x6e737c5bu + 0x3eab8e8bu;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x7efc3b69u; else y ^= 0x45ef2b81u;
    y -= x >> 1;
    y *= 0x0cdd0427u;
    return y ^ (y >> 16);
}
unsigned f7706(unsigned x)
{
    unsigned y = x * 0x44290f81u + 0x0534c9b9u;
    y ^= y >> 14;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x4b0671ffu; else y ^= 0x90ee1d5fu;
    y -= x >> 7;
    y *= 0x18cfa3adu;
    return y ^ (y >> 16);
}
unsigned f7707(unsigned x)
{
    unsigned y = x * 0xe084c2d7u + 0x13685957u;
    y ^= y >> 9;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x3ef0bc45u; else y ^= 0x0675112du;
    y -= x >> 4;
    y *= 0x20e23663u;
    return y ^ (y >> 16);
}
unsigned f7708(unsigned x)
{
    unsigned y = x * 0x20d94fddu + 0xd30438e5u;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x48402fbbu; else y ^= 0x75bb2e6bu;
    y -= x >> 1;
    y *= 0x3a998dc9u;
    return y ^ (y >> 16);
}
unsigned f7709(unsigned x)
{
    unsigned y = x * 0xa088fc13u + 0x9f0cffe3u;
    y ^= y >> 11;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x3b124de1u; else y ^= 0xd5c59899u;
    y -= x >> 3;
    y *= 0x18f6c75fu;
    return y ^ (y >> 16);
}
unsigned f7710(unsigned x)
{
    unsigned y = x * 0xb6aff8f9u + 0xee98c1d1u;
    y ^= y >> 8;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x1abe6437u; else y ^= 0x9d5d4f37u;
    y -= x >> 4;
    y *= 0xaa67aca5u;
    return y ^ (y >> 16);
}
unsigned f7711(unsigned x)
{
    unsigned y = x * 0x4591c40fu + 0x39a0ee2fu;
    y ^= y >> 7;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xb971ec3du; else y ^= 0x9de40dc5u;
    y -= x >> 7;
    y *= 0x61aa131bu;
    return y ^ (y >> 16);
}
unsigned f7712(unsigned x)
{
    unsigned y = x * 0x656186d5u + 0xfd93307du;
    y ^= y >> 8;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x0e1feb73u; else y ^= 0xc9802bc3u;
    y -= x >> 4;
    y *= 0x34ba3c41u;
    return y ^ (y >> 16);
}
unsigned f7713(unsigned x)
{
    unsigned y = x * 0xdcbd76cbu + 0xe119503bu;
    y ^= y >> 13;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x96db5359u; else y ^= 0xdcd77cb1u;
    y -= x >> 5;
    y *= 0x11a43597u;
    return y ^ (y >> 16);
}
unsigned f7714(unsigned x)
{
    unsigned y = x * 0x67f53571u + 0xbe5010e9u;
    y ^= y >> 5;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0xaa74616fu; else y ^= 0x5251300fu;
    y -= x >> 4;
    y *= 0xc3d0389du;
    return y ^ (y >> 16);
}
unsigned f7715(unsigned x)
{
    unsigned y = x * 0x34f33047u + 0xc0651207u;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x6ef0ff35u; else y ^= 0x4096b15du;
    y -= x >> 5;
    y *= 0x35220ad3u;
    return y ^ (y >> 16);
}
unsigned f7716(unsigned x)
{
    unsigned y = x * 0x646100cdu + 0xb553af15u;
    y ^= y >> 7;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x7338222bu; else y ^= 0x3fcb881bu;
    y -= x >> 1;
    y *= 0x4d035db9u;
    return y ^ (y >> 16);
}
unsigned f7717(unsigned x)
{
    unsigned y = x * 0x015ecc83u + 0xa638df93u;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x59082bd1u; else y ^= 0x18b437c9u;
    y -= x >> 7;
    y *= 0x9c312ecfu;
    return y ^ (y >> 16);
}
unsigned f7718(unsigned x)
{
    unsigned y = x * 0x67e5a4e9u + 0xa8761701u;
    y ^= y >> 8;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xc11049a7u; else y ^= 0x46c41fe7u;
    y -= x >> 6;
    y *= 0x36e42795u;
    return y ^ (y >> 16);
}
unsigned f7719(unsigned x)
{
    unsigned y = x * 0xaeace77fu + 0x179b24dfu;
    y ^= y >> 9;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x75c4d52du; else y ^= 0x29ca5bf5u;
    y -= x >> 3;
    y *= 0xc7abfd8bu;
    return y ^ (y >> 16);
}
unsigned f7720(unsigned x)
{
    unsigned y = x * 0x0c2a9dc5u + 0xf3cf14adu;
    y ^= y >> 10;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xd246b3e3u; else y ^= 0x95b5a373u;
    y -= x >> 4;
    y *= 0xb415d231u;
    return y ^ (y >> 16);
}
unsigned f7721(unsigned x)
{
    unsigned y = x * 0x8706dd3bu + 0x6a300debu;
    y ^= y >> 6;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x4975b749u; else y ^= 0x2ea729e1u;
    y -= x >> 1;
    y *= 0x50f59307u;
    return y ^ (y >> 16);
}
unsigned f7722(unsigned x)
{
    unsigned y = x * 0x411a2761u + 0x84623419u;
    y ^= y >> 7;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0xee05fcdfu; else y ^= 0x1d4c7ebfu;
    y -= x >> 3;
    y *= 0x4eea598du;
    return y ^ (y >> 16);
}
unsigned f7723(unsigned x)
{
    unsigned y = x * 0x80cec9b7u + 0x124586b7u;
    y ^= y >> 6;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x9f304e25u; else y ^= 0x13386d8du;
    y -= x >> 3;
    y *= 0xe875cb43u;
    return y ^ (y >> 16);
}
unsigned f7724(unsigned x)
{
    unsigned y = x * 0xf77d3dbdu + 0x048ac145u;
    y ^= y >> 8;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x3655809bu; else y ^= 0xc0b2ddcbu;
    y -= x >> 1;
    y *= 0xa1be79a9u;
    return y ^ (y >> 16);
}
unsigned f7725(unsigned x)
{
    unsigned y = x * 0xd41b88f3u + 0x109f3b43u;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x70acd5c1u; else y ^= 0xb537b2f9u;
    y -= x >> 2;
    y *= 0xc6d5423fu;
    return y ^ (y >> 16);
}
unsigned f7726(unsigned x)
{
    unsigned y = x * 0xa8579cd9u + 0x8627c831u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x84d55b17u; else y ^= 0x999cac97u;
    y -= x >> 4;
    y *= 0xf815ae85u;
    return y ^ (y >> 16);
}
unsigned f7727(unsigned x)
{
    unsigned y = x * 0x32f4b6efu + 0x2c02978fu;
    y ^= y >> 5;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x0ee24a1du; else y ^= 0xb6964625u;
    y -= x >> 1;
    y *= 0x2cf953fbu;
    return y ^ (y >> 16);
}
unsigned f7728(unsigned x)
{
    unsigned y = x * 0x7503c0b5u + 0xb68814ddu;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x6e3a6853u; else y ^= 0x3c139723u;
    y -= x >> 3;
    y *= 0x54763421u;
    return y ^ (y >> 16);
}
unsigned f7729(unsigned x)
{
    unsigned y = x * 0x404eafabu + 0x6282c79bu;
    y ^= y >> 15;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x87626739u; else y ^= 0xada93311u;
    y -= x >> 7;
    y *= 0x4ec01c77u;
    return y ^ (y >> 16);
}
unsigned f7730(unsigned x)
{
    unsigned y = x * 0x5c0ee551u + 0x68163349u;
    y ^= y >> 8;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x488a444fu; else y ^= 0xa603096fu;
    y -= x >> 6;
    y *= 0x1705067du;
    return y ^ (y >> 16);
}
unsigned f7731(unsigned x)
{
    unsigned y = x * 0xa1c68f27u + 0xbe8cb767u;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x0275a915u; else y ^= 0xbf1545bdu;
    y -= x >> 1;
    y *= 0xc47c77b3u;
    return y ^ (y >> 16);
}
unsigned f7732(unsigned x)
{
    unsigned y = x * 0xbed506adu + 0xfdc46f75u;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xd0174b0bu; else y ^= 0x46842f7bu;
    y -= x >> 3;
    y *= 0x40e1e199u;
    return y ^ (y >> 16);
}
unsigned f7733(unsigned x)
{
    unsigned y = x * 0xc81e3163u + 0x7bb312f3u;
    y ^= y >> 3;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x95f74bb1u; else y ^= 0x6d7b0a29u;
    y -= x >> 3;
    y *= 0x5f3201afu;
    return y ^ (y >> 16);
}
unsigned f7734(unsigned x)
{
    unsigned y = x * 0x33dce0c9u + 0x0438d561u;
    y ^= y >> 15;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xc73c9887u; else y ^= 0x48e9f547u;
    y -= x >> 7;
    y *= 0x10434175u;
    return y ^ (y >> 16);
}
unsigned f7735(unsigned x)
{
    unsigned y = x * 0x4a78325fu + 0x273a463fu;
    y ^= y >> 14;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xc8f14b0du; else y ^= 0x2ae2cc55u;
    y -= x >> 4;
    y *= 0xfb91166bu;
    return y ^ (y >> 16);
}
unsigned f7736(unsigned x)
{
    unsigned y = x * 0x61f3efa5u + 0x04b9310du;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xacda08c3u; else y ^= 0x0f8d06d3u;
    y -= x >> 7;
    y *= 0x71526211u;
    return y ^ (y >> 16);
}
unsigned f7737(unsigned x)
{
    unsigned y = x * 0x7053ee1bu + 0x28647d4bu;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xc3f86329u; else y ^= 0xf7e89841u;
    y -= x >> 7;
    y *= 0xafb2d1e7u;
    return y ^ (y >> 16);
}
unsigned f7738(unsigned x)
{
    unsigned y = x * 0x600a6f41u + 0x5dd70e79u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x659037bfu; else y ^= 0x8a57d01fu;
    y -= x >> 3;
    y *= 0x7fc73f6du;
    return y ^ (y >> 16);
}
unsigned f7739(unsigned x)
{
    unsigned y = x * 0x46498097u + 0xdc7da417u;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xea481005u; else y ^= 0x1ca839edu;
    y -= x >> 2;
    y *= 0x6f951023u;
    return y ^ (y >> 16);
}
unsigned f7740(unsigned x)
{
    unsigned y = x * 0xd5cf5b9du + 0xaddbb9a5u;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x73bc817bu; else y ^= 0xd5127d2bu;
    y -= x >> 6;
    y *= 0x15449589u;
    return y ^ (y >> 16);
}
unsigned f7741(unsigned x)
{
    unsigned y = x * 0x5985c5d3u + 0x32a766a3u;
    y ^= y >> 4;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x579e8da1u; else y ^= 0xc7693d59u;
    y -= x >> 1;
    y *= 0x04566d1fu;
    return y ^ (y >> 16);
}
unsigned f7742(unsigned x)
{
    unsigned y = x * 0xd90c70b9u + 0x1af43e91u;
    y ^= y >> 12;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x1a3501f7u; else y ^= 0x496ef9f7u;
    y -= x >> 5;
    y *= 0x2073e065u;
    return y ^ (y >> 16);
}
unsigned f7743(unsigned x)
{
    unsigned y = x * 0xf60659cfu + 0x736530efu;
    y ^= y >> 4;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x7ed8d7fdu; else y ^= 0x1d0aee85u;
    y -= x >> 7;
    y *= 0xf23244dbu;
    return y ^ (y >> 16);
}
unsigned f7744(unsigned x)
{
    unsigned y = x * 0x43c22a95u + 0x851d693du;
    y ^= y >> 15;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x85c49533u; else y ^= 0xf0d4f283u;
    y -= x >> 1;
    y *= 0x40e15c01u;
    return y ^ (y >> 16);
}
unsigned f7745(unsigned x)
{
    unsigned y = x * 0x8395988bu + 0x9fe82efbu;
    y ^= y >> 11;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xe54eab19u; else y ^= 0x07305971u;
    y -= x >> 1;
    y *= 0xa93cb357u;
    return y ^ (y >> 16);
}
unsigned f7746(unsigned x)
{
    unsigned y = x * 0xff03c531u + 0x6dcfc5a9u;
    y ^= y >> 5;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xd966d72fu; else y ^= 0x01edd2cfu;
    y -= x >> 5;
    y *= 0xe398045du;
    return y ^ (y >> 16);
}
unsigned f7747(unsigned x)
{
    unsigned y = x * 0x5d869e07u + 0x951b4cc7u;
    y ^= y >> 11;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xb6ee82f5u; else y ^= 0xcc2c4a1du;
    y -= x >> 7;
    y *= 0x1cde9493u;
    return y ^ (y >> 16);
}
unsigned f7748(unsigned x)
{
    unsigned y = x * 0x7e933c8du + 0x216b9fd5u;
    y ^= y >> 8;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xb94423ebu; else y ^= 0xd5f0c6dbu;
    y -= x >> 6;
    y *= 0xdc7d9579u;
    return y ^ (y >> 16);
}
unsigned f7749(unsigned x)
{
    unsigned y = x * 0x41314643u + 0xde6f3653u;
    y ^= y >> 6;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xaf199b91u; else y ^= 0x3cad4c89u;
    y -= x >> 4;
    y *= 0x9e11848fu;
    return y ^ (y >> 16);
}
unsigned f7750(unsigned x)
{
    unsigned y = x * 0x693d4ca9u + 0x6e6503c1u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xb06d9767u; else y ^= 0x81aebaa7u;
    y -= x >> 7;
    y *= 0x386e8b55u;
    return y ^ (y >> 16);
}
unsigned f7751(unsigned x)
{
    unsigned y = x * 0x2f2e2d3fu + 0xe466579fu;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x923ff0edu; else y ^= 0x0329acb5u;
    y -= x >> 7;
    y *= 0x945bdf4bu;
    return y ^ (y >> 16);
}
unsigned f7752(unsigned x)
{
    unsigned y = x * 0x29f57185u + 0xf62fbd6du;
    y ^= y >> 4;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x8d590da3u; else y ^= 0xfe5e5a33u;
    y -= x >> 5;
    y *= 0xc41a21f1u;
    return y ^ (y >> 16);
}
unsigned f7753(unsigned x)
{
    unsigned y = x * 0x5b52aefbu + 0xe2e0dcabu;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x343c3f09u; else y ^= 0x610b76a1u;
    y -= x >> 2;
    y *= 0x718cc0c7u;
    return y ^ (y >> 16);
}
unsigned f7754(unsigned x)
{
    unsigned y = x * 0xe5b1e721u + 0xe3eb58d9u;
    y ^= y >> 5;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x911d229fu; else y ^= 0x8e28117fu;
    y -= x >> 5;
    y *= 0x839e554du;
    return y ^ (y >> 16);
}
unsigned f7755(unsigned x)
{
    unsigned y = x * 0x876ce777u + 0xd328b177u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xc77001e5u; else y ^= 0x659c764du;
    y -= x >> 5;
    y *= 0xfc380503u;
    return y ^ (y >> 16);
}
unsigned f7756(unsigned x)
{
    unsigned y = x * 0x1207a97du + 0x94cf2205u;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x0d6d325bu; else y ^= 0xc8720c8bu;
    y -= x >> 3;
    y *= 0x16e3e169u;
    return y ^ (y >> 16);
}
unsigned f7757(unsigned x)
{
    unsigned y = x * 0xe4bfb2b3u + 0x35bd8203u;
    y ^= y >> 9;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xf09f7581u; else y ^= 0x6ab237b9u;
    y -= x >> 7;
    y *= 0xccf247ffu;
    return y ^ (y >> 16);
}
unsigned f7758(unsigned x)
{
    unsigned y = x * 0xa8867499u + 0x7e5624f1u;
    y ^= y >> 11;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xcd5558d7u; else y ^= 0x79ec3757u;
    y -= x >> 1;
    y *= 0xc6ba4245u;
    return y ^ (y >> 16);
}
unsigned f7759(unsigned x)
{
    unsigned y = x * 0x583eacafu + 0x67e0ba4fu;
    y ^= y >> 3;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xdb8d95ddu; else y ^= 0x631a06e5u;
    y -= x >> 2;
    y *= 0x9a4ce5bbu;
    return y ^ (y >> 16);
}
unsigned f7760(unsigned x)
{
    unsigned y = x * 0xb2d4c475u + 0x5e2b2d9du;
    y ^= y >> 6;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x64b67213u; else y ^= 0x445c3de3u;
    y -= x >> 6;
    y *= 0xb6b3b3e1u;
    return y ^ (y >> 16);
}
unsigned f7761(unsigned x)
{
    unsigned y = x * 0xbd8a316bu + 0xf0e1865bu;
    y ^= y >> 13;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x4c581ef9u; else y ^= 0x46c4efd1u;
    y -= x >> 5;
    y *= 0xaf91fa37u;
    return y ^ (y >> 16);
}
unsigned f7762(unsigned x)
{
    unsigned y = x * 0xab8bd511u + 0x7fd4c809u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x42821a0fu; else y ^= 0xaa298c2fu;
    y -= x >> 4;
    y *= 0x77c1323du;
    return y ^ (y >> 16);
}
unsigned f7763(unsigned x)
{
    unsigned y = x * 0x84ab5ce7u + 0xf328d227u;
    y ^= y >> 4;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x69938cd5u; else y ^= 0xa8b3be7du;
    y -= x >> 3;
    y *= 0xaa406173u;
    return y ^ (y >> 16);
}
unsigned f7764(unsigned x)
{
    unsigned y = x * 0xefd3a26du + 0xa4214035u;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x21b6accbu; else y ^= 0xf1a94e3bu;
    y -= x >> 7;
    y *= 0xf78e7959u;
    return y ^ (y >> 16);
}
unsigned f7765(unsigned x)
{
    unsigned y = x * 0xc6900b23u + 0xad0549b3u;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xbb271b71u; else y ^= 0x42a2fee9u;
    y -= x >> 2;
    y *= 0x5a47b76fu;
    return y ^ (y >> 16);
}
unsigned f7766(unsigned x)
{
    unsigned y = x * 0x3dbee889u + 0xd652a221u;
    y ^= y >> 10;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x351b4647u; else y ^= 0x0c2a7007u;
    y -= x >> 6;
    y *= 0x889e0535u;
    return y ^ (y >> 16);
}
unsigned f7767(unsigned x)
{
    unsigned y = x * 0xac46d81fu + 0xb53758ffu;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x99e8c6cdu; else y ^= 0x0276fd15u;
    y -= x >> 2;
    y *= 0x6104582bu;
    return y ^ (y >> 16);
}
unsigned f7768(unsigned x)
{
    unsigned y = x * 0xfb672365u + 0x3b0ab9cdu;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x29bbc283u; else y ^= 0x6cc19d93u;
    y -= x >> 1;
    y *= 0x7f2511d1u;
    return y ^ (y >> 16);
}
unsigned f7769(unsigned x)
{
    unsigned y = x * 0xc4fb1fdbu + 0x5f3d2c0bu;
    y ^= y >> 11;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x0bf94ae9u; else y ^= 0xe567c501u;
    y -= x >> 3;
    y *= 0xeafb5fa7u;
    return y ^ (y >> 16);
}
unsigned f7770(unsigned x)
{
    unsigned y = x * 0xc2c88f01u + 0xa4f71339u;
    y ^= y >> 8;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xdc24bd7fu; else y ^= 0x7ad542dfu;
    y -= x >> 3;
    y *= 0x9ea79b2du;
    return y ^ (y >> 16);
}
unsigned f7771(unsigned x)
{
    unsigned y = x * 0xa6b0fe57u + 0x735eaed7u;
    y ^= y >> 14;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xc9e023c5u; else y ^= 0xaced22adu;
    y -= x >> 4;
    y *= 0xa056a9e3u;
    return y ^ (y >> 16);
}
unsigned f7772(unsigned x)
{
    unsigned y = x * 0x6e5e275du + 0x7b3cfa65u;
    y ^= y >> 10;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x5c5f933bu; else y ^= 0x0c698bebu;
    y -= x >> 1;
    y *= 0x54545d49u;
    return y ^ (y >> 16);
}
unsigned f7773(unsigned x)
{
    unsigned y = x * 0xf5c14f93u + 0x26798d63u;
    y ^= y >> 6;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xe8678d61u; else y ^= 0x396aa219u;
    y -= x >> 6;
    y *= 0xa820d2dfu;
    return y ^ (y >> 16);
}
unsigned f7774(unsigned x)
{
    unsigned y = x * 0xa27da879u + 0x3da57b51u;
    y ^= y >> 7;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x9cae5fb7u; else y ^= 0x142c64b7u;
    y -= x >> 4;
    y *= 0x7a20d425u;
    return y ^ (y >> 16);
}
unsigned f7775(unsigned x)
{
    unsigned y = x * 0xaf15af8fu + 0xfd8d33afu;
    y ^= y >> 6;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x633883bdu; else y ^= 0x169b8f45u;
    y -= x >> 1;
    y *= 0x5a41369bu;
    return y ^ (y >> 16);
}
unsigned f7776(unsigned x)
{
    unsigned y = x * 0x8f738e55u + 0xb28961fdu;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xe707fef3u; else y ^= 0x6f417943u;
    y -= x >> 4;
    y *= 0x1ea53bc1u;
    return y ^ (y >> 16);
}
unsigned f7777(unsigned x)
{
    unsigned y = x * 0x51247a4bu + 0x0906cdbbu;
    y ^= y >> 13;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x8436c2d9u; else y ^= 0x85bef631u;
    y -= x >> 4;
    y *= 0xfc37f117u;
    return y ^ (y >> 16);
}
unsigned f7778(unsigned x)
{
    unsigned y = x * 0x685f14f1u + 0x8a7d3a69u;
    y ^= y >> 7;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xf5540cefu; else y ^= 0x7ece358fu;
    y -= x >> 6;
    y *= 0x8db8901du;
    return y ^ (y >> 16);
}
unsigned f7779(unsigned x)
{
    unsigned y = x * 0x3faccbc7u + 0xa3cd4787u;
    y ^= y >> 7;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xe39cc6b5u; else y ^= 0x1183a2ddu;
    y -= x >> 3;
    y *= 0xa499de53u;
    return y ^ (y >> 16);
}
unsigned f7780(unsigned x)
{
    unsigned y = x * 0xcace384du + 0x05bd5095u;
    y ^= y >> 14;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x4866e5abu; else y ^= 0xf945c59bu;
    y -= x >> 1;
    y *= 0x95cc8d39u;
    return y ^ (y >> 16);
}
unsigned f7781(unsigned x)
{
    unsigned y = x * 0x7e328003u + 0xa20d4d13u;
    y ^= y >> 13;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x7cd7cb51u; else y ^= 0x77b42149u;
    y -= x >> 6;
    y *= 0x214c9a4fu;
    return y ^ (y >> 16);
}
unsigned f7782(unsigned x)
{
    unsigned y = x * 0x1319b469u + 0xe759b081u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x19bda527u; else y ^= 0x1f751567u;
    y -= x >> 4;
    y *= 0xc609af15u;
    return y ^ (y >> 16);
}
unsigned f7783(unsigned x)
{
    unsigned y = x * 0x9d3a32ffu + 0x9bc54a5fu;
    y ^= y >> 8;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x1423ccadu; else y ^= 0x74a2bd75u;
    y -= x >> 4;
    y *= 0x7c82810bu;
    return y ^ (y >> 16);
}
unsigned f7784(unsigned x)
{
    unsigned y = x * 0x59810545u + 0xc222262du;
    y ^= y >> 6;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0x03fa2763u; else y ^= 0x414ed0f3u;
    y -= x >> 5;
    y *= 0x212b31b1u;
    return y ^ (y >> 16);
}
unsigned f7785(unsigned x)
{
    unsigned y = x * 0x764540bbu + 0xbf116b6bu;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xe8e786c9u; else y ^= 0xbc558361u;
    y -= x >> 6;
    y *= 0x7c76ae87u;
    return y ^ (y >> 16);
}
unsigned f7786(unsigned x)
{
    unsigned y = x * 0x940666e1u + 0x6b523d99u;
    y ^= y >> 8;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x3e1f085fu; else y ^= 0x3e77643fu;
    y -= x >> 6;
    y *= 0x811b110du;
    return y ^ (y >> 16);
}
unsigned f7787(unsigned x)
{
    unsigned y = x * 0x128dc537u + 0x56379c37u;
    y ^= y >> 15;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x70d075a5u; else y ^= 0x2d723f0du;
    y -= x >> 5;
    y *= 0x39e8fec3u;
    return y ^ (y >> 16);
}
unsigned f7788(unsigned x)
{
    unsigned y = x * 0x190ad53du + 0x1efd42c5u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x058ba41bu; else y ^= 0x6e90fb4bu;
    y -= x >> 3;
    y *= 0xa74e0929u;
    return y ^ (y >> 16);
}
unsigned f7789(unsigned x)
{
    unsigned y = x * 0xd8829c73u + 0xed7388c3u;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x97aed541u; else y ^= 0x09ea7c79u;
    y -= x >> 7;
    y *= 0xa95a0dbfu;
    return y ^ (y >> 16);
}
unsigned f7790(unsigned x)
{
    unsigned y = x * 0x7eaa0c59u + 0xa23a41b1u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x92b81697u; else y ^= 0x1d478217u;
    y -= x >> 7;
    y *= 0xb5df9605u;
    return y ^ (y >> 16);
}
unsigned f7791(unsigned x)
{
    unsigned y = x * 0xdc03626fu + 0xc4829d0fu;
    y ^= y >> 13;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xc011a19du; else y ^= 0xc16787a5u;
    y -= x >> 7;
    y *= 0xb307377bu;
    return y ^ (y >> 16);
}
unsigned f7792(unsigned x)
{
    unsigned y = x * 0x92d68835u + 0x6f10065du;
    y ^= y >> 6;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xb4b13bd3u; else y ^= 0x861ca4a3u;
    y -= x >> 5;
    y *= 0x8d6df3a1u;
    return y ^ (y >> 16);
}
unsigned f7793(unsigned x)
{
    unsigned y = x * 0xed5c732bu + 0xf7f0051bu;
    y ^= y >> 14;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x80a296b9u; else y ^= 0x99766c91u;
    y -= x >> 3;
    y *= 0x35a697f7u;
    return y ^ (y >> 16);
}
unsigned f7794(unsigned x)
{
    unsigned y = x * 0xe83584d1u + 0xb6211cc9u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xef54afcfu; else y ^= 0xfbf3ceefu;
    y -= x >> 5;
    y *= 0x4bb61dfdu;
    return y ^ (y >> 16);
}
unsigned f7795(unsigned x)
{
    unsigned y = x * 0xc302eaa7u + 0x8e20ace7u;
    y ^= y >> 11;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xda423095u; else y ^= 0x3f73f73du;
    y -= x >> 3;
    y *= 0x0fe30b33u;
    return y ^ (y >> 16);
}
unsigned f7796(unsigned x)
{
    unsigned y = x * 0x33bafe2du + 0xc217d0f5u;
    y ^= y >> 12;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xb84cce8bu; else y ^= 0xa85e2cfbu;
    y -= x >> 1;
    y *= 0xe6efd119u;
    return y ^ (y >> 16);
}
unsigned f7797(unsigned x)
{
    unsigned y = x * 0x5a10a4e3u + 0x541f4073u;
    y ^= y >> 9;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x62e3ab31u; else y ^= 0x1038b3a9u;
    y -= x >> 6;
    y *= 0x0c982d2fu;
    return y ^ (y >> 16);
}
unsigned f7798(unsigned x)
{
    unsigned y = x * 0x7705b049u + 0x08d22ee1u;
    y ^= y >> 13;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0x2eccb407u; else y ^= 0x0ea6aac7u;
    y -= x >> 5;
    y *= 0xa1e988f5u;
    return y ^ (y >> 16);
}
unsigned f7799(unsigned x)
{
    unsigned y = x * 0x69803ddfu + 0x36282bbfu;
    y ^= y >> 9;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xa129028du; else y ^= 0xa184edd5u;
    y -= x >> 6;
    y *= 0x4dce59ebu;
    return y ^ (y >> 16);
}
unsigned f7800(unsigned x)
{
    unsigned y = x * 0xb37b1725u + 0xf64e028du;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x6a0c3c43u; else y ^= 0x3e9df453u;
    y -= x >> 5;
    y *= 0xd4e48191u;
    return y ^ (y >> 16);
}
unsigned f7801(unsigned x)
{
    unsigned y = x * 0x8429119bu + 0x7ff59acbu;
    y ^= y >> 15;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x94bef2a9u; else y ^= 0xd92cb1c1u;
    y -= x >> 4;
    y *= 0x9276ad67u;
    return y ^ (y >> 16);
}
unsigned f7802(unsigned x)
{
    unsigned y = x * 0xa2236ec1u + 0x3d54d7f9u;
    y ^= y >> 5;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x3a84033fu; else y ^= 0x6326759fu;
    y -= x >> 2;
    y *= 0x4730b6edu;
    return y ^ (y >> 16);
}
unsigned f7803(unsigned x)
{
    unsigned y = x * 0x457b3c17u + 0x30cb7997u;
    y ^= y >> 12;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x2778f785u; else y ^= 0x9e03cb6du;
    y -= x >> 7;
    y *= 0x72e703a3u;
    return y ^ (y >> 16);
}
unsigned f7804(unsigned x)
{
    unsigned y = x * 0xac45b31du + 0x39e7fb25u;
    y ^= y >> 10;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0xf9e964fbu; else y ^= 0x18805aabu;
    y -= x >> 7;
    y *= 0x1588e509u;
    return y ^ (y >> 16);
}
unsigned f7805(unsigned x)
{
    unsigned y = x * 0xa4fb9953u + 0x4f437423u;
    y ^= y >> 13;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x032d4d21u; else y ^= 0xee89c6d9u;
    y -= x >> 4;
    y *= 0x7015f89fu;
    return y ^ (y >> 16);
}
unsigned f7806(unsigned x)
{
    unsigned y = x * 0x20c3a039u + 0xb16c7811u;
    y ^= y >> 6;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xc5ea7d77u; else y ^= 0xb6558f77u;
    y -= x >> 5;
    y *= 0xe12e87e5u;
    return y ^ (y >> 16);
}
unsigned f7807(unsigned x)
{
    unsigned y = x * 0x4c7fc54fu + 0xe8d8f66fu;
    y ^= y >> 13;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x0850ef7du; else y ^= 0xe955f005u;
    y -= x >> 1;
    y *= 0x7196e85bu;
    return y ^ (y >> 16);
}
unsigned f7808(unsigned x)
{
    unsigned y = x * 0x6235b215u + 0xfc971abdu;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x41aa28b3u; else y ^= 0x7985c003u;
    y -= x >> 5;
    y *= 0xc3c5db81u;
    return y ^ (y >> 16);
}
unsigned f7809(unsigned x)
{
    unsigned y = x * 0x8d2a1c0bu + 0x29352c7bu;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x61539a99u; else y ^= 0x134352f1u;
    y -= x >> 7;
    y *= 0x0e55eed7u;
    return y ^ (y >> 16);
}
unsigned f7810(unsigned x)
{
    unsigned y = x * 0x89c724b1u + 0x67186f29u;
    y ^= y >> 15;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xb9fc02afu; else y ^= 0x39b2584fu;
    y -= x >> 7;
    y *= 0x43f1dbddu;
    return y ^ (y >> 16);
}
unsigned f7811(unsigned x)
{
    unsigned y = x * 0x4f25b987u + 0xb53b0247u;
    y ^= y >> 15;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xeebbca75u; else y ^= 0xe75cbb9du;
    y -= x >> 3;
    y *= 0xbc13e813u;
    return y ^ (y >> 16);
}
unsigned f7812(unsigned x)
{
    unsigned y = x * 0xbad1f40du + 0x5108c155u;
    y ^= y >> 7;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x4860676bu; else y ^= 0x168a845bu;
    y -= x >> 4;
    y *= 0x46b044f9u;
    return y ^ (y >> 16);
}
unsigned f7813(unsigned x)
{
    unsigned y = x * 0x182279c3u + 0x35d323d3u;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x8802bb11u; else y ^= 0x7c88b609u;
    y -= x >> 2;
    y *= 0xc1a2700fu;
    return y ^ (y >> 16);
}
unsigned f7814(unsigned x)
{
    unsigned y = x * 0x233adc29u + 0x5e141d41u;
    y ^= y >> 15;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x50c072e7u; else y ^= 0x48d73027u;
    y -= x >> 2;
    y *= 0xb97592d5u;
    return y ^ (y >> 16);
}
unsigned f7815(unsigned x)
{
    unsigned y = x * 0x0490f8bfu + 0xbe77fd1fu;
    y ^= y >> 5;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x4d30686du; else y ^= 0xccf58e35u;
    y -= x >> 2;
    y *= 0x87dfe2cbu;
    return y ^ (y >> 16);
}
unsigned f7816(unsigned x)
{
    unsigned y = x * 0x648d5905u + 0xbe664eedu;
    y ^= y >> 8;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x75ea0123u; else y ^= 0x034707b3u;
    y -= x >> 6;
    y *= 0x71090171u;
    return y ^ (y >> 16);
}
unsigned f7817(unsigned x)
{
    unsigned y = x * 0x4f9e927bu + 0x7b81ba2bu;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x05378e89u; else y ^= 0xeb455021u;
    y -= x >> 5;
    y *= 0xa5735c47u;
    return y ^ (y >> 16);
}
unsigned f7818(unsigned x)
{
    unsigned y = x * 0xe1d7a6a1u + 0x5d56e259u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xe0cbae1fu; else y ^= 0x0efa76ffu;
    y -= x >> 3;
    y *= 0x79208ccdu;
    return y ^ (y >> 16);
}
unsigned f7819(unsigned x)
{
    unsigned y = x * 0xc5f162f7u + 0xd43246f7u;
    y ^= y >> 9;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x4511a965u; else y ^= 0x3179c7cdu;
    y -= x >> 5;
    y *= 0xc148b883u;
    return y ^ (y >> 16);
}
unsigned f7820(unsigned x)
{
    unsigned y = x * 0x2e46c0fdu + 0x81d52385u;
    y ^= y >> 14;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x7670d5dbu; else y ^= 0x8fcfaa0bu;
    y -= x >> 3;
    y *= 0xd0bcf0e9u;
    return y ^ (y >> 16);
}
unsigned f7821(unsigned x)
{
    unsigned y = x * 0x3f244633u + 0xec814f83u;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xdb9af501u; else y ^= 0x35a08139u;
    y -= x >> 7;
    y *= 0x27cc937fu;
    return y ^ (y >> 16);
}
unsigned f7822(unsigned x)
{
    unsigned y = x * 0x98826419u + 0x2c941e71u;
    y ^= y >> 7;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x58bd9457u; else y ^= 0x1c6e8cd7u;
    y -= x >> 3;
    y *= 0x4f45a9c5u;
    return y ^ (y >> 16);
}
unsigned f7823(unsigned x)
{
    unsigned y = x * 0xfa02d82fu + 0x32a83fcfu;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0xbe2e6d5du; else y ^= 0x103ec865u;
    y -= x >> 6;
    y *= 0xaee8493bu;
    return y ^ (y >> 16);
}
unsigned f7824(unsigned x)
{
    unsigned y = x * 0x8ec90bf5u + 0x3ff69f1du;
    y ^= y >> 6;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xcdeac593u; else y ^= 0x1614cb63u;
    y -= x >> 6;
    y *= 0x2e64f361u;
    return y ^ (y >> 16);
}
unsigned f7825(unsigned x)
{
    unsigned y = x * 0x778574ebu + 0x646e43dbu;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x7201ce79u; else y ^= 0x407da951u;
    y -= x >> 3;
    y *= 0x44bdf5b7u;
    return y ^ (y >> 16);
}
unsigned f7826(unsigned x)
{
    unsigned y = x * 0x57cbf491u + 0x3dbb3189u;
    y ^= y >> 5;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x6ac2058fu; else y ^= 0xec21d1afu;
    y -= x >> 3;
    y *= 0x74a3c9bdu;
    return y ^ (y >> 16);
}
unsigned f7827(unsigned x)
{
    unsigned y = x * 0x308d3867u + 0x383447a7u;
    y ^= y >> 12;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xae419455u; else y ^= 0x3a15effdu;
    y -= x >> 2;
    y *= 0x452474f3u;
    return y ^ (y >> 16);
}
unsigned f7828(unsigned x)
{
    unsigned y = x * 0x5c4b19edu + 0x266821b5u;
    y ^= y >> 3;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x1b99b04bu; else y ^= 0xb762cbbbu;
    y -= x >> 1;
    y *= 0x3cc5e8d9u;
    return y ^ (y >> 16);
}
unsigned f7829(unsigned x)
{
    unsigned y = x * 0x425ffea3u + 0x95c0f733u;
    y ^= y >> 7;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xb2ecfaf1u; else y ^= 0x68fc2869u;
    y -= x >> 5;
    y *= 0x71e362efu;
    return y ^ (y >> 16);
}
unsigned f7830(unsigned x)
{
    unsigned y = x * 0xfd713809u + 0xc6777ba1u;
    y ^= y >> 15;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x6810e1c7u; else y ^= 0x591ea587u;
    y -= x >> 7;
    y *= 0x95e5ccb5u;
    return y ^ (y >> 16);
}
unsigned f7831(unsigned x)
{
    unsigned y = x * 0xede4639fu + 0x0accbe7fu;
    y ^= y >> 11;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x9071fe4du; else y ^= 0x36cc9e95u;
    y -= x >> 5;
    y *= 0x29af1babu;
    return y ^ (y >> 16);
}
unsigned f7832(unsigned x)
{
    unsigned y = x * 0xb3efcae5u + 0x7d430b4du;
    y ^= y >> 9;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x0d8b7603u; else y ^= 0x09e20b13u;
    y -= x >> 4;
    y *= 0x7850b151u;
    return y ^ (y >> 16);
}
unsigned f7833(unsigned x)
{
    unsigned y = x * 0x859dc35bu + 0xe74dc98bu;
    y ^= y >> 7;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x5c095a69u; else y ^= 0x5df75e81u;
    y -= x >> 7;
    y *= 0x39e4bb27u;
    return y ^ (y >> 16);
}
unsigned f7834(unsigned x)
{
    unsigned y = x * 0xf3db0e81u + 0x49b05cb9u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xcc6e08ffu; else y ^= 0x040b685fu;
    y -= x >> 4;
    y *= 0x0b2292adu;
    return y ^ (y >> 16);
}
unsigned f7835(unsigned x)
{
    unsigned y = x * 0x266839d7u + 0x2d840457u;
    y ^= y >> 8;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x0cd28b45u; else y ^= 0x96ac342du;
    y -= x >> 4;
    y *= 0x67061d63u;
    return y ^ (y >> 16);
}
unsigned f7836(unsigned x)
{
    unsigned y = x * 0x1145feddu + 0xa89cbbe5u;
    y ^= y >> 13;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x0419f6bbu; else y ^= 0xb616e96bu;
    y -= x >> 5;
    y *= 0x36a22cc9u;
    return y ^ (y >> 16);
}
unsigned f7837(unsigned x)
{
    unsigned y = x * 0x56f4a313u + 0x41c51ae3u;
    y ^= y >> 4;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x7dafcce1u; else y ^= 0x6986ab99u;
    y -= x >> 1;
    y *= 0x87f5de5fu;
    return y ^ (y >> 16);
}
unsigned f7838(unsigned x)
{
    unsigned y = x * 0x219e57f9u + 0x910934d1u;
    y ^= y >> 15;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x79a95b37u; else y ^= 0xa8aa7a37u;
    y -= x >> 5;
    y *= 0x3f5cfba5u;
    return y ^ (y >> 16);
}
unsigned f7839(unsigned x)
{
    unsigned y = x * 0x6a049b0fu + 0x0608792fu;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xcfe21b3du; else y ^= 0xb3fa10c5u;
    y -= x >> 2;
    y *= 0xcff35a1bu;
    return y ^ (y >> 16);
}
unsigned f7840(unsigned x)
{
    unsigned y = x * 0x95c895d5u + 0x9a06937du;
    y ^= y >> 10;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x656b1273u; else y ^= 0x0461c6c3u;
    y -= x >> 1;
    y *= 0xe6033b41u;
    return y ^ (y >> 16);
}
unsigned f7841(unsigned x)
{
    unsigned y = x * 0x3f667dcbu + 0xcd334b3bu;
    y ^= y >> 7;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x2a653259u; else y ^= 0x2a7d6fb1u;
    y -= x >> 1;
    y *= 0xa356ac97u;
    return y ^ (y >> 16);
}
unsigned f7842(unsigned x)
{
    unsigned y = x * 0x08fbf471u + 0x166163e9u;
    y ^= y >> 11;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xa31eb86fu; else y ^= 0x635a3b0fu;
    y -= x >> 6;
    y *= 0x4803e79du;
    return y ^ (y >> 16);
}
unsigned f7843(unsigned x)
{
    unsigned y = x * 0xbfb16747u + 0x52247d07u;
    y ^= y >> 11;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x920b8e35u; else y ^= 0xe477945du;
    y -= x >> 3;
    y *= 0x130cb1d3u;
    return y ^ (y >> 16);
}
unsigned f7844(unsigned x)
{
    unsigned y = x * 0x805e6fcdu + 0xb20df215u;
    y ^= y >> 10;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xa0f0a92bu; else y ^= 0x5a7f031bu;
    y -= x >> 1;
    y *= 0x7ce8bcb9u;
    return y ^ (y >> 16);
}
unsigned f7845(unsigned x)
{
    unsigned y = x * 0x2ec13383u + 0x9e80ba93u;
    y ^= y >> 4;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x565a6ad1u; else y ^= 0xbdeb0ac9u;
    y -= x >> 7;
    y *= 0xdad305cfu;
    return y ^ (y >> 16);
}
unsigned f7846(unsigned x)
{
    unsigned y = x * 0x1760c3e9u + 0xdd544a01u;
    y ^= y >> 15;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x693600a7u; else y ^= 0xe6950ae7u;
    y -= x >> 2;
    y *= 0xac723695u;
    return y ^ (y >> 16);
}
unsigned f7847(unsigned x)
{
    unsigned y = x * 0x30f27e7fu + 0x8d3e6fdfu;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x4f25c42du; else y ^= 0x1ae21ef5u;
    y -= x >> 5;
    y *= 0x7e34048bu;
    return y ^ (y >> 16);
}
unsigned f7848(unsigned x)
{
    unsigned y = x * 0xd4da6cc5u + 0x11bc37adu;
    y ^= y >> 7;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xe2e89ae3u; else y ^= 0xa906fe73u;
    y -= x >> 7;
    y *= 0x19739131u;
    return y ^ (y >> 16);
}
unsigned f7849(unsigned x)
{
    unsigned y = x * 0x1f1ea43bu + 0x54f1c8ebu;
    y ^= y >> 6;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xe6ec5649u; else y ^= 0x589adce1u;
    y -= x >> 4;
    y *= 0xe042ca07u;
    return y ^ (y >> 16);
}
unsigned f7850(unsigned x)
{
    unsigned y = x * 0x24e5a661u + 0xbcb94719u;
    y ^= y >> 13;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x24e313dfu; else y ^= 0xa07149bfu;
    y -= x >> 1;
    y *= 0x5d6ec88du;
    return y ^ (y >> 16);
}
unsigned f7851(unsigned x)
{
    unsigned y = x * 0x0557c0b7u + 0x45d8b1b7u;
    y ^= y >> 14;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xadf39d25u; else y ^= 0xf873108du;
    y -= x >> 6;
    y *= 0x72173243u;
    return y ^ (y >> 16);
}
unsigned f7852(unsigned x)
{
    unsigned y = x * 0x337b6cbdu + 0x5c16c445u;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x77dcc79bu; else y ^= 0xc8ee18cbu;
    y -= x >> 6;
    y *= 0xd0f098a9u;
    return y ^ (y >> 16);
}
unsigned f7853(unsigned x)
{
    unsigned y = x * 0x6864aff3u + 0xa7a6d643u;
    y ^= y >> 13;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xf223d4c1u; else y ^= 0x509445f9u;
    y -= x >> 1;
    y *= 0xd409d93fu;
    return y ^ (y >> 16);
}
unsigned f7854(unsigned x)
{
    unsigned y = x * 0x23cf7bd9u + 0x1823bb31u;
    y ^= y >> 11;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x6325d217u; else y ^= 0xd0215797u;
    y -= x >> 3;
    y *= 0xdcac7d85u;
    return y ^ (y >> 16);
}
unsigned f7855(unsigned x)
{
    unsigned y = x * 0xadfd0defu + 0x6311a28fu;
    y ^= y >> 13;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x97a3f91du; else y ^= 0x4e5fc925u;
    y -= x >> 1;
    y *= 0x85b01afbu;
    return y ^ (y >> 16);
}
unsigned f7856(unsigned x)
{
    unsigned y = x * 0xe06c4fb5u + 0xe79ef7ddu;
    y ^= y >> 5;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xe0230f53u; else y ^= 0xc904b223u;
    y -= x >> 5;
    y *= 0xaf58b321u;
    return y ^ (y >> 16);
}
unsigned f7857(unsigned x)
{
    unsigned y = x * 0xc3c536abu + 0xe31c429bu;
    y ^= y >> 6;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x2e35c639u; else y ^= 0x969aa611u;
    y -= x >> 1;
    y *= 0x00981377u;
    return y ^ (y >> 16);
}
unsigned f7858(unsigned x)
{
    unsigned y = x * 0x000f2451u + 0x09630649u;
    y ^= y >> 13;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x908a1b4fu; else y ^= 0x8b73946fu;
    y -= x >> 4;
    y *= 0x944a357du;
    return y ^ (y >> 16);
}
unsigned f7859(unsigned x)
{
    unsigned y = x * 0x610a4627u + 0x5a23a267u;
    y ^= y >> 15;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xff51b815u; else y ^= 0x0f59a8bdu;
    y -= x >> 4;
    y *= 0x59c49eb3u;
    return y ^ (y >> 16);
}
unsigned f7860(unsigned x)
{
    unsigned y = x * 0xfb43f5adu + 0x5fd23275u;
    y ^= y >> 4;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x935d520bu; else y ^= 0x2b772a7bu;
    y -= x >> 1;
    y *= 0xe6d0c099u;
    return y ^ (y >> 16);
}
unsigned f7861(unsigned x)
{
    unsigned y = x * 0xff3e1863u + 0x56aa6df3u;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x91030ab1u; else y ^= 0x9fad5d29u;
    y -= x >> 2;
    y *= 0x45e958afu;
    return y ^ (y >> 16);
}
unsigned f7862(unsigned x)
{
    unsigned y = x * 0xaec17fc9u + 0xfa028861u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x54a7cf87u; else y ^= 0xb4526047u;
    y -= x >> 6;
    y *= 0x5e52d075u;
    return y ^ (y >> 16);
}
unsigned f7863(unsigned x)
{
    unsigned y = x * 0x6533495fu + 0x53e5113fu;
    y ^= y >> 3;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xd983ba0du; else y ^= 0xb10e0f55u;
    y -= x >> 4;
    y *= 0x1c669d6bu;
    return y ^ (y >> 16);
}
unsigned f7864(unsigned x)
{
    unsigned y = x * 0xe6853ea5u + 0xd6a9d40du;
    y ^= y >> 6;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x73f96fc3u; else y ^= 0x134de1d3u;
    y -= x >> 6;
    y *= 0x2f29a111u;
    return y ^ (y >> 16);
}
unsigned f7865(unsigned x)
{
    unsigned y = x * 0x6119351bu + 0xb205b84bu;
    y ^= y >> 9;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x1f988229u; else y ^= 0xbe87cb41u;
    y -= x >> 3;
    y *= 0x350588e7u;
    return y ^ (y >> 16);
}
unsigned f7866(unsigned x)
{
    unsigned y = x * 0x6daf6e41u + 0xacc9a179u;
    y ^= y >> 5;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x9da2cebfu; else y ^= 0xde441b1fu;
    y -= x >> 3;
    y *= 0x3c3d2e6du;
    return y ^ (y >> 16);
}
unsigned f7867(unsigned x)
{
    unsigned y = x * 0x0d37f797u + 0x42484f17u;
    y ^= y >> 5;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x43acdf05u; else y ^= 0xfda65cedu;
    y -= x >> 5;
    y *= 0xbc73f723u;
    return y ^ (y >> 16);
}
unsigned f7868(unsigned x)
{
    unsigned y = x * 0xdf1f0a9du + 0x461b3ca5u;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xf2b1487bu; else y ^= 0x61ed382bu;
    y -= x >> 4;
    y *= 0x55603489u;
    return y ^ (y >> 16);
}
unsigned f7869(unsigned x)
{
    unsigned y = x * 0xbb6c6cd3u + 0x52be81a3u;
    y ^= y >> 12;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xedaf0ca1u; else y ^= 0xed215059u;
    y -= x >> 3;
    y *= 0xdb80841fu;
    return y ^ (y >> 16);
}
unsigned f7870(unsigned x)
{
    unsigned y = x * 0x32cdcfb9u + 0xb73bb191u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x5baaf8f7u; else y ^= 0x23eb24f7u;
    y -= x >> 2;
    y *= 0x3e6c2f65u;
    return y ^ (y >> 16);
}
unsigned f7871(unsigned x)
{
    unsigned y = x * 0x636430cfu + 0xe5dbbbefu;
    y ^= y >> 15;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xdbac06fdu; else y ^= 0x5547f185u;
    y -= x >> 4;
    y *= 0xcd168bdbu;
    return y ^ (y >> 16);
}
unsigned f7872(unsigned x)
{
    unsigned y = x * 0xc3ec3995u + 0x8197cc3du;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xe20abc33u; else y ^= 0xc4958d83u;
    y -= x >> 7;
    y *= 0xfb1d5b01u;
    return y ^ (y >> 16);
}
unsigned f7873(unsigned x)
{
    unsigned y = x * 0x2f999f8bu + 0x81c129fbu;
    y ^= y >> 15;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x4d2b8a19u; else y ^= 0x062d4c71u;
    y -= x >> 6;
    y *= 0x3efa2a57u;
    return y ^ (y >> 16);
}
unsigned f7874(unsigned x)
{
    unsigned y = x * 0x4bbd8431u + 0x6b1818a9u;
    y ^= y >> 9;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xec7c2e2fu; else y ^= 0xec85ddcfu;
    y -= x >> 4;
    y *= 0x9baeb35du;
    return y ^ (y >> 16);
}
unsigned f7875(unsigned x)
{
    unsigned y = x * 0x850fd507u + 0xc349b7c7u;
    y ^= y >> 14;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x474c11f5u; else y ^= 0x5f942d1du;
    y -= x >> 4;
    y *= 0x19443b93u;
    return y ^ (y >> 16);
}
unsigned f7876(unsigned x)
{
    unsigned y = x * 0x0d33ab8du + 0x978ce2d5u;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xf9d7aaebu; else y ^= 0xb1e341dbu;
    y -= x >> 5;
    y *= 0x8635f479u;
    return y ^ (y >> 16);
}
unsigned f7877(unsigned x)
{
    unsigned y = x * 0xa1cead43u + 0xa0d61153u;
    y ^= y >> 12;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x2d9eda91u; else y ^= 0x6e9b1f89u;
    y -= x >> 5;
    y *= 0x889e5b8fu;
    return y ^ (y >> 16);
}
unsigned f7878(unsigned x)
{
    unsigned y = x * 0x2d4b6ba9u + 0x2fda36c1u;
    y ^= y >> 3;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x36de4e67u; else y ^= 0xa16ea5a7u;
    y -= x >> 2;
    y *= 0xf8bf9a55u;
    return y ^ (y >> 16);
}
unsigned f7879(unsigned x)
{
    unsigned y = x * 0xae1ec43fu + 0x08d8a29fu;
    y ^= y >> 10;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xebc3dfedu; else y ^= 0x2d286fb5u;
    y -= x >> 5;
    y *= 0xe73ee64bu;
    return y ^ (y >> 16);
}
unsigned f7880(unsigned x)
{
    unsigned y = x * 0xf4284085u + 0xa2e3e06du;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x0ab5f4a3u; else y ^= 0x574eb533u;
    y -= x >> 4;
    y *= 0x402ae0f1u;
    return y ^ (y >> 16);
}
unsigned f7881(unsigned x)
{
    unsigned y = x * 0xdc8575fbu + 0x482197abu;
    y ^= y >> 7;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xabc5de09u; else y ^= 0x2f1629a1u;
    y -= x >> 7;
    y *= 0xe0a4f7c7u;
    return y ^ (y >> 16);
}
unsigned f7882(unsigned x)
{
    unsigned y = x * 0x72f06621u + 0x4c396bd9u;
    y ^= y >> 10;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x7625399fu; else y ^= 0x539bdc7fu;
    y -= x >> 5;
    y *= 0xdfc5c44du;
    return y ^ (y >> 16);
}
unsigned f7883(unsigned x)
{
    unsigned y = x * 0xf480de77u + 0x63eadc77u;
    y ^= y >> 14;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xd53650e5u; else y ^= 0xc91e194du;
    y -= x >> 2;
    y *= 0xec146c03u;
    return y ^ (y >> 16);
}
unsigned f7884(unsigned x)
{
    unsigned y = x * 0xca68d87du + 0x0c822505u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xe18f795bu; else y ^= 0x76ac478bu;
    y -= x >> 1;
    y *= 0xa5a90069u;
    return y ^ (y >> 16);
}
unsigned f7885(unsigned x)
{
    unsigned y = x * 0x6403d9b3u + 0x53a41d03u;
    y ^= y >> 3;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0xd1097481u; else y ^= 0x7d85cab9u;
    y -= x >> 3;
    y *= 0xf9d1deffu;
    return y ^ (y >> 16);
}
unsigned f7886(unsigned x)
{
    unsigned y = x * 0x0e515399u + 0x1fa917f1u;
    y ^= y >> 11;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xb5b0cfd7u; else y ^= 0x511fe257u;
    y -= x >> 4;
    y *= 0x67d41145u;
    return y ^ (y >> 16);
}
unsigned f7887(unsigned x)
{
    unsigned y = x * 0xb3b203afu + 0xc67ec54fu;
    y ^= y >> 4;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xce3244ddu; else y ^= 0x3a8a89e5u;
    y -= x >> 5;
    y *= 0xef1eacbbu;
    return y ^ (y >> 16);
}
unsigned f7888(unsigned x)
{
    unsigned y = x * 0x81805375u + 0x3cc9109du;
    y ^= y >> 11;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0xdb1a1913u; else y ^= 0x33ac58e3u;
    y -= x >> 6;
    y *= 0xe60932e1u;
    return y ^ (y >> 16);
}
unsigned f7889(unsigned x)
{
    unsigned y = x * 0xf9dbb86bu + 0xe0ba015bu;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x82fe7df9u; else y ^= 0xb68d62d1u;
    y -= x >> 7;
    y *= 0x4cf4f137u;
    return y ^ (y >> 16);
}
unsigned f7890(unsigned x)
{
    unsigned y = x * 0xa6bf1411u + 0xcbd89b09u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0xfc6cf10fu; else y ^= 0xaaa9172fu;
    y -= x >> 7;
    y *= 0x0c69613du;
    return y ^ (y >> 16);
}
unsigned f7891(unsigned x)
{
    unsigned y = x * 0xa83a13e7u + 0x1caebd27u;
    y ^= y >> 8;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xa7329bd5u; else y ^= 0xf5ff217du;
    y -= x >> 1;
    y *= 0x1d838873u;
    return y ^ (y >> 16);
}
unsigned f7892(unsigned x)
{
    unsigned y = x * 0x6265916du + 0xbd160335u;
    y ^= y >> 15;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x2757b3cbu; else y ^= 0xd15b493bu;
    y -= x >> 1;
    y *= 0x92d05859u;
    return y ^ (y >> 16);
}
unsigned f7893(unsigned x)
{
    unsigned y = x * 0xd06af223u + 0x3b9ba4b3u;
    y ^= y >> 4;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xa2e5da71u; else y ^= 0xc70c51e9u;
    y -= x >> 7;
    y *= 0x046a0e6fu;
    return y ^ (y >> 16);
}
unsigned f7894(unsigned x)
{
    unsigned y = x * 0x28b68789u + 0x4e335521u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x28517d47u; else y ^= 0xa901db07u;
    y -= x >> 6;
    y *= 0xb4f09435u;
    return y ^ (y >> 16);
}
unsigned f7895(unsigned x)
{
    unsigned y = x * 0xbb2cef1fu + 0xf23123ffu;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xae1e35cdu; else y ^= 0xbf094015u;
    y -= x >> 3;
    y *= 0x0db4df2bu;
    return y ^ (y >> 16);
}
unsigned f7896(unsigned x)
{
    unsigned y = x * 0xf4fb7265u + 0xc9425ccdu;
    y ^= y >> 8;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xbd162983u; else y ^= 0x5fa17893u;
    y -= x >> 1;
    y *= 0x7f2f50d1u;
    return y ^ (y >> 16);
}
unsigned f7897(unsigned x)
{
    unsigned y = x * 0x6e5b66dbu + 0xbcdd670bu;
    y ^= y >> 10;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x5d2c69e9u; else y ^= 0x059df801u;
    y -= x >> 2;
    y *= 0x979916a7u;
    return y ^ (y >> 16);
}
unsigned f7898(unsigned x)
{
    unsigned y = x * 0x85608e01u + 0x0960a639u;
    y ^= y >> 8;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x79e2547fu; else y ^= 0x32908ddfu;
    y -= x >> 1;
    y *= 0xec408a2du;
    return y ^ (y >> 16);
}
unsigned f7899(unsigned x)
{
    unsigned y = x * 0x7daa7557u + 0x07d859d7u;
    y ^= y >> 3;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x55c7f2c5u; else y ^= 0xf9b245adu;
    y -= x >> 5;
    y *= 0x72f090e3u;
    return y ^ (y >> 16);
}
unsigned f7900(unsigned x)
{
    unsigned y = x * 0x1790d65du + 0x51237d65u;
    y ^= y >> 5;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xfd6f5a3bu; else y ^= 0x58c346ebu;
    y -= x >> 1;
    y *= 0xcf82fc49u;
    return y ^ (y >> 16);
}
unsigned f7901(unsigned x)
{
    unsigned y = x * 0x4222f693u + 0x96efa863u;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xa8eb0c61u; else y ^= 0x7c19b519u;
    y -= x >> 1;
    y *= 0x1675e9dfu;
    return y ^ (y >> 16);
}
unsigned f7902(unsigned x)
{
    unsigned y = x * 0xa2120779u + 0xbec3ee51u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0xcfaf56b7u; else y ^= 0x20d78fb7u;
    y -= x >> 1;
    y *= 0x481c2325u;
    return y ^ (y >> 16);
}
unsigned f7903(unsigned x)
{
    unsigned y = x * 0x545e868fu + 0xd912beafu;
    y ^= y >> 8;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x0d6eb2bdu; else y ^= 0x6bff9245u;
    y -= x >> 7;
    y *= 0x80c07d9bu;
    return y ^ (y >> 16);
}
unsigned f7904(unsigned x)
{
    unsigned y = x * 0x46609d55u + 0x6a0ac4fdu;
    y ^= y >> 3;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x074925f3u; else y ^= 0x2ee11443u;
    y -= x >> 4;
    y *= 0x38d43ac1u;
    return y ^ (y >> 16);
}
unsigned f7905(unsigned x)
{
    unsigned y = x * 0xe583814bu + 0x939ec8bbu;
    y ^= y >> 11;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xf766a1d9u; else y ^= 0xa112e931u;
    y -= x >> 5;
    y *= 0x25006817u;
    return y ^ (y >> 16);
}
unsigned f7906(unsigned x)
{
    unsigned y = x * 0x77cbd3f1u + 0xf7fc8d69u;
    y ^= y >> 11;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x91d463efu; else y ^= 0x85f5408fu;
    y -= x >> 4;
    y *= 0x00b23f1du;
    return y ^ (y >> 16);
}
unsigned f7907(unsigned x)
{
    unsigned y = x * 0x530102c7u + 0x116ab287u;
    y ^= y >> 6;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x483d55b5u; else y ^= 0x6f7285ddu;
    y -= x >> 4;
    y *= 0xfe7a8553u;
    return y ^ (y >> 16);
}
unsigned f7908(unsigned x)
{
    unsigned y = x * 0x1311a74du + 0x30459395u;
    y ^= y >> 5;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xbad56cabu; else y ^= 0xc977409bu;
    y -= x >> 6;
    y *= 0x7057ec39u;
    return y ^ (y >> 16);
}
unsigned f7909(unsigned x)
{
    unsigned y = x * 0x110ae703u + 0xc1932813u;
    y ^= y >> 4;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x13900a51u; else y ^= 0x8158f449u;
    y -= x >> 3;
    y *= 0xa6c4714fu;
    return y ^ (y >> 16);
}
unsigned f7910(unsigned x)
{
    unsigned y = x * 0x62bad369u + 0xe065e381u;
    y ^= y >> 9;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x4d795c27u; else y ^= 0xe2240067u;
    y -= x >> 2;
    y *= 0xb81dbe15u;
    return y ^ (y >> 16);
}
unsigned f7911(unsigned x)
{
    unsigned y = x * 0xc7d5c9ffu + 0xf206955fu;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xb4cabbadu; else y ^= 0x92888075u;
    y -= x >> 4;
    y *= 0x0ac0880bu;
    return y ^ (y >> 16);
}
unsigned f7912(unsigned x)
{
    unsigned y = x * 0xcc36d445u + 0x189d492du;
    y ^= y >> 11;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x6d120e63u; else y ^= 0xf2de2bf3u;
    y -= x >> 2;
    y *= 0xcaeef0b1u;
    return y ^ (y >> 16);
}
unsigned f7913(unsigned x)
{
    unsigned y = x * 0x3f9307bbu + 0x11d1266bu;
    y ^= y >> 4;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x318425c9u; else y ^= 0x59773661u;
    y -= x >> 6;
    y *= 0x1a59e587u;
    return y ^ (y >> 16);
}
unsigned f7914(unsigned x)
{
    unsigned y = x * 0xa1b7e5e1u + 0x8e975099u;
    y ^= y >> 10;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x00521f5fu; else y ^= 0x493a2f3fu;
    y -= x >> 6;
    y *= 0x71e5800du;
    return y ^ (y >> 16);
}
unsigned f7915(unsigned x)
{
    unsigned y = x * 0x772cbc37u + 0xa728c737u;
    y ^= y >> 7;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xa499c4a5u; else y ^= 0xaa3ae20du;
    y -= x >> 7;
    y *= 0x8f0065c3u;
    return y ^ (y >> 16);
}
unsigned f7916(unsigned x)
{
    unsigned y = x * 0x54cf043du + 0xb1d745c5u;
    y ^= y >> 8;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x4b48eb1bu; else y ^= 0xb5ca364bu;
    y -= x >> 1;
    y *= 0x0ca62829u;
    return y ^ (y >> 16);
}
unsigned f7917(unsigned x)
{
    unsigned y = x * 0x01c1c373u + 0xe53923c3u;
    y ^= y >> 14;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x2e0bd441u; else y ^= 0x9f350f79u;
    y -= x >> 1;
    y *= 0xa4e4a4bfu;
    return y ^ (y >> 16);
}
unsigned f7918(unsigned x)
{
    unsigned y = x * 0x05c7eb59u + 0xbde434b1u;
    y ^= y >> 13;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x141e8d97u; else y ^= 0x782a2d17u;
    y -= x >> 5;
    y *= 0xba7c6505u;
    return y ^ (y >> 16);
}
unsigned f7919(unsigned x)
{
    unsigned y = x * 0x86e1b96fu + 0x8dafa80fu;
    y ^= y >> 13;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xa399509du; else y ^= 0x537f0aa5u;
    y -= x >> 4;
    y *= 0x62f3fe7bu;
    return y ^ (y >> 16);
}
unsigned f7920(unsigned x)
{
    unsigned y = x * 0x2bc51735u + 0xd634e95du;
    y ^= y >> 11;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0x6e8fe2d3u; else y ^= 0xaacbbfa3u;
    y -= x >> 1;
    y *= 0x683672a1u;
    return y ^ (y >> 16);
}
unsigned f7921(unsigned x)
{
    unsigned y = x * 0x0188fa2bu + 0x8a07801bu;
    y ^= y >> 7;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xfe1bf5b9u; else y ^= 0x7b15df91u;
    y -= x >> 2;
    y *= 0xcd948ef7u;
    return y ^ (y >> 16);
}
unsigned f7922(unsigned x)
{
    unsigned y = x * 0xd19bc3d1u + 0xf7dbefc9u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x0a2a86cfu; else y ^= 0xda8259efu;
    y -= x >> 3;
    y *= 0xfec14cfdu;
    return y ^ (y >> 16);
}
unsigned f7923(unsigned x)
{
    unsigned y = x * 0x19dca1a7u + 0x689597e7u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x3fa43f95u; else y ^= 0xe4c65a3du;
    y -= x >> 6;
    y *= 0x20213233u;
    return y ^ (y >> 16);
}
unsigned f7924(unsigned x)
{
    unsigned y = x * 0xa36fed2du + 0x4cf393f5u;
    y ^= y >> 11;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x9f48d58bu; else y ^= 0x35cf27fbu;
    y -= x >> 7;
    y *= 0xae84b019u;
    return y ^ (y >> 16);
}
unsigned f7925(unsigned x)
{
    unsigned y = x * 0xb5a68be3u + 0xa9549b73u;
    y ^= y >> 13;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x4e556a31u; else y ^= 0xb1d906a9u;
    y -= x >> 7;
    y *= 0xe925842fu;
    return y ^ (y >> 16);
}
unsigned f7926(unsigned x)
{
    unsigned y = x * 0xc9104f49u + 0x2dc9e1e1u;
    y ^= y >> 6;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xd6cdeb07u; else y ^= 0x7fed15c7u;
    y -= x >> 1;
    y *= 0x137f17f5u;
    return y ^ (y >> 16);
}
unsigned f7927(unsigned x)
{
    unsigned y = x * 0x9b9154dfu + 0x8670f6bfu;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x0001718du; else y ^= 0xcf7e30d5u;
    y -= x >> 2;
    y *= 0xa559e0ebu;
    return y ^ (y >> 16);
}
unsigned f7928(unsigned x)
{
    unsigned y = x * 0x49126625u + 0xdbcca58du;
    y ^= y >> 8;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xc8a1a343u; else y ^= 0xb39ccf53u;
    y -= x >> 3;
    y *= 0xae21c091u;
    return y ^ (y >> 16);
}
unsigned f7929(unsigned x)
{
    unsigned y = x * 0xc524589bu + 0xa494d5cbu;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x528511a9u; else y ^= 0xfdf9e4c1u;
    y -= x >> 4;
    y *= 0x355f6467u;
    return y ^ (y >> 16);
}
unsigned f7930(unsigned x)
{
    unsigned y = x * 0x70ae6dc1u + 0xc2356af9u;
    y ^= y >> 5;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xecec9a3fu; else y ^= 0x01b0c09fu;
    y -= x >> 7;
    y *= 0xececa5edu;
    return y ^ (y >> 16);
}
unsigned f7931(unsigned x)
{
    unsigned y = x * 0xbb7fb317u + 0xd6f42497u;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x8ce3c685u; else y ^= 0x718fee6du;
    y -= x >> 5;
    y *= 0x4a3beaa3u;
    return y ^ (y >> 16);
}
unsigned f7932(unsigned x)
{
    unsigned y = x * 0x7c5b621du + 0xc8757e25u;
    y ^= y >> 11;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x1c142bfbu; else y ^= 0x975915abu;
    y -= x >> 7;
    y *= 0xc2ca8409u;
    return y ^ (y >> 16);
}
unsigned f7933(unsigned x)
{
    unsigned y = x * 0x1ad84053u + 0xe3188f23u;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xc523cc21u; else y ^= 0xd92fd9d9u;
    y -= x >> 5;
    y *= 0xa4960f9fu;
    return y ^ (y >> 16);
}
unsigned f7934(unsigned x)
{
    unsigned y = x * 0x7d2aff39u + 0x0261eb11u;
    y ^= y >> 4;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xf9767477u; else y ^= 0x582fba77u;
    y -= x >> 6;
    y *= 0x862cd6e5u;
    return y ^ (y >> 16);
}
unsigned f7935(unsigned x)
{
    unsigned y = x * 0x18b39c4fu + 0xf06d816fu;
    y ^= y >> 6;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x06ea1e7du; else y ^= 0x56e0f305u;
    y -= x >> 2;
    y *= 0xc2b12f5bu;
    return y ^ (y >> 16);
}
unsigned f7936(unsigned x)
{
    unsigned y = x * 0x36e5c115u + 0xca1f7dbdu;
    y ^= y >> 15;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xe4e64fb3u; else y ^= 0x78045b03u;
    y -= x >> 2;
    y *= 0x94e7da81u;
    return y ^ (y >> 16);
}
unsigned f7937(unsigned x)
{
    unsigned y = x * 0xa8e4230bu + 0x0f8c277bu;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x16d67999u; else y ^= 0xb5ee45f1u;
    y -= x >> 1;
    y *= 0x592965d7u;
    return y ^ (y >> 16);
}
unsigned f7938(unsigned x)
{
    unsigned y = x * 0x72e6e3b1u + 0x0fcec229u;
    y ^= y >> 7;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x4ee759afu; else y ^= 0xa068634fu;
    y -= x >> 5;
    y *= 0xf8ce8addu;
    return y ^ (y >> 16);
}
unsigned f7939(unsigned x)
{
    unsigned y = x * 0x9d44f087u + 0x05476d47u;
    y ^= y >> 13;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x8e9f5975u; else y ^= 0xead29e9du;
    y -= x >> 2;
    y *= 0xb26f8f13u;
    return y ^ (y >> 16);
}
unsigned f7940(unsigned x)
{
    unsigned y = x * 0x03b8630du + 0x6af80455u;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x0ba9ee6bu; else y ^= 0x0dfaff5bu;
    y -= x >> 5;
    y *= 0x090ea3f9u;
    return y ^ (y >> 16);
}
unsigned f7941(unsigned x)
{
    unsigned y = x * 0xdc35e0c3u + 0x4577fed3u;
    y ^= y >> 14;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xcdedfa11u; else y ^= 0xa8e48909u;
    y -= x >> 7;
    y *= 0xd105470fu;
    return y ^ (y >> 16);
}
unsigned f7942(unsigned x)
{
    unsigned y = x * 0x756efb29u + 0x39b75041u;
    y ^= y >> 5;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x00c729e7u; else y ^= 0xd1751b27u;
    y -= x >> 2;
    y *= 0xc44ca1d5u;
    return y ^ (y >> 16);
}
unsigned f7943(unsigned x)
{
    unsigned y = x * 0x89d78fbfu + 0xc988481fu;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xfbfa576du; else y ^= 0x99c25135u;
    y -= x >> 3;
    y *= 0xf078e9cbu;
    return y ^ (y >> 16);
}
unsigned f7944(unsigned x)
{
    unsigned y = x * 0x26c62805u + 0xd9a871edu;
    y ^= y >> 3;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x49bce823u; else y ^= 0x207562b3u;
    y -= x >> 6;
    y *= 0x5f7fc071u;
    return y ^ (y >> 16);
}
unsigned f7945(unsigned x)
{
    unsigned y = x * 0xc007597bu + 0x2ec0752bu;
    y ^= y >> 3;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x15e72d89u; else y ^= 0x827e0321u;
    y -= x >> 4;
    y *= 0xc1219347u;
    return y ^ (y >> 16);
}
unsigned f7946(unsigned x)
{
    unsigned y = x * 0x46fc25a1u + 0xc692f559u;
    y ^= y >> 9;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xaf29c51fu; else y ^= 0x620c41ffu;
    y -= x >> 3;
    y *= 0x458dfbcdu;
    return y ^ (y >> 16);
}
unsigned f7947(unsigned x)
{
    unsigned y = x * 0x311b59f7u + 0x485271f7u;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0xc5ddf865u; else y ^= 0x62896acdu;
    y -= x >> 2;
    y *= 0x7a9b1f83u;
    return y ^ (y >> 16);
}
unsigned f7948(unsigned x)
{
    unsigned y = x * 0xf46deffdu + 0x2ad62685u;
    y ^= y >> 14;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x0cc91cdbu; else y ^= 0x6307e50bu;
    y -= x >> 7;
    y *= 0x83a80fe9u;
    return y ^ (y >> 16);
}
unsigned f7949(unsigned x)
{
    unsigned y = x * 0xd15e6d33u + 0x1125ea83u;
    y ^= y >> 14;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x7eeaf401u; else y ^= 0x58621439u;
    y -= x >> 4;
    y *= 0xa1022a7fu;
    return y ^ (y >> 16);
}
unsigned f7950(unsigned x)
{
    unsigned y = x * 0x77f34319u + 0x2d951171u;
    y ^= y >> 7;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x022f0b57u; else y ^= 0xde0037d7u;
    y -= x >> 5;
    y *= 0x5e6578c5u;
    return y ^ (y >> 16);
}
unsigned f7951(unsigned x)
{
    unsigned y = x * 0x634c2f2fu + 0xa9644acfu;
    y ^= y >> 9;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x19991c5du; else y ^= 0xd7fd4b65u;
    y -= x >> 2;
    y *= 0x18f0103bu;
    return y ^ (y >> 16);
}
unsigned f7952(unsigned x)
{
    unsigned y = x * 0x58fa9af5u + 0x0aa2821du;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x0a446c93u; else y ^= 0x4322e663u;
    y -= x >> 2;
    y *= 0x8ba07261u;
    return y ^ (y >> 16);
}
unsigned f7953(unsigned x)
{
    unsigned y = x * 0x828cfbebu + 0xcbc4bedbu;
    y ^= y >> 11;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xed4e2d79u; else y ^= 0x7ef41c51u;
    y -= x >> 1;
    y *= 0xe636ecb7u;
    return y ^ (y >> 16);
}
unsigned f7954(unsigned x)
{
    unsigned y = x * 0xc6653391u + 0xc02d0489u;
    y ^= y >> 10;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xd582dc8fu; else y ^= 0x6bbf5cafu;
    y -= x >> 2;
    y *= 0x4d11f8bdu;
    return y ^ (y >> 16);
}
unsigned f7955(unsigned x)
{
    unsigned y = x * 0x89b1ef67u + 0xe69832a7u;
    y ^= y >> 15;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x2266a355u; else y ^= 0x926f52fdu;
    y -= x >> 3;
    y *= 0xb15d9bf3u;
    return y ^ (y >> 16);
}
unsigned f7956(unsigned x)
{
    unsigned y = x * 0x902308edu + 0xde2ae4b5u;
    y ^= y >> 8;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x82f0b74bu; else y ^= 0xa592c6bbu;
    y -= x >> 7;
    y *= 0x67adc7d9u;
    return y ^ (y >> 16);
}
unsigned f7957(unsigned x)
{
    unsigned y = x * 0x6eb0e5a3u + 0xc4955233u;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xb911b9f1u; else y ^= 0xf2d37b69u;
    y -= x >> 2;
    y *= 0xefdbb9efu;
    return y ^ (y >> 16);
}
unsigned f7958(unsigned x)
{
    unsigned y = x * 0xad8ed709u + 0xc3862ea1u;
    y ^= y >> 13;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x13dd18c7u; else y ^= 0x41d41087u;
    y -= x >> 3;
    y *= 0xb3be5bb5u;
    return y ^ (y >> 16);
}
unsigned f7959(unsigned x)
{
    unsigned y = x * 0x72207a9fu + 0x7164897fu;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x80ed6d4du; else y ^= 0x112ce195u;
    y -= x >> 4;
    y *= 0x4b15a2abu;
    return y ^ (y >> 16);
}
unsigned f7960(unsigned x)
{
    unsigned y = x * 0x0c8a19e5u + 0x5508ae4du;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x365bdd03u; else y ^= 0x93ffe613u;
    y -= x >> 3;
    y *= 0xc1c0f051u;
    return y ^ (y >> 16);
}
unsigned f7961(unsigned x)
{
    unsigned y = x * 0x3d340a5bu + 0xc5ec048bu;
    y ^= y >> 3;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xfd627969u; else y ^= 0x325b9181u;
    y -= x >> 2;
    y *= 0xa2187227u;
    return y ^ (y >> 16);
}
unsigned f7962(unsigned x)
{
    unsigned y = x * 0x25590d81u + 0xfa07efb9u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x42819fffu; else y ^= 0x0c64b35fu;
    y -= x >> 5;
    y *= 0xd00181adu;
    return y ^ (y >> 16);
}
unsigned f7963(unsigned x)
{
    unsigned y = x * 0xca77b0d7u + 0xc85baf57u;
    y ^= y >> 15;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xf2c05a45u; else y ^= 0x0bff572du;
    y -= x >> 5;
    y *= 0xc2160463u;
    return y ^ (y >> 16);
}
unsigned f7964(unsigned x)
{
    unsigned y = x * 0x8f3eadddu + 0x6ad13ee5u;
    y ^= y >> 15;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x065fbdbbu; else y ^= 0xda6ea46bu;
    y -= x >> 3;
    y *= 0x0cf6cbc9u;
    return y ^ (y >> 16);
}
unsigned f7965(unsigned x)
{
    unsigned y = x * 0x354c4a13u + 0xcbf935e3u;
    y ^= y >> 5;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x18194be1u; else y ^= 0x8723be99u;
    y -= x >> 1;
    y *= 0xb1a0f55fu;
    return y ^ (y >> 16);
}
unsigned f7966(unsigned x)
{
    unsigned y = x * 0x91d8b6f9u + 0x9cd5a7d1u;
    y ^= y >> 13;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xbcc05237u; else y ^= 0x42b3a537u;
    y -= x >> 6;
    y *= 0xe25e4aa5u;
    return y ^ (y >> 16);
}
unsigned f7967(unsigned x)
{
    unsigned y = x * 0x4c23720fu + 0xfcac042fu;
    y ^= y >> 11;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x29de4a3du; else y ^= 0x34ac13c5u;
    y -= x >> 5;
    y *= 0x2aa8a11bu;
    return y ^ (y >> 16);
}
unsigned f7968(unsigned x)
{
    unsigned y = x * 0x6f3ba4d5u + 0xd895f67du;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x4aa23973u; else y ^= 0x94bf61c3u;
    y -= x >> 4;
    y *= 0xc5183a41u;
    return y ^ (y >> 16);
}
unsigned f7969(unsigned x)
{
    unsigned y = x * 0x817b84cbu + 0xc249463bu;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x593b1159u; else y ^= 0xbf7f62b1u;
    y -= x >> 3;
    y *= 0x9f352397u;
    return y ^ (y >> 16);
}
unsigned f7970(unsigned x)
{
    unsigned y = x * 0xe2ceb371u + 0xc54eb6e9u;
    y ^= y >> 6;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x9f750f6fu; else y ^= 0x6c9f460fu;
    y -= x >> 2;
    y *= 0xc5c3969du;
    return y ^ (y >> 16);
}
unsigned f7971(unsigned x)
{
    unsigned y = x * 0x979b9e47u + 0x279fe807u;
    y ^= y >> 15;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xd4321d35u; else y ^= 0x6874775du;
    y -= x >> 5;
    y *= 0xe4e358d3u;
    return y ^ (y >> 16);
}
unsigned f7972(unsigned x)
{
    unsigned y = x * 0x10e7decdu + 0xf6643515u;
    y ^= y >> 5;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xd415302bu; else y ^= 0xac2e7e1bu;
    y -= x >> 2;
    y *= 0xde1a1bb9u;
    return y ^ (y >> 16);
}
unsigned f7973(unsigned x)
{
    unsigned y = x * 0x230f9a83u + 0x31449593u;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xe278a9d1u; else y ^= 0x57fdddc9u;
    y -= x >> 2;
    y *= 0x6320dccfu;
    return y ^ (y >> 16);
}
unsigned f7974(unsigned x)
{
    unsigned y = x * 0xe327e2e9u + 0x468e7d01u;
    y ^= y >> 6;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x6487b7a7u; else y ^= 0x5821f5e7u;
    y -= x >> 6;
    y *= 0xb70c4595u;
    return y ^ (y >> 16);
}
unsigned f7975(unsigned x)
{
    unsigned y = x * 0xbfe4157fu + 0xd01dbadfu;
    y ^= y >> 13;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xd312b32du; else y ^= 0x5195e1f5u;
    y -= x >> 3;
    y *= 0x60280b8bu;
    return y ^ (y >> 16);
}
unsigned f7976(unsigned x)
{
    unsigned y = x * 0x8d963bc5u + 0x0cc55aadu;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xa07681e3u; else y ^= 0x44d45973u;
    y -= x >> 2;
    y *= 0x639d5031u;
    return y ^ (y >> 16);
}
unsigned f7977(unsigned x)
{
    unsigned y = x * 0x95a26b3bu + 0xdbaf83ebu;
    y ^= y >> 6;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xb6aef549u; else y ^= 0x14ea8fe1u;
    y -= x >> 1;
    y *= 0xc8bc0107u;
    return y ^ (y >> 16);
}
unsigned f7978(unsigned x)
{
    unsigned y = x * 0xb87d2561u + 0xf6ec5a19u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x2e6c2adfu; else y ^= 0x3ed214bfu;
    y -= x >> 2;
    y *= 0x4c7f378du;
    return y ^ (y >> 16);
}
unsigned f7979(unsigned x)
{
    unsigned y = x * 0x860cb7b7u + 0x4027dcb7u;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xa2c2ec25u; else y ^= 0x78c9b38du;
    y -= x >> 6;
    y *= 0x8ea49943u;
    return y ^ (y >> 16);
}
unsigned f7980(unsigned x)
{
    unsigned y = x * 0x8b059bbdu + 0x163ec745u;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x3dd00e9bu; else y ^= 0x1b2553cbu;
    y -= x >> 2;
    y *= 0x486eb7a9u;
    return y ^ (y >> 16);
}
unsigned f7981(unsigned x)
{
    unsigned y = x * 0x2299d6f3u + 0x4c2a7143u;
    y ^= y >> 12;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xf966d3c1u; else y ^= 0x0bccd8f9u;
    y -= x >> 2;
    y *= 0x79ea703fu;
    return y ^ (y >> 16);
}
unsigned f7982(unsigned x)
{
    unsigned y = x * 0x92935ad9u + 0x697bae31u;
    y ^= y >> 6;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xc3a24917u; else y ^= 0xdb620297u;
    y -= x >> 4;
    y *= 0x9d4f4c85u;
    return y ^ (y >> 16);
}
unsigned f7983(unsigned x)
{
    unsigned y = x * 0x44b164efu + 0xca5cad8fu;
    y ^= y >> 5;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xf1f1a81du; else y ^= 0xc6c54c25u;
    y -= x >> 5;
    y *= 0x08d2e1fbu;
    return y ^ (y >> 16);
}
unsigned f7984(unsigned x)
{
    unsigned y = x * 0x42e0deb5u + 0xf0d1daddu;
    y ^= y >> 7;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xddf7b653u; else y ^= 0xd171cd23u;
    y -= x >> 2;
    y *= 0x66073221u;
    return y ^ (y >> 16);
}
unsigned f7985(unsigned x)
{
    unsigned y = x * 0xe4a7bdabu + 0x52b1bd9bu;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x5e552539u; else y ^= 0x1ce81911u;
    y -= x >> 1;
    y *= 0xba9c0a77u;
    return y ^ (y >> 16);
}
unsigned f7986(unsigned x)
{
    unsigned y = x * 0x8adb6351u + 0x178bd949u;
    y ^= y >> 8;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x3a35f24fu; else y ^= 0x6f201f6fu;
    y -= x >> 4;
    y *= 0x991b647du;
    return y ^ (y >> 16);
}
unsigned f7987(unsigned x)
{
    unsigned y = x * 0x8b79fd27u + 0xff768d67u;
    y ^= y >> 10;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x6939c715u; else y ^= 0x75ba0bbdu;
    y -= x >> 2;
    y *= 0xe0f8c5b3u;
    return y ^ (y >> 16);
}
unsigned f7988(unsigned x)
{
    unsigned y = x * 0xba3ee4adu + 0xff7bf575u;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x1a0f590bu; else y ^= 0x2d66257bu;
    y -= x >> 2;
    y *= 0xac0b9f99u;
    return y ^ (y >> 16);
}
unsigned f7989(unsigned x)
{
    unsigned y = x * 0x7b49ff63u + 0x721dc8f3u;
    y ^= y >> 10;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xc8dac9b1u; else y ^= 0xdcbbb029u;
    y -= x >> 3;
    y *= 0xd44cafafu;
    return y ^ (y >> 16);
}
unsigned f7990(unsigned x)
{
    unsigned y = x * 0xb3f21ec9u + 0xfa283b61u;
    y ^= y >> 14;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x533f0687u; else y ^= 0xb776cb47u;
    y -= x >> 3;
    y *= 0x8f6e5f75u;
    return y ^ (y >> 16);
}
unsigned f7991(unsigned x)
{
    unsigned y = x * 0x6a9a605fu + 0xd3cbdc3fu;
    y ^= y >> 12;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xa2a2290du; else y ^= 0x72d55255u;
    y -= x >> 3;
    y *= 0x26a8246bu;
    return y ^ (y >> 16);
}
unsigned f7992(unsigned x)
{
    unsigned y = x * 0x29228da5u + 0x3bb6770du;
    y ^= y >> 11;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x6604d6c3u; else y ^= 0x458abcd3u;
    y -= x >> 6;
    y *= 0x7fcce011u;
    return y ^ (y >> 16);
}
unsigned f7993(unsigned x)
{
    unsigned y = x * 0x6e4a7c1bu + 0x3da2f34bu;
    y ^= y >> 4;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x1b84a129u; else y ^= 0xed82fe41u;
    y -= x >> 2;
    y *= 0x31843fe7u;
    return y ^ (y >> 16);
}
unsigned f7994(unsigned x)
{
    unsigned y = x * 0x59206d41u + 0x93983479u;
    y ^= y >> 15;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x866165bfu; else y ^= 0xd36c661fu;
    y -= x >> 2;
    y *= 0xe73f1d6du;
    return y ^ (y >> 16);
}
unsigned f7995(unsigned x)
{
    unsigned y = x * 0x6e526e97u + 0xb4cefa17u;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x511dae05u; else y ^= 0x2fc07fedu;
    y -= x >> 4;
    y *= 0x1a3ede23u;
    return y ^ (y >> 16);
}
unsigned f7996(unsigned x)
{
    unsigned y = x * 0x91fab99du + 0xb6f6bfa5u;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x34120f7bu; else y ^= 0x9ec3f32bu;
    y -= x >> 1;
    y *= 0x4bc7d389u;
    return y ^ (y >> 16);
}
unsigned f7997(unsigned x)
{
    unsigned y = x * 0x413f13d3u + 0xa6519ca3u;
    y ^= y >> 14;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x378b8ba1u; else y ^= 0xc8b56359u;
    y -= x >> 1;
    y *= 0x29569b1fu;
    return y ^ (y >> 16);
}
unsigned f7998(unsigned x)
{
    unsigned y = x * 0x6ddb2eb9u + 0x68df2491u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0xbd4ceff7u; else y ^= 0x19234ff7u;
    y -= x >> 3;
    y *= 0x06707e65u;
    return y ^ (y >> 16);
}
unsigned f7999(unsigned x)
{
    unsigned y = x * 0x4a6e07cfu + 0x8e8e46efu;
    y ^= y >> 8;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x980b35fdu; else y ^= 0xe420f485u;
    y -= x >> 6;
    y *= 0x1066d2dbu;
    return y ^ (y >> 16);
}
