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
unsigned f3000(unsigned x)
{
    unsigned y = x * 0xcbe784a5u + 0x96d5a20du;
    y ^= y >> 3;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xf36425c3u; else y ^= 0x9b315fd3u;
    y -= x >> 3;
    y *= 0xcf6a4711u;
    return y ^ (y >> 16);
}
unsigned f3001(unsigned x)
{
    unsigned y = x * 0xe064ab1bu + 0x271af64bu;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x6687e829u; else y ^= 0xc78a3941u;
    y -= x >> 2;
    y *= 0xdc925ee7u;
    return y ^ (y >> 16);
}
unsigned f3002(unsigned x)
{
    unsigned y = x * 0x2a659441u + 0xe9ebcf79u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xa33464bfu; else y ^= 0x9cf4f91fu;
    y -= x >> 5;
    y *= 0x052fb46du;
    return y ^ (y >> 16);
}
unsigned f3003(unsigned x)
{
    unsigned y = x * 0x14a64d97u + 0x8e76ed17u;
    y ^= y >> 7;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x1baa2505u; else y ^= 0x43d12aedu;
    y -= x >> 5;
    y *= 0xfb71ad23u;
    return y ^ (y >> 16);
}
unsigned f3004(unsigned x)
{
    unsigned y = x * 0xc4bf109du + 0x7111caa5u;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x30efbe7bu; else y ^= 0x2e79762bu;
    y -= x >> 5;
    y *= 0x1bfa9a89u;
    return y ^ (y >> 16);
}
unsigned f3005(unsigned x)
{
    unsigned y = x * 0x0843a2d3u + 0x60d47fa3u;
    y ^= y >> 14;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x147032a1u; else y ^= 0xaaf27e59u;
    y -= x >> 3;
    y *= 0xfd951a1fu;
    return y ^ (y >> 16);
}
unsigned f3006(unsigned x)
{
    unsigned y = x * 0x3fcdb5b9u + 0x1c449f91u;
    y ^= y >> 10;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x2cfc4ef7u; else y ^= 0x8fc0c2f7u;
    y -= x >> 6;
    y *= 0x72847565u;
    return y ^ (y >> 16);
}
unsigned f3007(unsigned x)
{
    unsigned y = x * 0x76ca46cfu + 0x470719efu;
    y ^= y >> 8;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x25c70cfdu; else y ^= 0xc29d7f85u;
    y -= x >> 7;
    y *= 0x3fc801dbu;
    return y ^ (y >> 16);
}
unsigned f3008(unsigned x)
{
    unsigned y = x * 0x09a1ff95u + 0xb6511a3du;
    y ^= y >> 13;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x1eb4f233u; else y ^= 0x39828b83u;
    y -= x >> 1;
    y *= 0x6d698101u;
    return y ^ (y >> 16);
}
unsigned f3009(unsigned x)
{
    unsigned y = x * 0xe494958bu + 0x4b8fe7fbu;
    y ^= y >> 15;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x2c167019u; else y ^= 0x66453a71u;
    y -= x >> 4;
    y *= 0x87ae8057u;
    return y ^ (y >> 16);
}
unsigned f3010(unsigned x)
{
    unsigned y = x * 0x345f2a31u + 0x1c7fc6a9u;
    y ^= y >> 10;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xa0a5442fu; else y ^= 0x2ab83bcfu;
    y -= x >> 4;
    y *= 0x23c4b95du;
    return y ^ (y >> 16);
}
unsigned f3011(unsigned x)
{
    unsigned y = x * 0x8685ab07u + 0xcda9d5c7u;
    y ^= y >> 11;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x2f5cd7f5u; else y ^= 0x6f0c7b1du;
    y -= x >> 5;
    y *= 0xab417193u;
    return y ^ (y >> 16);
}
unsigned f3012(unsigned x)
{
    unsigned y = x * 0x81d7318du + 0xb800f0d5u;
    y ^= y >> 13;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xfb85a0ebu; else y ^= 0xade8ffdbu;
    y -= x >> 2;
    y *= 0x888bda79u;
    return y ^ (y >> 16);
}
unsigned f3013(unsigned x)
{
    unsigned y = x * 0xc0856343u + 0x24158f53u;
    y ^= y >> 12;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0xdc0b8091u; else y ^= 0x3171cd89u;
    y -= x >> 2;
    y *= 0x7b0a718fu;
    return y ^ (y >> 16);
}
unsigned f3014(unsigned x)
{
    unsigned y = x * 0x9be6d1a9u + 0x8518a4c1u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0x9bf72467u; else y ^= 0xc235c3a7u;
    y -= x >> 2;
    y *= 0xccab6055u;
    return y ^ (y >> 16);
}
unsigned f3015(unsigned x)
{
    unsigned y = x * 0x16bc5a3fu + 0x9ba5809fu;
    y ^= y >> 6;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x8ca265edu; else y ^= 0x1cbb7db5u;
    y -= x >> 2;
    y *= 0x8b1fdc4bu;
    return y ^ (y >> 16);
}
unsigned f3016(unsigned x)
{
    unsigned y = x * 0x35918685u + 0xb40aae6du;
    y ^= y >> 3;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x7effaaa3u; else y ^= 0x14253333u;
    y -= x >> 7;
    y *= 0x75e286f1u;
    return y ^ (y >> 16);
}
unsigned f3017(unsigned x)
{
    unsigned y = x * 0x2d8febfbu + 0x3d89d5abu;
    y ^= y >> 11;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0xe00c4409u; else y ^= 0xc82397a1u;
    y -= x >> 3;
    y *= 0x36e0cdc7u;
    return y ^ (y >> 16);
}
unsigned f3018(unsigned x)
{
    unsigned y = x * 0x90dd8c21u + 0xafc699d9u;
    y ^= y >> 8;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x7145cf9fu; else y ^= 0x322fba7fu;
    y -= x >> 5;
    y *= 0x665f4a4du;
    return y ^ (y >> 16);
}
unsigned f3019(unsigned x)
{
    unsigned y = x * 0x345e3477u + 0x895c7a77u;
    y ^= y >> 15;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x98ba96e5u; else y ^= 0x79c3e74du;
    y -= x >> 4;
    y *= 0xfb712203u;
    return y ^ (y >> 16);
}
unsigned f3020(unsigned x)
{
    unsigned y = x * 0xa56fde7du + 0x1653b305u;
    y ^= y >> 13;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xbd0cef5bu; else y ^= 0x690b858bu;
    y -= x >> 1;
    y *= 0xd11a6669u;
    return y ^ (y >> 16);
}
unsigned f3021(unsigned x)
{
    unsigned y = x * 0xd6fa0fb3u + 0x0eed1b03u;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x40819a81u; else y ^= 0xf341f8b9u;
    y -= x >> 1;
    y *= 0x04f574ffu;
    return y ^ (y >> 16);
}
unsigned f3022(unsigned x)
{
    unsigned y = x * 0xe3e83999u + 0xeefd05f1u;
    y ^= y >> 12;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xa2f125d7u; else y ^= 0x73b88057u;
    y -= x >> 6;
    y *= 0xd6f35745u;
    return y ^ (y >> 16);
}
unsigned f3023(unsigned x)
{
    unsigned y = x * 0x91e719afu + 0x93cd234fu;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xcd344addu; else y ^= 0x103b17e5u;
    y -= x >> 6;
    y *= 0x8a8f22bbu;
    return y ^ (y >> 16);
}
unsigned f3024(unsigned x)
{
    unsigned y = x * 0x51fd1975u + 0x2a3d5e9du;
    y ^= y >> 6;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xb9634f13u; else y ^= 0xeb4c56e3u;
    y -= x >> 2;
    y *= 0x488c58e1u;
    return y ^ (y >> 16);
}
unsigned f3025(unsigned x)
{
    unsigned y = x * 0x0555ae6bu + 0x309bbf5bu;
    y ^= y >> 13;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x420063f9u; else y ^= 0x827050d1u;
    y -= x >> 5;
    y *= 0x55184737u;
    return y ^ (y >> 16);
}
unsigned f3026(unsigned x)
{
    unsigned y = x * 0x7b57ba11u + 0x376b4909u;
    y ^= y >> 13;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x0ee5070fu; else y ^= 0x227e752fu;
    y -= x >> 3;
    y *= 0xc8e6673du;
    return y ^ (y >> 16);
}
unsigned f3027(unsigned x)
{
    unsigned y = x * 0xa2dee9e7u + 0x9211db27u;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x098a61d5u; else y ^= 0xb7b26f7du;
    y -= x >> 3;
    y *= 0x8c9fbe73u;
    return y ^ (y >> 16);
}
unsigned f3028(unsigned x)
{
    unsigned y = x * 0x7330176du + 0x3c251135u;
    y ^= y >> 14;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xab04a9cbu; else y ^= 0xd8f4073bu;
    y -= x >> 6;
    y *= 0x4cbd3e59u;
    return y ^ (y >> 16);
}
unsigned f3029(unsigned x)
{
    unsigned y = x * 0xd200a823u + 0x49ce22b3u;
    y ^= y >> 13;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x84c98071u; else y ^= 0xb58dffe9u;
    y -= x >> 5;
    y *= 0xa8a5246fu;
    return y ^ (y >> 16);
}
unsigned f3030(unsigned x)
{
    unsigned y = x * 0xe2a8ed89u + 0x397cc321u;
    y ^= y >> 9;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xca195347u; else y ^= 0xf24bf907u;
    y -= x >> 1;
    y *= 0xb2a35a35u;
    return y ^ (y >> 16);
}
unsigned f3031(unsigned x)
{
    unsigned y = x * 0x6759851fu + 0xdae101ffu;
    y ^= y >> 7;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x0aa3bbcdu; else y ^= 0x76b74e15u;
    y -= x >> 1;
    y *= 0x1f14d52bu;
    return y ^ (y >> 16);
}
unsigned f3032(unsigned x)
{
    unsigned y = x * 0xdfebb865u + 0x2ae42acdu;
    y ^= y >> 15;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xefbedf83u; else y ^= 0x1ceaf693u;
    y -= x >> 3;
    y *= 0xefddf6d1u;
    return y ^ (y >> 16);
}
unsigned f3033(unsigned x)
{
    unsigned y = x * 0x0aa4dcdbu + 0xee18a50bu;
    y ^= y >> 7;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x5449cfe9u; else y ^= 0x16366601u;
    y -= x >> 1;
    y *= 0x2e03eca7u;
    return y ^ (y >> 16);
}
unsigned f3034(unsigned x)
{
    unsigned y = x * 0x0a04b401u + 0xead8d439u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xac11ea7fu; else y ^= 0x14876bdfu;
    y -= x >> 3;
    y *= 0x0e01102du;
    return y ^ (y >> 16);
}
unsigned f3035(unsigned x)
{
    unsigned y = x * 0xe776cb57u + 0xda0cf7d7u;
    y ^= y >> 6;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x125338c5u; else y ^= 0xd45313adu;
    y -= x >> 2;
    y *= 0xdc2c46e3u;
    return y ^ (y >> 16);
}
unsigned f3036(unsigned x)
{
    unsigned y = x * 0x257edc5du + 0x69500b65u;
    y ^= y >> 13;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xafabd03bu; else y ^= 0xec7584ebu;
    y -= x >> 7;
    y *= 0xf54b6249u;
    return y ^ (y >> 16);
}
unsigned f3037(unsigned x)
{
    unsigned y = x * 0xc4b82c93u + 0x6aeba663u;
    y ^= y >> 7;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x269a3261u; else y ^= 0xc140e319u;
    y -= x >> 3;
    y *= 0x0c287fdfu;
    return y ^ (y >> 16);
}
unsigned f3038(unsigned x)
{
    unsigned y = x * 0x35bfed79u + 0x7fe2dc51u;
    y ^= y >> 9;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x8a5eacb7u; else y ^= 0x8db32db7u;
    y -= x >> 4;
    y *= 0xbfc26925u;
    return y ^ (y >> 16);
}
unsigned f3039(unsigned x)
{
    unsigned y = x * 0x5ee29c8fu + 0x96041cafu;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xbed7b8bdu; else y ^= 0x998b2045u;
    y -= x >> 2;
    y *= 0x3e6ff39bu;
    return y ^ (y >> 16);
}
unsigned f3040(unsigned x)
{
    unsigned y = x * 0xcf246355u + 0x6fba12fdu;
    y ^= y >> 4;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x30b15bf3u; else y ^= 0x54b41243u;
    y -= x >> 4;
    y *= 0x110e60c1u;
    return y ^ (y >> 16);
}
unsigned f3041(unsigned x)
{
    unsigned y = x * 0xa0fc774bu + 0x851386bbu;
    y ^= y >> 12;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x4bff87d9u; else y ^= 0x2040d731u;
    y -= x >> 2;
    y *= 0x5e12be17u;
    return y ^ (y >> 16);
}
unsigned f3042(unsigned x)
{
    unsigned y = x * 0x1ddb79f1u + 0xd53a3b69u;
    y ^= y >> 11;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x241b79efu; else y ^= 0x7aed9e8fu;
    y -= x >> 6;
    y *= 0xaf16451du;
    return y ^ (y >> 16);
}
unsigned f3043(unsigned x)
{
    unsigned y = x * 0x1854d8c7u + 0x2550d087u;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x125c1bb5u; else y ^= 0x02e0d3ddu;
    y -= x >> 2;
    y *= 0xb435bb53u;
    return y ^ (y >> 16);
}
unsigned f3044(unsigned x)
{
    unsigned y = x * 0xdd832d4du + 0x9d6fa195u;
    y ^= y >> 15;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xda0162abu; else y ^= 0xb822fe9bu;
    y -= x >> 6;
    y *= 0x575bd239u;
    return y ^ (y >> 16);
}
unsigned f3045(unsigned x)
{
    unsigned y = x * 0xbeff9d03u + 0x2638a613u;
    y ^= y >> 6;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xce6ab051u; else y ^= 0x1305a249u;
    y -= x >> 1;
    y *= 0xde4e874fu;
    return y ^ (y >> 16);
}
unsigned f3046(unsigned x)
{
    unsigned y = x * 0x3d843969u + 0x493a5181u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xbd703227u; else y ^= 0x47711e67u;
    y -= x >> 1;
    y *= 0x8d178415u;
    return y ^ (y >> 16);
}
unsigned f3047(unsigned x)
{
    unsigned y = x * 0xf9115fffu + 0x1419735fu;
    y ^= y >> 15;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xaa7741adu; else y ^= 0x61d18e75u;
    y -= x >> 3;
    y *= 0x631f7e0bu;
    return y ^ (y >> 16);
}
unsigned f3048(unsigned x)
{
    unsigned y = x * 0x6e2e1a45u + 0x8a3a172du;
    y ^= y >> 3;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xe799c463u; else y ^= 0x3c1aa9f3u;
    y -= x >> 5;
    y *= 0xdc1496b1u;
    return y ^ (y >> 16);
}
unsigned f3049(unsigned x)
{
    unsigned y = x * 0x609b7dbbu + 0xfa5f646bu;
    y ^= y >> 15;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x80f88bc9u; else y ^= 0x891aa461u;
    y -= x >> 7;
    y *= 0x4273bb87u;
    return y ^ (y >> 16);
}
unsigned f3050(unsigned x)
{
    unsigned y = x * 0x52930be1u + 0x057a7e99u;
    y ^= y >> 7;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x6b10b55fu; else y ^= 0xd2140d3fu;
    y -= x >> 7;
    y *= 0xcc4d060du;
    return y ^ (y >> 16);
}
unsigned f3051(unsigned x)
{
    unsigned y = x * 0xbc681237u + 0xb9a06537u;
    y ^= y >> 7;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x27ac0aa5u; else y ^= 0x2e56b00du;
    y -= x >> 2;
    y *= 0x9b9b1bc3u;
    return y ^ (y >> 16);
}
unsigned f3052(unsigned x)
{
    unsigned y = x * 0x93240a3du + 0xc7ded3c5u;
    y ^= y >> 15;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xcdc4611bu; else y ^= 0x264f744bu;
    y -= x >> 6;
    y *= 0x82458e29u;
    return y ^ (y >> 16);
}
unsigned f3053(unsigned x)
{
    unsigned y = x * 0x3d75f973u + 0xfd6821c3u;
    y ^= y >> 8;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x3f71fa41u; else y ^= 0x8b473d79u;
    y -= x >> 2;
    y *= 0x46a63abfu;
    return y ^ (y >> 16);
}
unsigned f3054(unsigned x)
{
    unsigned y = x * 0x0d0cd159u + 0xb84e22b1u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x0dbce397u; else y ^= 0x82c8cb17u;
    y -= x >> 7;
    y *= 0xc829ab05u;
    return y ^ (y >> 16);
}
unsigned f3055(unsigned x)
{
    unsigned y = x * 0xdf34cf6fu + 0x7dc4060fu;
    y ^= y >> 12;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xc4e9569du; else y ^= 0x886598a5u;
    y -= x >> 3;
    y *= 0xfc62747bu;
    return y ^ (y >> 16);
}
unsigned f3056(unsigned x)
{
    unsigned y = x * 0x5a4fdd35u + 0x139f375du;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x4c9718d3u; else y ^= 0x2a51bda3u;
    y -= x >> 3;
    y *= 0xfba798a1u;
    return y ^ (y >> 16);
}
unsigned f3057(unsigned x)
{
    unsigned y = x * 0x8680f02bu + 0xf88f3e1bu;
    y ^= y >> 6;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x5dcbdbb9u; else y ^= 0xb50ecd91u;
    y -= x >> 7;
    y *= 0x6915e4f7u;
    return y ^ (y >> 16);
}
unsigned f3058(unsigned x)
{
    unsigned y = x * 0xeea269d1u + 0xbe449dc9u;
    y ^= y >> 8;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xfdc09ccfu; else y ^= 0x501db7efu;
    y -= x >> 1;
    y *= 0x1c8c52fdu;
    return y ^ (y >> 16);
}
unsigned f3059(unsigned x)
{
    unsigned y = x * 0x3b5f77a7u + 0x0e7eb5e7u;
    y ^= y >> 14;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x1f0a0595u; else y ^= 0x296fa83du;
    y -= x >> 7;
    y *= 0x45fb6833u;
    return y ^ (y >> 16);
}
unsigned f3060(unsigned x)
{
    unsigned y = x * 0x0508732du + 0xf7b8a1f5u;
    y ^= y >> 8;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x3373cb8bu; else y ^= 0xa70de5fbu;
    y -= x >> 5;
    y *= 0xf81f9619u;
    return y ^ (y >> 16);
}
unsigned f3061(unsigned x)
{
    unsigned y = x * 0x997a41e3u + 0xefed1973u;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0x47a71031u; else y ^= 0x1e30b4a9u;
    y -= x >> 3;
    y *= 0x557e9a2fu;
    return y ^ (y >> 16);
}
unsigned f3062(unsigned x)
{
    unsigned y = x * 0x5a30b549u + 0xbba94fe1u;
    y ^= y >> 4;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x6673c107u; else y ^= 0xb4bd33c7u;
    y -= x >> 2;
    y *= 0x2d3fddf5u;
    return y ^ (y >> 16);
}
unsigned f3063(unsigned x)
{
    unsigned y = x * 0x535beadfu + 0x8566d4bfu;
    y ^= y >> 7;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x2c54f78du; else y ^= 0xc5e23ed5u;
    y -= x >> 1;
    y *= 0xde37d6ebu;
    return y ^ (y >> 16);
}
unsigned f3064(unsigned x)
{
    unsigned y = x * 0x6f90ac25u + 0xdce4738du;
    y ^= y >> 13;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xd4885943u; else y ^= 0xd44c4d53u;
    y -= x >> 4;
    y *= 0x853e6691u;
    return y ^ (y >> 16);
}
unsigned f3065(unsigned x)
{
    unsigned y = x * 0x646bce9bu + 0x7ff613cbu;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x4fd077a9u; else y ^= 0xb42852c1u;
    y -= x >> 4;
    y *= 0x00a83a67u;
    return y ^ (y >> 16);
}
unsigned f3066(unsigned x)
{
    unsigned y = x * 0xd34093c1u + 0xa60398f9u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x51ba303fu; else y ^= 0x94ed9e9fu;
    y -= x >> 2;
    y *= 0xdd7b2bedu;
    return y ^ (y >> 16);
}
unsigned f3067(unsigned x)
{
    unsigned y = x * 0x4daa0917u + 0x7d2ec297u;
    y ^= y >> 5;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x63fd0c85u; else y ^= 0xdea6bc6du;
    y -= x >> 7;
    y *= 0x03b5a0a3u;
    return y ^ (y >> 16);
}
unsigned f3068(unsigned x)
{
    unsigned y = x * 0xa897681du + 0x8bd80c25u;
    y ^= y >> 15;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x284ea1fbu; else y ^= 0xe03153abu;
    y -= x >> 3;
    y *= 0x9dc0ea09u;
    return y ^ (y >> 16);
}
unsigned f3069(unsigned x)
{
    unsigned y = x * 0x792b7653u + 0x2afa8d23u;
    y ^= y >> 15;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xafc0f221u; else y ^= 0x03ad07d9u;
    y -= x >> 3;
    y *= 0x73e6a59fu;
    return y ^ (y >> 16);
}
unsigned f3070(unsigned x)
{
    unsigned y = x * 0x6d86e539u + 0x3d96d911u;
    y ^= y >> 9;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x6383ca77u; else y ^= 0x14115877u;
    y -= x >> 7;
    y *= 0x77611ce5u;
    return y ^ (y >> 16);
}
unsigned f3071(unsigned x)
{
    unsigned y = x * 0xa055b24fu + 0x1724df6fu;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x15a1247du; else y ^= 0x02a28105u;
    y -= x >> 3;
    y *= 0xb15ea55bu;
    return y ^ (y >> 16);
}
unsigned f3072(unsigned x)
{
    unsigned y = x * 0xb8b78715u + 0x1ec4cbbdu;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xa10c85b3u; else y ^= 0xfcbd5903u;
    y -= x >> 3;
    y *= 0xe9100081u;
    return y ^ (y >> 16);
}
unsigned f3073(unsigned x)
{
    unsigned y = x * 0xd0db190bu + 0x96a6e57bu;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xb71d5f99u; else y ^= 0x723233f1u;
    y -= x >> 7;
    y *= 0x4899bbd7u;
    return y ^ (y >> 16);
}
unsigned f3074(unsigned x)
{
    unsigned y = x * 0x6c6489b1u + 0xf6e27029u;
    y ^= y >> 5;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x454c6fafu; else y ^= 0x5a26c14fu;
    y -= x >> 1;
    y *= 0xc38090ddu;
    return y ^ (y >> 16);
}
unsigned f3075(unsigned x)
{
    unsigned y = x * 0x6c76c687u + 0xf0b38b47u;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xf0cc1f75u; else y ^= 0x8036ec9du;
    y -= x >> 4;
    y *= 0x31e8c513u;
    return y ^ (y >> 16);
}
unsigned f3076(unsigned x)
{
    unsigned y = x * 0x99f7e90du + 0x62d81255u;
    y ^= y >> 4;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xae53e46bu; else y ^= 0x5d4cbd5bu;
    y -= x >> 3;
    y *= 0xaac089f9u;
    return y ^ (y >> 16);
}
unsigned f3077(unsigned x)
{
    unsigned y = x * 0x3f6896c3u + 0xb9837cd3u;
    y ^= y >> 15;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x2b36a011u; else y ^= 0xe7673709u;
    y -= x >> 5;
    y *= 0xd3ad5d0fu;
    return y ^ (y >> 16);
}
unsigned f3078(unsigned x)
{
    unsigned y = x * 0x12666129u + 0x5421be41u;
    y ^= y >> 11;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xc19bffe7u; else y ^= 0x49483927u;
    y -= x >> 5;
    y *= 0x505467d5u;
    return y ^ (y >> 16);
}
unsigned f3079(unsigned x)
{
    unsigned y = x * 0x89b125bfu + 0x08e1261fu;
    y ^= y >> 10;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xbc74dd6du; else y ^= 0x86c15f35u;
    y -= x >> 6;
    y *= 0x6355dfcbu;
    return y ^ (y >> 16);
}
unsigned f3080(unsigned x)
{
    unsigned y = x * 0x5f4b6e05u + 0xa9bb3fedu;
    y ^= y >> 3;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xf0829e23u; else y ^= 0x2417e0b3u;
    y -= x >> 5;
    y *= 0xe2136671u;
    return y ^ (y >> 16);
}
unsigned f3081(unsigned x)
{
    unsigned y = x * 0x970dcf7bu + 0xf874b32bu;
    y ^= y >> 14;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xd6899389u; else y ^= 0xe6b77121u;
    y -= x >> 7;
    y *= 0x01196947u;
    return y ^ (y >> 16);
}
unsigned f3082(unsigned x)
{
    unsigned y = x * 0xa0c54ba1u + 0xaecc2359u;
    y ^= y >> 15;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x8f865b1fu; else y ^= 0x232c1fffu;
    y -= x >> 1;
    y *= 0xe9c381cdu;
    return y ^ (y >> 16);
}
unsigned f3083(unsigned x)
{
    unsigned y = x * 0x41b4aff7u + 0x95d00ff7u;
    y ^= y >> 7;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x3e7e3e65u; else y ^= 0xb81b38cdu;
    y -= x >> 5;
    y *= 0xaa73d583u;
    return y ^ (y >> 16);
}
unsigned f3084(unsigned x)
{
    unsigned y = x * 0x8c10f5fdu + 0x0b13b485u;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x1c4292dbu; else y ^= 0x3fb3230bu;
    y -= x >> 3;
    y *= 0x997575e9u;
    return y ^ (y >> 16);
}
unsigned f3085(unsigned x)
{
    unsigned y = x * 0x7bd0a333u + 0x343ae883u;
    y ^= y >> 13;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x483f1a01u; else y ^= 0x18ca4239u;
    y -= x >> 2;
    y *= 0xdf61c07fu;
    return y ^ (y >> 16);
}
unsigned f3086(unsigned x)
{
    unsigned y = x * 0x86e62919u + 0x7114ff71u;
    y ^= y >> 9;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xce2b6157u; else y ^= 0x1ea4d5d7u;
    y -= x >> 2;
    y *= 0x40a0bec5u;
    return y ^ (y >> 16);
}
unsigned f3087(unsigned x)
{
    unsigned y = x * 0xbbbd452fu + 0xca3ea8cfu;
    y ^= y >> 7;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x5337225du; else y ^= 0x2a19d965u;
    y -= x >> 6;
    y *= 0x965c863bu;
    return y ^ (y >> 16);
}
unsigned f3088(unsigned x)
{
    unsigned y = x * 0x9b9360f5u + 0x1602d01du;
    y ^= y >> 6;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x8e09a293u; else y ^= 0x388ee463u;
    y -= x >> 2;
    y *= 0x65ff9861u;
    return y ^ (y >> 16);
}
unsigned f3089(unsigned x)
{
    unsigned y = x * 0xe702f1ebu + 0xc6f27cdbu;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xc3ac1379u; else y ^= 0x45030a51u;
    y -= x >> 5;
    y *= 0xdb1642b7u;
    return y ^ (y >> 16);
}
unsigned f3090(unsigned x)
{
    unsigned y = x * 0xc1d9d991u + 0xbf6bb289u;
    y ^= y >> 11;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x3036f28fu; else y ^= 0xed20baafu;
    y -= x >> 1;
    y *= 0xc22afebdu;
    return y ^ (y >> 16);
}
unsigned f3091(unsigned x)
{
    unsigned y = x * 0x1812c567u + 0x8b0750a7u;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x34da6955u; else y ^= 0xd80ea0fdu;
    y -= x >> 2;
    y *= 0x33f5d1f3u;
    return y ^ (y >> 16);
}
unsigned f3092(unsigned x)
{
    unsigned y = x * 0xb8898eedu + 0xf2a5f2b5u;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x8d99ad4bu; else y ^= 0xee7784bbu;
    y -= x >> 6;
    y *= 0x16f6add9u;
    return y ^ (y >> 16);
}
unsigned f3093(unsigned x)
{
    unsigned y = x * 0x5ac29ba3u + 0x7193d033u;
    y ^= y >> 8;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x5fd15ff1u; else y ^= 0xbb012969u;
    y -= x >> 5;
    y *= 0xaa52cfefu;
    return y ^ (y >> 16);
}
unsigned f3094(unsigned x)
{
    unsigned y = x * 0x6bdd3d09u + 0x91fb9ca1u;
    y ^= y >> 5;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xd760eec7u; else y ^= 0x302a2e87u;
    y -= x >> 4;
    y *= 0x9f8d21b5u;
    return y ^ (y >> 16);
}
unsigned f3095(unsigned x)
{
    unsigned y = x * 0x3b89109fu + 0x14a0677fu;
    y ^= y >> 7;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xf30ef34du; else y ^= 0x8446ef95u;
    y -= x >> 5;
    y *= 0x117198abu;
    return y ^ (y >> 16);
}
unsigned f3096(unsigned x)
{
    unsigned y = x * 0xa4965fe5u + 0xf3967c4du;
    y ^= y >> 4;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x41809303u; else y ^= 0x46156413u;
    y -= x >> 3;
    y *= 0x954b9651u;
    return y ^ (y >> 16);
}
unsigned f3097(unsigned x)
{
    unsigned y = x * 0xc579805bu + 0x3973428bu;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x56dbdf69u; else y ^= 0x2c1fff81u;
    y -= x >> 1;
    y *= 0xe83f4827u;
    return y ^ (y >> 16);
}
unsigned f3098(unsigned x)
{
    unsigned y = x * 0x7bd93381u + 0x3e2c1db9u;
    y ^= y >> 12;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xdfed35ffu; else y ^= 0xdee7915fu;
    y -= x >> 4;
    y *= 0x055e07adu;
    return y ^ (y >> 16);
}
unsigned f3099(unsigned x)
{
    unsigned y = x * 0x4b0006d7u + 0x909c4d57u;
    y ^= y >> 15;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x1a67a045u; else y ^= 0x098c252du;
    y -= x >> 2;
    y *= 0xf1cdba63u;
    return y ^ (y >> 16);
}
unsigned f3100(unsigned x)
{
    unsigned y = x * 0xcfc8b3ddu + 0x9769cce5u;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x529833bbu; else y ^= 0xc66ce26bu;
    y -= x >> 6;
    y *= 0xf31b31c9u;
    return y ^ (y >> 16);
}
unsigned f3101(unsigned x)
{
    unsigned y = x * 0x155d8013u + 0x35c133e3u;
    y ^= y >> 9;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x85a471e1u; else y ^= 0xf4f6ec99u;
    y -= x >> 5;
    y *= 0x608f8b5fu;
    return y ^ (y >> 16);
}
unsigned f3102(unsigned x)
{
    unsigned y = x * 0xb4e29cf9u + 0x702095d1u;
    y ^= y >> 11;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x9c2ba837u; else y ^= 0x9b9b4337u;
    y -= x >> 1;
    y *= 0x832090a5u;
    return y ^ (y >> 16);
}
unsigned f3103(unsigned x)
{
    unsigned y = x * 0xd6e3880fu + 0x9b29622fu;
    y ^= y >> 9;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x8be3503du; else y ^= 0x1ca3a1c5u;
    y -= x >> 5;
    y *= 0x3054171bu;
    return y ^ (y >> 16);
}
unsigned f3104(unsigned x)
{
    unsigned y = x * 0xa01b6ad5u + 0xfa31447du;
    y ^= y >> 7;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x3f866f73u; else y ^= 0x265e5fc3u;
    y -= x >> 2;
    y *= 0xab2e6041u;
    return y ^ (y >> 16);
}
unsigned f3105(unsigned x)
{
    unsigned y = x * 0x7bf07acbu + 0x4d0a043bu;
    y ^= y >> 13;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x1b2ff759u; else y ^= 0xd6d950b1u;
    y -= x >> 4;
    y *= 0x0b037997u;
    return y ^ (y >> 16);
}
unsigned f3106(unsigned x)
{
    unsigned y = x * 0xc5ba5971u + 0x943864e9u;
    y ^= y >> 14;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x7ff8256fu; else y ^= 0xf923a40fu;
    y -= x >> 4;
    y *= 0xa2c39c9du;
    return y ^ (y >> 16);
}
unsigned f3107(unsigned x)
{
    unsigned y = x * 0xb6ab7447u + 0xb8920607u;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x846ce335u; else y ^= 0x7dcec55du;
    y -= x >> 2;
    y *= 0xd41a8ed3u;
    return y ^ (y >> 16);
}
unsigned f3108(unsigned x)
{
    unsigned y = x * 0xe8f564cdu + 0xb6fa4315u;
    y ^= y >> 12;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x603d262bu; else y ^= 0xca263c1bu;
    y -= x >> 6;
    y *= 0x107a01b9u;
    return y ^ (y >> 16);
}
unsigned f3109(unsigned x)
{
    unsigned y = x * 0x61805083u + 0xe2b61393u;
    y ^= y >> 13;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x782f4fd1u; else y ^= 0x21568bc9u;
    y -= x >> 2;
    y *= 0xb6e6f2cfu;
    return y ^ (y >> 16);
}
unsigned f3110(unsigned x)
{
    unsigned y = x * 0x984d48e9u + 0xb08eeb01u;
    y ^= y >> 14;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xbc3a8da7u; else y ^= 0xb07b13e7u;
    y -= x >> 7;
    y *= 0xb0220b95u;
    return y ^ (y >> 16);
}
unsigned f3111(unsigned x)
{
    unsigned y = x * 0x945bab7fu + 0xbabc98dfu;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0xd45b392du; else y ^= 0x9a4aeff5u;
    y -= x >> 1;
    y *= 0x5383018bu;
    return y ^ (y >> 16);
}
unsigned f3112(unsigned x)
{
    unsigned y = x * 0x92a981c5u + 0x394e28adu;
    y ^= y >> 8;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x997a37e3u; else y ^= 0x30dcd773u;
    y -= x >> 5;
    y *= 0xed9ef631u;
    return y ^ (y >> 16);
}
unsigned f3113(unsigned x)
{
    unsigned y = x * 0x08a6e13bu + 0x7489c1ebu;
    y ^= y >> 15;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x3e7f5b49u; else y ^= 0x4bb9fde1u;
    y -= x >> 5;
    y *= 0x6691d707u;
    return y ^ (y >> 16);
}
unsigned f3114(unsigned x)
{
    unsigned y = x * 0xd1344b61u + 0xae7b8819u;
    y ^= y >> 7;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x8a66c0dfu; else y ^= 0xc637f2bfu;
    y -= x >> 1;
    y *= 0xb082bd8du;
    return y ^ (y >> 16);
}
unsigned f3115(unsigned x)
{
    unsigned y = x * 0x28040db7u + 0x16ab7ab7u;
    y ^= y >> 7;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x46f13225u; else y ^= 0x9dd1818du;
    y -= x >> 7;
    y *= 0x07bb4f43u;
    return y ^ (y >> 16);
}
unsigned f3116(unsigned x)
{
    unsigned y = x * 0x71f6a1bdu + 0x7eb25545u;
    y ^= y >> 5;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xc047849bu; else y ^= 0x51f691cbu;
    y -= x >> 6;
    y *= 0x546a1da9u;
    return y ^ (y >> 16);
}
unsigned f3117(unsigned x)
{
    unsigned y = x * 0xe1ca0cf3u + 0x28256f43u;
    y ^= y >> 10;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x90a8f9c1u; else y ^= 0xfe8b06f9u;
    y -= x >> 4;
    y *= 0x5ae8063fu;
    return y ^ (y >> 16);
}
unsigned f3118(unsigned x)
{
    unsigned y = x * 0x7f3440d9u + 0x14119c31u;
    y ^= y >> 5;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x27fc9f17u; else y ^= 0xa00ca097u;
    y -= x >> 6;
    y *= 0x8a189285u;
    return y ^ (y >> 16);
}
unsigned f3119(unsigned x)
{
    unsigned y = x * 0x23407aefu + 0x29fd0b8fu;
    y ^= y >> 14;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x39ddae1du; else y ^= 0xf417da25u;
    y -= x >> 3;
    y *= 0x503d57fbu;
    return y ^ (y >> 16);
}
unsigned f3120(unsigned x)
{
    unsigned y = x * 0x4f87a4b5u + 0x482828ddu;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xad7aec53u; else y ^= 0xeac3cb23u;
    y -= x >> 3;
    y *= 0x9d545821u;
    return y ^ (y >> 16);
}
unsigned f3121(unsigned x)
{
    unsigned y = x * 0x8e9bb3abu + 0x48857b9bu;
    y ^= y >> 5;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x81610b39u; else y ^= 0x8d0d0711u;
    y -= x >> 7;
    y *= 0xced96077u;
    return y ^ (y >> 16);
}
unsigned f3122(unsigned x)
{
    unsigned y = x * 0xfabe0951u + 0x2da08749u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x8208084fu; else y ^= 0x0a477d6fu;
    y -= x >> 2;
    y *= 0x5b826a7du;
    return y ^ (y >> 16);
}
unsigned f3123(unsigned x)
{
    unsigned y = x * 0xccb8d327u + 0x706bab67u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x64bb8d15u; else y ^= 0x3a4f59bdu;
    y -= x >> 2;
    y *= 0x664efbb3u;
    return y ^ (y >> 16);
}
unsigned f3124(unsigned x)
{
    unsigned y = x * 0x1f736aadu + 0xbbad0375u;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x01364f0bu; else y ^= 0xbbf0e37bu;
    y -= x >> 7;
    y *= 0x97028599u;
    return y ^ (y >> 16);
}
unsigned f3125(unsigned x)
{
    unsigned y = x * 0x9599b563u + 0xb38246f3u;
    y ^= y >> 5;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xb3086fb1u; else y ^= 0xdebf5e29u;
    y -= x >> 1;
    y *= 0x62e1c5afu;
    return y ^ (y >> 16);
}
unsigned f3126(unsigned x)
{
    unsigned y = x * 0xf56e84c9u + 0xa733a961u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x90a0dc87u; else y ^= 0x2d52e947u;
    y -= x >> 5;
    y *= 0x034b2575u;
    return y ^ (y >> 16);
}
unsigned f3127(unsigned x)
{
    unsigned y = x * 0x4ba0f65fu + 0xa94dba3fu;
    y ^= y >> 15;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xd091af0du; else y ^= 0xa0a56055u;
    y -= x >> 4;
    y *= 0xe0821a6bu;
    return y ^ (y >> 16);
}
unsigned f3128(unsigned x)
{
    unsigned y = x * 0x68bcd3a5u + 0x75ba450du;
    y ^= y >> 10;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x96678cc3u; else y ^= 0xb7063ad3u;
    y -= x >> 6;
    y *= 0xe5c58611u;
    return y ^ (y >> 16);
}
unsigned f3129(unsigned x)
{
    unsigned y = x * 0xc58df21bu + 0x3750314bu;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x272c0729u; else y ^= 0xc8dd6c41u;
    y -= x >> 5;
    y *= 0x388915e7u;
    return y ^ (y >> 16);
}
unsigned f3130(unsigned x)
{
    unsigned y = x * 0xb98e9341u + 0x96126279u;
    y ^= y >> 14;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x626afbbfu; else y ^= 0x7335441fu;
    y -= x >> 1;
    y *= 0xd769a36du;
    return y ^ (y >> 16);
}
unsigned f3131(unsigned x)
{
    unsigned y = x * 0xa338c497u + 0xed159817u;
    y ^= y >> 4;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xff52f405u; else y ^= 0xbbc34dedu;
    y -= x >> 4;
    y *= 0xe6349423u;
    return y ^ (y >> 16);
}
unsigned f3132(unsigned x)
{
    unsigned y = x * 0xdcd2bf9du + 0x0ac54da5u;
    y ^= y >> 15;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xa648857bu; else y ^= 0x1be8312bu;
    y -= x >> 4;
    y *= 0x931a3989u;
    return y ^ (y >> 16);
}
unsigned f3133(unsigned x)
{
    unsigned y = x * 0x490e49d3u + 0xdfff9aa3u;
    y ^= y >> 9;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x3e04b1a1u; else y ^= 0xd7de9159u;
    y -= x >> 5;
    y *= 0xbde3311fu;
    return y ^ (y >> 16);
}
unsigned f3134(unsigned x)
{
    unsigned y = x * 0x999314b9u + 0xf2401291u;
    y ^= y >> 5;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xd81645f7u; else y ^= 0x5d10edf7u;
    y -= x >> 2;
    y *= 0x8cc0c465u;
    return y ^ (y >> 16);
}
unsigned f3135(unsigned x)
{
    unsigned y = x * 0x5e4c1dcfu + 0xb2d1a4efu;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x435e3bfdu; else y ^= 0xc64e8285u;
    y -= x >> 1;
    y *= 0x131048dbu;
    return y ^ (y >> 16);
}
unsigned f3136(unsigned x)
{
    unsigned y = x * 0x1f100e95u + 0xf8bf7d3du;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x9bdf1933u; else y ^= 0x86572683u;
    y -= x >> 5;
    y *= 0xcd298001u;
    return y ^ (y >> 16);
}
unsigned f3137(unsigned x)
{
    unsigned y = x * 0x69fc9c8bu + 0x34fce2fbu;
    y ^= y >> 11;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xe5f74f19u; else y ^= 0x88f62d71u;
    y -= x >> 1;
    y *= 0x290ff757u;
    return y ^ (y >> 16);
}
unsigned f3138(unsigned x)
{
    unsigned y = x * 0x8f9ce931u + 0x7ffc19a9u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x0fde9b2fu; else y ^= 0x48a446cfu;
    y -= x >> 2;
    y *= 0x4e9f685du;
    return y ^ (y >> 16);
}
unsigned f3139(unsigned x)
{
    unsigned y = x * 0xeab2e207u + 0xc5ac40c7u;
    y ^= y >> 4;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x46fe66f5u; else y ^= 0x52685e1du;
    y -= x >> 2;
    y *= 0x0a8b1893u;
    return y ^ (y >> 16);
}
unsigned f3140(unsigned x)
{
    unsigned y = x * 0xbc3ba08du + 0x089633d5u;
    y ^= y >> 10;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x977d27ebu; else y ^= 0xeb6f7adbu;
    y -= x >> 7;
    y *= 0xd6483979u;
    return y ^ (y >> 16);
}
unsigned f3141(unsigned x)
{
    unsigned y = x * 0x0506ca43u + 0x66906a53u;
    y ^= y >> 15;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xfb14bf91u; else y ^= 0xf393a089u;
    y -= x >> 6;
    y *= 0xa3bb488fu;
    return y ^ (y >> 16);
}
unsigned f3142(unsigned x)
{
    unsigned y = x * 0x0cf8f0a9u + 0x2941d7c1u;
    y ^= y >> 13;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x810bdb67u; else y ^= 0x25c9aea7u;
    y -= x >> 7;
    y *= 0x06406f55u;
    return y ^ (y >> 16);
}
unsigned f3143(unsigned x)
{
    unsigned y = x * 0xa4d0f13fu + 0x2a6bcb9fu;
    y ^= y >> 15;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xc3ea54edu; else y ^= 0x6b2e40b5u;
    y -= x >> 4;
    y *= 0xbb66e34bu;
    return y ^ (y >> 16);
}
unsigned f3144(unsigned x)
{
    unsigned y = x * 0x52085585u + 0x1fb2d16du;
    y ^= y >> 4;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0xa24091a3u; else y ^= 0x87298e33u;
    y -= x >> 6;
    y *= 0x247745f1u;
    return y ^ (y >> 16);
}
unsigned f3145(unsigned x)
{
    unsigned y = x * 0xad26b2fbu + 0x6b5e90abu;
    y ^= y >> 12;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xd699e309u; else y ^= 0xe2e24aa1u;
    y -= x >> 4;
    y *= 0x269d04c7u;
    return y ^ (y >> 16);
}
unsigned f3146(unsigned x)
{
    unsigned y = x * 0xf9a00b21u + 0xc748acd9u;
    y ^= y >> 3;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xc771e69fu; else y ^= 0x1bf7857fu;
    y -= x >> 5;
    y *= 0xd24ab94du;
    return y ^ (y >> 16);
}
unsigned f3147(unsigned x)
{
    unsigned y = x * 0x93162b77u + 0xf4f2a577u;
    y ^= y >> 4;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x6ac4e5e5u; else y ^= 0x26398a4du;
    y -= x >> 5;
    y *= 0x53318903u;
    return y ^ (y >> 16);
}
unsigned f3148(unsigned x)
{
    unsigned y = x * 0xe6950d7du + 0x817ab605u;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x9193365bu; else y ^= 0xb9d9c08bu;
    y -= x >> 7;
    y *= 0xb0e38569u;
    return y ^ (y >> 16);
}
unsigned f3149(unsigned x)
{
    unsigned y = x * 0x7f2236b3u + 0x0de7b603u;
    y ^= y >> 4;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0x0e6f9981u; else y ^= 0x5f498bb9u;
    y -= x >> 1;
    y *= 0x04f90bffu;
    return y ^ (y >> 16);
}
unsigned f3150(unsigned x)
{
    unsigned y = x * 0xe3b71899u + 0x5c03f8f1u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x1ef09cd7u; else y ^= 0x1fc02b57u;
    y -= x >> 2;
    y *= 0xae512645u;
    return y ^ (y >> 16);
}
unsigned f3151(unsigned x)
{
    unsigned y = x * 0xd17e70afu + 0x0dbf2e4fu;
    y ^= y >> 4;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0xfa9cf9ddu; else y ^= 0xa51f9ae5u;
    y -= x >> 4;
    y *= 0xe1c4e9bbu;
    return y ^ (y >> 16);
}
unsigned f3152(unsigned x)
{
    unsigned y = x * 0x6feca875u + 0x80cf419du;
    y ^= y >> 14;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x9aaaf613u; else y ^= 0xd5b071e3u;
    y -= x >> 5;
    y *= 0x7765d7e1u;
    return y ^ (y >> 16);
}
unsigned f3153(unsigned x)
{
    unsigned y = x * 0xa50b356bu + 0xea083a5bu;
    y ^= y >> 15;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x64aac2f9u; else y ^= 0xa7ecc3d1u;
    y -= x >> 5;
    y *= 0x281f3e37u;
    return y ^ (y >> 16);
}
unsigned f3154(unsigned x)
{
    unsigned y = x * 0x5f0ef911u + 0xbba31c09u;
    y ^= y >> 3;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x8ef3de0fu; else y ^= 0x7852002fu;
    y -= x >> 3;
    y *= 0x4a52963du;
    return y ^ (y >> 16);
}
unsigned f3155(unsigned x)
{
    unsigned y = x * 0xad11a0e7u + 0xe76bc627u;
    y ^= y >> 5;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x886d70d5u; else y ^= 0x86f1d27du;
    y -= x >> 3;
    y *= 0xacc6e573u;
    return y ^ (y >> 16);
}
unsigned f3156(unsigned x)
{
    unsigned y = x * 0x8b86066du + 0xa18dd435u;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x9609b0cbu; else y ^= 0xdc3a023bu;
    y -= x >> 1;
    y *= 0x26031d59u;
    return y ^ (y >> 16);
}
unsigned f3157(unsigned x)
{
    unsigned y = x * 0x89bf8f23u + 0x5a787db3u;
    y ^= y >> 5;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0xe70c3f71u; else y ^= 0x9c2b52e9u;
    y -= x >> 3;
    y *= 0xfaeb7b6fu;
    return y ^ (y >> 16);
}
unsigned f3158(unsigned x)
{
    unsigned y = x * 0x94a48c89u + 0xa6117621u;
    y ^= y >> 12;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xc5f38a47u; else y ^= 0x34f76407u;
    y -= x >> 3;
    y *= 0x1239e935u;
    return y ^ (y >> 16);
}
unsigned f3159(unsigned x)
{
    unsigned y = x * 0x6f639c1fu + 0x242eccffu;
    y ^= y >> 5;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xf69d2acdu; else y ^= 0xc9bd9115u;
    y -= x >> 3;
    y *= 0x33295c2bu;
    return y ^ (y >> 16);
}
unsigned f3160(unsigned x)
{
    unsigned y = x * 0x65c40765u + 0x2a0fcdcdu;
    y ^= y >> 14;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xf2fd4683u; else y ^= 0x2bded193u;
    y -= x >> 3;
    y *= 0xfc6c35d1u;
    return y ^ (y >> 16);
}
unsigned f3161(unsigned x)
{
    unsigned y = x * 0xbc6923dbu + 0x564ce00bu;
    y ^= y >> 14;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x3e80eee9u; else y ^= 0x95209901u;
    y -= x >> 7;
    y *= 0x0545a3a7u;
    return y ^ (y >> 16);
}
unsigned f3162(unsigned x)
{
    unsigned y = x * 0x0220b301u + 0x50766739u;
    y ^= y >> 14;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xa4f3817fu; else y ^= 0x9296b6dfu;
    y -= x >> 3;
    y *= 0x655dff2du;
    return y ^ (y >> 16);
}
unsigned f3163(unsigned x)
{
    unsigned y = x * 0xda144257u + 0x2b5aa2d7u;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x9c7f07c5u; else y ^= 0x1c0c36adu;
    y -= x >> 1;
    y *= 0xe0aa2de3u;
    return y ^ (y >> 16);
}
unsigned f3164(unsigned x)
{
    unsigned y = x * 0xd1758b5du + 0x24aa8e65u;
    y ^= y >> 15;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x5b1f973bu; else y ^= 0x1d633febu;
    y -= x >> 5;
    y *= 0xdb7e0149u;
    return y ^ (y >> 16);
}
unsigned f3165(unsigned x)
{
    unsigned y = x * 0x83fdd393u + 0x3e75c163u;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x2ea1b161u; else y ^= 0xaf23f619u;
    y -= x >> 4;
    y *= 0x37a196dfu;
    return y ^ (y >> 16);
}
unsigned f3166(unsigned x)
{
    unsigned y = x * 0x69584c79u + 0x5eb54f51u;
    y ^= y >> 11;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x7b03a3b7u; else y ^= 0x513258b7u;
    y -= x >> 1;
    y *= 0xfe01b825u;
    return y ^ (y >> 16);
}
unsigned f3167(unsigned x)
{
    unsigned y = x * 0x524f738fu + 0xaedda7afu;
    y ^= y >> 9;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x1dd1e7bdu; else y ^= 0x9e632345u;
    y -= x >> 1;
    y *= 0x71533a9bu;
    return y ^ (y >> 16);
}
unsigned f3168(unsigned x)
{
    unsigned y = x * 0x8f557255u + 0xd12f75fdu;
    y ^= y >> 14;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x05d682f3u; else y ^= 0x9167ad43u;
    y -= x >> 4;
    y *= 0x84c15fc1u;
    return y ^ (y >> 16);
}
unsigned f3169(unsigned x)
{
    unsigned y = x * 0x22bf7e4bu + 0x9b3f81bbu;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x453366d9u; else y ^= 0x8348ca31u;
    y -= x >> 3;
    y *= 0xe67f3517u;
    return y ^ (y >> 16);
}
unsigned f3170(unsigned x)
{
    unsigned y = x * 0xefcc38f1u + 0x4ced8e69u;
    y ^= y >> 7;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xf0bfd0efu; else y ^= 0xf968a98fu;
    y -= x >> 6;
    y *= 0x88d3f41du;
    return y ^ (y >> 16);
}
unsigned f3171(unsigned x)
{
    unsigned y = x * 0xbc4d0fc7u + 0x20c23b87u;
    y ^= y >> 11;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x7240aab5u; else y ^= 0x14c3b6ddu;
    y -= x >> 1;
    y *= 0x04fa6253u;
    return y ^ (y >> 16);
}
unsigned f3172(unsigned x)
{
    unsigned y = x * 0xc58a9c4du + 0x866be495u;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xbbd3e9abu; else y ^= 0x6de8799bu;
    y -= x >> 7;
    y *= 0x09eb3139u;
    return y ^ (y >> 16);
}
unsigned f3173(unsigned x)
{
    unsigned y = x * 0xc9bc0403u + 0xc9d28113u;
    y ^= y >> 10;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xb9a6ef51u; else y ^= 0x50de7549u;
    y -= x >> 4;
    y *= 0x75ea5e4fu;
    return y ^ (y >> 16);
}
unsigned f3174(unsigned x)
{
    unsigned y = x * 0x6e295869u + 0x48fa8481u;
    y ^= y >> 9;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xa3cfe927u; else y ^= 0x11f40967u;
    y -= x >> 6;
    y *= 0x6c6f9315u;
    return y ^ (y >> 16);
}
unsigned f3175(unsigned x)
{
    unsigned y = x * 0x06d0f6ffu + 0x18aebe5fu;
    y ^= y >> 4;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x1ce230adu; else y ^= 0x882b5175u;
    y -= x >> 7;
    y *= 0xe2c1850bu;
    return y ^ (y >> 16);
}
unsigned f3176(unsigned x)
{
    unsigned y = x * 0xa727e945u + 0x03a93a2du;
    y ^= y >> 11;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x8a95ab63u; else y ^= 0x0bbe04f3u;
    y -= x >> 4;
    y *= 0x6c5c55b1u;
    return y ^ (y >> 16);
}
unsigned f3177(unsigned x)
{
    unsigned y = x * 0x3c4d44bbu + 0x99b31f6bu;
    y ^= y >> 10;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x7c992ac9u; else y ^= 0x96f05761u;
    y -= x >> 4;
    y *= 0xb4faf287u;
    return y ^ (y >> 16);
}
unsigned f3178(unsigned x)
{
    unsigned y = x * 0xefc88ae1u + 0x7bf39199u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x7267cc5fu; else y ^= 0x452ad83fu;
    y -= x >> 2;
    y *= 0xc0db750du;
    return y ^ (y >> 16);
}
unsigned f3179(unsigned x)
{
    unsigned y = x * 0x66ab0937u + 0xa9659037u;
    y ^= y >> 9;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x93b959a5u; else y ^= 0x5813530du;
    y -= x >> 3;
    y *= 0xec9682c3u;
    return y ^ (y >> 16);
}
unsigned f3180(unsigned x)
{
    unsigned y = x * 0x4bac393du + 0x322cd6c5u;
    y ^= y >> 7;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x27e5a81bu; else y ^= 0x941caf4bu;
    y -= x >> 2;
    y *= 0x6ca1ad29u;
    return y ^ (y >> 16);
}
unsigned f3181(unsigned x)
{
    unsigned y = x * 0x23992073u + 0xda41bcc3u;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x7752f941u; else y ^= 0x1dc5d079u;
    y -= x >> 7;
    y *= 0xe954d1bfu;
    return y ^ (y >> 16);
}
unsigned f3182(unsigned x)
{
    unsigned y = x * 0x622eb059u + 0xc3ac15b1u;
    y ^= y >> 10;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x76c75a97u; else y ^= 0x767f7617u;
    y -= x >> 6;
    y *= 0x770a7a05u;
    return y ^ (y >> 16);
}
unsigned f3183(unsigned x)
{
    unsigned y = x * 0x4237266fu + 0xa645110fu;
    y ^= y >> 14;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xd735059du; else y ^= 0xbbf11ba5u;
    y -= x >> 5;
    y *= 0xc2b33b7bu;
    return y ^ (y >> 16);
}
unsigned f3184(unsigned x)
{
    unsigned y = x * 0xb6826c35u + 0x56b81a5du;
    y ^= y >> 5;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x0559bfd3u; else y ^= 0x4e14d8a3u;
    y -= x >> 4;
    y *= 0x89f417a1u;
    return y ^ (y >> 16);
}
unsigned f3185(unsigned x)
{
    unsigned y = x * 0x1211772bu + 0xd83ab91bu;
    y ^= y >> 5;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0xfb493ab9u; else y ^= 0x70624091u;
    y -= x >> 4;
    y *= 0x8aa7dbf7u;
    return y ^ (y >> 16);
}
unsigned f3186(unsigned x)
{
    unsigned y = x * 0x748ca8d1u + 0xdc3370c9u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xb2ba73cfu; else y ^= 0xc80042efu;
    y -= x >> 2;
    y *= 0xb05b81fdu;
    return y ^ (y >> 16);
}
unsigned f3187(unsigned x)
{
    unsigned y = x * 0xccdd2ea7u + 0xd8c7a0e7u;
    y ^= y >> 7;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x39b01495u; else y ^= 0xb4b60b3du;
    y -= x >> 7;
    y *= 0x971d8f33u;
    return y ^ (y >> 16);
}
unsigned f3188(unsigned x)
{
    unsigned y = x * 0x0e81622du + 0xb30864f5u;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x13d3d28bu; else y ^= 0xdc12e0fbu;
    y -= x >> 5;
    y *= 0x31b87519u;
    return y ^ (y >> 16);
}
unsigned f3189(unsigned x)
{
    unsigned y = x * 0x36f428e3u + 0xcb367473u;
    y ^= y >> 5;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x619ccf31u; else y ^= 0xc60507a9u;
    y -= x >> 6;
    y *= 0xae2ff12fu;
    return y ^ (y >> 16);
}
unsigned f3190(unsigned x)
{
    unsigned y = x * 0xa73f5449u + 0xf95502e1u;
    y ^= y >> 6;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x6b18f807u; else y ^= 0x8fd79ec7u;
    y -= x >> 4;
    y *= 0x46196cf5u;
    return y ^ (y >> 16);
}
unsigned f3191(unsigned x)
{
    unsigned y = x * 0x529101dfu + 0x26039fbfu;
    y ^= y >> 9;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x56f1668du; else y ^= 0x6e4f81d5u;
    y -= x >> 1;
    y *= 0xb1275debu;
    return y ^ (y >> 16);
}
unsigned f3192(unsigned x)
{
    unsigned y = x * 0x056bfb25u + 0x9757168du;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x3701c043u; else y ^= 0x695f2853u;
    y -= x >> 3;
    y *= 0x1effa591u;
    return y ^ (y >> 16);
}
unsigned f3193(unsigned x)
{
    unsigned y = x * 0xc1cb159bu + 0x33294ecbu;
    y ^= y >> 5;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xda9a96a9u; else y ^= 0x5ba985c1u;
    y -= x >> 1;
    y *= 0x2234f167u;
    return y ^ (y >> 16);
}
unsigned f3194(unsigned x)
{
    unsigned y = x * 0x8b4f92c1u + 0xd0182bf9u;
    y ^= y >> 14;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x3346c73fu; else y ^= 0x3dcbe99fu;
    y -= x >> 2;
    y *= 0x80fb1aedu;
    return y ^ (y >> 16);
}
unsigned f3195(unsigned x)
{
    unsigned y = x * 0x33528017u + 0xa42b6d97u;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x3babdb85u; else y ^= 0x1126df6du;
    y -= x >> 1;
    y *= 0xa0ee87a3u;
    return y ^ (y >> 16);
}
unsigned f3196(unsigned x)
{
    unsigned y = x * 0x6f71171du + 0xe3d98f25u;
    y ^= y >> 7;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x68dd68fbu; else y ^= 0xc79e0eabu;
    y -= x >> 1;
    y *= 0xea068909u;
    return y ^ (y >> 16);
}
unsigned f3197(unsigned x)
{
    unsigned y = x * 0xf5ec1d53u + 0x25e3a823u;
    y ^= y >> 11;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x6d3b7121u; else y ^= 0x3d871ad9u;
    y -= x >> 2;
    y *= 0x398abc9fu;
    return y ^ (y >> 16);
}
unsigned f3198(unsigned x)
{
    unsigned y = x * 0x31f24439u + 0x10404c11u;
    y ^= y >> 4;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0xa8b3c177u; else y ^= 0x30bf8377u;
    y -= x >> 2;
    y *= 0x00a36be5u;
    return y ^ (y >> 16);
}
unsigned f3199(unsigned x)
{
    unsigned y = x * 0x8ead894fu + 0xa00d6a6fu;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xbcfe537du; else y ^= 0x03a18405u;
    y -= x >> 1;
    y *= 0x22dcec5bu;
    return y ^ (y >> 16);
}
unsigned f3200(unsigned x)
{
    unsigned y = x * 0x0aab9615u + 0xfa412ebdu;
    y ^= y >> 6;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x8d2cacb3u; else y ^= 0x7c4ff403u;
    y -= x >> 2;
    y *= 0xc7b5ff81u;
    return y ^ (y >> 16);
}
unsigned f3201(unsigned x)
{
    unsigned y = x * 0xedf9200bu + 0x8c91e07bu;
    y ^= y >> 7;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x26a43e99u; else y ^= 0x809126f1u;
    y -= x >> 5;
    y *= 0x471132d7u;
    return y ^ (y >> 16);
}
unsigned f3202(unsigned x)
{
    unsigned y = x * 0xcc0848b1u + 0x4dccc329u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0xde5bc6afu; else y ^= 0x7c30cc4fu;
    y -= x >> 7;
    y *= 0xd3213fddu;
    return y ^ (y >> 16);
}
unsigned f3203(unsigned x)
{
    unsigned y = x * 0x9f39fd87u + 0x9293f647u;
    y ^= y >> 15;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xfff3ae75u; else y ^= 0x9ba0cf9du;
    y -= x >> 2;
    y *= 0xb3286c13u;
    return y ^ (y >> 16);
}
unsigned f3204(unsigned x)
{
    unsigned y = x * 0x76a2580du + 0x1f3b5555u;
    y ^= y >> 15;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xf5016b6bu; else y ^= 0xbe51385bu;
    y -= x >> 7;
    y *= 0x7922e8f9u;
    return y ^ (y >> 16);
}
unsigned f3205(unsigned x)
{
    unsigned y = x * 0x0f5ffdc3u + 0x513c57d3u;
    y ^= y >> 11;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x79a5df11u; else y ^= 0xebf70a09u;
    y -= x >> 5;
    y *= 0xc934340fu;
    return y ^ (y >> 16);
}
unsigned f3206(unsigned x)
{
    unsigned y = x * 0x799e8029u + 0x5a78f141u;
    y ^= y >> 12;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x7846b6e7u; else y ^= 0x9dba2427u;
    y -= x >> 6;
    y *= 0xbc6f76d5u;
    return y ^ (y >> 16);
}
unsigned f3207(unsigned x)
{
    unsigned y = x * 0xc61bbcbfu + 0x0645711fu;
    y ^= y >> 6;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x3102cc6du; else y ^= 0x40022235u;
    y -= x >> 4;
    y *= 0xd152e6cbu;
    return y ^ (y >> 16);
}
unsigned f3208(unsigned x)
{
    unsigned y = x * 0x5bc83d05u + 0x4bf162edu;
    y ^= y >> 4;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x92398523u; else y ^= 0x635a3bb3u;
    y -= x >> 3;
    y *= 0x6b0e2571u;
    return y ^ (y >> 16);
}
unsigned f3209(unsigned x)
{
    unsigned y = x * 0x2dda967bu + 0x7c476e2bu;
    y ^= y >> 10;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xce3d3289u; else y ^= 0x12a42421u;
    y -= x >> 7;
    y *= 0x456ba047u;
    return y ^ (y >> 16);
}
unsigned f3210(unsigned x)
{
    unsigned y = x * 0x496dcaa1u + 0x0f3c3659u;
    y ^= y >> 7;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x7708721fu; else y ^= 0x2291eaffu;
    y -= x >> 3;
    y *= 0xadf4f0cdu;
    return y ^ (y >> 16);
}
unsigned f3211(unsigned x)
{
    unsigned y = x * 0x4682a6f7u + 0x6cc43af7u;
    y ^= y >> 4;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x6b8e8d65u; else y ^= 0xfa1edbcdu;
    y -= x >> 6;
    y *= 0xf3aa3c83u;
    return y ^ (y >> 16);
}
unsigned f3212(unsigned x)
{
    unsigned y = x * 0xc2fc24fdu + 0x6f88b785u;
    y ^= y >> 15;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xdafed9dbu; else y ^= 0xbd7f5e0bu;
    y -= x >> 2;
    y *= 0x056494e9u;
    return y ^ (y >> 16);
}
unsigned f3213(unsigned x)
{
    unsigned y = x * 0x5eeeca33u + 0x41f38383u;
    y ^= y >> 5;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x41131901u; else y ^= 0xdcbfd539u;
    y -= x >> 1;
    y *= 0xd3bb577fu;
    return y ^ (y >> 16);
}
unsigned f3214(unsigned x)
{
    unsigned y = x * 0x685b0819u + 0x85c9f271u;
    y ^= y >> 15;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xb340d857u; else y ^= 0x3d0a80d7u;
    y -= x >> 3;
    y *= 0x6e048dc5u;
    return y ^ (y >> 16);
}
unsigned f3215(unsigned x)
{
    unsigned y = x * 0xb12a9c2fu + 0xe44eb3cfu;
    y ^= y >> 8;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0xd165d15du; else y ^= 0x774c5c65u;
    y -= x >> 7;
    y *= 0x2ac84d3bu;
    return y ^ (y >> 16);
}
unsigned f3216(unsigned x)
{
    unsigned y = x * 0x9d08eff5u + 0x20a2b31du;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x5d474993u; else y ^= 0x68b0ff63u;
    y -= x >> 5;
    y *= 0x2abf1761u;
    return y ^ (y >> 16);
}
unsigned f3217(unsigned x)
{
    unsigned y = x * 0x7d6e78ebu + 0xffdcf7dbu;
    y ^= y >> 14;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x92fc7279u; else y ^= 0x812d7d51u;
    y -= x >> 6;
    y *= 0x5a3339b7u;
    return y ^ (y >> 16);
}
unsigned f3218(unsigned x)
{
    unsigned y = x * 0x80f71891u + 0xc2118589u;
    y ^= y >> 14;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x091bc98fu; else y ^= 0x4a1245afu;
    y -= x >> 6;
    y *= 0x6f5d2dbdu;
    return y ^ (y >> 16);
}
unsigned f3219(unsigned x)
{
    unsigned y = x * 0xffdb7c67u + 0xed3f3ba7u;
    y ^= y >> 13;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xd2437855u; else y ^= 0x7a5c03fdu;
    y -= x >> 5;
    y *= 0x7512f8f3u;
    return y ^ (y >> 16);
}
unsigned f3220(unsigned x)
{
    unsigned y = x * 0x7a257dedu + 0xbedcb5b5u;
    y ^= y >> 11;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x0254b44bu; else y ^= 0x083b7fbbu;
    y -= x >> 3;
    y *= 0xe7e28cd9u;
    return y ^ (y >> 16);
}
unsigned f3221(unsigned x)
{
    unsigned y = x * 0x5cf782a3u + 0x2a7c2b33u;
    y ^= y >> 7;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x487a1ef1u; else y ^= 0xef0c7c69u;
    y -= x >> 3;
    y *= 0x786f26efu;
    return y ^ (y >> 16);
}
unsigned f3222(unsigned x)
{
    unsigned y = x * 0x4afedc09u + 0xcbbe4fa1u;
    y ^= y >> 12;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x33d125c7u; else y ^= 0x46b39987u;
    y -= x >> 4;
    y *= 0xd8a9b0b5u;
    return y ^ (y >> 16);
}
unsigned f3223(unsigned x)
{
    unsigned y = x * 0x60e9279fu + 0x0f8c327fu;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xa34e624du; else y ^= 0xbd1b3295u;
    y -= x >> 4;
    y *= 0xc23c1fabu;
    return y ^ (y >> 16);
}
unsigned f3224(unsigned x)
{
    unsigned y = x * 0x7174aee5u + 0x04501f4du;
    y ^= y >> 12;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x0234fa03u; else y ^= 0xf4473f13u;
    y -= x >> 2;
    y *= 0x533fd551u;
    return y ^ (y >> 16);
}
unsigned f3225(unsigned x)
{
    unsigned y = x * 0xad73c75bu + 0x2aa57d8bu;
    y ^= y >> 4;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xf938fe69u; else y ^= 0xa7383281u;
    y -= x >> 1;
    y *= 0x2316ff27u;
    return y ^ (y >> 16);
}
unsigned f3226(unsigned x)
{
    unsigned y = x * 0x4adb3281u + 0x37b7b0b9u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x5924ccffu; else y ^= 0x3594dc5fu;
    y -= x >> 6;
    y *= 0xbc00f6adu;
    return y ^ (y >> 16);
}
unsigned f3227(unsigned x)
{
    unsigned y = x * 0xb2b37dd7u + 0x7047f857u;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0xe6996f45u; else y ^= 0x41d3482du;
    y -= x >> 4;
    y *= 0xa6c1a163u;
    return y ^ (y >> 16);
}
unsigned f3228(unsigned x)
{
    unsigned y = x * 0x388562ddu + 0x07124fe5u;
    y ^= y >> 7;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x8741fabbu; else y ^= 0xd7589d6bu;
    y -= x >> 6;
    y *= 0x9c73d0c9u;
    return y ^ (y >> 16);
}
unsigned f3229(unsigned x)
{
    unsigned y = x * 0x8e992713u + 0x2b094ee3u;
    y ^= y >> 10;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xcf91f0e1u; else y ^= 0x05c7ff99u;
    y -= x >> 2;
    y *= 0xef5ea25fu;
    return y ^ (y >> 16);
}
unsigned f3230(unsigned x)
{
    unsigned y = x * 0xc120fbf9u + 0x21a108d1u;
    y ^= y >> 11;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x44e69f37u; else y ^= 0x74786e37u;
    y -= x >> 1;
    y *= 0x7e65dfa5u;
    return y ^ (y >> 16);
}
unsigned f3231(unsigned x)
{
    unsigned y = x * 0xaf265f0fu + 0x5720ed2fu;
    y ^= y >> 11;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x82a37f3du; else y ^= 0x14c9a4c5u;
    y -= x >> 1;
    y *= 0xbf6d5e1bu;
    return y ^ (y >> 16);
}
unsigned f3232(unsigned x)
{
    unsigned y = x * 0x6ad279d5u + 0xaab4a77du;
    y ^= y >> 13;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x01a19673u; else y ^= 0x3bcffac3u;
    y -= x >> 2;
    y *= 0x4bc75f41u;
    return y ^ (y >> 16);
}
unsigned f3233(unsigned x)
{
    unsigned y = x * 0xd36981cbu + 0xd5b3ff3bu;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x3809d659u; else y ^= 0xfb8f43b1u;
    y -= x >> 7;
    y *= 0x0e85f097u;
    return y ^ (y >> 16);
}
unsigned f3234(unsigned x)
{
    unsigned y = x * 0xca111871u + 0x9559b7e9u;
    y ^= y >> 10;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x54727c6fu; else y ^= 0x01bcaf0fu;
    y -= x >> 4;
    y *= 0x6f474b9du;
    return y ^ (y >> 16);
}
unsigned f3235(unsigned x)
{
    unsigned y = x * 0xc739ab47u + 0xa3e17107u;
    y ^= y >> 8;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xa9d77235u; else y ^= 0x7dbfa85du;
    y -= x >> 5;
    y *= 0xc4d535d3u;
    return y ^ (y >> 16);
}
unsigned f3236(unsigned x)
{
    unsigned y = x * 0x0142d3cdu + 0x81c48615u;
    y ^= y >> 5;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x2ac5ad2bu; else y ^= 0x0969b71bu;
    y -= x >> 7;
    y *= 0xb1af60b9u;
    return y ^ (y >> 16);
}
unsigned f3237(unsigned x)
{
    unsigned y = x * 0xf5b2b783u + 0x018dee93u;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xc0d18ed1u; else y ^= 0x379d5ec9u;
    y -= x >> 1;
    y *= 0xf958c9cfu;
    return y ^ (y >> 16);
}
unsigned f3238(unsigned x)
{
    unsigned y = x * 0xad1867e9u + 0x687d1e01u;
    y ^= y >> 3;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x123044a7u; else y ^= 0xb1dbfee7u;
    y -= x >> 7;
    y *= 0x90001a95u;
    return y ^ (y >> 16);
}
unsigned f3239(unsigned x)
{
    unsigned y = x * 0xae71427fu + 0x33efe3dfu;
    y ^= y >> 14;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x120c282du; else y ^= 0xa172b2f5u;
    y -= x >> 6;
    y *= 0x4edb088bu;
    return y ^ (y >> 16);
}
unsigned f3240(unsigned x)
{
    unsigned y = x * 0xf9a950c5u + 0x1f4b4badu;
    y ^= y >> 6;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xb8ec1ee3u; else y ^= 0xf2be3273u;
    y -= x >> 6;
    y *= 0x864cb531u;
    return y ^ (y >> 16);
}
unsigned f3241(unsigned x)
{
    unsigned y = x * 0xb98ea83bu + 0x4fdb7cebu;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x2945fa49u; else y ^= 0xc0bdb0e1u;
    y -= x >> 7;
    y *= 0xcbaf0e07u;
    return y ^ (y >> 16);
}
unsigned f3242(unsigned x)
{
    unsigned y = x * 0x5c4fca61u + 0x83e29b19u;
    y ^= y >> 8;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x8113d7dfu; else y ^= 0x54ecbdbfu;
    y -= x >> 7;
    y *= 0x8b572c8du;
    return y ^ (y >> 16);
}
unsigned f3243(unsigned x)
{
    unsigned y = x * 0x965d04b7u + 0x37cea5b7u;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x5c048125u; else y ^= 0x931c248du;
    y -= x >> 5;
    y *= 0x482cb643u;
    return y ^ (y >> 16);
}
unsigned f3244(unsigned x)
{
    unsigned y = x * 0x2e44d0bdu + 0xd84e5845u;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xc29ecb9bu; else y ^= 0xd2c1cccbu;
    y -= x >> 1;
    y *= 0xb8ec3ca9u;
    return y ^ (y >> 16);
}
unsigned f3245(unsigned x)
{
    unsigned y = x * 0x80e333f3u + 0xb9bd0a43u;
    y ^= y >> 10;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xa16ff8c1u; else y ^= 0xfef799f9u;
    y -= x >> 3;
    y *= 0x4fec9d3fu;
    return y ^ (y >> 16);
}
unsigned f3246(unsigned x)
{
    unsigned y = x * 0x23fc1fd9u + 0x9d1d8f31u;
    y ^= y >> 15;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x181d1617u; else y ^= 0xcc214b97u;
    y -= x >> 7;
    y *= 0xdcff6185u;
    return y ^ (y >> 16);
}
unsigned f3247(unsigned x)
{
    unsigned y = x * 0x1a18d1efu + 0x789c168fu;
    y ^= y >> 12;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xaaef5d1du; else y ^= 0xd5f15d25u;
    y -= x >> 5;
    y *= 0x11c41efbu;
    return y ^ (y >> 16);
}
unsigned f3248(unsigned x)
{
    unsigned y = x * 0x5d4033b5u + 0xf54f0bddu;
    y ^= y >> 5;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xd2339353u; else y ^= 0xfa44e623u;
    y -= x >> 2;
    y *= 0x6f86d721u;
    return y ^ (y >> 16);
}
unsigned f3249(unsigned x)
{
    unsigned y = x * 0x4ee23aabu + 0x0daef69bu;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x39846a39u; else y ^= 0x350e7a11u;
    y -= x >> 3;
    y *= 0xba815777u;
    return y ^ (y >> 16);
}
unsigned f3250(unsigned x)
{
    unsigned y = x * 0x8a0e4851u + 0x5ffd5a49u;
    y ^= y >> 15;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x6dd7df4fu; else y ^= 0x0f48086fu;
    y -= x >> 4;
    y *= 0x2917997du;
    return y ^ (y >> 16);
}
unsigned f3251(unsigned x)
{
    unsigned y = x * 0xd9cc8a27u + 0x8d929667u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x6be79c15u; else y ^= 0x4ea3bcbdu;
    y -= x >> 7;
    y *= 0x566722b3u;
    return y ^ (y >> 16);
}
unsigned f3252(unsigned x)
{
    unsigned y = x * 0x603259adu + 0x53cac675u;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xa94c560bu; else y ^= 0x6d73de7bu;
    y -= x >> 3;
    y *= 0x36416499u;
    return y ^ (y >> 16);
}
unsigned f3253(unsigned x)
{
    unsigned y = x * 0x7b899c63u + 0x5d09a1f3u;
    y ^= y >> 10;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x81642eb1u; else y ^= 0x6a01b129u;
    y -= x >> 5;
    y *= 0x15691cafu;
    return y ^ (y >> 16);
}
unsigned f3254(unsigned x)
{
    unsigned y = x * 0x5da323c9u + 0x080d5c61u;
    y ^= y >> 14;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x93dc1387u; else y ^= 0x224b5447u;
    y -= x >> 4;
    y *= 0xc3aab475u;
    return y ^ (y >> 16);
}
unsigned f3255(unsigned x)
{
    unsigned y = x * 0xc62c0d5fu + 0x0188853fu;
    y ^= y >> 13;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x4d741e0du; else y ^= 0xa4e0a355u;
    y -= x >> 7;
    y *= 0x8e27a16bu;
    return y ^ (y >> 16);
}
unsigned f3256(unsigned x)
{
    unsigned y = x * 0x939e22a5u + 0x77bae80du;
    y ^= y >> 9;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xb456f3c3u; else y ^= 0x115715d3u;
    y -= x >> 1;
    y *= 0x5eecc511u;
    return y ^ (y >> 16);
}
unsigned f3257(unsigned x)
{
    unsigned y = x * 0x1723391bu + 0x59816c4bu;
    y ^= y >> 11;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x581c2629u; else y ^= 0xc28c9f41u;
    y -= x >> 6;
    y *= 0x5babcce7u;
    return y ^ (y >> 16);
}
unsigned f3258(unsigned x)
{
    unsigned y = x * 0xf6839241u + 0x6a14f579u;
    y ^= y >> 9;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x224d92bfu; else y ^= 0xfab18f1fu;
    y -= x >> 4;
    y *= 0x682f926du;
    return y ^ (y >> 16);
}
unsigned f3259(unsigned x)
{
    unsigned y = x * 0x1bf73b97u + 0x68704317u;
    y ^= y >> 14;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x6707c305u; else y ^= 0x14d170edu;
    y -= x >> 2;
    y *= 0x31e37b23u;
    return y ^ (y >> 16);
}
unsigned f3260(unsigned x)
{
    unsigned y = x * 0x6e726e9du + 0x0d14d0a5u;
    y ^= y >> 3;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x2e0d4c7bu; else y ^= 0xc952ec2bu;
    y -= x >> 7;
    y *= 0x9085d889u;
    return y ^ (y >> 16);
}
unsigned f3261(unsigned x)
{
    unsigned y = x * 0xfdc4f0d3u + 0xa2a6b5a3u;
    y ^= y >> 5;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0xeb6530a1u; else y ^= 0x4aa6a459u;
    y -= x >> 6;
    y *= 0x44dd481fu;
    return y ^ (y >> 16);
}
unsigned f3262(unsigned x)
{
    unsigned y = x * 0xa4a473b9u + 0x6d978591u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0xf35c3cf7u; else y ^= 0x551d18f7u;
    y -= x >> 4;
    y *= 0x21091365u;
    return y ^ (y >> 16);
}
unsigned f3263(unsigned x)
{
    unsigned y = x * 0x0f79f4cfu + 0x64d82fefu;
    y ^= y >> 13;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0x90816afdu; else y ^= 0xb09b8585u;
    y -= x >> 3;
    y *= 0x9ec48fdbu;
    return y ^ (y >> 16);
}
unsigned f3264(unsigned x)
{
    unsigned y = x * 0x498a1d95u + 0xd949e03du;
    y ^= y >> 10;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xf2f54033u; else y ^= 0x84a7c183u;
    y -= x >> 6;
    y *= 0x86b57f01u;
    return y ^ (y >> 16);
}
unsigned f3265(unsigned x)
{
    unsigned y = x * 0x9ad0a38bu + 0x0365ddfbu;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0xe7242e19u; else y ^= 0x2f032071u;
    y -= x >> 3;
    y *= 0xc09d6e57u;
    return y ^ (y >> 16);
}
unsigned f3266(unsigned x)
{
    unsigned y = x * 0x4fa6a831u + 0xf6546ca9u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x8ec3f22fu; else y ^= 0x7acc51cfu;
    y -= x >> 1;
    y *= 0x5f06175du;
    return y ^ (y >> 16);
}
unsigned f3267(unsigned x)
{
    unsigned y = x * 0x280c1907u + 0x9d6aabc7u;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0xe9abf5f5u; else y ^= 0x11e0411du;
    y -= x >> 1;
    y *= 0xa9c0bf93u;
    return y ^ (y >> 16);
}
unsigned f3268(unsigned x)
{
    unsigned y = x * 0x572c0f8du + 0x1cc776d5u;
    y ^= y >> 3;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x04e0aeebu; else y ^= 0x3bf1f5dbu;
    y -= x >> 1;
    y *= 0x01509879u;
    return y ^ (y >> 16);
}
unsigned f3269(unsigned x)
{
    unsigned y = x * 0x5c743143u + 0x9f874553u;
    y ^= y >> 3;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xd4e9fe91u; else y ^= 0x66917389u;
    y -= x >> 3;
    y *= 0x22181f8fu;
    return y ^ (y >> 16);
}
unsigned f3270(unsigned x)
{
    unsigned y = x * 0x46570fa9u + 0x3dc70ac1u;
    y ^= y >> 12;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x454c9267u; else y ^= 0xf71999a7u;
    y -= x >> 1;
    y *= 0x40e17e55u;
    return y ^ (y >> 16);
}
unsigned f3271(unsigned x)
{
    unsigned y = x * 0x4b91883fu + 0xa26e169fu;
    y ^= y >> 3;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x91be43edu; else y ^= 0x7b3d03b5u;
    y -= x >> 5;
    y *= 0xe319ea4bu;
    return y ^ (y >> 16);
}
unsigned f3272(unsigned x)
{
    unsigned y = x * 0xca8b2485u + 0x6476f46du;
    y ^= y >> 6;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xbe6d78a3u; else y ^= 0xdea9e933u;
    y -= x >> 2;
    y *= 0xe3d804f1u;
    return y ^ (y >> 16);
}
unsigned f3273(unsigned x)
{
    unsigned y = x * 0xd72979fbu + 0x112f4babu;
    y ^= y >> 13;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xab738209u; else y ^= 0xcbfcfda1u;
    y -= x >> 5;
    y *= 0xfb853bc7u;
    return y ^ (y >> 16);
}
unsigned f3274(unsigned x)
{
    unsigned y = x * 0x3e2e8a21u + 0x9ca6bfd9u;
    y ^= y >> 15;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xfc49fd9fu; else y ^= 0x3cfb507fu;
    y -= x >> 1;
    y *= 0x0ac2284du;
    return y ^ (y >> 16);
}
unsigned f3275(unsigned x)
{
    unsigned y = x * 0x79fa2277u + 0xc344d077u;
    y ^= y >> 11;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x8edb34e5u; else y ^= 0x69cb2d4du;
    y -= x >> 1;
    y *= 0x89ddf003u;
    return y ^ (y >> 16);
}
unsigned f3276(unsigned x)
{
    unsigned y = x * 0x2f463c7du + 0xcb3db905u;
    y ^= y >> 13;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xb6857d5bu; else y ^= 0x30a3fb8bu;
    y -= x >> 1;
    y *= 0x84f8a469u;
    return y ^ (y >> 16);
}
unsigned f3277(unsigned x)
{
    unsigned y = x * 0x99365db3u + 0x765e5103u;
    y ^= y >> 13;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x8e299881u; else y ^= 0xa72d1eb9u;
    y -= x >> 1;
    y *= 0xa9a8a2ffu;
    return y ^ (y >> 16);
}
unsigned f3278(unsigned x)
{
    unsigned y = x * 0x82d1f799u + 0xc466ebf1u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xa91c13d7u; else y ^= 0x3c83d657u;
    y -= x >> 5;
    y *= 0xcdbaf545u;
    return y ^ (y >> 16);
}
unsigned f3279(unsigned x)
{
    unsigned y = x * 0x38c1c7afu + 0xd3ed394fu;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xe591a8ddu; else y ^= 0x96a01de5u;
    y -= x >> 5;
    y *= 0x2f66b0bbu;
    return y ^ (y >> 16);
}
unsigned f3280(unsigned x)
{
    unsigned y = x * 0xf0e83775u + 0xab7d249du;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x53de9d13u; else y ^= 0x97908ce3u;
    y -= x >> 1;
    y *= 0x2e0b56e1u;
    return y ^ (y >> 16);
}
unsigned f3281(unsigned x)
{
    unsigned y = x * 0xae2cbc6bu + 0x6e70b55bu;
    y ^= y >> 5;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xbca121f9u; else y ^= 0xa6c536d1u;
    y -= x >> 6;
    y *= 0x8f523537u;
    return y ^ (y >> 16);
}
unsigned f3282(unsigned x)
{
    unsigned y = x * 0x55923811u + 0x68b6ef09u;
    y ^= y >> 3;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x7caeb50fu; else y ^= 0xe8618b2fu;
    y -= x >> 2;
    y *= 0x3f4ac53du;
    return y ^ (y >> 16);
}
unsigned f3283(unsigned x)
{
    unsigned y = x * 0xae7057e7u + 0xe281b127u;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0xe05c7fd5u; else y ^= 0x684d357du;
    y -= x >> 3;
    y *= 0x0ada0c73u;
    return y ^ (y >> 16);
}
unsigned f3284(unsigned x)
{
    unsigned y = x * 0x1267f56du + 0xc0929735u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x107ab7cbu; else y ^= 0xd87bfd3bu;
    y -= x >> 2;
    y *= 0xca94fc59u;
    return y ^ (y >> 16);
}
unsigned f3285(unsigned x)
{
    unsigned y = x * 0xd26a7623u + 0x079ed8b3u;
    y ^= y >> 14;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0xb21afe71u; else y ^= 0x49a4a5e9u;
    y -= x >> 6;
    y *= 0x00ddd26fu;
    return y ^ (y >> 16);
}
unsigned f3286(unsigned x)
{
    unsigned y = x * 0x7cec2b89u + 0x59022921u;
    y ^= y >> 14;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xbef9c147u; else y ^= 0xab5ecf07u;
    y -= x >> 5;
    y *= 0xc0dc7835u;
    return y ^ (y >> 16);
}
unsigned f3287(unsigned x)
{
    unsigned y = x * 0x6e19b31fu + 0xdcb897ffu;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x872299cdu; else y ^= 0xd45fd415u;
    y -= x >> 7;
    y *= 0xfca9e32bu;
    return y ^ (y >> 16);
}
unsigned f3288(unsigned x)
{
    unsigned y = x * 0x15a85665u + 0xb85770cdu;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x6d27ad83u; else y ^= 0xc54eac93u;
    y -= x >> 1;
    y *= 0xc7c674d1u;
    return y ^ (y >> 16);
}
unsigned f3289(unsigned x)
{
    unsigned y = x * 0x56996adbu + 0x9c7d1b0bu;
    y ^= y >> 11;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x75040de9u; else y ^= 0xb866cc01u;
    y -= x >> 7;
    y *= 0xdfb35aa7u;
    return y ^ (y >> 16);
}
unsigned f3290(unsigned x)
{
    unsigned y = x * 0x0408b201u + 0x09effa39u;
    y ^= y >> 4;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x5a81187fu; else y ^= 0xcde201dfu;
    y -= x >> 3;
    y *= 0x9746ee2du;
    return y ^ (y >> 16);
}
unsigned f3291(unsigned x)
{
    unsigned y = x * 0xf2ddb957u + 0x25644dd7u;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x46b6d6c5u; else y ^= 0xb0e159adu;
    y -= x >> 1;
    y *= 0x421414e3u;
    return y ^ (y >> 16);
}
unsigned f3292(unsigned x)
{
    unsigned y = x * 0x12f83a5du + 0x34a11165u;
    y ^= y >> 5;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x94ff5e3bu; else y ^= 0xda4cfaebu;
    y -= x >> 5;
    y *= 0x23fca049u;
    return y ^ (y >> 16);
}
unsigned f3293(unsigned x)
{
    unsigned y = x * 0xb32f7a93u + 0xa17bdc63u;
    y ^= y >> 8;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x16753061u; else y ^= 0x0ee30919u;
    y -= x >> 1;
    y *= 0xe5c6addfu;
    return y ^ (y >> 16);
}
unsigned f3294(unsigned x)
{
    unsigned y = x * 0x2a3cab79u + 0x8ee3c251u;
    y ^= y >> 4;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x17d49ab7u; else y ^= 0xcb6d83b7u;
    y -= x >> 1;
    y *= 0x524d0725u;
    return y ^ (y >> 16);
}
unsigned f3295(unsigned x)
{
    unsigned y = x * 0xcb684a8fu + 0x19f332afu;
    y ^= y >> 6;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xc85816bdu; else y ^= 0x75d72645u;
    y -= x >> 5;
    y *= 0xd8a2819bu;
    return y ^ (y >> 16);
}
unsigned f3296(unsigned x)
{
    unsigned y = x * 0x00928155u + 0x3cc0d8fdu;
    y ^= y >> 8;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xb0e7a9f3u; else y ^= 0xcb974843u;
    y -= x >> 4;
    y *= 0xae405ec1u;
    return y ^ (y >> 16);
}
unsigned f3297(unsigned x)
{
    unsigned y = x * 0xcbee854bu + 0x62677cbbu;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x61b345d9u; else y ^= 0x15acbd31u;
    y -= x >> 1;
    y *= 0xa117ac17u;
    return y ^ (y >> 16);
}
unsigned f3298(unsigned x)
{
    unsigned y = x * 0x8288f7f1u + 0x037ce169u;
    y ^= y >> 5;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x891027efu; else y ^= 0x981fb48fu;
    y -= x >> 5;
    y *= 0x641da31du;
    return y ^ (y >> 16);
}
unsigned f3299(unsigned x)
{
    unsigned y = x * 0x757146c7u + 0x87efa687u;
    y ^= y >> 15;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xf93139b5u; else y ^= 0x6ec299ddu;
    y -= x >> 4;
    y *= 0x91ab0953u;
    return y ^ (y >> 16);
}
unsigned f3300(unsigned x)
{
    unsigned y = x * 0x2a1e0b4du + 0x1f042795u;
    y ^= y >> 12;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xeb1270abu; else y ^= 0x02a9f49bu;
    y -= x >> 6;
    y *= 0x75c69039u;
    return y ^ (y >> 16);
}
unsigned f3301(unsigned x)
{
    unsigned y = x * 0xe3646b03u + 0xafe85c13u;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xbbaf2e51u; else y ^= 0x6b934849u;
    y -= x >> 4;
    y *= 0x1f32354fu;
    return y ^ (y >> 16);
}
unsigned f3302(unsigned x)
{
    unsigned y = x * 0x431a7769u + 0x6516b781u;
    y ^= y >> 9;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0xa55ba027u; else y ^= 0xd632f467u;
    y -= x >> 5;
    y *= 0xe8d3a215u;
    return y ^ (y >> 16);
}
unsigned f3303(unsigned x)
{
    unsigned y = x * 0xe93c8dffu + 0x1280095fu;
    y ^= y >> 11;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x41d91fadu; else y ^= 0x5c211475u;
    y -= x >> 7;
    y *= 0xd5cf8c0bu;
    return y ^ (y >> 16);
}
unsigned f3304(unsigned x)
{
    unsigned y = x * 0xd82db845u + 0xc2345d2du;
    y ^= y >> 8;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x227d9263u; else y ^= 0x0bdd5ff3u;
    y -= x >> 7;
    y *= 0x697014b1u;
    return y ^ (y >> 16);
}
unsigned f3305(unsigned x)
{
    unsigned y = x * 0x3e6b0bbbu + 0x7d02da6bu;
    y ^= y >> 15;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x3285c9c9u; else y ^= 0x1f220a61u;
    y -= x >> 4;
    y *= 0x48ae2987u;
    return y ^ (y >> 16);
}
unsigned f3306(unsigned x)
{
    unsigned y = x * 0xc4ca09e1u + 0xdc48a499u;
    y ^= y >> 6;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x146ae35fu; else y ^= 0xfb7da33fu;
    y -= x >> 7;
    y *= 0x9df5e40du;
    return y ^ (y >> 16);
}
unsigned f3307(unsigned x)
{
    unsigned y = x * 0xd51a0037u + 0x87e6bb37u;
    y ^= y >> 14;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0xedd2a8a5u; else y ^= 0x84ebf60du;
    y -= x >> 4;
    y *= 0x187de9c3u;
    return y ^ (y >> 16);
}
unsigned f3308(unsigned x)
{
    unsigned y = x * 0x27c0683du + 0x6716d9c5u;
    y ^= y >> 14;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x4e72ef1bu; else y ^= 0xf3e5ea4bu;
    y -= x >> 1;
    y *= 0x2749cc29u;
    return y ^ (y >> 16);
}
unsigned f3309(unsigned x)
{
    unsigned y = x * 0x77a84773u + 0x6c9757c3u;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xbcfff841u; else y ^= 0xb8206379u;
    y -= x >> 5;
    y *= 0xecaf68bfu;
    return y ^ (y >> 16);
}
unsigned f3310(unsigned x)
{
    unsigned y = x * 0x329c8f59u + 0x766608b1u;
    y ^= y >> 4;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x29fdd197u; else y ^= 0x66f22117u;
    y -= x >> 3;
    y *= 0x09f74905u;
    return y ^ (y >> 16);
}
unsigned f3311(unsigned x)
{
    unsigned y = x * 0x88e57d6fu + 0x27021c0fu;
    y ^= y >> 12;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xc30cb49du; else y ^= 0x38189ea5u;
    y -= x >> 7;
    y *= 0xfb70027bu;
    return y ^ (y >> 16);
}
unsigned f3312(unsigned x)
{
    unsigned y = x * 0x11c0fb35u + 0xd9ecfd5du;
    y ^= y >> 3;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x920866d3u; else y ^= 0x9553f3a3u;
    y -= x >> 1;
    y *= 0xfc0c96a1u;
    return y ^ (y >> 16);
}
unsigned f3313(unsigned x)
{
    unsigned y = x * 0x830dfe2bu + 0x4ee2341bu;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xaa1299b9u; else y ^= 0xb111b391u;
    y -= x >> 2;
    y *= 0x7c65d2f7u;
    return y ^ (y >> 16);
}
unsigned f3314(unsigned x)
{
    unsigned y = x * 0x6942e7d1u + 0x4efe43c9u;
    y ^= y >> 9;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x91604acfu; else y ^= 0x661ecdefu;
    y -= x >> 1;
    y *= 0xd3b6b0fdu;
    return y ^ (y >> 16);
}
unsigned f3315(unsigned x)
{
    unsigned y = x * 0x9186e5a7u + 0xd4cc8be7u;
    y ^= y >> 14;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xc9622395u; else y ^= 0xbe186e3du;
    y -= x >> 2;
    y *= 0x222bb633u;
    return y ^ (y >> 16);
}
unsigned f3316(unsigned x)
{
    unsigned y = x * 0xa286512du + 0x13f427f5u;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xff9fd98bu; else y ^= 0xd613dbfbu;
    y -= x >> 2;
    y *= 0x129d5419u;
    return y ^ (y >> 16);
}
unsigned f3317(unsigned x)
{
    unsigned y = x * 0x615a0fe3u + 0x8efbcf73u;
    y ^= y >> 11;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x405e8e31u; else y ^= 0x60b55aa9u;
    y -= x >> 5;
    y *= 0x768d482fu;
    return y ^ (y >> 16);
}
unsigned f3318(unsigned x)
{
    unsigned y = x * 0x0699f349u + 0x295cb5e1u;
    y ^= y >> 15;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xa8ea2f07u; else y ^= 0x2aae09c7u;
    y -= x >> 4;
    y *= 0x49fefbf5u;
    return y ^ (y >> 16);
}
unsigned f3319(unsigned x)
{
    unsigned y = x * 0x047218dfu + 0x41dc6abfu;
    y ^= y >> 12;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x4219d58du; else y ^= 0xba58c4d5u;
    y -= x >> 4;
    y *= 0xb582e4ebu;
    return y ^ (y >> 16);
}
unsigned f3320(unsigned x)
{
    unsigned y = x * 0x61534a25u + 0x4ce5b98du;
    y ^= y >> 12;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x0c672743u; else y ^= 0xd4ee0353u;
    y -= x >> 4;
    y *= 0xd38ce491u;
    return y ^ (y >> 16);
}
unsigned f3321(unsigned x)
{
    unsigned y = x * 0x83965c9bu + 0x905889cbu;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x8db0b5a9u; else y ^= 0x5386b8c1u;
    y -= x >> 2;
    y *= 0x82eda867u;
    return y ^ (y >> 16);
}
unsigned f3322(unsigned x)
{
    unsigned y = x * 0xa92a91c1u + 0x7a08bef9u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x8d7f5e3fu; else y ^= 0xafe6349fu;
    y -= x >> 1;
    y *= 0x1b0709edu;
    return y ^ (y >> 16);
}
unsigned f3323(unsigned x)
{
    unsigned y = x * 0x7b26f717u + 0xffe41897u;
    y ^= y >> 10;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xcf66aa85u; else y ^= 0xfcc3026du;
    y -= x >> 5;
    y *= 0x97136ea3u;
    return y ^ (y >> 16);
}
unsigned f3324(unsigned x)
{
    unsigned y = x * 0xe7d6c61du + 0x7c771225u;
    y ^= y >> 7;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xb3d82ffbu; else y ^= 0x0706c9abu;
    y -= x >> 7;
    y *= 0x74982809u;
    return y ^ (y >> 16);
}
unsigned f3325(unsigned x)
{
    unsigned y = x * 0xde98c453u + 0xfc48c323u;
    y ^= y >> 15;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x6681f021u; else y ^= 0x153d2dd9u;
    y -= x >> 2;
    y *= 0x3ddad39fu;
    return y ^ (y >> 16);
}
unsigned f3326(unsigned x)
{
    unsigned y = x * 0x5fa9a339u + 0xe045bf11u;
    y ^= y >> 7;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xd60fb877u; else y ^= 0x9029ae77u;
    y -= x >> 4;
    y *= 0x3bf1bae5u;
    return y ^ (y >> 16);
}
unsigned f3327(unsigned x)
{
    unsigned y = x * 0xbeb1604fu + 0x8731f56fu;
    y ^= y >> 8;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xcbe7827du; else y ^= 0xc33c8705u;
    y -= x >> 7;
    y *= 0x44c7335bu;
    return y ^ (y >> 16);
}
unsigned f3328(unsigned x)
{
    unsigned y = x * 0xa9aba515u + 0x4bd991bdu;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x4b38d3b3u; else y ^= 0x455e8f03u;
    y -= x >> 1;
    y *= 0xb827fe81u;
    return y ^ (y >> 16);
}
unsigned f3329(unsigned x)
{
    unsigned y = x * 0xae83270bu + 0xff78db7bu;
    y ^= y >> 5;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00080000u) y += 0x95771d99u; else y ^= 0x6a4c19f1u;
    y -= x >> 7;
    y *= 0xb3b4a9d7u;
    return y ^ (y >> 16);
}
unsigned f3330(unsigned x)
{
    unsigned y = x * 0x487807b1u + 0x0f931629u;
    y ^= y >> 8;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xff171dafu; else y ^= 0xca76d74fu;
    y -= x >> 5;
    y *= 0x004deeddu;
    return y ^ (y >> 16);
}
unsigned f3331(unsigned x)
{
    unsigned y = x * 0x23293487u + 0x2c306147u;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xd2273d75u; else y ^= 0x6b26b29du;
    y -= x >> 4;
    y *= 0x6c541313u;
    return y ^ (y >> 16);
}
unsigned f3332(unsigned x)
{
    unsigned y = x * 0xebd8c70du + 0x773a9855u;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x051af26bu; else y ^= 0xca51b35bu;
    y -= x >> 4;
    y *= 0xdcd147f9u;
    return y ^ (y >> 16);
}
unsigned f3333(unsigned x)
{
    unsigned y = x * 0xea4364c3u + 0x777132d3u;
    y ^= y >> 12;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x3ae11e11u; else y ^= 0xf962dd09u;
    y -= x >> 7;
    y *= 0x8c670b0fu;
    return y ^ (y >> 16);
}
unsigned f3334(unsigned x)
{
    unsigned y = x * 0x61229f29u + 0x292c2441u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x861d6de7u; else y ^= 0x77e80f27u;
    y -= x >> 5;
    y *= 0x619685d5u;
    return y ^ (y >> 16);
}
unsigned f3335(unsigned x)
{
    unsigned y = x * 0x933253bfu + 0x04e5bc1fu;
    y ^= y >> 12;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x741cbb6du; else y ^= 0x92dee535u;
    y -= x >> 2;
    y *= 0x2ebbedcbu;
    return y ^ (y >> 16);
}
unsigned f3336(unsigned x)
{
    unsigned y = x * 0xec510c05u + 0x9f4385edu;
    y ^= y >> 12;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x24dc6c23u; else y ^= 0x1f1896b3u;
    y -= x >> 4;
    y *= 0xbcd4e471u;
    return y ^ (y >> 16);
}
unsigned f3337(unsigned x)
{
    unsigned y = x * 0x67135d7bu + 0x1016292bu;
    y ^= y >> 13;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x5c3cd189u; else y ^= 0x64ecd721u;
    y -= x >> 2;
    y *= 0xe6e9d747u;
    return y ^ (y >> 16);
}
unsigned f3338(unsigned x)
{
    unsigned y = x * 0x85e249a1u + 0x85884959u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xb536891fu; else y ^= 0x7133b5ffu;
    y -= x >> 3;
    y *= 0x76b25fcdu;
    return y ^ (y >> 16);
}
unsigned f3339(unsigned x)
{
    unsigned y = x * 0x4b7c9df7u + 0xbe7465f7u;
    y ^= y >> 15;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x22aadc65u; else y ^= 0xab3e7ecdu;
    y -= x >> 2;
    y *= 0x13cca383u;
    return y ^ (y >> 16);
}
unsigned f3340(unsigned x)
{
    unsigned y = x * 0x397353fdu + 0x8a99ba85u;
    y ^= y >> 12;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xe22720dbu; else y ^= 0xf947990bu;
    y -= x >> 3;
    y *= 0x1d9fb3e9u;
    return y ^ (y >> 16);
}
unsigned f3341(unsigned x)
{
    unsigned y = x * 0xabf8f133u + 0x51281e83u;
    y ^= y >> 13;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xa3b31801u; else y ^= 0xd4916839u;
    y -= x >> 6;
    y *= 0xe4c0ee7fu;
    return y ^ (y >> 16);
}
unsigned f3342(unsigned x)
{
    unsigned y = x * 0xa11be719u + 0xeddae571u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x1e824f57u; else y ^= 0xe42c2bd7u;
    y -= x >> 6;
    y *= 0x1b745cc5u;
    return y ^ (y >> 16);
}
unsigned f3343(unsigned x)
{
    unsigned y = x * 0x4643f32fu + 0x629abecfu;
    y ^= y >> 5;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x4520805du; else y ^= 0xf91adf65u;
    y -= x >> 1;
    y *= 0xada0143bu;
    return y ^ (y >> 16);
}
unsigned f3344(unsigned x)
{
    unsigned y = x * 0x398a7ef5u + 0xd75e961du;
    y ^= y >> 11;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xfc70f093u; else y ^= 0x084f1a63u;
    y -= x >> 1;
    y *= 0x2f4a9661u;
    return y ^ (y >> 16);
}
unsigned f3345(unsigned x)
{
    unsigned y = x * 0x7545ffebu + 0x9bc372dbu;
    y ^= y >> 8;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x4f98d179u; else y ^= 0xeeb3f051u;
    y -= x >> 3;
    y *= 0xe57c30b7u;
    return y ^ (y >> 16);
}
unsigned f3346(unsigned x)
{
    unsigned y = x * 0x0ae05791u + 0x45935889u;
    y ^= y >> 4;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xc7aca08fu; else y ^= 0xd93fd0afu;
    y -= x >> 1;
    y *= 0xc81b5cbdu;
    return y ^ (y >> 16);
}
unsigned f3347(unsigned x)
{
    unsigned y = x * 0x56d03367u + 0x0d3326a7u;
    y ^= y >> 13;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x80b88755u; else y ^= 0x06c566fdu;
    y -= x >> 1;
    y *= 0xec1c1ff3u;
    return y ^ (y >> 16);
}
unsigned f3348(unsigned x)
{
    unsigned y = x * 0xe24d6cedu + 0x1caf78b5u;
    y ^= y >> 3;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xfe7bbb4bu; else y ^= 0xb2fb7abbu;
    y -= x >> 2;
    y *= 0x3c1a6bd9u;
    return y ^ (y >> 16);
}
unsigned f3349(unsigned x)
{
    unsigned y = x * 0xe81869a3u + 0x17e08633u;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x51eeddf1u; else y ^= 0x41f3cf69u;
    y -= x >> 2;
    y *= 0x72377defu;
    return y ^ (y >> 16);
}
unsigned f3350(unsigned x)
{
    unsigned y = x * 0x186c7b09u + 0xa3dd02a1u;
    y ^= y >> 13;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x056d5cc7u; else y ^= 0xa8f90487u;
    y -= x >> 2;
    y *= 0x98d23fb5u;
    return y ^ (y >> 16);
}
unsigned f3351(unsigned x)
{
    unsigned y = x * 0xf4f53e9fu + 0x91b3fd7fu;
    y ^= y >> 5;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x3019d14du; else y ^= 0x858b7595u;
    y -= x >> 7;
    y *= 0x2072a6abu;
    return y ^ (y >> 16);
}
unsigned f3352(unsigned x)
{
    unsigned y = x * 0xa05efde5u + 0x7c25c24du;
    y ^= y >> 10;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x31d56103u; else y ^= 0xc4f51a13u;
    y -= x >> 3;
    y *= 0x88001451u;
    return y ^ (y >> 16);
}
unsigned f3353(unsigned x)
{
    unsigned y = x * 0x75da0e5bu + 0x91d3b88bu;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x9fe21d69u; else y ^= 0x1eac6581u;
    y -= x >> 1;
    y *= 0xd91ab627u;
    return y ^ (y >> 16);
}
unsigned f3354(unsigned x)
{
    unsigned y = x * 0xdba93181u + 0xdd1f43b9u;
    y ^= y >> 11;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x070863ffu; else y ^= 0x617e275fu;
    y -= x >> 6;
    y *= 0x852fe5adu;
    return y ^ (y >> 16);
}
unsigned f3355(unsigned x)
{
    unsigned y = x * 0xb892f4d7u + 0x10afa357u;
    y ^= y >> 15;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x0ad73e45u; else y ^= 0x9f366b2du;
    y -= x >> 7;
    y *= 0xb0a18863u;
    return y ^ (y >> 16);
}
unsigned f3356(unsigned x)
{
    unsigned y = x * 0x6ece11ddu + 0xa356d2e5u;
    y ^= y >> 8;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0x4257c1bbu; else y ^= 0x0c40586bu;
    y -= x >> 5;
    y *= 0x60186fc9u;
    return y ^ (y >> 16);
}
unsigned f3357(unsigned x)
{
    unsigned y = x * 0x6fc0ce13u + 0x47cd69e3u;
    y ^= y >> 5;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xb14b6fe1u; else y ^= 0xe0751299u;
    y -= x >> 1;
    y *= 0x78d9b95fu;
    return y ^ (y >> 16);
}
unsigned f3358(unsigned x)
{
    unsigned y = x * 0x12ab5af9u + 0x7c7d7bd1u;
    y ^= y >> 14;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x11cd9637u; else y ^= 0x1c119937u;
    y -= x >> 2;
    y *= 0xc7b72ea5u;
    return y ^ (y >> 16);
}
unsigned f3359(unsigned x)
{
    unsigned y = x * 0x8515360fu + 0x7d54782fu;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xfcefae3du; else y ^= 0xb78ba7c5u;
    y -= x >> 3;
    y *= 0x7af2a51bu;
    return y ^ (y >> 16);
}
unsigned f3360(unsigned x)
{
    unsigned y = x * 0x1e9588d5u + 0x3d540a7du;
    y ^= y >> 8;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0x91a8bd73u; else y ^= 0xe6bd95c3u;
    y -= x >> 2;
    y *= 0x5a2c5e41u;
    return y ^ (y >> 16);
}
unsigned f3361(unsigned x)
{
    unsigned y = x * 0x4a4e88cbu + 0xa759fa3bu;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x302fb559u; else y ^= 0xa7a136b1u;
    y -= x >> 3;
    y *= 0xbc346797u;
    return y ^ (y >> 16);
}
unsigned f3362(unsigned x)
{
    unsigned y = x * 0x4733d771u + 0x2d570ae9u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x6c98d36fu; else y ^= 0x4291ba0fu;
    y -= x >> 2;
    y *= 0x7556fa9du;
    return y ^ (y >> 16);
}
unsigned f3363(unsigned x)
{
    unsigned y = x * 0x64f3e247u + 0x12ecdc07u;
    y ^= y >> 12;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x2e4e0135u; else y ^= 0x9dcc8b5du;
    y -= x >> 3;
    y *= 0xe97bdcd3u;
    return y ^ (y >> 16);
}
unsigned f3364(unsigned x)
{
    unsigned y = x * 0xce1c42cdu + 0xd42ac915u;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x3aba342bu; else y ^= 0xbfa9321bu;
    y -= x >> 2;
    y *= 0xc430bfb9u;
    return y ^ (y >> 16);
}
unsigned f3365(unsigned x)
{
    unsigned y = x * 0x90d11e83u + 0xfae1c993u;
    y ^= y >> 6;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0xd83fcdd1u; else y ^= 0x82c031c9u;
    y -= x >> 3;
    y *= 0xc576a0cfu;
    return y ^ (y >> 16);
}
unsigned f3366(unsigned x)
{
    unsigned y = x * 0x1e2f86e9u + 0x94c75101u;
    y ^= y >> 14;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xfb51fba7u; else y ^= 0xc4f8e9e7u;
    y -= x >> 2;
    y *= 0x44ea2995u;
    return y ^ (y >> 16);
}
unsigned f3367(unsigned x)
{
    unsigned y = x * 0x1532d97fu + 0xba5f2edfu;
    y ^= y >> 11;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x3a49172du; else y ^= 0x2e3675f5u;
    y -= x >> 1;
    y *= 0xb59f0f8bu;
    return y ^ (y >> 16);
}
unsigned f3368(unsigned x)
{
    unsigned y = x * 0x90b51fc5u + 0x22646eadu;
    y ^= y >> 11;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0xc54a05e3u; else y ^= 0x7d1b8d73u;
    y -= x >> 7;
    y *= 0x43c67431u;
    return y ^ (y >> 16);
}
unsigned f3369(unsigned x)
{
    unsigned y = x * 0x88e26f3bu + 0x072937ebu;
    y ^= y >> 13;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x86589949u; else y ^= 0x081d63e1u;
    y -= x >> 1;
    y *= 0xc9f84507u;
    return y ^ (y >> 16);
}
unsigned f3370(unsigned x)
{
    unsigned y = x * 0xd7374961u + 0x9b25ae19u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x8a6ceedfu; else y ^= 0x3edd88bfu;
    y -= x >> 3;
    y *= 0x86b79b8du;
    return y ^ (y >> 16);
}
unsigned f3371(unsigned x)
{
    unsigned y = x * 0x40e1fbb7u + 0x5fadd0b7u;
    y ^= y >> 15;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x9723d025u; else y ^= 0x6382c78du;
    y -= x >> 4;
    y *= 0x5b8a1d43u;
    return y ^ (y >> 16);
}
unsigned f3372(unsigned x)
{
    unsigned y = x * 0x461effbdu + 0xd4865b45u;
    y ^= y >> 9;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x8962129bu; else y ^= 0xdd8907cbu;
    y -= x >> 6;
    y *= 0xa5ba5ba9u;
    return y ^ (y >> 16);
}
unsigned f3373(unsigned x)
{
    unsigned y = x * 0x85e85af3u + 0x98d0a543u;
    y ^= y >> 8;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0x7802f7c1u; else y ^= 0x5f402cf9u;
    y -= x >> 5;
    y *= 0x1d9d343fu;
    return y ^ (y >> 16);
}
unsigned f3374(unsigned x)
{
    unsigned y = x * 0xfc0ffed9u + 0x25858231u;
    y ^= y >> 10;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xca698d17u; else y ^= 0x0cf1f697u;
    y -= x >> 1;
    y *= 0x4bf23085u;
    return y ^ (y >> 16);
}
unsigned f3375(unsigned x)
{
    unsigned y = x * 0x6c9d28efu + 0x3777218fu;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x2d8d0c1du; else y ^= 0xd866e025u;
    y -= x >> 4;
    y *= 0x3db6e5fbu;
    return y ^ (y >> 16);
}
unsigned f3376(unsigned x)
{
    unsigned y = x * 0xa204c2b5u + 0xba91eeddu;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xc2d83a53u; else y ^= 0xc5420123u;
    y -= x >> 4;
    y *= 0xdd855621u;
    return y ^ (y >> 16);
}
unsigned f3377(unsigned x)
{
    unsigned y = x * 0xec94c1abu + 0x01d4719bu;
    y ^= y >> 8;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xbaf3c939u; else y ^= 0xba6bed11u;
    y -= x >> 6;
    y *= 0xee554e77u;
    return y ^ (y >> 16);
}
unsigned f3378(unsigned x)
{
    unsigned y = x * 0x402a8751u + 0x3f362d49u;
    y ^= y >> 12;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0xfb53b64fu; else y ^= 0x5284936fu;
    y -= x >> 2;
    y *= 0xbe38c87du;
    return y ^ (y >> 16);
}
unsigned f3379(unsigned x)
{
    unsigned y = x * 0x920c4127u + 0xf4758167u;
    y ^= y >> 12;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x201fab15u; else y ^= 0xb9141fbdu;
    y -= x >> 1;
    y *= 0x786b49b3u;
    return y ^ (y >> 16);
}
unsigned f3380(unsigned x)
{
    unsigned y = x * 0x637d48adu + 0x69848975u;
    y ^= y >> 15;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x54ce5d0bu; else y ^= 0x7bf2d97bu;
    y -= x >> 3;
    y *= 0x34cc4399u;
    return y ^ (y >> 16);
}
unsigned f3381(unsigned x)
{
    unsigned y = x * 0xe6658363u + 0x870cfcf3u;
    y ^= y >> 12;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xcc8bedb1u; else y ^= 0x40200429u;
    y -= x >> 4;
    y *= 0xaf9c73afu;
    return y ^ (y >> 16);
}
unsigned f3382(unsigned x)
{
    unsigned y = x * 0x9023c2c9u + 0xb3430f61u;
    y ^= y >> 9;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x48434a87u; else y ^= 0xeeffbf47u;
    y -= x >> 2;
    y *= 0xa7164375u;
    return y ^ (y >> 16);
}
unsigned f3383(unsigned x)
{
    unsigned y = x * 0x6b63245fu + 0xecff503fu;
    y ^= y >> 8;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xc2e28d0du; else y ^= 0x24b7e655u;
    y -= x >> 7;
    y *= 0x6539286bu;
    return y ^ (y >> 16);
}
unsigned f3384(unsigned x)
{
    unsigned y = x * 0xbc8b71a5u + 0x4cd78b0du;
    y ^= y >> 3;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x3d325ac3u; else y ^= 0xda23f0d3u;
    y -= x >> 5;
    y *= 0xaae00411u;
    return y ^ (y >> 16);
}
unsigned f3385(unsigned x)
{
    unsigned y = x * 0xc524801bu + 0xbdaea74bu;
    y ^= y >> 10;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x69584529u; else y ^= 0x6497d241u;
    y -= x >> 7;
    y *= 0x35fa83e7u;
    return y ^ (y >> 16);
}
unsigned f3386(unsigned x)
{
    unsigned y = x * 0x51449141u + 0x15f38879u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xd2dc29bfu; else y ^= 0x6369da1fu;
    y -= x >> 4;
    y *= 0x2781816du;
    return y ^ (y >> 16);
}
unsigned f3387(unsigned x)
{
    unsigned y = x * 0x6ee1b297u + 0x3086ee17u;
    y ^= y >> 7;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xc2c89205u; else y ^= 0xfefb93edu;
    y -= x >> 7;
    y *= 0xce7e6223u;
    return y ^ (y >> 16);
}
unsigned f3388(unsigned x)
{
    unsigned y = x * 0xe99e1d9du + 0x280053a5u;
    y ^= y >> 13;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xb83e137bu; else y ^= 0x66b9a72bu;
    y -= x >> 7;
    y *= 0x843d7789u;
    return y ^ (y >> 16);
}
unsigned f3389(unsigned x)
{
    unsigned y = x * 0x166797d3u + 0xd8c9d0a3u;
    y ^= y >> 3;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x8c91afa1u; else y ^= 0xb34ab759u;
    y -= x >> 7;
    y *= 0x82835f1fu;
    return y ^ (y >> 16);
}
unsigned f3390(unsigned x)
{
    unsigned y = x * 0xd101d2b9u + 0x3e4af891u;
    y ^= y >> 6;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x6ece33f7u; else y ^= 0xa7e543f7u;
    y -= x >> 7;
    y *= 0x9f5d6265u;
    return y ^ (y >> 16);
}
unsigned f3391(unsigned x)
{
    unsigned y = x * 0x7a53cbcfu + 0x8d1abaefu;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x7d3099fdu; else y ^= 0x31848885u;
    y -= x >> 7;
    y *= 0xd2e4d6dbu;
    return y ^ (y >> 16);
}
unsigned f3392(unsigned x)
{
    unsigned y = x * 0xf9102c95u + 0x07f0433du;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x13f76733u; else y ^= 0x64745c83u;
    y -= x >> 6;
    y *= 0x0a0d7e01u;
    return y ^ (y >> 16);
}
unsigned f3393(unsigned x)
{
    unsigned y = x * 0x6710aa8bu + 0xe6cad8fbu;
    y ^= y >> 8;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x9f9d0d19u; else y ^= 0x086c1371u;
    y -= x >> 1;
    y *= 0x3e56e557u;
    return y ^ (y >> 16);
}
unsigned f3394(unsigned x)
{
    unsigned y = x * 0xe47c6731u + 0x2f88bfa9u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x0d55492fu; else y ^= 0xf1305ccfu;
    y -= x >> 4;
    y *= 0xc4f8c65du;
    return y ^ (y >> 16);
}
unsigned f3395(unsigned x)
{
    unsigned y = x * 0x2e915007u + 0x84e516c7u;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x876584f5u; else y ^= 0x5d74241du;
    y -= x >> 7;
    y *= 0x78e26693u;
    return y ^ (y >> 16);
}
unsigned f3396(unsigned x)
{
    unsigned y = x * 0xc2a87e8du + 0xa494b9d5u;
    y ^= y >> 3;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x33b035ebu; else y ^= 0xcf7070dbu;
    y -= x >> 2;
    y *= 0x79a4f779u;
    return y ^ (y >> 16);
}
unsigned f3397(unsigned x)
{
    unsigned y = x * 0xb6cd9843u + 0xfefa2053u;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0xd98b3d91u; else y ^= 0x3a6b4689u;
    y -= x >> 4;
    y *= 0xe620f68fu;
    return y ^ (y >> 16);
}
unsigned f3398(unsigned x)
{
    unsigned y = x * 0xb8012ea9u + 0x72a83dc1u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xd8b94967u; else y ^= 0x662584a7u;
    y -= x >> 6;
    y *= 0xec8e8d55u;
    return y ^ (y >> 16);
}
unsigned f3399(unsigned x)
{
    unsigned y = x * 0xfafe1f3fu + 0x33ac619fu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x661e32edu; else y ^= 0xfce7c6b5u;
    y -= x >> 7;
    y *= 0xf238f14bu;
    return y ^ (y >> 16);
}
unsigned f3400(unsigned x)
{
    unsigned y = x * 0x0f19f385u + 0x3257176du;
    y ^= y >> 3;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xc3865fa3u; else y ^= 0x4aa64433u;
    y -= x >> 5;
    y *= 0x2404c3f1u;
    return y ^ (y >> 16);
}
unsigned f3401(unsigned x)
{
    unsigned y = x * 0x9b9840fbu + 0x5efc06abu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0xce992109u; else y ^= 0x3373b0a1u;
    y -= x >> 1;
    y *= 0xa59972c7u;
    return y ^ (y >> 16);
}
unsigned f3402(unsigned x)
{
    unsigned y = x * 0xce890921u + 0xdfe0d2d9u;
    y ^= y >> 4;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xffce149fu; else y ^= 0xc53b1b7fu;
    y -= x >> 4;
    y *= 0x7fc5974du;
    return y ^ (y >> 16);
}
unsigned f3403(unsigned x)
{
    unsigned y = x * 0xd90a1977u + 0x2452fb77u;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x74fd83e5u; else y ^= 0xf478d04du;
    y -= x >> 7;
    y *= 0x8f765703u;
    return y ^ (y >> 16);
}
unsigned f3404(unsigned x)
{
    unsigned y = x * 0xef836b7du + 0xa39cbc05u;
    y ^= y >> 12;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x1be3c45bu; else y ^= 0xfd6a368bu;
    y -= x >> 3;
    y *= 0xbd59c369u;
    return y ^ (y >> 16);
}
unsigned f3405(unsigned x)
{
    unsigned y = x * 0x153684b3u + 0x7850ec03u;
    y ^= y >> 6;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x2faf9781u; else y ^= 0x7aecb1b9u;
    y -= x >> 5;
    y *= 0xe30439ffu;
    return y ^ (y >> 16);
}
unsigned f3406(unsigned x)
{
    unsigned y = x * 0x3138d699u + 0xd825def1u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000200u) y += 0x31738ad7u; else y ^= 0xfa038157u;
    y -= x >> 2;
    y *= 0xa530c445u;
    return y ^ (y >> 16);
}
unsigned f3407(unsigned x)
{
    unsigned y = x * 0xb7b11eafu + 0x1657444fu;
    y ^= y >> 3;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0xfe1257ddu; else y ^= 0x94bca0e5u;
    y -= x >> 7;
    y *= 0x637477bbu;
    return y ^ (y >> 16);
}
unsigned f3408(unsigned x)
{
    unsigned y = x * 0x44efc675u + 0x5a47079du;
    y ^= y >> 15;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0xd4fe4413u; else y ^= 0x60eca7e3u;
    y -= x >> 7;
    y *= 0xdc7cd5e1u;
    return y ^ (y >> 16);
}
unsigned f3409(unsigned x)
{
    unsigned y = x * 0x10ba436bu + 0xedd5305bu;
    y ^= y >> 13;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xb9e380f9u; else y ^= 0x2ef9a9d1u;
    y -= x >> 6;
    y *= 0x7ab12c37u;
    return y ^ (y >> 16);
}
unsigned f3410(unsigned x)
{
    unsigned y = x * 0xcee17711u + 0xeea6c209u;
    y ^= y >> 15;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xc8158c0fu; else y ^= 0xa2ad162fu;
    y -= x >> 6;
    y *= 0x17cef43du;
    return y ^ (y >> 16);
}
unsigned f3411(unsigned x)
{
    unsigned y = x * 0x96fb0ee7u + 0xb3539c27u;
    y ^= y >> 3;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x81578ed5u; else y ^= 0x0bc4987du;
    y -= x >> 5;
    y *= 0x96d93373u;
    return y ^ (y >> 16);
}
unsigned f3412(unsigned x)
{
    unsigned y = x * 0x77d5e46du + 0x49335a35u;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x0a57becbu; else y ^= 0xfdb9f83bu;
    y -= x >> 1;
    y *= 0xaa72db59u;
    return y ^ (y >> 16);
}
unsigned f3413(unsigned x)
{
    unsigned y = x * 0x9c015d23u + 0x814133b3u;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x55f5bd71u; else y ^= 0x6df9f8e9u;
    y -= x >> 6;
    y *= 0xaa7c296fu;
    return y ^ (y >> 16);
}
unsigned f3414(unsigned x)
{
    unsigned y = x * 0x0b7fca89u + 0x024edc21u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xa52bf847u; else y ^= 0x85823a07u;
    y -= x >> 4;
    y *= 0x2e8b0735u;
    return y ^ (y >> 16);
}
unsigned f3415(unsigned x)
{
    unsigned y = x * 0x537bca1fu + 0x347e62ffu;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x2c3408cdu; else y ^= 0x469e1715u;
    y -= x >> 5;
    y *= 0x6b966a2bu;
    return y ^ (y >> 16);
}
unsigned f3416(unsigned x)
{
    unsigned y = x * 0x5f98a565u + 0x85bb13cdu;
    y ^= y >> 10;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x4e3e1483u; else y ^= 0x193a8793u;
    y -= x >> 1;
    y *= 0xc1ecb3d1u;
    return y ^ (y >> 16);
}
unsigned f3417(unsigned x)
{
    unsigned y = x * 0xc935b1dbu + 0xf0a9560bu;
    y ^= y >> 11;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x67d32ce9u; else y ^= 0x3008ff01u;
    y -= x >> 7;
    y *= 0xad4d11a7u;
    return y ^ (y >> 16);
}
unsigned f3418(unsigned x)
{
    unsigned y = x * 0x7fbcb101u + 0xc7458d39u;
    y ^= y >> 4;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0xbcbaaf7fu; else y ^= 0xf6694cdfu;
    y -= x >> 2;
    y *= 0x13bbdd2du;
    return y ^ (y >> 16);
}
unsigned f3419(unsigned x)
{
    unsigned y = x * 0x21d33057u + 0xf829f8d7u;
    y ^= y >> 3;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x80faa5c5u; else y ^= 0x42d27cadu;
    y -= x >> 3;
    y *= 0xf069fbe3u;
    return y ^ (y >> 16);
}
unsigned f3420(unsigned x)
{
    unsigned y = x * 0x5a06e95du + 0x49339465u;
    y ^= y >> 11;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x4d4b253bu; else y ^= 0x5332b5ebu;
    y -= x >> 4;
    y *= 0x3ec73f49u;
    return y ^ (y >> 16);
}
unsigned f3421(unsigned x)
{
    unsigned y = x * 0x424d2193u + 0xc3fdf763u;
    y ^= y >> 3;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x4e14af61u; else y ^= 0x907e1c19u;
    y -= x >> 7;
    y *= 0x0697c4dfu;
    return y ^ (y >> 16);
}
unsigned f3422(unsigned x)
{
    unsigned y = x * 0xe86d0a79u + 0xc06e3551u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x50d191b7u; else y ^= 0x2c64aeb7u;
    y -= x >> 4;
    y *= 0x2ca45625u;
    return y ^ (y >> 16);
}
unsigned f3423(unsigned x)
{
    unsigned y = x * 0xba2d218fu + 0x0744bdafu;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x2e6a45bdu; else y ^= 0xcfe72945u;
    y -= x >> 2;
    y *= 0x645dc89bu;
    return y ^ (y >> 16);
}
unsigned f3424(unsigned x)
{
    unsigned y = x * 0x92db9055u + 0x626e3bfdu;
    y ^= y >> 14;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x21e4d0f3u; else y ^= 0x3342e343u;
    y -= x >> 4;
    y *= 0xfd8b5dc1u;
    return y ^ (y >> 16);
}
unsigned f3425(unsigned x)
{
    unsigned y = x * 0x8c898c4bu + 0x0a8b77bbu;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x117f24d9u; else y ^= 0x876cb031u;
    y -= x >> 5;
    y *= 0x7ddc2317u;
    return y ^ (y >> 16);
}
unsigned f3426(unsigned x)
{
    unsigned y = x * 0x4611b6f1u + 0xa8e83469u;
    y ^= y >> 7;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xdd0c7eefu; else y ^= 0x8712bf8fu;
    y -= x >> 4;
    y *= 0xb0f3521du;
    return y ^ (y >> 16);
}
unsigned f3427(unsigned x)
{
    unsigned y = x * 0x33c17dc7u + 0x8ad91187u;
    y ^= y >> 13;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x172dc8b5u; else y ^= 0xc0dd7cddu;
    y -= x >> 6;
    y *= 0x4a47b053u;
    return y ^ (y >> 16);
}
unsigned f3428(unsigned x)
{
    unsigned y = x * 0x7b3d7a4du + 0x17386a95u;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x57bcf7abu; else y ^= 0xa6676f9bu;
    y -= x >> 6;
    y *= 0x0aedef39u;
    return y ^ (y >> 16);
}
unsigned f3429(unsigned x)
{
    unsigned y = x * 0xfbf8d203u + 0x087a3713u;
    y ^= y >> 6;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x44836d51u; else y ^= 0x13241b49u;
    y -= x >> 3;
    y *= 0xca260c4fu;
    return y ^ (y >> 16);
}
unsigned f3430(unsigned x)
{
    unsigned y = x * 0x2c579669u + 0x4d8eea81u;
    y ^= y >> 13;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xb2135727u; else y ^= 0xc42ddf67u;
    y -= x >> 1;
    y *= 0x7243b115u;
    return y ^ (y >> 16);
}
unsigned f3431(unsigned x)
{
    unsigned y = x * 0x905424ffu + 0x318d545fu;
    y ^= y >> 11;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x895c0eadu; else y ^= 0x8db2d775u;
    y -= x >> 4;
    y *= 0x2c49930bu;
    return y ^ (y >> 16);
}
unsigned f3432(unsigned x)
{
    unsigned y = x * 0x713f8745u + 0x75db802du;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x9f517963u; else y ^= 0x6c78baf3u;
    y -= x >> 3;
    y *= 0x434fd3b1u;
    return y ^ (y >> 16);
}
unsigned f3433(unsigned x)
{
    unsigned y = x * 0x56f4d2bbu + 0xd44e956bu;
    y ^= y >> 13;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x12be68c9u; else y ^= 0xd1afbd61u;
    y -= x >> 5;
    y *= 0xed8d6087u;
    return y ^ (y >> 16);
}
unsigned f3434(unsigned x)
{
    unsigned y = x * 0x419788e1u + 0xd679b799u;
    y ^= y >> 6;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x4119fa5fu; else y ^= 0x250c6e3fu;
    y -= x >> 7;
    y *= 0xd39c530du;
    return y ^ (y >> 16);
}
unsigned f3435(unsigned x)
{
    unsigned y = x * 0xf7b4f737u + 0x8523e637u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0xa5f7f7a5u; else y ^= 0x64e0990du;
    y -= x >> 3;
    y *= 0x0f5150c3u;
    return y ^ (y >> 16);
}
unsigned f3436(unsigned x)
{
    unsigned y = x * 0x9760973du + 0x169cdcc5u;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x316c361bu; else y ^= 0x75ab254bu;
    y -= x >> 7;
    y *= 0x223deb29u;
    return y ^ (y >> 16);
}
unsigned f3437(unsigned x)
{
    unsigned y = x * 0x29a36e73u + 0xe468f2c3u;
    y ^= y >> 9;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x8078f741u; else y ^= 0x0a56f679u;
    y -= x >> 5;
    y *= 0x40b5ffbfu;
    return y ^ (y >> 16);
}
unsigned f3438(unsigned x)
{
    unsigned y = x * 0xee566e59u + 0x807bfbb1u;
    y ^= y >> 13;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x17604897u; else y ^= 0x8420cc17u;
    y -= x >> 1;
    y *= 0xf0f01805u;
    return y ^ (y >> 16);
}
unsigned f3439(unsigned x)
{
    unsigned y = x * 0xa33fd46fu + 0x2ffb270fu;
    y ^= y >> 11;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xf870639du; else y ^= 0xacdc21a5u;
    y -= x >> 7;
    y *= 0x9698c97bu;
    return y ^ (y >> 16);
}
unsigned f3440(unsigned x)
{
    unsigned y = x * 0xdc0b8a35u + 0x4d3de05du;
    y ^= y >> 7;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xe2a30dd3u; else y ^= 0x300f0ea3u;
    y -= x >> 5;
    y *= 0xc1f115a1u;
    return y ^ (y >> 16);
}
unsigned f3441(unsigned x)
{
    unsigned y = x * 0xc976852bu + 0x8c85af1bu;
    y ^= y >> 5;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0xda27f8b9u; else y ^= 0x271d2691u;
    y -= x >> 6;
    y *= 0x2e4fc9f7u;
    return y ^ (y >> 16);
}
unsigned f3442(unsigned x)
{
    unsigned y = x * 0x3cc526d1u + 0xc6a516c9u;
    y ^= y >> 5;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x89b221cfu; else y ^= 0x5a7958efu;
    y -= x >> 7;
    y *= 0xf69ddffdu;
    return y ^ (y >> 16);
}
unsigned f3443(unsigned x)
{
    unsigned y = x * 0x795c9ca7u + 0x328d76e7u;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0x3e203295u; else y ^= 0xf596d13du;
    y -= x >> 4;
    y *= 0xd725dd33u;
    return y ^ (y >> 16);
}
unsigned f3444(unsigned x)
{
    unsigned y = x * 0x3117402du + 0xca7beaf5u;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xe6d7e08bu; else y ^= 0xc510d6fbu;
    y -= x >> 3;
    y *= 0x0ace3319u;
    return y ^ (y >> 16);
}
unsigned f3445(unsigned x)
{
    unsigned y = x * 0x08abf6e3u + 0x6b3d2a73u;
    y ^= y >> 8;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x53ec4d31u; else y ^= 0x9e41ada9u;
    y -= x >> 2;
    y *= 0x9e969f2fu;
    return y ^ (y >> 16);
}
unsigned f3446(unsigned x)
{
    unsigned y = x * 0xe8409249u + 0xfbc068e1u;
    y ^= y >> 4;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0x0fe76607u; else y ^= 0xb54074c7u;
    y -= x >> 1;
    y *= 0xa8f08af5u;
    return y ^ (y >> 16);
}
unsigned f3447(unsigned x)
{
    unsigned y = x * 0x58ff2fdfu + 0x08f135bfu;
    y ^= y >> 12;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x5dce448du; else y ^= 0x59fe07d5u;
    y -= x >> 1;
    y *= 0xdb4a6bebu;
    return y ^ (y >> 16);
}
unsigned f3448(unsigned x)
{
    unsigned y = x * 0xf3469925u + 0xad905c8du;
    y ^= y >> 15;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x44b88e43u; else y ^= 0x46f8de53u;
    y -= x >> 4;
    y *= 0x12e62391u;
    return y ^ (y >> 16);
}
unsigned f3449(unsigned x)
{
    unsigned y = x * 0x99cda39bu + 0xc783c4cbu;
    y ^= y >> 4;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xd912d4a9u; else y ^= 0x4bbfebc1u;
    y -= x >> 6;
    y *= 0x12d25f67u;
    return y ^ (y >> 16);
}
unsigned f3450(unsigned x)
{
    unsigned y = x * 0x9cd190c1u + 0x53d551f9u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x5063f53fu; else y ^= 0x1b3c7f9fu;
    y -= x >> 5;
    y *= 0x1b9ef8edu;
    return y ^ (y >> 16);
}
unsigned f3451(unsigned x)
{
    unsigned y = x * 0x15276e17u + 0xc058c397u;
    y ^= y >> 4;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x8f2d7985u; else y ^= 0x517b256du;
    y -= x >> 3;
    y *= 0xd62455a3u;
    return y ^ (y >> 16);
}
unsigned f3452(unsigned x)
{
    unsigned y = x * 0x81c8751du + 0x05b09525u;
    y ^= y >> 4;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xf93ef6fbu; else y ^= 0xce6b84abu;
    y -= x >> 3;
    y *= 0xad75c709u;
    return y ^ (y >> 16);
}
unsigned f3453(unsigned x)
{
    unsigned y = x * 0x23316b53u + 0xde29de23u;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x0b946f21u; else y ^= 0x3acf40d9u;
    y -= x >> 5;
    y *= 0x70d6ea9fu;
    return y ^ (y >> 16);
}
unsigned f3454(unsigned x)
{
    unsigned y = x * 0x66ad0239u + 0x5da73211u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xdb97af77u; else y ^= 0x624fd977u;
    y -= x >> 3;
    y *= 0x994c09e5u;
    return y ^ (y >> 16);
}
unsigned f3455(unsigned x)
{
    unsigned y = x * 0x2061374fu + 0xfc92806fu;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xb25cb17du; else y ^= 0xf1738a05u;
    y -= x >> 3;
    y *= 0x071d7a5bu;
    return y ^ (y >> 16);
}
unsigned f3456(unsigned x)
{
    unsigned y = x * 0x05b7b415u + 0xc38df4bdu;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xcb30fab3u; else y ^= 0x87e92a03u;
    y -= x >> 6;
    y *= 0x2a65fd81u;
    return y ^ (y >> 16);
}
unsigned f3457(unsigned x)
{
    unsigned y = x * 0x02792e0bu + 0x1f5bd67bu;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x7395fc99u; else y ^= 0xdf630cf1u;
    y -= x >> 4;
    y *= 0x7e8420d7u;
    return y ^ (y >> 16);
}
unsigned f3458(unsigned x)
{
    unsigned y = x * 0x51b3c6b1u + 0xec356929u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x977e74afu; else y ^= 0x74f8e24fu;
    y -= x >> 5;
    y *= 0xbb069dddu;
    return y ^ (y >> 16);
}
unsigned f3459(unsigned x)
{
    unsigned y = x * 0xe8446b87u + 0xed88cc47u;
    y ^= y >> 12;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xd766cc75u; else y ^= 0x9ec8959du;
    y -= x >> 3;
    y *= 0x4d6bba13u;
    return y ^ (y >> 16);
}
unsigned f3460(unsigned x)
{
    unsigned y = x * 0x699b360du + 0x1ad5db55u;
    y ^= y >> 9;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xcea0796bu; else y ^= 0xb14e2e5bu;
    y -= x >> 4;
    y *= 0x45cba6f9u;
    return y ^ (y >> 16);
}
unsigned f3461(unsigned x)
{
    unsigned y = x * 0xc012cbc3u + 0x5c220dd3u;
    y ^= y >> 14;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xdee85d11u; else y ^= 0xbfaab009u;
    y -= x >> 2;
    y *= 0x0d45e20fu;
    return y ^ (y >> 16);
}
unsigned f3462(unsigned x)
{
    unsigned y = x * 0x38f2be29u + 0x703b5741u;
    y ^= y >> 9;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xdb2024e7u; else y ^= 0x07d1fa27u;
    y -= x >> 2;
    y *= 0xafc994d5u;
    return y ^ (y >> 16);
}
unsigned f3463(unsigned x)
{
    unsigned y = x * 0xe0f4eabfu + 0x34c2071fu;
    y ^= y >> 15;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xf5c2aa6du; else y ^= 0x2f57a835u;
    y -= x >> 1;
    y *= 0x6b90f4cbu;
    return y ^ (y >> 16);
}
unsigned f3464(unsigned x)
{
    unsigned y = x * 0x80e5db05u + 0x53b1a8edu;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x986b5323u; else y ^= 0x8752f1b3u;
    y -= x >> 2;
    y *= 0x4767a371u;
    return y ^ (y >> 16);
}
unsigned f3465(unsigned x)
{
    unsigned y = x * 0x32b8247bu + 0xe3e0e42bu;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xf0887089u; else y ^= 0x8d918a21u;
    y -= x >> 5;
    y *= 0xd5940e47u;
    return y ^ (y >> 16);
}
unsigned f3466(unsigned x)
{
    unsigned y = x * 0xc622c8a1u + 0xc1b05c59u;
    y ^= y >> 12;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x3a10a01fu; else y ^= 0x3f1180ffu;
    y -= x >> 1;
    y *= 0xb3fbcecdu;
    return y ^ (y >> 16);
}
unsigned f3467(unsigned x)
{
    unsigned y = x * 0x40a294f7u + 0xbae090f7u;
    y ^= y >> 6;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xd3d32b65u; else y ^= 0x7b7a21cdu;
    y -= x >> 2;
    y *= 0xfadb0a83u;
    return y ^ (y >> 16);
}
unsigned f3468(unsigned x)
{
    unsigned y = x * 0x5f7682fdu + 0x0c46bd85u;
    y ^= y >> 12;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x21bb67dbu; else y ^= 0x230bd40bu;
    y -= x >> 1;
    y *= 0x5226d2e9u;
    return y ^ (y >> 16);
}
unsigned f3469(unsigned x)
{
    unsigned y = x * 0x52ef1833u + 0x91d8b983u;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xe01f1701u; else y ^= 0xb03efb39u;
    y -= x >> 7;
    y *= 0x0272857fu;
    return y ^ (y >> 16);
}
unsigned f3470(unsigned x)
{
    unsigned y = x * 0xa128c619u + 0x5947d871u;
    y ^= y >> 9;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xffefc657u; else y ^= 0x4409d6d7u;
    y -= x >> 4;
    y *= 0xb8f02bc5u;
    return y ^ (y >> 16);
}
unsigned f3471(unsigned x)
{
    unsigned y = x * 0x6b094a2fu + 0x7522c9cfu;
    y ^= y >> 3;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x1e672f5du; else y ^= 0x5f856265u;
    y -= x >> 1;
    y *= 0x0ee3db3bu;
    return y ^ (y >> 16);
}
unsigned f3472(unsigned x)
{
    unsigned y = x * 0xe1180df5u + 0xea36791du;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x5b869793u; else y ^= 0x47693563u;
    y -= x >> 3;
    y *= 0xe3a21561u;
    return y ^ (y >> 16);
}
unsigned f3473(unsigned x)
{
    unsigned y = x * 0xbe8986ebu + 0xcaa5eddbu;
    y ^= y >> 10;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x69813079u; else y ^= 0x3d966351u;
    y -= x >> 6;
    y *= 0x6cf127b7u;
    return y ^ (y >> 16);
}
unsigned f3474(unsigned x)
{
    unsigned y = x * 0xcf959691u + 0xf9f12b89u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x5be9778fu; else y ^= 0xcaa95bafu;
    y -= x >> 6;
    y *= 0x3c658bbdu;
    return y ^ (y >> 16);
}
unsigned f3475(unsigned x)
{
    unsigned y = x * 0x0cf0ea67u + 0x1ae311a7u;
    y ^= y >> 4;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0xb0399655u; else y ^= 0x2d4ac9fdu;
    y -= x >> 3;
    y *= 0x891146f3u;
    return y ^ (y >> 16);
}
unsigned f3476(unsigned x)
{
    unsigned y = x * 0x61015bedu + 0xbc1e3bb5u;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x720ec24bu; else y ^= 0x1eb775bbu;
    y -= x >> 7;
    y *= 0x839e4ad9u;
    return y ^ (y >> 16);
}
unsigned f3477(unsigned x)
{
    unsigned y = x * 0xec2550a3u + 0x69c0e133u;
    y ^= y >> 3;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0xec2f9cf1u; else y ^= 0x63b72269u;
    y -= x >> 7;
    y *= 0x87abd4efu;
    return y ^ (y >> 16);
}
unsigned f3478(unsigned x)
{
    unsigned y = x * 0x44261a09u + 0xca57b5a1u;
    y ^= y >> 15;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x3c3593c7u; else y ^= 0x86fa6f87u;
    y -= x >> 6;
    y *= 0x5006ceb5u;
    return y ^ (y >> 16);
}
unsigned f3479(unsigned x)
{
    unsigned y = x * 0xe7ad559fu + 0xcb17c87fu;
    y ^= y >> 8;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x0971404du; else y ^= 0x8d97b895u;
    y -= x >> 4;
    y *= 0x1c152dabu;
    return y ^ (y >> 16);
}
unsigned f3480(unsigned x)
{
    unsigned y = x * 0xa1554ce5u + 0x0b17654du;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xc061c803u; else y ^= 0xe81ef513u;
    y -= x >> 2;
    y *= 0xa38c5351u;
    return y ^ (y >> 16);
}
unsigned f3481(unsigned x)
{
    unsigned y = x * 0x0eac555bu + 0x9efdf38bu;
    y ^= y >> 5;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xbad73c69u; else y ^= 0x427c9881u;
    y -= x >> 7;
    y *= 0xfa4a6d27u;
    return y ^ (y >> 16);
}
unsigned f3482(unsigned x)
{
    unsigned y = x * 0x9e433081u + 0xde62d6b9u;
    y ^= y >> 14;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xd997faffu; else y ^= 0x92a3725fu;
    y -= x >> 3;
    y *= 0xd0ead4adu;
    return y ^ (y >> 16);
}
unsigned f3483(unsigned x)
{
    unsigned y = x * 0x4c9e6bd7u + 0xa1d34e57u;
    y ^= y >> 12;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xf7210d45u; else y ^= 0xd1b58e2du;
    y -= x >> 7;
    y *= 0xff6d6f63u;
    return y ^ (y >> 16);
}
unsigned f3484(unsigned x)
{
    unsigned y = x * 0xe2a2c0ddu + 0x1c3755e5u;
    y ^= y >> 13;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x73d988bbu; else y ^= 0x9524136bu;
    y -= x >> 2;
    y *= 0xae090ec9u;
    return y ^ (y >> 16);
}
unsigned f3485(unsigned x)
{
    unsigned y = x * 0xa8d47513u + 0xbc0d84e3u;
    y ^= y >> 3;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x9ad0eee1u; else y ^= 0x34fe2599u;
    y -= x >> 4;
    y *= 0xed00d05fu;
    return y ^ (y >> 16);
}
unsigned f3486(unsigned x)
{
    unsigned y = x * 0x1981b9f9u + 0x30b5eed1u;
    y ^= y >> 5;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0xf2e08d37u; else y ^= 0xc266c437u;
    y -= x >> 7;
    y *= 0xcf147da5u;
    return y ^ (y >> 16);
}
unsigned f3487(unsigned x)
{
    unsigned y = x * 0x48b00d0fu + 0x3dc4032fu;
    y ^= y >> 11;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x6ac7dd3du; else y ^= 0xb4e9aac5u;
    y -= x >> 5;
    y *= 0x52e3ec1bu;
    return y ^ (y >> 16);
}
unsigned f3488(unsigned x)
{
    unsigned y = x * 0x2b6497d5u + 0x620f6d7du;
    y ^= y >> 4;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xdf9be473u; else y ^= 0x572730c3u;
    y -= x >> 5;
    y *= 0x465d5d41u;
    return y ^ (y >> 16);
}
unsigned f3489(unsigned x)
{
    unsigned y = x * 0xd09f8fcbu + 0xf1fbf53bu;
    y ^= y >> 3;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x73a19459u; else y ^= 0x8b0f29b1u;
    y -= x >> 4;
    y *= 0x040ede97u;
    return y ^ (y >> 16);
}
unsigned f3490(unsigned x)
{
    unsigned y = x * 0xad229671u + 0x0c305de9u;
    y ^= y >> 12;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xb86b2a6fu; else y ^= 0xeba2c50fu;
    y -= x >> 1;
    y *= 0x24f2a99du;
    return y ^ (y >> 16);
}
unsigned f3491(unsigned x)
{
    unsigned y = x * 0x7fda1947u + 0x35b44707u;
    y ^= y >> 10;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x81d09035u; else y ^= 0x8df56e5du;
    y -= x >> 1;
    y *= 0x320e83d3u;
    return y ^ (y >> 16);
}
unsigned f3492(unsigned x)
{
    unsigned y = x * 0xbf81b1cdu + 0x5e2d0c15u;
    y ^= y >> 10;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x801abb2bu; else y ^= 0x1ce4ad1bu;
    y -= x >> 2;
    y *= 0xb7fe1eb9u;
    return y ^ (y >> 16);
}
unsigned f3493(unsigned x)
{
    unsigned y = x * 0x22db8583u + 0xfeb1a493u;
    y ^= y >> 15;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x2e7a0cd1u; else y ^= 0xb2bf04c9u;
    y -= x >> 7;
    y *= 0x0b4077cfu;
    return y ^ (y >> 16);
}
unsigned f3494(unsigned x)
{
    unsigned y = x * 0x5b92a5e9u + 0xe56d8401u;
    y ^= y >> 6;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x679fb2a7u; else y ^= 0x19d1d4e7u;
    y -= x >> 3;
    y *= 0x3ee03895u;
    return y ^ (y >> 16);
}
unsigned f3495(unsigned x)
{
    unsigned y = x * 0xb8a0707fu + 0x7e0a79dfu;
    y ^= y >> 5;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0xbd12062du; else y ^= 0xf09638f5u;
    y -= x >> 1;
    y *= 0x77cf168bu;
    return y ^ (y >> 16);
}
unsigned f3496(unsigned x)
{
    unsigned y = x * 0xc7cceec5u + 0xf29991adu;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xae93ece3u; else y ^= 0xfff4e873u;
    y -= x >> 5;
    y *= 0x960c3331u;
    return y ^ (y >> 16);
}
unsigned f3497(unsigned x)
{
    unsigned y = x * 0x66a2363bu + 0xca72f2ebu;
    y ^= y >> 11;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0xc5b73849u; else y ^= 0xd1d916e1u;
    y -= x >> 5;
    y *= 0x516d7c07u;
    return y ^ (y >> 16);
}
unsigned f3498(unsigned x)
{
    unsigned y = x * 0xb1eac861u + 0xa444c119u;
    y ^= y >> 10;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x967205dfu; else y ^= 0xb40a53bfu;
    y -= x >> 3;
    y *= 0x12a40a8du;
    return y ^ (y >> 16);
}
unsigned f3499(unsigned x)
{
    unsigned y = x * 0x1792f2b7u + 0xbe48fbb7u;
    y ^= y >> 5;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x684f1f25u; else y ^= 0xbf056a8du;
    y -= x >> 2;
    y *= 0x31d38443u;
    return y ^ (y >> 16);
}
