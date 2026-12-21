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
unsigned f4500(unsigned x)
{
    unsigned y = x * 0x0250d3edu + 0x718453b5u;
    y ^= y >> 10;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x59d6fa4bu; else y ^= 0x20074dbbu;
    y -= x >> 6;
    y *= 0x766d42d9u;
    return y ^ (y >> 16);
}
unsigned f4501(unsigned x)
{
    unsigned y = x * 0x8dbc88a3u + 0x9a33b933u;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x9ae594f1u; else y ^= 0x08c1ba69u;
    y -= x >> 2;
    y *= 0x977e8cefu;
    return y ^ (y >> 16);
}
unsigned f4502(unsigned x)
{
    unsigned y = x * 0x64a31209u + 0x831d4da1u;
    y ^= y >> 14;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xaca74bc7u; else y ^= 0x5d75c787u;
    y -= x >> 5;
    y *= 0x475b46b5u;
    return y ^ (y >> 16);
}
unsigned f4503(unsigned x)
{
    unsigned y = x * 0x4d9e0d9fu + 0xdaa6207fu;
    y ^= y >> 9;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x17dcb84du; else y ^= 0x3fe9d095u;
    y -= x >> 6;
    y *= 0x9c5965abu;
    return y ^ (y >> 16);
}
unsigned f4504(unsigned x)
{
    unsigned y = x * 0xb2b7c4e5u + 0x42947d4du;
    y ^= y >> 13;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x0df50003u; else y ^= 0x1addcd13u;
    y -= x >> 6;
    y *= 0x749e4b51u;
    return y ^ (y >> 16);
}
unsigned f4505(unsigned x)
{
    unsigned y = x * 0xa46e8d5bu + 0xdfbfcb8bu;
    y ^= y >> 4;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x6d303469u; else y ^= 0x1dee3081u;
    y -= x >> 3;
    y *= 0x95f82527u;
    return y ^ (y >> 16);
}
unsigned f4506(unsigned x)
{
    unsigned y = x * 0x33c32881u + 0x536f6eb9u;
    y ^= y >> 10;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x1644b2ffu; else y ^= 0x583dca5fu;
    y -= x >> 7;
    y *= 0x0a724cadu;
    return y ^ (y >> 16);
}
unsigned f4507(unsigned x)
{
    unsigned y = x * 0x6b2a23d7u + 0x8560a657u;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xfb1f8545u; else y ^= 0xdd9ea62du;
    y -= x >> 4;
    y *= 0xa6fca763u;
    return y ^ (y >> 16);
}
unsigned f4508(unsigned x)
{
    unsigned y = x * 0xa8f838ddu + 0x692b6de5u;
    y ^= y >> 13;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x2717c0bbu; else y ^= 0x2bb1eb6bu;
    y -= x >> 1;
    y *= 0x103e06c9u;
    return y ^ (y >> 16);
}
unsigned f4509(unsigned x)
{
    unsigned y = x * 0x4ea1ad13u + 0x2b7e5ce3u;
    y ^= y >> 15;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x7face6e1u; else y ^= 0x7c36bd99u;
    y -= x >> 2;
    y *= 0x0e69885fu;
    return y ^ (y >> 16);
}
unsigned f4510(unsigned x)
{
    unsigned y = x * 0x4ee4b1f9u + 0xe36986d1u;
    y ^= y >> 12;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x51a84537u; else y ^= 0x47801c37u;
    y -= x >> 6;
    y *= 0x43aef5a5u;
    return y ^ (y >> 16);
}
unsigned f4511(unsigned x)
{
    unsigned y = x * 0x51b6c50fu + 0x71b05b2fu;
    y ^= y >> 15;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x9939553du; else y ^= 0xddc9c2c5u;
    y -= x >> 6;
    y *= 0x919e241bu;
    return y ^ (y >> 16);
}
unsigned f4512(unsigned x)
{
    unsigned y = x * 0x978d0fd5u + 0x93da857du;
    y ^= y >> 15;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x84651c73u; else y ^= 0x1fe408c3u;
    y -= x >> 7;
    y *= 0x58955541u;
    return y ^ (y >> 16);
}
unsigned f4513(unsigned x)
{
    unsigned y = x * 0xae57c7cbu + 0xca7bcd3bu;
    y ^= y >> 6;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0xa5e08c59u; else y ^= 0xef6ec1b1u;
    y -= x >> 4;
    y *= 0x71129697u;
    return y ^ (y >> 16);
}
unsigned f4514(unsigned x)
{
    unsigned y = x * 0x19488e71u + 0x79eaf5e9u;
    y ^= y >> 10;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xdb2de26fu; else y ^= 0x5c9b1d0fu;
    y -= x >> 1;
    y *= 0xf980219du;
    return y ^ (y >> 16);
}
unsigned f4515(unsigned x)
{
    unsigned y = x * 0x713bd147u + 0x125f9f07u;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xbb950835u; else y ^= 0xd32c865du;
    y -= x >> 1;
    y *= 0x03d3bbd3u;
    return y ^ (y >> 16);
}
unsigned f4516(unsigned x)
{
    unsigned y = x * 0xee5d29cdu + 0x002f2415u;
    y ^= y >> 8;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0xae4ef32bu; else y ^= 0x0230851bu;
    y -= x >> 6;
    y *= 0x851916b9u;
    return y ^ (y >> 16);
}
unsigned f4517(unsigned x)
{
    unsigned y = x * 0xec5ebd83u + 0x16a07c93u;
    y ^= y >> 10;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x34fc04d1u; else y ^= 0xe1a59cc9u;
    y -= x >> 7;
    y *= 0xd5bf2fcfu;
    return y ^ (y >> 16);
}
unsigned f4518(unsigned x)
{
    unsigned y = x * 0x815b9de9u + 0x078f1c01u;
    y ^= y >> 5;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xbc3d6aa7u; else y ^= 0x7f092ce7u;
    y -= x >> 2;
    y *= 0x4440b095u;
    return y ^ (y >> 16);
}
unsigned f4519(unsigned x)
{
    unsigned y = x * 0xdc3d287fu + 0xb7d4d1dfu;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x0f097e2du; else y ^= 0x0d8450f5u;
    y -= x >> 4;
    y *= 0xe47f4e8bu;
    return y ^ (y >> 16);
}
unsigned f4520(unsigned x)
{
    unsigned y = x * 0x823b66c5u + 0xcc32a9adu;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x8a1324e3u; else y ^= 0x882fc073u;
    y -= x >> 1;
    y *= 0x94ea2b31u;
    return y ^ (y >> 16);
}
unsigned f4521(unsigned x)
{
    unsigned y = x * 0xdbd06e3bu + 0x1430caebu;
    y ^= y >> 6;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x135c3049u; else y ^= 0xf4a6aee1u;
    y -= x >> 4;
    y *= 0x57473407u;
    return y ^ (y >> 16);
}
unsigned f4522(unsigned x)
{
    unsigned y = x * 0x8036c061u + 0x702d5919u;
    y ^= y >> 8;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xd6cabddfu; else y ^= 0x71e0abbfu;
    y -= x >> 7;
    y *= 0x45b7828du;
    return y ^ (y >> 16);
}
unsigned f4523(unsigned x)
{
    unsigned y = x * 0x834aaab7u + 0xe59253b7u;
    y ^= y >> 12;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x8b599725u; else y ^= 0xab0a828du;
    y -= x >> 7;
    y *= 0xcd4ebc43u;
    return y ^ (y >> 16);
}
unsigned f4524(unsigned x)
{
    unsigned y = x * 0x6466a6bdu + 0xb7ea7645u;
    y ^= y >> 8;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xbd3b919bu; else y ^= 0x6fd61acbu;
    y -= x >> 6;
    y *= 0x1e5572a9u;
    return y ^ (y >> 16);
}
unsigned f4525(unsigned x)
{
    unsigned y = x * 0x4d92b9f3u + 0xff4d1843u;
    y ^= y >> 8;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0xf809eec1u; else y ^= 0x0b7957f9u;
    y -= x >> 5;
    y *= 0x1f0e833fu;
    return y ^ (y >> 16);
}
unsigned f4526(unsigned x)
{
    unsigned y = x * 0xc91ed5d9u + 0x44590d31u;
    y ^= y >> 10;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xe0d5bc17u; else y ^= 0xe953f997u;
    y -= x >> 5;
    y *= 0x50977785u;
    return y ^ (y >> 16);
}
unsigned f4527(unsigned x)
{
    unsigned y = x * 0x208037efu + 0x97b6848fu;
    y ^= y >> 3;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x0ab4331du; else y ^= 0x19f47b25u;
    y -= x >> 5;
    y *= 0x2e3be4fbu;
    return y ^ (y >> 16);
}
unsigned f4528(unsigned x)
{
    unsigned y = x * 0xea09c9b5u + 0x56d7e9ddu;
    y ^= y >> 3;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xc11e1953u; else y ^= 0xccf3f423u;
    y -= x >> 7;
    y *= 0x4e53cd21u;
    return y ^ (y >> 16);
}
unsigned f4529(unsigned x)
{
    unsigned y = x * 0x13d780abu + 0xc971c49bu;
    y ^= y >> 11;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xda3a2039u; else y ^= 0xc3e0f811u;
    y -= x >> 4;
    y *= 0x2084fd77u;
    return y ^ (y >> 16);
}
unsigned f4530(unsigned x)
{
    unsigned y = x * 0xa904be51u + 0xeae19849u;
    y ^= y >> 13;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x0fea454fu; else y ^= 0x9031766fu;
    y -= x >> 2;
    y *= 0x3fff6f7du;
    return y ^ (y >> 16);
}
unsigned f4531(unsigned x)
{
    unsigned y = x * 0xd305b027u + 0x787bc467u;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x11343215u; else y ^= 0x09f39abdu;
    y -= x >> 3;
    y *= 0x210ca8b3u;
    return y ^ (y >> 16);
}
unsigned f4532(unsigned x)
{
    unsigned y = x * 0xe3bbafadu + 0xb1786475u;
    y ^= y >> 6;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xa65c9c0bu; else y ^= 0x46b5ac7bu;
    y -= x >> 6;
    y *= 0x180a1a99u;
    return y ^ (y >> 16);
}
unsigned f4533(unsigned x)
{
    unsigned y = x * 0xb59ca263u + 0x86f72ff3u;
    y ^= y >> 14;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x90cda4b1u; else y ^= 0x5fdcef29u;
    y -= x >> 2;
    y *= 0x84a682afu;
    return y ^ (y >> 16);
}
unsigned f4534(unsigned x)
{
    unsigned y = x * 0x160559c9u + 0x3a525a61u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x74a03987u; else y ^= 0xfd638247u;
    y -= x >> 4;
    y *= 0xfefa4a75u;
    return y ^ (y >> 16);
}
unsigned f4535(unsigned x)
{
    unsigned y = x * 0x6a8ef35fu + 0x05b8733fu;
    y ^= y >> 11;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xc460740du; else y ^= 0xcdb54155u;
    y -= x >> 1;
    y *= 0xecd2e76bu;
    return y ^ (y >> 16);
}
unsigned f4536(unsigned x)
{
    unsigned y = x * 0x04ff38a5u + 0x56c5460du;
    y ^= y >> 8;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x8864f9c3u; else y ^= 0x4523a3d3u;
    y -= x >> 2;
    y *= 0x94493b11u;
    return y ^ (y >> 16);
}
unsigned f4537(unsigned x)
{
    unsigned y = x * 0xd22bff1bu + 0xcc91ba4bu;
    y ^= y >> 7;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xa1d15c29u; else y ^= 0x1f289d41u;
    y -= x >> 7;
    y *= 0xc57af2e7u;
    return y ^ (y >> 16);
}
unsigned f4538(unsigned x)
{
    unsigned y = x * 0xeee98841u + 0x8272b379u;
    y ^= y >> 14;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x061b78bfu; else y ^= 0x99707d1fu;
    y -= x >> 3;
    y *= 0x3ffee86du;
    return y ^ (y >> 16);
}
unsigned f4539(unsigned x)
{
    unsigned y = x * 0x62dbe197u + 0xa65ef117u;
    y ^= y >> 5;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x12abd905u; else y ^= 0x2c62ceedu;
    y -= x >> 7;
    y *= 0x396c8123u;
    return y ^ (y >> 16);
}
unsigned f4540(unsigned x)
{
    unsigned y = x * 0x7bc3449du + 0xddb3eea5u;
    y ^= y >> 14;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xb0f1127bu; else y ^= 0x0ea23a2bu;
    y -= x >> 6;
    y *= 0x910e0e89u;
    return y ^ (y >> 16);
}
unsigned f4541(unsigned x)
{
    unsigned y = x * 0x349b76d3u + 0xfcd1c3a3u;
    y ^= y >> 9;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x41fe26a1u; else y ^= 0x08bb6259u;
    y -= x >> 4;
    y *= 0x79962e1fu;
    return y ^ (y >> 16);
}
unsigned f4542(unsigned x)
{
    unsigned y = x * 0x6aa629b9u + 0x05c60391u;
    y ^= y >> 11;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x5d8be2f7u; else y ^= 0x73fac6f7u;
    y -= x >> 4;
    y *= 0x64702965u;
    return y ^ (y >> 16);
}
unsigned f4543(unsigned x)
{
    unsigned y = x * 0x8f385acfu + 0xaffd9defu;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x0af540fdu; else y ^= 0xa321a385u;
    y -= x >> 1;
    y *= 0xf30355dbu;
    return y ^ (y >> 16);
}
unsigned f4544(unsigned x)
{
    unsigned y = x * 0xb7e2b395u + 0xd6b5be3du;
    y ^= y >> 8;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x6b86c633u; else y ^= 0xd571cf83u;
    y -= x >> 5;
    y *= 0x51017501u;
    return y ^ (y >> 16);
}
unsigned f4545(unsigned x)
{
    unsigned y = x * 0x974ce98bu + 0x85a3abfbu;
    y ^= y >> 3;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x8438e419u; else y ^= 0x24489e71u;
    y -= x >> 7;
    y *= 0xcf981457u;
    return y ^ (y >> 16);
}
unsigned f4546(unsigned x)
{
    unsigned y = x * 0xb7dc1e31u + 0xe30baaa9u;
    y ^= y >> 10;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x21ad582fu; else y ^= 0x0940bfcfu;
    y -= x >> 6;
    y *= 0x941ced5du;
    return y ^ (y >> 16);
}
unsigned f4547(unsigned x)
{
    unsigned y = x * 0x75fc3f07u + 0x5c3ed9c7u;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x64078bf5u; else y ^= 0x16931f1du;
    y -= x >> 1;
    y *= 0xdd8d4593u;
    return y ^ (y >> 16);
}
unsigned f4548(unsigned x)
{
    unsigned y = x * 0x62a4658du + 0x2d3814d5u;
    y ^= y >> 7;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x88f7f4ebu; else y ^= 0xb52ec3dbu;
    y -= x >> 5;
    y *= 0x7af84e79u;
    return y ^ (y >> 16);
}
unsigned f4549(unsigned x)
{
    unsigned y = x * 0x176e3743u + 0x0dcfd353u;
    y ^= y >> 7;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xb9127491u; else y ^= 0x23bfb189u;
    y -= x >> 3;
    y *= 0xb9ac858fu;
    return y ^ (y >> 16);
}
unsigned f4550(unsigned x)
{
    unsigned y = x * 0xcc5845a9u + 0x6ebf08c1u;
    y ^= y >> 14;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x2247b867u; else y ^= 0xf79cc7a7u;
    y -= x >> 5;
    y *= 0x04c01455u;
    return y ^ (y >> 16);
}
unsigned f4551(unsigned x)
{
    unsigned y = x * 0x5c0b6e3fu + 0xae69049fu;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x341999edu; else y ^= 0xf454a1b5u;
    y -= x >> 5;
    y *= 0xd84c304bu;
    return y ^ (y >> 16);
}
unsigned f4552(unsigned x)
{
    unsigned y = x * 0x863b3a85u + 0xf924526du;
    y ^= y >> 7;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x92e27ea3u; else y ^= 0xa0517733u;
    y -= x >> 2;
    y *= 0x39737af1u;
    return y ^ (y >> 16);
}
unsigned f4553(unsigned x)
{
    unsigned y = x * 0x58793ffbu + 0x927a99abu;
    y ^= y >> 14;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0xfe47b809u; else y ^= 0x7ccbfba1u;
    y -= x >> 6;
    y *= 0xc90b61c7u;
    return y ^ (y >> 16);
}
unsigned f4554(unsigned x)
{
    unsigned y = x * 0x64938021u + 0xfc977dd9u;
    y ^= y >> 11;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x23aee39fu; else y ^= 0xa5053e7fu;
    y -= x >> 5;
    y *= 0x71807e4du;
    return y ^ (y >> 16);
}
unsigned f4555(unsigned x)
{
    unsigned y = x * 0x0055c877u + 0x48de7e77u;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xd84e4ae5u; else y ^= 0xc47f8b4du;
    y -= x >> 6;
    y *= 0xd14df603u;
    return y ^ (y >> 16);
}
unsigned f4556(unsigned x)
{
    unsigned y = x * 0xe546127du + 0xc05fd705u;
    y ^= y >> 7;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xaf30435bu; else y ^= 0x3dae498bu;
    y -= x >> 4;
    y *= 0x8a1fda69u;
    return y ^ (y >> 16);
}
unsigned f4557(unsigned x)
{
    unsigned y = x * 0x57b3e3b3u + 0x74a45f03u;
    y ^= y >> 15;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xfe418e81u; else y ^= 0xf254dcb9u;
    y -= x >> 6;
    y *= 0xb97888ffu;
    return y ^ (y >> 16);
}
unsigned f4558(unsigned x)
{
    unsigned y = x * 0x3332ad99u + 0x190869f1u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x5a42b9d7u; else y ^= 0xd48c8457u;
    y -= x >> 7;
    y *= 0xc2710b45u;
    return y ^ (y >> 16);
}
unsigned f4559(unsigned x)
{
    unsigned y = x * 0x07572dafu + 0x329da74fu;
    y ^= y >> 8;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x0c347eddu; else y ^= 0x2b293be5u;
    y -= x >> 7;
    y *= 0x68ec76bbu;
    return y ^ (y >> 16);
}
unsigned f4560(unsigned x)
{
    unsigned y = x * 0x824fcd75u + 0x284c029du;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x33972313u; else y ^= 0xb5f59ae3u;
    y -= x >> 7;
    y *= 0xbd564ce1u;
    return y ^ (y >> 16);
}
unsigned f4561(unsigned x)
{
    unsigned y = x * 0xefb0026bu + 0x76a9835bu;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0xdf94d7f9u; else y ^= 0x8dfdb4d1u;
    y -= x >> 1;
    y *= 0xacc3db37u;
    return y ^ (y >> 16);
}
unsigned f4562(unsigned x)
{
    unsigned y = x * 0x4086ae11u + 0x32c12d09u;
    y ^= y >> 11;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x95ef1b0fu; else y ^= 0x2be0f92fu;
    y -= x >> 6;
    y *= 0xe4109b3du;
    return y ^ (y >> 16);
}
unsigned f4563(unsigned x)
{
    unsigned y = x * 0x16977de7u + 0x8cc0df27u;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x314715d5u; else y ^= 0x59e3137du;
    y -= x >> 4;
    y *= 0x454d9273u;
    return y ^ (y >> 16);
}
unsigned f4564(unsigned x)
{
    unsigned y = x * 0x574f4b6du + 0x17463535u;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xe918fdcbu; else y ^= 0x7133cb3bu;
    y -= x >> 2;
    y *= 0x259bb259u;
    return y ^ (y >> 16);
}
unsigned f4565(unsigned x)
{
    unsigned y = x * 0x0bcb7c23u + 0xa9c266b3u;
    y ^= y >> 6;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x64827471u; else y ^= 0x09a5e3e9u;
    y -= x >> 5;
    y *= 0x1649386fu;
    return y ^ (y >> 16);
}
unsigned f4566(unsigned x)
{
    unsigned y = x * 0x7a0c6189u + 0xb42d2721u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x1dabe747u; else y ^= 0xa8ccfd07u;
    y -= x >> 1;
    y *= 0xceca0e35u;
    return y ^ (y >> 16);
}
unsigned f4567(unsigned x)
{
    unsigned y = x * 0xa02a991fu + 0x37fe85ffu;
    y ^= y >> 9;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xc66cefcdu; else y ^= 0xf13a7215u;
    y -= x >> 7;
    y *= 0x15e3292bu;
    return y ^ (y >> 16);
}
unsigned f4568(unsigned x)
{
    unsigned y = x * 0x3d276c65u + 0x4627cecdu;
    y ^= y >> 15;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xff83b383u; else y ^= 0xc4513a93u;
    y -= x >> 2;
    y *= 0xf720ead1u;
    return y ^ (y >> 16);
}
unsigned f4569(unsigned x)
{
    unsigned y = x * 0x8bb030dbu + 0x4b83690bu;
    y ^= y >> 10;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x3a7743e9u; else y ^= 0xa8e8ca01u;
    y -= x >> 6;
    y *= 0x567080a7u;
    return y ^ (y >> 16);
}
unsigned f4570(unsigned x)
{
    unsigned y = x * 0x71eca801u + 0x8cf3b839u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x3afcfe7fu; else y ^= 0x06b6efdfu;
    y -= x >> 3;
    y *= 0xbe74442du;
    return y ^ (y >> 16);
}
unsigned f4571(unsigned x)
{
    unsigned y = x * 0x5e305f57u + 0x6a28fbd7u;
    y ^= y >> 9;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0x0f78ecc5u; else y ^= 0x5238b7adu;
    y -= x >> 6;
    y *= 0x46eb1ae3u;
    return y ^ (y >> 16);
}
unsigned f4572(unsigned x)
{
    unsigned y = x * 0x0327105du + 0x41c62f65u;
    y ^= y >> 4;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xb0f1243bu; else y ^= 0x8e9248ebu;
    y -= x >> 4;
    y *= 0x5742d649u;
    return y ^ (y >> 16);
}
unsigned f4573(unsigned x)
{
    unsigned y = x * 0xd6d40093u + 0x935cea63u;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0x798c2661u; else y ^= 0x829dc719u;
    y -= x >> 6;
    y *= 0x062d93dfu;
    return y ^ (y >> 16);
}
unsigned f4574(unsigned x)
{
    unsigned y = x * 0x4e7c6179u + 0x2b784051u;
    y ^= y >> 5;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x757240b7u; else y ^= 0x142131b7u;
    y -= x >> 6;
    y *= 0x99d21d25u;
    return y ^ (y >> 16);
}
unsigned f4575(unsigned x)
{
    unsigned y = x * 0x7e54b08fu + 0x33aea0afu;
    y ^= y >> 9;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000080u) y += 0xeca9ecbdu; else y ^= 0x5fe34445u;
    y -= x >> 5;
    y *= 0x64ef479bu;
    return y ^ (y >> 16);
}
unsigned f4576(unsigned x)
{
    unsigned y = x * 0xb6891755u + 0xdc72b6fdu;
    y ^= y >> 8;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x95472ff3u; else y ^= 0xc7175643u;
    y -= x >> 6;
    y *= 0x9c0a54c1u;
    return y ^ (y >> 16);
}
unsigned f4577(unsigned x)
{
    unsigned y = x * 0x1ff8cb4bu + 0x701b4abbu;
    y ^= y >> 13;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x5405fbd9u; else y ^= 0x3a583b31u;
    y -= x >> 2;
    y *= 0xf2805217u;
    return y ^ (y >> 16);
}
unsigned f4578(unsigned x)
{
    unsigned y = x * 0xe9bc6df1u + 0xe65a1f69u;
    y ^= y >> 5;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x7e278defu; else y ^= 0xf82a228fu;
    y -= x >> 2;
    y *= 0x8a12791du;
    return y ^ (y >> 16);
}
unsigned f4579(unsigned x)
{
    unsigned y = x * 0x7d4f6cc7u + 0xf519d487u;
    y ^= y >> 6;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xe22acfb5u; else y ^= 0xb0bb77ddu;
    y -= x >> 1;
    y *= 0x30458f53u;
    return y ^ (y >> 16);
}
unsigned f4580(unsigned x)
{
    unsigned y = x * 0x19f4614du + 0x0f7ac595u;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xa5b7b6abu; else y ^= 0xfa5cc29bu;
    y -= x >> 1;
    y *= 0xbbac4639u;
    return y ^ (y >> 16);
}
unsigned f4581(unsigned x)
{
    unsigned y = x * 0x58ac7103u + 0x3566ea13u;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000800u) y += 0xf5d5a451u; else y ^= 0x29e78649u;
    y -= x >> 1;
    y *= 0xc7f49b4fu;
    return y ^ (y >> 16);
}
unsigned f4582(unsigned x)
{
    unsigned y = x * 0x20d9ad69u + 0xd5f4b581u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xcb44c627u; else y ^= 0x680c2267u;
    y -= x >> 4;
    y *= 0xc2503815u;
    return y ^ (y >> 16);
}
unsigned f4583(unsigned x)
{
    unsigned y = x * 0xb26473ffu + 0xc490f75fu;
    y ^= y >> 7;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x4f9275adu; else y ^= 0x303eb275u;
    y -= x >> 4;
    y *= 0x608fd20bu;
    return y ^ (y >> 16);
}
unsigned f4584(unsigned x)
{
    unsigned y = x * 0x4cfbce45u + 0x4ca7bb2du;
    y ^= y >> 7;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xf0409863u; else y ^= 0xb7baedf3u;
    y -= x >> 4;
    y *= 0xec098ab1u;
    return y ^ (y >> 16);
}
unsigned f4585(unsigned x)
{
    unsigned y = x * 0xd4c8d1bbu + 0x3944286bu;
    y ^= y >> 15;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x9417ffc9u; else y ^= 0xfad70861u;
    y -= x >> 1;
    y *= 0x6e224f87u;
    return y ^ (y >> 16);
}
unsigned f4586(unsigned x)
{
    unsigned y = x * 0x53acffe1u + 0x1ddf6299u;
    y ^= y >> 6;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0xe37dc95fu; else y ^= 0xcc9d913fu;
    y -= x >> 7;
    y *= 0x77123a0du;
    return y ^ (y >> 16);
}
unsigned f4587(unsigned x)
{
    unsigned y = x * 0x8ae3a637u + 0xc3566937u;
    y ^= y >> 6;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0xd763bea5u; else y ^= 0x3066540du;
    y -= x >> 7;
    y *= 0x183befc3u;
    return y ^ (y >> 16);
}
unsigned f4588(unsigned x)
{
    unsigned y = x * 0xa39e3e3du + 0x3fbef7c5u;
    y ^= y >> 15;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0xfb2bb51bu; else y ^= 0xeee6384bu;
    y -= x >> 1;
    y *= 0x722f0229u;
    return y ^ (y >> 16);
}
unsigned f4589(unsigned x)
{
    unsigned y = x * 0x9df3cd73u + 0x619365c3u;
    y ^= y >> 13;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x08000000u) y += 0xac95ee41u; else y ^= 0xafee2179u;
    y -= x >> 4;
    y *= 0x132d4ebfu;
    return y ^ (y >> 16);
}
unsigned f4590(unsigned x)
{
    unsigned y = x * 0x143b4559u + 0xa66d86b1u;
    y ^= y >> 7;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x59927797u; else y ^= 0x57d0cf17u;
    y -= x >> 4;
    y *= 0x05cb5f05u;
    return y ^ (y >> 16);
}
unsigned f4591(unsigned x)
{
    unsigned y = x * 0x75a8e36fu + 0x63488a0fu;
    y ^= y >> 9;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0xf68d8a9du; else y ^= 0xeb27bca5u;
    y -= x >> 5;
    y *= 0x0803c87bu;
    return y ^ (y >> 16);
}
unsigned f4592(unsigned x)
{
    unsigned y = x * 0xadc69135u + 0x0001db5du;
    y ^= y >> 11;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xd88eecd3u; else y ^= 0x3d6f01a3u;
    y -= x >> 3;
    y *= 0xa1d58ca1u;
    return y ^ (y >> 16);
}
unsigned f4593(unsigned x)
{
    unsigned y = x * 0x771f442bu + 0xa191021bu;
    y ^= y >> 12;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x75444fb9u; else y ^= 0x1eb03191u;
    y -= x >> 2;
    y *= 0xe74578f7u;
    return y ^ (y >> 16);
}
unsigned f4594(unsigned x)
{
    unsigned y = x * 0x06355dd1u + 0x462e81c9u;
    y ^= y >> 3;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x77ceb0cfu; else y ^= 0x0a343befu;
    y -= x >> 5;
    y *= 0x4c5a86fdu;
    return y ^ (y >> 16);
}
unsigned f4595(unsigned x)
{
    unsigned y = x * 0x7e9c0ba7u + 0x9c61b9e7u;
    y ^= y >> 4;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xcbeab995u; else y ^= 0x73f44c3du;
    y -= x >> 1;
    y *= 0x426d3c33u;
    return y ^ (y >> 16);
}
unsigned f4596(unsigned x)
{
    unsigned y = x * 0x6ecba72du + 0xb1adc5f5u;
    y ^= y >> 14;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xe9cc1f8bu; else y ^= 0x2c41a9fbu;
    y -= x >> 7;
    y *= 0x0ce20a19u;
    return y ^ (y >> 16);
}
unsigned f4597(unsigned x)
{
    unsigned y = x * 0x900915e3u + 0x67555d73u;
    y ^= y >> 6;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x7bc40431u; else y ^= 0xd8dc98a9u;
    y -= x >> 2;
    y *= 0x8826ae2fu;
    return y ^ (y >> 16);
}
unsigned f4598(unsigned x)
{
    unsigned y = x * 0xee782949u + 0x5b6db3e1u;
    y ^= y >> 8;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x9b8a5507u; else y ^= 0xa87237c7u;
    y -= x >> 6;
    y *= 0x308a91f5u;
    return y ^ (y >> 16);
}
unsigned f4599(unsigned x)
{
    unsigned y = x * 0x9a30fedfu + 0x123858bfu;
    y ^= y >> 14;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x0fc22b8du; else y ^= 0x193962d5u;
    y -= x >> 5;
    y *= 0xbf4a2aebu;
    return y ^ (y >> 16);
}
unsigned f4600(unsigned x)
{
    unsigned y = x * 0xc4f06025u + 0x977c178du;
    y ^= y >> 5;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x53112d43u; else y ^= 0x5d269153u;
    y -= x >> 2;
    y *= 0xe2e55a91u;
    return y ^ (y >> 16);
}
unsigned f4601(unsigned x)
{
    unsigned y = x * 0xe8bb229bu + 0xf954d7cbu;
    y ^= y >> 7;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x74e1eba9u; else y ^= 0x85eeb6c1u;
    y -= x >> 4;
    y *= 0x1c98ce67u;
    return y ^ (y >> 16);
}
unsigned f4602(unsigned x)
{
    unsigned y = x * 0xf28c87c1u + 0xd5b27cf9u;
    y ^= y >> 11;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x40a9443fu; else y ^= 0xa0d1229fu;
    y -= x >> 5;
    y *= 0x57925fedu;
    return y ^ (y >> 16);
}
unsigned f4603(unsigned x)
{
    unsigned y = x * 0xa0e79d17u + 0x297ec697u;
    y ^= y >> 7;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x3b46c085u; else y ^= 0x35e0606du;
    y -= x >> 1;
    y *= 0x8f3874a3u;
    return y ^ (y >> 16);
}
unsigned f4604(unsigned x)
{
    unsigned y = x * 0x00e39c1du + 0x94223025u;
    y ^= y >> 3;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x1ed7f5fbu; else y ^= 0xa84217abu;
    y -= x >> 1;
    y *= 0x809c5e09u;
    return y ^ (y >> 16);
}
unsigned f4605(unsigned x)
{
    unsigned y = x * 0x650b4a53u + 0xc3dfd123u;
    y ^= y >> 11;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x3c16e621u; else y ^= 0xac9debd9u;
    y -= x >> 4;
    y *= 0x1fefb99fu;
    return y ^ (y >> 16);
}
unsigned f4606(unsigned x)
{
    unsigned y = x * 0x08275939u + 0xaf403d11u;
    y ^= y >> 3;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xbd1b5e77u; else y ^= 0xe0b35c77u;
    y -= x >> 5;
    y *= 0x0d94d0e5u;
    return y ^ (y >> 16);
}
unsigned f4607(unsigned x)
{
    unsigned y = x * 0xfacbc64fu + 0x0d83636fu;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0xe017587du; else y ^= 0x72cea505u;
    y -= x >> 3;
    y *= 0xbf21f95bu;
    return y ^ (y >> 16);
}
unsigned f4608(unsigned x)
{
    unsigned y = x * 0xad403b15u + 0x1bd16fbdu;
    y ^= y >> 5;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0x116659b3u; else y ^= 0x29949d03u;
    y -= x >> 3;
    y *= 0x2f6ff481u;
    return y ^ (y >> 16);
}
unsigned f4609(unsigned x)
{
    unsigned y = x * 0x901b6d0bu + 0x96a2a97bu;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x0307d399u; else y ^= 0xec5d97f1u;
    y -= x >> 2;
    y *= 0xdd8b4fd7u;
    return y ^ (y >> 16);
}
unsigned f4610(unsigned x)
{
    unsigned y = x * 0x94a97db1u + 0xd6965429u;
    y ^= y >> 3;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xac5c83afu; else y ^= 0x9a17454fu;
    y -= x >> 2;
    y *= 0x5d20c4ddu;
    return y ^ (y >> 16);
}
unsigned f4611(unsigned x)
{
    unsigned y = x * 0xfaf55a87u + 0xa5b08f47u;
    y ^= y >> 8;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x2fbed375u; else y ^= 0x7865909du;
    y -= x >> 2;
    y *= 0xebbc9913u;
    return y ^ (y >> 16);
}
unsigned f4612(unsigned x)
{
    unsigned y = x * 0x860d1d0du + 0x95b73655u;
    y ^= y >> 7;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x2c4e386bu; else y ^= 0x3e7a815bu;
    y -= x >> 5;
    y *= 0x14f4fdf9u;
    return y ^ (y >> 16);
}
unsigned f4613(unsigned x)
{
    unsigned y = x * 0x0fd96ac3u + 0xd225c0d3u;
    y ^= y >> 15;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xb1059411u; else y ^= 0xa6dd1b09u;
    y -= x >> 4;
    y *= 0x9c57710fu;
    return y ^ (y >> 16);
}
unsigned f4614(unsigned x)
{
    unsigned y = x * 0x3c9fd529u + 0x87f02241u;
    y ^= y >> 3;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x0af493e7u; else y ^= 0xf9173d27u;
    y -= x >> 3;
    y *= 0x56b11bd5u;
    return y ^ (y >> 16);
}
unsigned f4615(unsigned x)
{
    unsigned y = x * 0xeb0839bfu + 0x7b0caa1fu;
    y ^= y >> 11;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xb334116du; else y ^= 0x10028335u;
    y -= x >> 6;
    y *= 0x850a33cbu;
    return y ^ (y >> 16);
}
unsigned f4616(unsigned x)
{
    unsigned y = x * 0xa03d2205u + 0x2d7ce3edu;
    y ^= y >> 13;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xe1ed7223u; else y ^= 0x732c24b3u;
    y -= x >> 2;
    y *= 0x526c5a71u;
    return y ^ (y >> 16);
}
unsigned f4617(unsigned x)
{
    unsigned y = x * 0xc87f237bu + 0x854d772bu;
    y ^= y >> 6;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000008u) y += 0x728d0789u; else y ^= 0x1987d521u;
    y -= x >> 1;
    y *= 0x7a4bfd47u;
    return y ^ (y >> 16);
}
unsigned f4618(unsigned x)
{
    unsigned y = x * 0xe3433fa1u + 0x16c50759u;
    y ^= y >> 15;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0x01f76f1fu; else y ^= 0xc969a3ffu;
    y -= x >> 3;
    y *= 0x882cb5cdu;
    return y ^ (y >> 16);
}
unsigned f4619(unsigned x)
{
    unsigned y = x * 0xc6b443f7u + 0x8dba13f7u;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x3259f265u; else y ^= 0xb57edccdu;
    y -= x >> 5;
    y *= 0xc1d8a983u;
    return y ^ (y >> 16);
}
unsigned f4620(unsigned x)
{
    unsigned y = x * 0xc12f29fdu + 0x14c7d885u;
    y ^= y >> 7;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xf8ede6dbu; else y ^= 0x603de70bu;
    y -= x >> 5;
    y *= 0x5442e9e9u;
    return y ^ (y >> 16);
}
unsigned f4621(unsigned x)
{
    unsigned y = x * 0xb0127733u + 0x7ada2c83u;
    y ^= y >> 9;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0x78c70e01u; else y ^= 0xe7052639u;
    y -= x >> 1;
    y *= 0xf7ecd47fu;
    return y ^ (y >> 16);
}
unsigned f4622(unsigned x)
{
    unsigned y = x * 0xd9f89d19u + 0x27486371u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x6284f557u; else y ^= 0x0be0d9d7u;
    y -= x >> 5;
    y *= 0xa46672c5u;
    return y ^ (y >> 16);
}
unsigned f4623(unsigned x)
{
    unsigned y = x * 0xa735592fu + 0x1a772ccfu;
    y ^= y >> 5;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xcb7f565du; else y ^= 0x98affd65u;
    y -= x >> 3;
    y *= 0x4341da3bu;
    return y ^ (y >> 16);
}
unsigned f4624(unsigned x)
{
    unsigned y = x * 0xe62e14f5u + 0x34b9741du;
    y ^= y >> 11;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x1fc57693u; else y ^= 0x78202863u;
    y -= x >> 7;
    y *= 0x51918c61u;
    return y ^ (y >> 16);
}
unsigned f4625(unsigned x)
{
    unsigned y = x * 0x51e545ebu + 0x36e840dbu;
    y ^= y >> 4;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0xe9088779u; else y ^= 0x10b86e51u;
    y -= x >> 2;
    y *= 0x33c9d6b7u;
    return y ^ (y >> 16);
}
unsigned f4626(unsigned x)
{
    unsigned y = x * 0x3fd0cd91u + 0x57e99689u;
    y ^= y >> 12;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xd149068fu; else y ^= 0x7beb3eafu;
    y -= x >> 7;
    y *= 0x5a9d32bdu;
    return y ^ (y >> 16);
}
unsigned f4627(unsigned x)
{
    unsigned y = x * 0xded35967u + 0x501e54a7u;
    y ^= y >> 4;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x3adf1d55u; else y ^= 0x0ee744fdu;
    y -= x >> 2;
    y *= 0x682ba5f3u;
    return y ^ (y >> 16);
}
unsigned f4628(unsigned x)
{
    unsigned y = x * 0xfbf0c2edu + 0x4f6f16b5u;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x3036014bu; else y ^= 0xc49f48bbu;
    y -= x >> 2;
    y *= 0xfb9d21d9u;
    return y ^ (y >> 16);
}
unsigned f4629(unsigned x)
{
    unsigned y = x * 0x02156fa3u + 0xe4701433u;
    y ^= y >> 12;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0xfc5253f1u; else y ^= 0x60410d69u;
    y -= x >> 3;
    y *= 0xd5fee3efu;
    return y ^ (y >> 16);
}
unsigned f4630(unsigned x)
{
    unsigned y = x * 0x9108b109u + 0x5ad400a1u;
    y ^= y >> 15;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xa1fb82c7u; else y ^= 0x05133287u;
    y -= x >> 1;
    y *= 0x5dfbd5b5u;
    return y ^ (y >> 16);
}
unsigned f4631(unsigned x)
{
    unsigned y = x * 0xc462249fu + 0xf525eb7fu;
    y ^= y >> 6;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x5220274du; else y ^= 0x74721395u;
    y -= x >> 5;
    y *= 0x50c7ecabu;
    return y ^ (y >> 16);
}
unsigned f4632(unsigned x)
{
    unsigned y = x * 0xc61a13e5u + 0x9182204du;
    y ^= y >> 12;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x22cd6703u; else y ^= 0x9463a813u;
    y -= x >> 4;
    y *= 0x5d568a51u;
    return y ^ (y >> 16);
}
unsigned f4633(unsigned x)
{
    unsigned y = x * 0xc10cd45bu + 0x32c6068bu;
    y ^= y >> 11;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x4ed15369u; else y ^= 0x40fa6381u;
    y -= x >> 2;
    y *= 0xabb3dc27u;
    return y ^ (y >> 16);
}
unsigned f4634(unsigned x)
{
    unsigned y = x * 0x66892781u + 0x7f6f01b9u;
    y ^= y >> 8;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x62e049ffu; else y ^= 0x287f155fu;
    y -= x >> 6;
    y *= 0x9d193badu;
    return y ^ (y >> 16);
}
unsigned f4635(unsigned x)
{
    unsigned y = x * 0x2ec19ad7u + 0xfd205157u;
    y ^= y >> 5;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x9fd55445u; else y ^= 0x7e19c92du;
    y -= x >> 3;
    y *= 0x92148e63u;
    return y ^ (y >> 16);
}
unsigned f4636(unsigned x)
{
    unsigned y = x * 0xf6b8e7ddu + 0x9387f0e5u;
    y ^= y >> 15;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xb26587bbu; else y ^= 0x1871a66bu;
    y -= x >> 7;
    y *= 0xeadaa5c9u;
    return y ^ (y >> 16);
}
unsigned f4637(unsigned x)
{
    unsigned y = x * 0xcf015413u + 0x231a77e3u;
    y ^= y >> 12;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x5f5e65e1u; else y ^= 0x097bd099u;
    y -= x >> 2;
    y *= 0xf29c9f5fu;
    return y ^ (y >> 16);
}
unsigned f4638(unsigned x)
{
    unsigned y = x * 0x656710f9u + 0xabddf9d1u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x18473c37u; else y ^= 0x52714737u;
    y -= x >> 1;
    y *= 0xa97844a5u;
    return y ^ (y >> 16);
}
unsigned f4639(unsigned x)
{
    unsigned y = x * 0xa05d9c0fu + 0x0e3be62fu;
    y ^= y >> 10;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x46fd843du; else y ^= 0xfaa3c5c5u;
    y -= x >> 2;
    y *= 0x995b6b1bu;
    return y ^ (y >> 16);
}
unsigned f4640(unsigned x)
{
    unsigned y = x * 0x75c81ed5u + 0xcb91e87du;
    y ^= y >> 12;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0xafa44373u; else y ^= 0xf1a9a3c3u;
    y -= x >> 3;
    y *= 0xc0f25441u;
    return y ^ (y >> 16);
}
unsigned f4641(unsigned x)
{
    unsigned y = x * 0xef74cecbu + 0xc5f9c83bu;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x3efe6b59u; else y ^= 0xb518b4b1u;
    y -= x >> 3;
    y *= 0x54790d97u;
    return y ^ (y >> 16);
}
unsigned f4642(unsigned x)
{
    unsigned y = x * 0x5e634d71u + 0xc68048e9u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x280c396fu; else y ^= 0x1fc8280fu;
    y -= x >> 4;
    y *= 0x4f07d09du;
    return y ^ (y >> 16);
}
unsigned f4643(unsigned x)
{
    unsigned y = x * 0x22ae0847u + 0xf6c30a07u;
    y ^= y >> 3;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x06839735u; else y ^= 0x0451695du;
    y -= x >> 6;
    y *= 0xbfb262d3u;
    return y ^ (y >> 16);
}
unsigned f4644(unsigned x)
{
    unsigned y = x * 0xd8ae98cdu + 0x6ead6715u;
    y ^= y >> 12;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x047b7a2bu; else y ^= 0xae48001bu;
    y -= x >> 3;
    y *= 0x149275b9u;
    return y ^ (y >> 16);
}
unsigned f4645(unsigned x)
{
    unsigned y = x * 0x5cb52483u + 0xe8cc5793u;
    y ^= y >> 9;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x706243d1u; else y ^= 0x0d606fc9u;
    y -= x >> 7;
    y *= 0x929506cfu;
    return y ^ (y >> 16);
}
unsigned f4646(unsigned x)
{
    unsigned y = x * 0x9d6abce9u + 0x8f714f01u;
    y ^= y >> 9;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0xf51721a7u; else y ^= 0x937e17e7u;
    y -= x >> 3;
    y *= 0x5ba2bf95u;
    return y ^ (y >> 16);
}
unsigned f4647(unsigned x)
{
    unsigned y = x * 0xd1b6bf7fu + 0x129c1cdfu;
    y ^= y >> 7;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x70be6d2du; else y ^= 0xa26013f5u;
    y -= x >> 4;
    y *= 0x0d7b558bu;
    return y ^ (y >> 16);
}
unsigned f4648(unsigned x)
{
    unsigned y = x * 0x09bf35c5u + 0xc263ccadu;
    y ^= y >> 9;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x67a90be3u; else y ^= 0x37651b73u;
    y -= x >> 6;
    y *= 0xd25bea31u;
    return y ^ (y >> 16);
}
unsigned f4649(unsigned x)
{
    unsigned y = x * 0x6b5c353bu + 0xb35685ebu;
    y ^= y >> 15;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0xf766cf49u; else y ^= 0x439e61e1u;
    y -= x >> 4;
    y *= 0xe1486b07u;
    return y ^ (y >> 16);
}
unsigned f4650(unsigned x)
{
    unsigned y = x * 0x69163f61u + 0xea086c19u;
    y ^= y >> 9;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0x2adbd4dfu; else y ^= 0x3c2976bfu;
    y -= x >> 1;
    y *= 0x968ff18du;
    return y ^ (y >> 16);
}
unsigned f4651(unsigned x)
{
    unsigned y = x * 0x1787a1b7u + 0xa0c97eb7u;
    y ^= y >> 4;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x52f0e625u; else y ^= 0xda89258du;
    y -= x >> 2;
    y *= 0xade42343u;
    return y ^ (y >> 16);
}
unsigned f4652(unsigned x)
{
    unsigned y = x * 0x1fb8d5bdu + 0xde3a7945u;
    y ^= y >> 3;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xc036d89bu; else y ^= 0x2e7555cbu;
    y -= x >> 6;
    y *= 0x6e1b91a9u;
    return y ^ (y >> 16);
}
unsigned f4653(unsigned x)
{
    unsigned y = x * 0xddcfe0f3u + 0x3538b343u;
    y ^= y >> 3;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x9894edc1u; else y ^= 0xfa59eaf9u;
    y -= x >> 7;
    y *= 0xf3771a3fu;
    return y ^ (y >> 16);
}
unsigned f4654(unsigned x)
{
    unsigned y = x * 0xb22ab4d9u + 0x96590031u;
    y ^= y >> 7;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0xb8da3317u; else y ^= 0x497ca497u;
    y -= x >> 7;
    y *= 0xe8024685u;
    return y ^ (y >> 16);
}
unsigned f4655(unsigned x)
{
    unsigned y = x * 0x97bc8eefu + 0x08e98f8fu;
    y ^= y >> 5;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000080u) y += 0x4cc9e21du; else y ^= 0x3281fe25u;
    y -= x >> 4;
    y *= 0x1266abfbu;
    return y ^ (y >> 16);
}
unsigned f4656(unsigned x)
{
    unsigned y = x * 0x654658b5u + 0xdd32ccddu;
    y ^= y >> 15;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x38fac053u; else y ^= 0x3ac90f23u;
    y -= x >> 5;
    y *= 0xe24a4c21u;
    return y ^ (y >> 16);
}
unsigned f4657(unsigned x)
{
    unsigned y = x * 0xe7c207abu + 0xe36f3f9bu;
    y ^= y >> 12;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x48a17f39u; else y ^= 0xbed66b11u;
    y -= x >> 4;
    y *= 0xb610f477u;
    return y ^ (y >> 16);
}
unsigned f4658(unsigned x)
{
    unsigned y = x * 0xf318fd51u + 0x5ab26b49u;
    y ^= y >> 6;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x7e1e1c4fu; else y ^= 0x91c6016fu;
    y -= x >> 7;
    y *= 0xb0989e7du;
    return y ^ (y >> 16);
}
unsigned f4659(unsigned x)
{
    unsigned y = x * 0xcafd6727u + 0x10b6af67u;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x97e44115u; else y ^= 0xa17bfdbdu;
    y -= x >> 4;
    y *= 0xc648cfb3u;
    return y ^ (y >> 16);
}
unsigned f4660(unsigned x)
{
    unsigned y = x * 0x907e9eadu + 0x7f4a2775u;
    y ^= y >> 10;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0x0416a30bu; else y ^= 0x470ca77bu;
    y -= x >> 6;
    y *= 0xdf8cf999u;
    return y ^ (y >> 16);
}
unsigned f4661(unsigned x)
{
    unsigned y = x * 0xe1b08963u + 0x05d28af3u;
    y ^= y >> 14;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xcbed63b1u; else y ^= 0xf2934229u;
    y -= x >> 2;
    y *= 0xbb91d9afu;
    return y ^ (y >> 16);
}
unsigned f4662(unsigned x)
{
    unsigned y = x * 0x3f7df8c9u + 0x9d200d61u;
    y ^= y >> 10;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x02000000u) y += 0xa4bf7087u; else y ^= 0x876fed47u;
    y -= x >> 1;
    y *= 0x50ddd975u;
    return y ^ (y >> 16);
}
unsigned f4663(unsigned x)
{
    unsigned y = x * 0x4a7e0a5fu + 0x01873e3fu;
    y ^= y >> 6;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xff46e30du; else y ^= 0xf1a48455u;
    y -= x >> 1;
    y *= 0xf21c6e6bu;
    return y ^ (y >> 16);
}
unsigned f4664(unsigned x)
{
    unsigned y = x * 0x2a6487a5u + 0x3af9e90du;
    y ^= y >> 5;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xce7860c3u; else y ^= 0xaec87ed3u;
    y -= x >> 6;
    y *= 0x2c347a11u;
    return y ^ (y >> 16);
}
unsigned f4665(unsigned x)
{
    unsigned y = x * 0xac65461bu + 0x1496f54bu;
    y ^= y >> 9;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x86057b29u; else y ^= 0x24cbd041u;
    y -= x >> 5;
    y *= 0x5781a9e7u;
    return y ^ (y >> 16);
}
unsigned f4666(unsigned x)
{
    unsigned y = x * 0x83a28741u + 0x6ce94679u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0xad620fbfu; else y ^= 0x1e80c81fu;
    y -= x >> 4;
    y *= 0xe0c8d76du;
    return y ^ (y >> 16);
}
unsigned f4667(unsigned x)
{
    unsigned y = x * 0xcb7e5897u + 0xbdcd9c17u;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x06e4a805u; else y ^= 0x91a4f1edu;
    y -= x >> 5;
    y *= 0x8f3f6823u;
    return y ^ (y >> 16);
}
unsigned f4668(unsigned x)
{
    unsigned y = x * 0x2666f39du + 0xbeb771a5u;
    y ^= y >> 14;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xe359d97bu; else y ^= 0x5be0f52bu;
    y -= x >> 6;
    y *= 0x33bdad89u;
    return y ^ (y >> 16);
}
unsigned f4669(unsigned x)
{
    unsigned y = x * 0xc4761dd3u + 0x05ccdea3u;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x7922a5a1u; else y ^= 0xdbf77559u;
    y -= x >> 1;
    y *= 0x69f4451fu;
    return y ^ (y >> 16);
}
unsigned f4670(unsigned x)
{
    unsigned y = x * 0xf3fb88b9u + 0xfc117691u;
    y ^= y >> 8;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x2ab5d9f7u; else y ^= 0xa21af1f7u;
    y -= x >> 6;
    y *= 0x173c7865u;
    return y ^ (y >> 16);
}
unsigned f4671(unsigned x)
{
    unsigned y = x * 0xcaca31cfu + 0xc69828efu;
    y ^= y >> 14;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x431c6ffdu; else y ^= 0xd622a685u;
    y -= x >> 4;
    y *= 0x4b5b9cdbu;
    return y ^ (y >> 16);
}
unsigned f4672(unsigned x)
{
    unsigned y = x * 0xa9e0c295u + 0xe274213du;
    y ^= y >> 9;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xffc0ed33u; else y ^= 0xd4166a83u;
    y -= x >> 4;
    y *= 0xc6517401u;
    return y ^ (y >> 16);
}
unsigned f4673(unsigned x)
{
    unsigned y = x * 0x05c4f08bu + 0x8ae0a6fbu;
    y ^= y >> 7;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x75a9c319u; else y ^= 0xcf499171u;
    y -= x >> 3;
    y *= 0xdb098b57u;
    return y ^ (y >> 16);
}
unsigned f4674(unsigned x)
{
    unsigned y = x * 0xaca9dd31u + 0x88d7fda9u;
    y ^= y >> 11;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x2cf6af2fu; else y ^= 0x79fccacfu;
    y -= x >> 5;
    y *= 0x61879c5du;
    return y ^ (y >> 16);
}
unsigned f4675(unsigned x)
{
    unsigned y = x * 0xe8397607u + 0x311144c7u;
    y ^= y >> 15;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xe0391af5u; else y ^= 0xab3f021du;
    y -= x >> 4;
    y *= 0x1be6ec93u;
    return y ^ (y >> 16);
}
unsigned f4676(unsigned x)
{
    unsigned y = x * 0x0398d48du + 0x091d57d5u;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xd5ff7bebu; else y ^= 0x36853edbu;
    y -= x >> 7;
    y *= 0x0844ad79u;
    return y ^ (y >> 16);
}
unsigned f4677(unsigned x)
{
    unsigned y = x * 0x1eff9e43u + 0x3e1aae53u;
    y ^= y >> 8;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0x79abb391u; else y ^= 0x90318489u;
    y -= x >> 4;
    y *= 0xc66d5c8fu;
    return y ^ (y >> 16);
}
unsigned f4678(unsigned x)
{
    unsigned y = x * 0x80fa64a9u + 0xb7383bc1u;
    y ^= y >> 10;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0x5d6c6f67u; else y ^= 0xe000b2a7u;
    y -= x >> 6;
    y *= 0x2ae52355u;
    return y ^ (y >> 16);
}
unsigned f4679(unsigned x)
{
    unsigned y = x * 0xf230053fu + 0x8bff4f9fu;
    y ^= y >> 5;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x59f188edu; else y ^= 0xb61764b5u;
    y -= x >> 5;
    y *= 0x81a3374bu;
    return y ^ (y >> 16);
}
unsigned f4680(unsigned x)
{
    unsigned y = x * 0xd3420985u + 0xf21c756du;
    y ^= y >> 10;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x413365a3u; else y ^= 0x2925d233u;
    y -= x >> 1;
    y *= 0x919839f1u;
    return y ^ (y >> 16);
}
unsigned f4681(unsigned x)
{
    unsigned y = x * 0xb52006fbu + 0xc01f54abu;
    y ^= y >> 11;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x40655709u; else y ^= 0xa3daaea1u;
    y -= x >> 3;
    y *= 0x56d798c7u;
    return y ^ (y >> 16);
}
unsigned f4682(unsigned x)
{
    unsigned y = x * 0xfae5ff21u + 0x5a6990d9u;
    y ^= y >> 3;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xc9eafa9fu; else y ^= 0x859d097fu;
    y -= x >> 4;
    y *= 0x53fbed4du;
    return y ^ (y >> 16);
}
unsigned f4683(unsigned x)
{
    unsigned y = x * 0xa11dbf77u + 0xb544a977u;
    y ^= y >> 12;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x62e899e5u; else y ^= 0xe6452e4du;
    y -= x >> 1;
    y *= 0x7c1e5d03u;
    return y ^ (y >> 16);
}
unsigned f4684(unsigned x)
{
    unsigned y = x * 0x60fb417du + 0xfad6da05u;
    y ^= y >> 10;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x28c68a5bu; else y ^= 0xb64c848bu;
    y -= x >> 4;
    y *= 0xbd78f969u;
    return y ^ (y >> 16);
}
unsigned f4685(unsigned x)
{
    unsigned y = x * 0x36ec0ab3u + 0xc56efa03u;
    y ^= y >> 8;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x01bf8d81u; else y ^= 0x0cac6fb9u;
    y -= x >> 2;
    y *= 0x518c1fffu;
    return y ^ (y >> 16);
}
unsigned f4686(unsigned x)
{
    unsigned y = x * 0x8a918c99u + 0xae5f5cf1u;
    y ^= y >> 10;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x605230d7u; else y ^= 0x29642f57u;
    y -= x >> 3;
    y *= 0xda5eda45u;
    return y ^ (y >> 16);
}
unsigned f4687(unsigned x)
{
    unsigned y = x * 0x02fe84afu + 0x9f5fb24fu;
    y ^= y >> 14;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0xfc2d2dddu; else y ^= 0x775dbee5u;
    y -= x >> 2;
    y *= 0x2d323dbbu;
    return y ^ (y >> 16);
}
unsigned f4688(unsigned x)
{
    unsigned y = x * 0x24cf5c75u + 0xd02de59du;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0x13eeca13u; else y ^= 0x1a29b5e3u;
    y -= x >> 5;
    y *= 0x29bfcbe1u;
    return y ^ (y >> 16);
}
unsigned f4689(unsigned x)
{
    unsigned y = x * 0x6075896bu + 0x13e5fe5bu;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00080000u) y += 0x61cf36f9u; else y ^= 0x43ca27d1u;
    y -= x >> 4;
    y *= 0x51dad237u;
    return y ^ (y >> 16);
}
unsigned f4690(unsigned x)
{
    unsigned y = x * 0xe5cded11u + 0x01490009u;
    y ^= y >> 10;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x1a0df20fu; else y ^= 0x1c84842fu;
    y -= x >> 1;
    y *= 0xb00cca3du;
    return y ^ (y >> 16);
}
unsigned f4691(unsigned x)
{
    unsigned y = x * 0x96da34e7u + 0x06eaca27u;
    y ^= y >> 13;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0xbcba24d5u; else y ^= 0x6272767du;
    y -= x >> 3;
    y *= 0x2c84b973u;
    return y ^ (y >> 16);
}
unsigned f4692(unsigned x)
{
    unsigned y = x * 0x7e353a6du + 0x8ffef835u;
    y ^= y >> 11;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x6d2e04cbu; else y ^= 0x8049c63bu;
    y -= x >> 4;
    y *= 0x66719159u;
    return y ^ (y >> 16);
}
unsigned f4693(unsigned x)
{
    unsigned y = x * 0x6e9a6323u + 0x703cc1b3u;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x90553371u; else y ^= 0xa29336e9u;
    y -= x >> 4;
    y *= 0xb49f8f6fu;
    return y ^ (y >> 16);
}
unsigned f4694(unsigned x)
{
    unsigned y = x * 0x97980089u + 0xcd11da21u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0xd7961e47u; else y ^= 0xb8486807u;
    y -= x >> 7;
    y *= 0xc2f09d35u;
    return y ^ (y >> 16);
}
unsigned f4695(unsigned x)
{
    unsigned y = x * 0x1844b01fu + 0x181c50ffu;
    y ^= y >> 6;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x48f65ecdu; else y ^= 0x3f90b515u;
    y -= x >> 5;
    y *= 0x8b07b02bu;
    return y ^ (y >> 16);
}
unsigned f4696(unsigned x)
{
    unsigned y = x * 0x9b8fbb65u + 0x5aa371cdu;
    y ^= y >> 11;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x75d21a83u; else y ^= 0xb1151593u;
    y -= x >> 5;
    y *= 0xd53f29d1u;
    return y ^ (y >> 16);
}
unsigned f4697(unsigned x)
{
    unsigned y = x * 0x028477dbu + 0x7b87a40bu;
    y ^= y >> 3;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x983e62e9u; else y ^= 0x3c22fd01u;
    y -= x >> 1;
    y *= 0x33c237a7u;
    return y ^ (y >> 16);
}
unsigned f4698(unsigned x)
{
    unsigned y = x * 0xbf98a701u + 0x40e14b39u;
    y ^= y >> 11;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xebee957fu; else y ^= 0xc3963adfu;
    y -= x >> 4;
    y *= 0x3461332du;
    return y ^ (y >> 16);
}
unsigned f4699(unsigned x)
{
    unsigned y = x * 0xfaddd657u + 0x0446a6d7u;
    y ^= y >> 11;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xfa34bbc5u; else y ^= 0x9741daadu;
    y -= x >> 1;
    y *= 0x867901e3u;
    return y ^ (y >> 16);
}
unsigned f4700(unsigned x)
{
    unsigned y = x * 0x91adbf5du + 0x5470b265u;
    y ^= y >> 6;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xe974eb3bu; else y ^= 0xaf5003ebu;
    y -= x >> 2;
    y *= 0xb9057549u;
    return y ^ (y >> 16);
}
unsigned f4701(unsigned x)
{
    unsigned y = x * 0xb529a793u + 0x80b70563u;
    y ^= y >> 13;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xdf23a561u; else y ^= 0x26d0da19u;
    y -= x >> 6;
    y *= 0x31b6aadfu;
    return y ^ (y >> 16);
}
unsigned f4702(unsigned x)
{
    unsigned y = x * 0x01a4c079u + 0x3a9ab351u;
    y ^= y >> 8;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000200u) y += 0x582737b7u; else y ^= 0xc8705cb7u;
    y -= x >> 5;
    y *= 0xc0a16c25u;
    return y ^ (y >> 16);
}
unsigned f4703(unsigned x)
{
    unsigned y = x * 0x95d1878fu + 0x87582bafu;
    y ^= y >> 9;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xb6341bbdu; else y ^= 0xa40b4745u;
    y -= x >> 4;
    y *= 0xece28e9bu;
    return y ^ (y >> 16);
}
unsigned f4704(unsigned x)
{
    unsigned y = x * 0xa34a2655u + 0x173819fdu;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x517c56f3u; else y ^= 0x459af143u;
    y -= x >> 4;
    y *= 0x754d53c1u;
    return y ^ (y >> 16);
}
unsigned f4705(unsigned x)
{
    unsigned y = x * 0x5acbd24bu + 0x321745bbu;
    y ^= y >> 8;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xd4c9dad9u; else y ^= 0x35b02e31u;
    y -= x >> 6;
    y *= 0xb4fcc917u;
    return y ^ (y >> 16);
}
unsigned f4706(unsigned x)
{
    unsigned y = x * 0xa53d2cf1u + 0xb05d7269u;
    y ^= y >> 7;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xb6dbe4efu; else y ^= 0x59752d8fu;
    y -= x >> 5;
    y *= 0x5660281du;
    return y ^ (y >> 16);
}
unsigned f4707(unsigned x)
{
    unsigned y = x * 0xff57a3c7u + 0x5d5b3f87u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xf69f5eb5u; else y ^= 0x83ee5addu;
    y -= x >> 4;
    y *= 0x301a3653u;
    return y ^ (y >> 16);
}
unsigned f4708(unsigned x)
{
    unsigned y = x * 0xb88bd04du + 0x93c70895u;
    y ^= y >> 12;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x089a3dabu; else y ^= 0x83f23d9bu;
    y -= x >> 2;
    y *= 0xfdcba539u;
    return y ^ (y >> 16);
}
unsigned f4709(unsigned x)
{
    unsigned y = x * 0xf678d803u + 0x56d0c513u;
    y ^= y >> 6;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0xd2a1e351u; else y ^= 0x22105949u;
    y -= x >> 2;
    y *= 0x13a0724fu;
    return y ^ (y >> 16);
}
unsigned f4710(unsigned x)
{
    unsigned y = x * 0xe50ecc69u + 0x8a04e881u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xd7b47d27u; else y ^= 0x475f0d67u;
    y -= x >> 1;
    y *= 0xde384715u;
    return y ^ (y >> 16);
}
unsigned f4711(unsigned x)
{
    unsigned y = x * 0x98340affu + 0xa7f6425fu;
    y ^= y >> 8;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x008d64adu; else y ^= 0xd9e87575u;
    y -= x >> 7;
    y *= 0x2941d90bu;
    return y ^ (y >> 16);
}
unsigned f4712(unsigned x)
{
    unsigned y = x * 0x06859d45u + 0x6366de2du;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0xee4c7f63u; else y ^= 0x2d2e48f3u;
    y -= x >> 3;
    y *= 0x75e149b1u;
    return y ^ (y >> 16);
}
unsigned f4713(unsigned x)
{
    unsigned y = x * 0x5d8a98bbu + 0x6867e36bu;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x2b489ec9u; else y ^= 0x24fcbb61u;
    y -= x >> 2;
    y *= 0x4eb98687u;
    return y ^ (y >> 16);
}
unsigned f4714(unsigned x)
{
    unsigned y = x * 0x6e727ee1u + 0xeaa87599u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x0ae4e05fu; else y ^= 0xc6845c3fu;
    y -= x >> 1;
    y *= 0x3230a90du;
    return y ^ (y >> 16);
}
unsigned f4715(unsigned x)
{
    unsigned y = x * 0x47369d37u + 0x43eb9437u;
    y ^= y >> 9;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x4c010da5u; else y ^= 0xdf72f70du;
    y -= x >> 3;
    y *= 0x8c4756c3u;
    return y ^ (y >> 16);
}
unsigned f4716(unsigned x)
{
    unsigned y = x * 0xe6b66d3du + 0x895cfac5u;
    y ^= y >> 6;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xca5cfc1bu; else y ^= 0x1483734bu;
    y -= x >> 7;
    y *= 0x001b2129u;
    return y ^ (y >> 16);
}
unsigned f4717(unsigned x)
{
    unsigned y = x * 0x8b26f473u + 0x203d00c3u;
    y ^= y >> 9;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x6a06ed41u; else y ^= 0x00bcb479u;
    y -= x >> 2;
    y *= 0x1debe5bfu;
    return y ^ (y >> 16);
}
unsigned f4718(unsigned x)
{
    unsigned y = x * 0x10ed2459u + 0xea1b79b1u;
    y ^= y >> 8;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0x1cacee97u; else y ^= 0x84577a17u;
    y -= x >> 6;
    y *= 0x453c2e05u;
    return y ^ (y >> 16);
}
unsigned f4719(unsigned x)
{
    unsigned y = x * 0x64bb3a6fu + 0x0e99950fu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x1b69399du; else y ^= 0xe6033fa5u;
    y -= x >> 2;
    y *= 0x0b648f7bu;
    return y ^ (y >> 16);
}
unsigned f4720(unsigned x)
{
    unsigned y = x * 0xde892035u + 0xa46abe5du;
    y ^= y >> 6;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x606193d3u; else y ^= 0x6b021ca3u;
    y -= x >> 5;
    y *= 0xbdb20ba1u;
    return y ^ (y >> 16);
}
unsigned f4721(unsigned x)
{
    unsigned y = x * 0xa3bfcb2bu + 0xf50c7d1bu;
    y ^= y >> 5;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xc251aeb9u; else y ^= 0x7a53a491u;
    y -= x >> 7;
    y *= 0xaae76ff7u;
    return y ^ (y >> 16);
}
unsigned f4722(unsigned x)
{
    unsigned y = x * 0x9daf9cd1u + 0xbe6d54c9u;
    y ^= y >> 3;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x00d887cfu; else y ^= 0xace6c6efu;
    y -= x >> 4;
    y *= 0x7ab9b5fdu;
    return y ^ (y >> 16);
}
unsigned f4723(unsigned x)
{
    unsigned y = x * 0x5629c2a7u + 0x1b7aa4e7u;
    y ^= y >> 11;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x4320c895u; else y ^= 0x488aaf3du;
    y -= x >> 4;
    y *= 0x2a9f6333u;
    return y ^ (y >> 16);
}
unsigned f4724(unsigned x)
{
    unsigned y = x * 0xd6d4962du + 0x904d88f5u;
    y ^= y >> 8;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0x333c268bu; else y ^= 0xfd16a4fbu;
    y -= x >> 7;
    y *= 0xfe0ae919u;
    return y ^ (y >> 16);
}
unsigned f4725(unsigned x)
{
    unsigned y = x * 0xa892fce3u + 0x886eb873u;
    y ^= y >> 15;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0xaf49c331u; else y ^= 0x4300eba9u;
    y -= x >> 7;
    y *= 0xfce8052fu;
    return y ^ (y >> 16);
}
unsigned f4726(unsigned x)
{
    unsigned y = x * 0xf716c849u + 0x556966e1u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x2e3f8c07u; else y ^= 0xe05ca2c7u;
    y -= x >> 5;
    y *= 0x2df420f5u;
    return y ^ (y >> 16);
}
unsigned f4727(unsigned x)
{
    unsigned y = x * 0xd97615dfu + 0xd9a523bfu;
    y ^= y >> 7;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x20ee9a8du; else y ^= 0xccf6a5d5u;
    y -= x >> 6;
    y *= 0xc349b1ebu;
    return y ^ (y >> 16);
}
unsigned f4728(unsigned x)
{
    unsigned y = x * 0x835baf25u + 0x773eba8du;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xf89a9443u; else y ^= 0x60096c53u;
    y -= x >> 4;
    y *= 0x9e369991u;
    return y ^ (y >> 16);
}
unsigned f4729(unsigned x)
{
    unsigned y = x * 0xdb2a699bu + 0x045812cbu;
    y ^= y >> 9;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xc33c0aa9u; else y ^= 0x51bfe9c1u;
    y -= x >> 2;
    y *= 0x14358567u;
    return y ^ (y >> 16);
}
unsigned f4730(unsigned x)
{
    unsigned y = x * 0x502b86c1u + 0x5e170ff9u;
    y ^= y >> 6;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xaa45db3fu; else y ^= 0x187f6d9fu;
    y -= x >> 5;
    y *= 0x69a24eedu;
    return y ^ (y >> 16);
}
unsigned f4731(unsigned x)
{
    unsigned y = x * 0x00a01417u + 0x294b7197u;
    y ^= y >> 15;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0xc3858f85u; else y ^= 0x75b0836du;
    y -= x >> 6;
    y *= 0x37815ba3u;
    return y ^ (y >> 16);
}
unsigned f4732(unsigned x)
{
    unsigned y = x * 0xfa4d4b1du + 0x5373b325u;
    y ^= y >> 11;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xbc76bcfbu; else y ^= 0x0f7ed2abu;
    y -= x >> 6;
    y *= 0x9871fd09u;
    return y ^ (y >> 16);
}
unsigned f4733(unsigned x)
{
    unsigned y = x * 0xd0dbf153u + 0x6898ec23u;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xa7216521u; else y ^= 0xacc7fed9u;
    y -= x >> 4;
    y *= 0xb5a3d09fu;
    return y ^ (y >> 16);
}
unsigned f4734(unsigned x)
{
    unsigned y = x * 0x9c22b839u + 0xc239b011u;
    y ^= y >> 6;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0xc45b5577u; else y ^= 0x7e318777u;
    y -= x >> 1;
    y *= 0xcf671fe5u;
    return y ^ (y >> 16);
}
unsigned f4735(unsigned x)
{
    unsigned y = x * 0xdd339d4fu + 0x613bee6fu;
    y ^= y >> 9;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x4204877du; else y ^= 0xc31da805u;
    y -= x >> 1;
    y *= 0x55b0405bu;
    return y ^ (y >> 16);
}
unsigned f4736(unsigned x)
{
    unsigned y = x * 0x7bc44a15u + 0xe09dd2bdu;
    y ^= y >> 3;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0xb49680b3u; else y ^= 0x7af73803u;
    y -= x >> 3;
    y *= 0xc3a5f381u;
    return y ^ (y >> 16);
}
unsigned f4737(unsigned x)
{
    unsigned y = x * 0x3649740bu + 0xc85da47bu;
    y ^= y >> 4;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x4a1eb299u; else y ^= 0xa30c8af1u;
    y -= x >> 1;
    y *= 0xe612c6d7u;
    return y ^ (y >> 16);
}
unsigned f4738(unsigned x)
{
    unsigned y = x * 0x2ddd3cb1u + 0x8fd0a729u;
    y ^= y >> 3;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x817bdaafu; else y ^= 0x2ef1504fu;
    y -= x >> 7;
    y *= 0xaf5173ddu;
    return y ^ (y >> 16);
}
unsigned f4739(unsigned x)
{
    unsigned y = x * 0xdbc89187u + 0x4460fa47u;
    y ^= y >> 10;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0x43766275u; else y ^= 0x651f739du;
    y -= x >> 6;
    y *= 0xec0c4013u;
    return y ^ (y >> 16);
}
unsigned f4740(unsigned x)
{
    unsigned y = x * 0x69478c0du + 0xfd6a7955u;
    y ^= y >> 5;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xc40bbf6bu; else y ^= 0x034efc5bu;
    y -= x >> 5;
    y *= 0xc2e75cf9u;
    return y ^ (y >> 16);
}
unsigned f4741(unsigned x)
{
    unsigned y = x * 0x42e0d1c3u + 0x77ae9bd3u;
    y ^= y >> 11;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000800u) y += 0x4104d311u; else y ^= 0x75bcee09u;
    y -= x >> 3;
    y *= 0x15ee480fu;
    return y ^ (y >> 16);
}
unsigned f4742(unsigned x)
{
    unsigned y = x * 0x8767f429u + 0x52975541u;
    y ^= y >> 4;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x02000000u) y += 0xb7af4ae7u; else y ^= 0xf2592827u;
    y -= x >> 6;
    y *= 0x4f5c2ad5u;
    return y ^ (y >> 16);
}
unsigned f4743(unsigned x)
{
    unsigned y = x * 0xcf82d0bfu + 0xe740f51fu;
    y ^= y >> 12;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xb652006du; else y ^= 0x5c934635u;
    y -= x >> 4;
    y *= 0x0c173acbu;
    return y ^ (y >> 16);
}
unsigned f4744(unsigned x)
{
    unsigned y = x * 0x6d49f105u + 0x7d0306edu;
    y ^= y >> 5;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xaeb45923u; else y ^= 0xe83e7fb3u;
    y -= x >> 2;
    y *= 0x24f71971u;
    return y ^ (y >> 16);
}
unsigned f4745(unsigned x)
{
    unsigned y = x * 0xdc5bea7bu + 0x28f0322bu;
    y ^= y >> 13;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x55d0a689u; else y ^= 0x71c48821u;
    y -= x >> 2;
    y *= 0xfcae3447u;
    return y ^ (y >> 16);
}
unsigned f4746(unsigned x)
{
    unsigned y = x * 0x597bbea1u + 0xdd851a59u;
    y ^= y >> 6;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xd989861fu; else y ^= 0xdf9f6effu;
    y -= x >> 6;
    y *= 0x62ee24cdu;
    return y ^ (y >> 16);
}
unsigned f4747(unsigned x)
{
    unsigned y = x * 0xad923af7u + 0x857e3ef7u;
    y ^= y >> 7;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xb7fa4165u; else y ^= 0x8cd27fcdu;
    y -= x >> 2;
    y *= 0xfe1f1083u;
    return y ^ (y >> 16);
}
unsigned f4748(unsigned x)
{
    unsigned y = x * 0xd2aa58fdu + 0x688cdb85u;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xfcba2ddbu; else y ^= 0x25da220bu;
    y -= x >> 7;
    y *= 0xb3c208e9u;
    return y ^ (y >> 16);
}
unsigned f4749(unsigned x)
{
    unsigned y = x * 0x6a409e33u + 0xfa62c783u;
    y ^= y >> 9;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x472b0d01u; else y ^= 0x794ab939u;
    y -= x >> 5;
    y *= 0x24566b7fu;
    return y ^ (y >> 16);
}
unsigned f4750(unsigned x)
{
    unsigned y = x * 0xb2fd7c19u + 0x844d5671u;
    y ^= y >> 13;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x71aa6c57u; else y ^= 0xf31684d7u;
    y -= x >> 1;
    y *= 0xb25a41c5u;
    return y ^ (y >> 16);
}
unsigned f4751(unsigned x)
{
    unsigned y = x * 0xf8b2b02fu + 0x475737cfu;
    y ^= y >> 13;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0xac3e055du; else y ^= 0xbd328065u;
    y -= x >> 4;
    y *= 0xe4bda13bu;
    return y ^ (y >> 16);
}
unsigned f4752(unsigned x)
{
    unsigned y = x * 0x0c33a3f5u + 0xb0a9571du;
    y ^= y >> 13;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x8e131d93u; else y ^= 0x42124363u;
    y -= x >> 3;
    y *= 0xf3e10b61u;
    return y ^ (y >> 16);
}
unsigned f4753(unsigned x)
{
    unsigned y = x * 0x5960ccebu + 0x73a2bbdbu;
    y ^= y >> 7;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0xb7e8e679u; else y ^= 0xfd32e151u;
    y -= x >> 1;
    y *= 0x24f6cdb7u;
    return y ^ (y >> 16);
}
unsigned f4754(unsigned x)
{
    unsigned y = x * 0x607e0c91u + 0xc4df6989u;
    y ^= y >> 8;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x4e3ddd8fu; else y ^= 0x93acc9afu;
    y -= x >> 2;
    y *= 0xf25f61bdu;
    return y ^ (y >> 16);
}
unsigned f4755(unsigned x)
{
    unsigned y = x * 0xdcac1067u + 0xf7263fa7u;
    y ^= y >> 3;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x84d82c55u; else y ^= 0x0a84a7fdu;
    y -= x >> 2;
    y *= 0x1058ccf3u;
    return y ^ (y >> 16);
}
unsigned f4756(unsigned x)
{
    unsigned y = x * 0x6c1cb1edu + 0x4ef5d9b5u;
    y ^= y >> 12;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0xde01084bu; else y ^= 0x0a3343bbu;
    y -= x >> 5;
    y *= 0xd41900d9u;
    return y ^ (y >> 16);
}
unsigned f4757(unsigned x)
{
    unsigned y = x * 0x4f5a56a3u + 0x73286f33u;
    y ^= y >> 9;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x4e8b12f1u; else y ^= 0x669c6069u;
    y -= x >> 1;
    y *= 0x902b3aefu;
    return y ^ (y >> 16);
}
unsigned f4758(unsigned x)
{
    unsigned y = x * 0x7bba5009u + 0x60e6b3a1u;
    y ^= y >> 15;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x5c7bb9c7u; else y ^= 0x086c9d87u;
    y -= x >> 4;
    y *= 0xcba864b5u;
    return y ^ (y >> 16);
}
unsigned f4759(unsigned x)
{
    unsigned y = x * 0xf9d23b9fu + 0xa6e1b67fu;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x38ef964du; else y ^= 0xc8965695u;
    y -= x >> 3;
    y *= 0x02a273abu;
    return y ^ (y >> 16);
}
unsigned f4760(unsigned x)
{
    unsigned y = x * 0x0b8862e5u + 0xd78bc34du;
    y ^= y >> 6;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xf691ce03u; else y ^= 0x40658313u;
    y -= x >> 5;
    y *= 0x8cdac951u;
    return y ^ (y >> 16);
}
unsigned f4761(unsigned x)
{
    unsigned y = x * 0x0e171b5bu + 0x0bc8418bu;
    y ^= y >> 13;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x04be7269u; else y ^= 0xf0629681u;
    y -= x >> 7;
    y *= 0x8c9b9327u;
    return y ^ (y >> 16);
}
unsigned f4762(unsigned x)
{
    unsigned y = x * 0x2b1b2681u + 0xe74a94b9u;
    y ^= y >> 9;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x3427e0ffu; else y ^= 0xddfc605fu;
    y -= x >> 1;
    y *= 0x124c2aadu;
    return y ^ (y >> 16);
}
unsigned f4763(unsigned x)
{
    unsigned y = x * 0xe08511d7u + 0x459bfc57u;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x6c972345u; else y ^= 0xd3b0ec2du;
    y -= x >> 3;
    y *= 0x22187563u;
    return y ^ (y >> 16);
}
unsigned f4764(unsigned x)
{
    unsigned y = x * 0xe20596ddu + 0x7a8073e5u;
    y ^= y >> 11;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x141f4ebbu; else y ^= 0x392d616bu;
    y -= x >> 6;
    y *= 0xafc344c9u;
    return y ^ (y >> 16);
}
unsigned f4765(unsigned x)
{
    unsigned y = x * 0x074cfb13u + 0x523292e3u;
    y ^= y >> 15;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0xa6dbe4e1u; else y ^= 0xf09ce399u;
    y -= x >> 7;
    y *= 0x217bb65fu;
    return y ^ (y >> 16);
}
unsigned f4766(unsigned x)
{
    unsigned y = x * 0x91356ff9u + 0xadae6cd1u;
    y ^= y >> 4;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x53123337u; else y ^= 0x3c1e7237u;
    y -= x >> 1;
    y *= 0x2d4d93a5u;
    return y ^ (y >> 16);
}
unsigned f4767(unsigned x)
{
    unsigned y = x * 0x3cb0730fu + 0x2503712fu;
    y ^= y >> 15;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x484db33du; else y ^= 0x5219c8c5u;
    y -= x >> 4;
    y *= 0x1d84b21bu;
    return y ^ (y >> 16);
}
unsigned f4768(unsigned x)
{
    unsigned y = x * 0x0d0f2dd5u + 0x75654b7du;
    y ^= y >> 8;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xf8cf6a73u; else y ^= 0x68eb3ec3u;
    y -= x >> 7;
    y *= 0x671b5341u;
    return y ^ (y >> 16);
}
unsigned f4769(unsigned x)
{
    unsigned y = x * 0x9ffdd5cbu + 0x1a73c33bu;
    y ^= y >> 6;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x83684a59u; else y ^= 0x921ea7b1u;
    y -= x >> 5;
    y *= 0x320b8497u;
    return y ^ (y >> 16);
}
unsigned f4770(unsigned x)
{
    unsigned y = x * 0xec4a0c71u + 0x39f19be9u;
    y ^= y >> 7;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x0896906fu; else y ^= 0x2b31330fu;
    y -= x >> 2;
    y *= 0xae1b7f9du;
    return y ^ (y >> 16);
}
unsigned f4771(unsigned x)
{
    unsigned y = x * 0xb14c3f47u + 0x6ee27507u;
    y ^= y >> 3;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x807e2635u; else y ^= 0xe5924c5du;
    y -= x >> 5;
    y *= 0xff7d09d3u;
    return y ^ (y >> 16);
}
unsigned f4772(unsigned x)
{
    unsigned y = x * 0x478c07cdu + 0xf4c7aa15u;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0xf014012bu; else y ^= 0xe15b7b1bu;
    y -= x >> 6;
    y *= 0xe557d4b9u;
    return y ^ (y >> 16);
}
unsigned f4773(unsigned x)
{
    unsigned y = x * 0x23f78b83u + 0xa5743293u;
    y ^= y >> 15;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x4a9482d1u; else y ^= 0xfdf742c9u;
    y -= x >> 3;
    y *= 0x2916ddcfu;
    return y ^ (y >> 16);
}
unsigned f4774(unsigned x)
{
    unsigned y = x * 0xe5c5dbe9u + 0x1baf8201u;
    y ^= y >> 10;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x111cd8a7u; else y ^= 0xc9af02e7u;
    y -= x >> 7;
    y *= 0x1810ce95u;
    return y ^ (y >> 16);
}
unsigned f4775(unsigned x)
{
    unsigned y = x * 0x63dc567fu + 0x8a9f67dfu;
    y ^= y >> 4;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x8cff5c2du; else y ^= 0x4cd7d6f5u;
    y -= x >> 7;
    y *= 0xf1e35c8bu;
    return y ^ (y >> 16);
}
unsigned f4776(unsigned x)
{
    unsigned y = x * 0x914f04c5u + 0x65b0efadu;
    y ^= y >> 5;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x822af2e3u; else y ^= 0xbf167673u;
    y -= x >> 2;
    y *= 0x0499a931u;
    return y ^ (y >> 16);
}
unsigned f4777(unsigned x)
{
    unsigned y = x * 0x6953fc3bu + 0x3e7840ebu;
    y ^= y >> 9;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x1dbd6e49u; else y ^= 0xf4f214e1u;
    y -= x >> 5;
    y *= 0x5475a207u;
    return y ^ (y >> 16);
}
unsigned f4778(unsigned x)
{
    unsigned y = x * 0x11c1be61u + 0x35bf7f19u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0xe198ebdfu; else y ^= 0x71ae41bfu;
    y -= x >> 1;
    y *= 0xd7f4608du;
    return y ^ (y >> 16);
}
unsigned f4779(unsigned x)
{
    unsigned y = x * 0x37f098b7u + 0x72bca9b7u;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x10943525u; else y ^= 0x7523c88du;
    y -= x >> 4;
    y *= 0xb1658a43u;
    return y ^ (y >> 16);
}
unsigned f4780(unsigned x)
{
    unsigned y = x * 0x069704bdu + 0x37267c45u;
    y ^= y >> 15;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0xd79e1f9bu; else y ^= 0x871090cbu;
    y -= x >> 3;
    y *= 0x162db0a9u;
    return y ^ (y >> 16);
}
unsigned f4781(unsigned x)
{
    unsigned y = x * 0x23f907f3u + 0xc8a04e43u;
    y ^= y >> 3;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0xceebecc1u; else y ^= 0xd9167df9u;
    y -= x >> 5;
    y *= 0xf08bb13fu;
    return y ^ (y >> 16);
}
unsigned f4782(unsigned x)
{
    unsigned y = x * 0x9e8293d9u + 0x77b4f331u;
    y ^= y >> 12;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xa30aaa17u; else y ^= 0xce614f97u;
    y -= x >> 6;
    y *= 0x6b791585u;
    return y ^ (y >> 16);
}
unsigned f4783(unsigned x)
{
    unsigned y = x * 0xbaa4e5efu + 0xfa589a8fu;
    y ^= y >> 15;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x706b911du; else y ^= 0xfbab8125u;
    y -= x >> 3;
    y *= 0xb0fd72fbu;
    return y ^ (y >> 16);
}
unsigned f4784(unsigned x)
{
    unsigned y = x * 0xe78ee7b5u + 0x0ba9afddu;
    y ^= y >> 15;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xccc36753u; else y ^= 0x741a2a23u;
    y -= x >> 4;
    y *= 0xe20ccb21u;
    return y ^ (y >> 16);
}
unsigned f4785(unsigned x)
{
    unsigned y = x * 0xe9188eabu + 0x3c68ba9bu;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x5054de39u; else y ^= 0x2727de11u;
    y -= x >> 3;
    y *= 0xe3c8eb77u;
    return y ^ (y >> 16);
}
unsigned f4786(unsigned x)
{
    unsigned y = x * 0x33f93c51u + 0x075f3e49u;
    y ^= y >> 6;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xddfdf34fu; else y ^= 0xe1968c6fu;
    y -= x >> 2;
    y *= 0xb8bdcd7du;
    return y ^ (y >> 16);
}
unsigned f4787(unsigned x)
{
    unsigned y = x * 0xbe211e27u + 0x02ad9a67u;
    y ^= y >> 5;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x9ba05015u; else y ^= 0x1f2060bdu;
    y -= x >> 4;
    y *= 0xed70f6b3u;
    return y ^ (y >> 16);
}
unsigned f4788(unsigned x)
{
    unsigned y = x * 0xcfcd8dadu + 0x5ab7ea75u;
    y ^= y >> 5;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xb53caa0bu; else y ^= 0xb45fa27bu;
    y -= x >> 7;
    y *= 0xd65bd899u;
    return y ^ (y >> 16);
}
unsigned f4789(unsigned x)
{
    unsigned y = x * 0xe2b07063u + 0x1529e5f3u;
    y ^= y >> 5;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x53d922b1u; else y ^= 0x60259529u;
    y -= x >> 7;
    y *= 0x2a2930afu;
    return y ^ (y >> 16);
}
unsigned f4790(unsigned x)
{
    unsigned y = x * 0x034297c9u + 0xda49c061u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xd60aa787u; else y ^= 0xf9385847u;
    y -= x >> 6;
    y *= 0x95cd6875u;
    return y ^ (y >> 16);
}
unsigned f4791(unsigned x)
{
    unsigned y = x * 0xa519215fu + 0xa092093fu;
    y ^= y >> 10;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x02b9520du; else y ^= 0x212fc755u;
    y -= x >> 1;
    y *= 0x70d1f56bu;
    return y ^ (y >> 16);
}
unsigned f4792(unsigned x)
{
    unsigned y = x * 0x1dd5d6a5u + 0x824a8c0du;
    y ^= y >> 15;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xcf77c7c3u; else y ^= 0x96e959d3u;
    y -= x >> 6;
    y *= 0x66ebb911u;
    return y ^ (y >> 16);
}
unsigned f4793(unsigned x)
{
    unsigned y = x * 0x330a8d1bu + 0xae98304bu;
    y ^= y >> 3;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x1a859a29u; else y ^= 0x62cb0341u;
    y -= x >> 2;
    y *= 0xf0b460e7u;
    return y ^ (y >> 16);
}
unsigned f4794(unsigned x)
{
    unsigned y = x * 0x06278641u + 0xbf3bd979u;
    y ^= y >> 15;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0x9554a6bfu; else y ^= 0x94cd131fu;
    y -= x >> 6;
    y *= 0x801ec66du;
    return y ^ (y >> 16);
}
unsigned f4795(unsigned x)
{
    unsigned y = x * 0x5e4ccf97u + 0x31f84717u;
    y ^= y >> 15;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0xbf297705u; else y ^= 0x180314edu;
    y -= x >> 2;
    y *= 0x85fe4f23u;
    return y ^ (y >> 16);
}
unsigned f4796(unsigned x)
{
    unsigned y = x * 0x8a96a29du + 0x4856f4a5u;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x682ea07bu; else y ^= 0xa91bb02bu;
    y -= x >> 7;
    y *= 0x9cb94c89u;
    return y ^ (y >> 16);
}
unsigned f4797(unsigned x)
{
    unsigned y = x * 0x083cc4d3u + 0x9243f9a3u;
    y ^= y >> 6;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x741324a1u; else y ^= 0x350f8859u;
    y -= x >> 1;
    y *= 0x60fe5c1fu;
    return y ^ (y >> 16);
}
unsigned f4798(unsigned x)
{
    unsigned y = x * 0x6e9ce7b9u + 0xd7b8e991u;
    y ^= y >> 8;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xa80bd0f7u; else y ^= 0x3af71cf7u;
    y -= x >> 4;
    y *= 0x8414c765u;
    return y ^ (y >> 16);
}
unsigned f4799(unsigned x)
{
    unsigned y = x * 0x100808cfu + 0x636eb3efu;
    y ^= y >> 13;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xeacf9efdu; else y ^= 0x2fbfa985u;
    y -= x >> 5;
    y *= 0x9c1fe3dbu;
    return y ^ (y >> 16);
}
unsigned f4800(unsigned x)
{
    unsigned y = x * 0xf0ead195u + 0xcc4e843du;
    y ^= y >> 9;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xade71433u; else y ^= 0xc4370583u;
    y -= x >> 4;
    y *= 0xd56d7301u;
    return y ^ (y >> 16);
}
unsigned f4801(unsigned x)
{
    unsigned y = x * 0x5fa8f78bu + 0xb519a1fbu;
    y ^= y >> 10;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xee66a219u; else y ^= 0x3da68471u;
    y -= x >> 5;
    y *= 0x1ca70257u;
    return y ^ (y >> 16);
}
unsigned f4802(unsigned x)
{
    unsigned y = x * 0x46439c31u + 0x818050a9u;
    y ^= y >> 7;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x87ec062fu; else y ^= 0x3ef4d5cfu;
    y -= x >> 5;
    y *= 0x547e4b5du;
    return y ^ (y >> 16);
}
unsigned f4803(unsigned x)
{
    unsigned y = x * 0x73a2ad07u + 0x259fafc7u;
    y ^= y >> 7;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x2776a9f5u; else y ^= 0x5c06e51du;
    y -= x >> 7;
    y *= 0xda2c9393u;
    return y ^ (y >> 16);
}
unsigned f4804(unsigned x)
{
    unsigned y = x * 0x4519438du + 0xe89e9ad5u;
    y ^= y >> 15;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00002000u) y += 0x347302ebu; else y ^= 0x0ad7b9dbu;
    y -= x >> 3;
    y *= 0xb2dd0c79u;
    return y ^ (y >> 16);
}
unsigned f4805(unsigned x)
{
    unsigned y = x * 0x797d0543u + 0xa4e18953u;
    y ^= y >> 15;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x3510f291u; else y ^= 0xed7f5789u;
    y -= x >> 2;
    y *= 0x68da338fu;
    return y ^ (y >> 16);
}
unsigned f4806(unsigned x)
{
    unsigned y = x * 0x3de883a9u + 0xb00d6ec1u;
    y ^= y >> 15;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xb7bd2667u; else y ^= 0x76209da7u;
    y -= x >> 1;
    y *= 0x92163255u;
    return y ^ (y >> 16);
}
unsigned f4807(unsigned x)
{
    unsigned y = x * 0xe1009c3fu + 0x92d19a9fu;
    y ^= y >> 12;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x565577edu; else y ^= 0x797627b5u;
    y -= x >> 5;
    y *= 0x62663e4bu;
    return y ^ (y >> 16);
}
unsigned f4808(unsigned x)
{
    unsigned y = x * 0xbc54d885u + 0x0430986du;
    y ^= y >> 9;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x28704ca3u; else y ^= 0xd6762d33u;
    y -= x >> 5;
    y *= 0x3a88f8f1u;
    return y ^ (y >> 16);
}
unsigned f4809(unsigned x)
{
    unsigned y = x * 0xfc32cdfbu + 0xa5c00fabu;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xa0cef609u; else y ^= 0xd94561a1u;
    y -= x >> 1;
    y *= 0x09cfcfc7u;
    return y ^ (y >> 16);
}
unsigned f4810(unsigned x)
{
    unsigned y = x * 0xad047e21u + 0xb617a3d9u;
    y ^= y >> 7;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x8ed3119fu; else y ^= 0xdd70d47fu;
    y -= x >> 4;
    y *= 0x43035c4du;
    return y ^ (y >> 16);
}
unsigned f4811(unsigned x)
{
    unsigned y = x * 0x0a11b677u + 0xc466d477u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x7f8ee8e5u; else y ^= 0xdf26d14du;
    y -= x >> 2;
    y *= 0x45dac403u;
    return y ^ (y >> 16);
}
unsigned f4812(unsigned x)
{
    unsigned y = x * 0x243c707du + 0x53e9dd05u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x32c8d15bu; else y ^= 0x94e6bf8bu;
    y -= x >> 6;
    y *= 0x251e1869u;
    return y ^ (y >> 16);
}
unsigned f4813(unsigned x)
{
    unsigned y = x * 0xc81031b3u + 0xbfb59503u;
    y ^= y >> 5;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xf7098c81u; else y ^= 0x42e002b9u;
    y -= x >> 5;
    y *= 0xce4bb6ffu;
    return y ^ (y >> 16);
}
unsigned f4814(unsigned x)
{
    unsigned y = x * 0xc13c6b99u + 0x7f124ff1u;
    y ^= y >> 5;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000200u) y += 0xb48da7d7u; else y ^= 0x2ef7da57u;
    y -= x >> 7;
    y *= 0x7a58a945u;
    return y ^ (y >> 16);
}
unsigned f4815(unsigned x)
{
    unsigned y = x * 0x6651dbafu + 0x985dbd4fu;
    y ^= y >> 15;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xe9b1dcddu; else y ^= 0x602e41e5u;
    y -= x >> 5;
    y *= 0x27e404bbu;
    return y ^ (y >> 16);
}
unsigned f4816(unsigned x)
{
    unsigned y = x * 0x6a5aeb75u + 0x8c2bc89du;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x0c327113u; else y ^= 0x95d9d0e3u;
    y -= x >> 7;
    y *= 0x5df54ae1u;
    return y ^ (y >> 16);
}
unsigned f4817(unsigned x)
{
    unsigned y = x * 0x7aa7106bu + 0xbc1e795bu;
    y ^= y >> 12;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x595595f9u; else y ^= 0x12f29ad1u;
    y -= x >> 5;
    y *= 0xcb1dc937u;
    return y ^ (y >> 16);
}
unsigned f4818(unsigned x)
{
    unsigned y = x * 0xdde12c11u + 0x38acd309u;
    y ^= y >> 9;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0x4bd8c90fu; else y ^= 0x67640f2fu;
    y -= x >> 6;
    y *= 0x2f94f93du;
    return y ^ (y >> 16);
}
unsigned f4819(unsigned x)
{
    unsigned y = x * 0x4e48ebe7u + 0x66d0b527u;
    y ^= y >> 14;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x613933d5u; else y ^= 0xbd1dd97du;
    y -= x >> 2;
    y *= 0x91a7e073u;
    return y ^ (y >> 16);
}
unsigned f4820(unsigned x)
{
    unsigned y = x * 0x53a7296du + 0x0253bb35u;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xc0af0bcbu; else y ^= 0xc85bc13bu;
    y -= x >> 6;
    y *= 0xb2937059u;
    return y ^ (y >> 16);
}
unsigned f4821(unsigned x)
{
    unsigned y = x * 0xa2554a23u + 0x13331cb3u;
    y ^= y >> 12;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0x64f3f271u; else y ^= 0x425c89e9u;
    y -= x >> 2;
    y *= 0x46a1e66fu;
    return y ^ (y >> 16);
}
unsigned f4822(unsigned x)
{
    unsigned y = x * 0x2b6f9f89u + 0x6c528d21u;
    y ^= y >> 5;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0xceac5547u; else y ^= 0x3b7fd307u;
    y -= x >> 4;
    y *= 0x46232c35u;
    return y ^ (y >> 16);
}
unsigned f4823(unsigned x)
{
    unsigned y = x * 0xc70ac71fu + 0xa7761bffu;
    y ^= y >> 7;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0xb00bcdcdu; else y ^= 0x8582f815u;
    y -= x >> 4;
    y *= 0xf598372bu;
    return y ^ (y >> 16);
}
unsigned f4824(unsigned x)
{
    unsigned y = x * 0x64040a65u + 0x3e3b14cdu;
    y ^= y >> 12;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0xa30c8183u; else y ^= 0x6854f093u;
    y -= x >> 7;
    y *= 0xb22968d1u;
    return y ^ (y >> 16);
}
unsigned f4825(unsigned x)
{
    unsigned y = x * 0xa1c4bedbu + 0xc987df0bu;
    y ^= y >> 15;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x825181e9u; else y ^= 0xb3b93001u;
    y -= x >> 2;
    y *= 0x543feea7u;
    return y ^ (y >> 16);
}
unsigned f4826(unsigned x)
{
    unsigned y = x * 0x5710a601u + 0x88aade39u;
    y ^= y >> 3;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x998c2c7fu; else y ^= 0x7db185dfu;
    y -= x >> 2;
    y *= 0xc4da222du;
    return y ^ (y >> 16);
}
unsigned f4827(unsigned x)
{
    unsigned y = x * 0xfdb74d57u + 0x872051d7u;
    y ^= y >> 5;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0x44fc8ac5u; else y ^= 0x6966fdadu;
    y -= x >> 1;
    y *= 0x62f2e8e3u;
    return y ^ (y >> 16);
}
unsigned f4828(unsigned x)
{
    unsigned y = x * 0xf5c06e5du + 0xfbb73565u;
    y ^= y >> 12;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xf064b23bu; else y ^= 0x9c09beebu;
    y -= x >> 7;
    y *= 0xbd141449u;
    return y ^ (y >> 16);
}
unsigned f4829(unsigned x)
{
    unsigned y = x * 0x436b4e93u + 0x3d8d2063u;
    y ^= y >> 15;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x08000000u) y += 0x64872461u; else y ^= 0x7cdfed19u;
    y -= x >> 4;
    y *= 0x1febc1dfu;
    return y ^ (y >> 16);
}
unsigned f4830(unsigned x)
{
    unsigned y = x * 0x82191f79u + 0xdb192651u;
    y ^= y >> 9;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x27082eb7u; else y ^= 0x737b87b7u;
    y -= x >> 4;
    y *= 0x3d7cbb25u;
    return y ^ (y >> 16);
}
unsigned f4831(unsigned x)
{
    unsigned y = x * 0x72fa5e8fu + 0x6d3db6afu;
    y ^= y >> 15;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x0b4a4abdu; else y ^= 0xfacf4a45u;
    y -= x >> 5;
    y *= 0xe941d59bu;
    return y ^ (y >> 16);
}
unsigned f4832(unsigned x)
{
    unsigned y = x * 0x81173555u + 0x9c197cfdu;
    y ^= y >> 9;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x239d7df3u; else y ^= 0x019a8c43u;
    y -= x >> 3;
    y *= 0x445c52c1u;
    return y ^ (y >> 16);
}
unsigned f4833(unsigned x)
{
    unsigned y = x * 0xfd0ad94bu + 0xe50f40bbu;
    y ^= y >> 8;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xb8d9b9d9u; else y ^= 0xa0642131u;
    y -= x >> 5;
    y *= 0xe9a54017u;
    return y ^ (y >> 16);
}
unsigned f4834(unsigned x)
{
    unsigned y = x * 0x6189ebf1u + 0xf93cc569u;
    y ^= y >> 10;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xfb3c3befu; else y ^= 0x1afc388fu;
    y -= x >> 5;
    y *= 0x6439d71du;
    return y ^ (y >> 16);
}
unsigned f4835(unsigned x)
{
    unsigned y = x * 0xd68bdac7u + 0x7158aa87u;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x721fedb5u; else y ^= 0xdf3d3dddu;
    y -= x >> 5;
    y *= 0xabdadd53u;
    return y ^ (y >> 16);
}
unsigned f4836(unsigned x)
{
    unsigned y = x * 0x13af3f4du + 0x07af4b95u;
    y ^= y >> 15;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xf8e8c4abu; else y ^= 0x2c83b89bu;
    y -= x >> 5;
    y *= 0x39370439u;
    return y ^ (y >> 16);
}
unsigned f4837(unsigned x)
{
    unsigned y = x * 0xe3313f03u + 0xfab6a013u;
    y ^= y >> 14;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x063a2251u; else y ^= 0x37152c49u;
    y -= x >> 1;
    y *= 0xb0f8494fu;
    return y ^ (y >> 16);
}
unsigned f4838(unsigned x)
{
    unsigned y = x * 0x8d8feb69u + 0x9a711b81u;
    y ^= y >> 7;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x3f503427u; else y ^= 0x606df867u;
    y -= x >> 3;
    y *= 0xd72c5615u;
    return y ^ (y >> 16);
}
unsigned f4839(unsigned x)
{
    unsigned y = x * 0x92afa1ffu + 0xc0978d5fu;
    y ^= y >> 5;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xa41453adu; else y ^= 0x712e3875u;
    y -= x >> 7;
    y *= 0xa55fe00bu;
    return y ^ (y >> 16);
}
unsigned f4840(unsigned x)
{
    unsigned y = x * 0xf81b6c45u + 0xff42012du;
    y ^= y >> 4;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x21446663u; else y ^= 0x131da3f3u;
    y -= x >> 6;
    y *= 0xac8508b1u;
    return y ^ (y >> 16);
}
unsigned f4841(unsigned x)
{
    unsigned y = x * 0x4cb85fbbu + 0x1b879e6bu;
    y ^= y >> 8;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xbcc53dc9u; else y ^= 0x097e6e61u;
    y -= x >> 3;
    y *= 0x907cbd87u;
    return y ^ (y >> 16);
}
unsigned f4842(unsigned x)
{
    unsigned y = x * 0x0103fde1u + 0xe14d8899u;
    y ^= y >> 13;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0x0cf7f75fu; else y ^= 0x43a7273fu;
    y -= x >> 2;
    y *= 0x15db180du;
    return y ^ (y >> 16);
}
unsigned f4843(unsigned x)
{
    unsigned y = x * 0x07b59437u + 0xf33cbf37u;
    y ^= y >> 14;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xeeaa5ca5u; else y ^= 0xd19b9a0du;
    y -= x >> 3;
    y *= 0x1b3ebdc3u;
    return y ^ (y >> 16);
}
unsigned f4844(unsigned x)
{
    unsigned y = x * 0x8d5a9c3du + 0xdd96fdc5u;
    y ^= y >> 7;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0xa5fa431bu; else y ^= 0x6c1cae4bu;
    y -= x >> 7;
    y *= 0x9e534029u;
    return y ^ (y >> 16);
}
unsigned f4845(unsigned x)
{
    unsigned y = x * 0x26461b73u + 0xd4629bc3u;
    y ^= y >> 8;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x7543ec41u; else y ^= 0x99674779u;
    y -= x >> 1;
    y *= 0xc9567cbfu;
    return y ^ (y >> 16);
}
unsigned f4846(unsigned x)
{
    unsigned y = x * 0xc8eb0359u + 0x15256cb1u;
    y ^= y >> 12;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x69f36597u; else y ^= 0xed9a2517u;
    y -= x >> 7;
    y *= 0xa8b8fd05u;
    return y ^ (y >> 16);
}
unsigned f4847(unsigned x)
{
    unsigned y = x * 0x7779916fu + 0x5226a00fu;
    y ^= y >> 7;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000080u) y += 0x59d0e89du; else y ^= 0x697ac2a5u;
    y -= x >> 7;
    y *= 0xc131567bu;
    return y ^ (y >> 16);
}
unsigned f4848(unsigned x)
{
    unsigned y = x * 0x4e57af35u + 0xc8efa15du;
    y ^= y >> 12;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xfc203ad3u; else y ^= 0xfc1137a3u;
    y -= x >> 4;
    y *= 0xfd5a8aa1u;
    return y ^ (y >> 16);
}
unsigned f4849(unsigned x)
{
    unsigned y = x * 0xf5cc522bu + 0x1f83f81bu;
    y ^= y >> 12;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x60ab0db9u; else y ^= 0x9b531791u;
    y -= x >> 3;
    y *= 0x7eb566f7u;
    return y ^ (y >> 16);
}
unsigned f4850(unsigned x)
{
    unsigned y = x * 0xe3f5dbd1u + 0xcb8827c9u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xf38e5ecfu; else y ^= 0xb5d551efu;
    y -= x >> 1;
    y *= 0x78a4e4fdu;
    return y ^ (y >> 16);
}
unsigned f4851(unsigned x)
{
    unsigned y = x * 0xa0e379a7u + 0x0c4f8fe7u;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x6f62d795u; else y ^= 0xdb3d123du;
    y -= x >> 3;
    y *= 0x8cbd8a33u;
    return y ^ (y >> 16);
}
unsigned f4852(unsigned x)
{
    unsigned y = x * 0x0969852du + 0x54894bf5u;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xc8182d8bu; else y ^= 0xd2e79ffbu;
    y -= x >> 1;
    y *= 0xd67fc819u;
    return y ^ (y >> 16);
}
unsigned f4853(unsigned x)
{
    unsigned y = x * 0x8e08e3e3u + 0xd2041373u;
    y ^= y >> 9;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xe79b8231u; else y ^= 0xe0013ea9u;
    y -= x >> 2;
    y *= 0x21555c2fu;
    return y ^ (y >> 16);
}
unsigned f4854(unsigned x)
{
    unsigned y = x * 0x52016749u + 0x81c119e1u;
    y ^= y >> 15;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x02000000u) y += 0x3a20c307u; else y ^= 0x18030dc7u;
    y -= x >> 6;
    y *= 0x5669aff5u;
    return y ^ (y >> 16);
}
unsigned f4855(unsigned x)
{
    unsigned y = x * 0x0b672cdfu + 0x5c4deebfu;
    y ^= y >> 13;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x32a7098du; else y ^= 0x644fe8d5u;
    y -= x >> 1;
    y *= 0x38b538ebu;
    return y ^ (y >> 16);
}
unsigned f4856(unsigned x)
{
    unsigned y = x * 0x47d2fe25u + 0x921d5d8du;
    y ^= y >> 8;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0x510ffb43u; else y ^= 0x79684753u;
    y -= x >> 5;
    y *= 0xb453d891u;
    return y ^ (y >> 16);
}
unsigned f4857(unsigned x)
{
    unsigned y = x * 0x7205b09bu + 0xf9574dcbu;
    y ^= y >> 9;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0x79e229a9u; else y ^= 0xaded1cc1u;
    y -= x >> 5;
    y *= 0x8afe3c67u;
    return y ^ (y >> 16);
}
unsigned f4858(unsigned x)
{
    unsigned y = x * 0x539685c1u + 0xa657a2f9u;
    y ^= y >> 5;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xcc8e723fu; else y ^= 0x9969b89fu;
    y -= x >> 1;
    y *= 0xb23e3dedu;
    return y ^ (y >> 16);
}
unsigned f4859(unsigned x)
{
    unsigned y = x * 0x02848b17u + 0x9dd41c97u;
    y ^= y >> 5;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x47d05e85u; else y ^= 0xae9ca66du;
    y -= x >> 1;
    y *= 0x78b642a3u;
    return y ^ (y >> 16);
}
unsigned f4860(unsigned x)
{
    unsigned y = x * 0xe542fa1du + 0x93613625u;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xa48183fbu; else y ^= 0x0eb78dabu;
    y -= x >> 5;
    y *= 0x2e939c09u;
    return y ^ (y >> 16);
}
unsigned f4861(unsigned x)
{
    unsigned y = x * 0xe8989853u + 0x28ce0723u;
    y ^= y >> 3;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x8df7e421u; else y ^= 0x8ace11d9u;
    y -= x >> 2;
    y *= 0xca03e79fu;
    return y ^ (y >> 16);
}
unsigned f4862(unsigned x)
{
    unsigned y = x * 0xd96a1739u + 0x128f2311u;
    y ^= y >> 3;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xf3c74c77u; else y ^= 0x9e6bb277u;
    y -= x >> 5;
    y *= 0x83456ee5u;
    return y ^ (y >> 16);
}
unsigned f4863(unsigned x)
{
    unsigned y = x * 0x4147744fu + 0x5330796fu;
    y ^= y >> 13;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x4b7db67du; else y ^= 0x1208ab05u;
    y -= x >> 6;
    y *= 0xdcaa875bu;
    return y ^ (y >> 16);
}
unsigned f4864(unsigned x)
{
    unsigned y = x * 0xd7545915u + 0x5b8635bdu;
    y ^= y >> 6;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x69b2a7b3u; else y ^= 0x55d5d303u;
    y -= x >> 3;
    y *= 0xa9a7f281u;
    return y ^ (y >> 16);
}
unsigned f4865(unsigned x)
{
    unsigned y = x * 0xbfe37b0bu + 0xb7149f7bu;
    y ^= y >> 6;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xd0819199u; else y ^= 0x75177df1u;
    y -= x >> 2;
    y *= 0x9cc63dd7u;
    return y ^ (y >> 16);
}
unsigned f4866(unsigned x)
{
    unsigned y = x * 0x23dcfbb1u + 0xf3e6fa29u;
    y ^= y >> 14;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x1e4731afu; else y ^= 0x30075b4fu;
    y -= x >> 5;
    y *= 0x5f0e22ddu;
    return y ^ (y >> 16);
}
unsigned f4867(unsigned x)
{
    unsigned y = x * 0x4dc7c887u + 0x1acd6547u;
    y ^= y >> 7;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0x5a39f175u; else y ^= 0x45f5569du;
    y -= x >> 3;
    y *= 0x6447e713u;
    return y ^ (y >> 16);
}
unsigned f4868(unsigned x)
{
    unsigned y = x * 0x250dfb0du + 0x40b9bc55u;
    y ^= y >> 8;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x6535466bu; else y ^= 0xb31f775bu;
    y -= x >> 2;
    y *= 0x4625bbf9u;
    return y ^ (y >> 16);
}
unsigned f4869(unsigned x)
{
    unsigned y = x * 0xc0d438c3u + 0xebb376d3u;
    y ^= y >> 11;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x83d01211u; else y ^= 0x8d78c109u;
    y -= x >> 5;
    y *= 0x9d311f0fu;
    return y ^ (y >> 16);
}
unsigned f4870(unsigned x)
{
    unsigned y = x * 0x927c1329u + 0x259a8841u;
    y ^= y >> 13;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xfb9601e7u; else y ^= 0xb1571327u;
    y -= x >> 4;
    y *= 0xc11339d5u;
    return y ^ (y >> 16);
}
unsigned f4871(unsigned x)
{
    unsigned y = x * 0x84a967bfu + 0x94b1401fu;
    y ^= y >> 4;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0xc7fbef6du; else y ^= 0x82c00935u;
    y -= x >> 3;
    y *= 0xc29041cbu;
    return y ^ (y >> 16);
}
unsigned f4872(unsigned x)
{
    unsigned y = x * 0x0e62c005u + 0xbda529edu;
    y ^= y >> 3;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0xac674023u; else y ^= 0x19ccdab3u;
    y -= x >> 3;
    y *= 0x004dd871u;
    return y ^ (y >> 16);
}
unsigned f4873(unsigned x)
{
    unsigned y = x * 0xd2a4b17bu + 0x1c8eed2bu;
    y ^= y >> 8;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0x0f604589u; else y ^= 0x305d3b21u;
    y -= x >> 3;
    y *= 0x1c3c6b47u;
    return y ^ (y >> 16);
}
unsigned f4874(unsigned x)
{
    unsigned y = x * 0xa3803da1u + 0xfa212d59u;
    y ^= y >> 12;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x47c79d1fu; else y ^= 0x851139ffu;
    y -= x >> 5;
    y *= 0x823b93cdu;
    return y ^ (y >> 16);
}
unsigned f4875(unsigned x)
{
    unsigned y = x * 0xd49c31f7u + 0x37fe69f7u;
    y ^= y >> 6;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0x07a69065u; else y ^= 0x134222cdu;
    y -= x >> 2;
    y *= 0x51517783u;
    return y ^ (y >> 16);
}
unsigned f4876(unsigned x)
{
    unsigned y = x * 0x63b187fdu + 0xb2edde85u;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x88f274dbu; else y ^= 0xe9725d0bu;
    y -= x >> 4;
    y *= 0xff8d27e9u;
    return y ^ (y >> 16);
}
unsigned f4877(unsigned x)
{
    unsigned y = x * 0xce5ac533u + 0xbb676283u;
    y ^= y >> 15;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xbf5b0c01u; else y ^= 0x7f6c4c39u;
    y -= x >> 1;
    y *= 0xad6c027fu;
    return y ^ (y >> 16);
}
unsigned f4878(unsigned x)
{
    unsigned y = x * 0x234e5b19u + 0x74ae4971u;
    y ^= y >> 5;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x46fbe357u; else y ^= 0xa3082fd7u;
    y -= x >> 4;
    y *= 0x805a10c5u;
    return y ^ (y >> 16);
}
unsigned f4879(unsigned x)
{
    unsigned y = x * 0x29dc072fu + 0x187342cfu;
    y ^= y >> 3;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xc288b45du; else y ^= 0x56510365u;
    y -= x >> 2;
    y *= 0xb4a5683bu;
    return y ^ (y >> 16);
}
unsigned f4880(unsigned x)
{
    unsigned y = x * 0x0d4532f5u + 0x18b53a1du;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x0c4cc493u; else y ^= 0xbb805e63u;
    y -= x >> 7;
    y *= 0x15fc8a61u;
    return y ^ (y >> 16);
}
unsigned f4881(unsigned x)
{
    unsigned y = x * 0x024853ebu + 0x535936dbu;
    y ^= y >> 8;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0xb4154579u; else y ^= 0x5b095451u;
    y -= x >> 1;
    y *= 0x624fc4b7u;
    return y ^ (y >> 16);
}
unsigned f4882(unsigned x)
{
    unsigned y = x * 0x8bf74b91u + 0xf2b13c89u;
    y ^= y >> 3;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xf0deb48fu; else y ^= 0x1daa54afu;
    y -= x >> 2;
    y *= 0x75ad90bdu;
    return y ^ (y >> 16);
}
unsigned f4883(unsigned x)
{
    unsigned y = x * 0x89b0c767u + 0x9bea2aa7u;
    y ^= y >> 4;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x1fdd3b55u; else y ^= 0x303e0afdu;
    y -= x >> 3;
    y *= 0x2e71f3f3u;
    return y ^ (y >> 16);
}
unsigned f4884(unsigned x)
{
    unsigned y = x * 0xc2d4a0edu + 0x20189cb5u;
    y ^= y >> 11;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x53380f4bu; else y ^= 0x20c33ebbu;
    y -= x >> 1;
    y *= 0x6fe0dfd9u;
    return y ^ (y >> 16);
}
unsigned f4885(unsigned x)
{
    unsigned y = x * 0x658b3da3u + 0x765cca33u;
    y ^= y >> 3;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x018fd1f1u; else y ^= 0xcbd3b369u;
    y -= x >> 4;
    y *= 0xb60391efu;
    return y ^ (y >> 16);
}
unsigned f4886(unsigned x)
{
    unsigned y = x * 0x94b7ef09u + 0x455566a1u;
    y ^= y >> 8;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x02000000u) y += 0xcc27f0c7u; else y ^= 0x97820887u;
    y -= x >> 6;
    y *= 0x0060f3b5u;
    return y ^ (y >> 16);
}
unsigned f4887(unsigned x)
{
    unsigned y = x * 0xddee529fu + 0x1fd9817fu;
    y ^= y >> 4;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x3c4b054du; else y ^= 0xec569995u;
    y -= x >> 2;
    y *= 0xa1e8faabu;
    return y ^ (y >> 16);
}
unsigned f4888(unsigned x)
{
    unsigned y = x * 0xf302b1e5u + 0xc4b1664du;
    y ^= y >> 6;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000020u) y += 0x79423503u; else y ^= 0x4ee35e13u;
    y -= x >> 5;
    y *= 0x732b0851u;
    return y ^ (y >> 16);
}
unsigned f4889(unsigned x)
{
    unsigned y = x * 0x7b8d625bu + 0x9ac67c8bu;
    y ^= y >> 6;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xfef79169u; else y ^= 0xdc26c981u;
    y -= x >> 7;
    y *= 0x28af4a27u;
    return y ^ (y >> 16);
}
unsigned f4890(unsigned x)
{
    unsigned y = x * 0xf1792581u + 0x3b0227b9u;
    y ^= y >> 11;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x7a1b77ffu; else y ^= 0xa8b5ab5fu;
    y -= x >> 1;
    y *= 0xda0b19adu;
    return y ^ (y >> 16);
}
unsigned f4891(unsigned x)
{
    unsigned y = x * 0x707488d7u + 0x8ed3a757u;
    y ^= y >> 4;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00008000u) y += 0xd164f245u; else y ^= 0x8e640f2du;
    y -= x >> 6;
    y *= 0x47085c63u;
    return y ^ (y >> 16);
}
unsigned f4892(unsigned x)
{
    unsigned y = x * 0xdade45ddu + 0xce14f6e5u;
    y ^= y >> 8;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0x3c4515bbu; else y ^= 0xbde51c6bu;
    y -= x >> 1;
    y *= 0xcef7e3c9u;
    return y ^ (y >> 16);
}
unsigned f4893(unsigned x)
{
    unsigned y = x * 0xe784a213u + 0xe8c6ade3u;
    y ^= y >> 15;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xc62563e1u; else y ^= 0xe199f699u;
    y -= x >> 2;
    y *= 0x8b06cd5fu;
    return y ^ (y >> 16);
}
unsigned f4894(unsigned x)
{
    unsigned y = x * 0x424fcef9u + 0x98dadfd1u;
    y ^= y >> 8;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xf2092a37u; else y ^= 0x34879d37u;
    y -= x >> 3;
    y *= 0x3f2ee2a5u;
    return y ^ (y >> 16);
}
unsigned f4895(unsigned x)
{
    unsigned y = x * 0x16af4a0fu + 0xe606fc2fu;
    y ^= y >> 13;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x0d29e23du; else y ^= 0x942bcbc5u;
    y -= x >> 5;
    y *= 0x0e19f91bu;
    return y ^ (y >> 16);
}
unsigned f4896(unsigned x)
{
    unsigned y = x * 0xcd623cd5u + 0x4154ae7du;
    y ^= y >> 5;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x4fe69173u; else y ^= 0xb5a8d9c3u;
    y -= x >> 1;
    y *= 0xbb105241u;
    return y ^ (y >> 16);
}
unsigned f4897(unsigned x)
{
    unsigned y = x * 0xaff2dccbu + 0xf7e9be3bu;
    y ^= y >> 12;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xe31e2959u; else y ^= 0x36809ab1u;
    y -= x >> 1;
    y *= 0xf9c9fb97u;
    return y ^ (y >> 16);
}
unsigned f4898(unsigned x)
{
    unsigned y = x * 0x32fccb71u + 0x843eeee9u;
    y ^= y >> 6;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x6ccce76fu; else y ^= 0xaed63e0fu;
    y -= x >> 3;
    y *= 0x86bb2e9du;
    return y ^ (y >> 16);
}
unsigned f4899(unsigned x)
{
    unsigned y = x * 0x0d167647u + 0xaabde007u;
    y ^= y >> 4;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x9984b535u; else y ^= 0x26ef2f5du;
    y -= x >> 7;
    y *= 0xb333b0d3u;
    return y ^ (y >> 16);
}
unsigned f4900(unsigned x)
{
    unsigned y = x * 0xaaf576cdu + 0x427ded15u;
    y ^= y >> 12;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00002000u) y += 0x6118882bu; else y ^= 0xcb6af61bu;
    y -= x >> 4;
    y *= 0x676933b9u;
    return y ^ (y >> 16);
}
unsigned f4901(unsigned x)
{
    unsigned y = x * 0x3225f283u + 0x7c980d93u;
    y ^= y >> 11;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0x3392c1d1u; else y ^= 0x636a15c9u;
    y -= x >> 3;
    y *= 0x8944b4cfu;
    return y ^ (y >> 16);
}
unsigned f4902(unsigned x)
{
    unsigned y = x * 0xca6cfae9u + 0x5c49b501u;
    y ^= y >> 10;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x004e8fa7u; else y ^= 0x519bede7u;
    y -= x >> 4;
    y *= 0xe98add95u;
    return y ^ (y >> 16);
}
unsigned f4903(unsigned x)
{
    unsigned y = x * 0x82aded7fu + 0x4fdeb2dfu;
    y ^= y >> 5;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xd3cc4b2du; else y ^= 0xbceb99f5u;
    y -= x >> 4;
    y *= 0x81b7638bu;
    return y ^ (y >> 16);
}
unsigned f4904(unsigned x)
{
    unsigned y = x * 0x88ead3c5u + 0x661a12adu;
    y ^= y >> 3;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0xc998d9e3u; else y ^= 0x4f43d173u;
    y -= x >> 2;
    y *= 0x9ba36831u;
    return y ^ (y >> 16);
}
unsigned f4905(unsigned x)
{
    unsigned y = x * 0xc5b7c33bu + 0xe595fbebu;
    y ^= y >> 14;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0xf6600d49u; else y ^= 0xb8a1c7e1u;
    y -= x >> 6;
    y *= 0xa0ced907u;
    return y ^ (y >> 16);
}
unsigned f4906(unsigned x)
{
    unsigned y = x * 0xea393d61u + 0x03529219u;
    y ^= y >> 14;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xeb0202dfu; else y ^= 0x426f0cbfu;
    y -= x >> 2;
    y *= 0x79e4cf8du;
    return y ^ (y >> 16);
}
unsigned f4907(unsigned x)
{
    unsigned y = x * 0xd4858fb7u + 0x8b6bd4b7u;
    y ^= y >> 12;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00008000u) y += 0x34438425u; else y ^= 0x2ada6b8du;
    y -= x >> 1;
    y *= 0xc7d2f143u;
    return y ^ (y >> 16);
}
unsigned f4908(unsigned x)
{
    unsigned y = x * 0x890133bdu + 0x72ae7f45u;
    y ^= y >> 3;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0xf371669bu; else y ^= 0xa9a7cbcbu;
    y -= x >> 4;
    y *= 0x868bcfa9u;
    return y ^ (y >> 16);
}
unsigned f4909(unsigned x)
{
    unsigned y = x * 0x100e2ef3u + 0xe983e943u;
    y ^= y >> 4;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x0b0eebc1u; else y ^= 0x57af10f9u;
    y -= x >> 3;
    y *= 0x064c483fu;
    return y ^ (y >> 16);
}
unsigned f4910(unsigned x)
{
    unsigned y = x * 0xfe2672d9u + 0x986ce631u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x8f672117u; else y ^= 0xa801fa97u;
    y -= x >> 6;
    y *= 0x4afbe485u;
    return y ^ (y >> 16);
}
unsigned f4911(unsigned x)
{
    unsigned y = x * 0x79393cefu + 0x9c03a58fu;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xe599401du; else y ^= 0x25710425u;
    y -= x >> 7;
    y *= 0xfa0039fbu;
    return y ^ (y >> 16);
}
unsigned f4912(unsigned x)
{
    unsigned y = x * 0xe0e376b5u + 0x923c92ddu;
    y ^= y >> 6;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00200000u) y += 0x6c780e53u; else y ^= 0xa8e74523u;
    y -= x >> 7;
    y *= 0xbd9b4a21u;
    return y ^ (y >> 16);
}
unsigned f4913(unsigned x)
{
    unsigned y = x * 0x07db15abu + 0x045e359bu;
    y ^= y >> 14;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x61543d39u; else y ^= 0xacd55111u;
    y -= x >> 6;
    y *= 0x99ace277u;
    return y ^ (y >> 16);
}
unsigned f4914(unsigned x)
{
    unsigned y = x * 0xdba57b51u + 0xa0e81149u;
    y ^= y >> 11;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0x1f89ca4fu; else y ^= 0xafa3176fu;
    y -= x >> 4;
    y *= 0xc86efc7du;
    return y ^ (y >> 16);
}
unsigned f4915(unsigned x)
{
    unsigned y = x * 0x9c70d527u + 0x7e608567u;
    y ^= y >> 5;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0x8c685f15u; else y ^= 0x32e0c3bdu;
    y -= x >> 4;
    y *= 0x86851db3u;
    return y ^ (y >> 16);
}
unsigned f4916(unsigned x)
{
    unsigned y = x * 0x11a87cadu + 0xf3c1ad75u;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xa9ceb10bu; else y ^= 0xbeae9d7bu;
    y -= x >> 3;
    y *= 0x6c76b799u;
    return y ^ (y >> 16);
}
unsigned f4917(unsigned x)
{
    unsigned y = x * 0xa89c5763u + 0xe4fd40f3u;
    y ^= y >> 5;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x9890e1b1u; else y ^= 0x5893e829u;
    y -= x >> 4;
    y *= 0xc06c87afu;
    return y ^ (y >> 16);
}
unsigned f4918(unsigned x)
{
    unsigned y = x * 0xd15336c9u + 0xa1cf7361u;
    y ^= y >> 10;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xf881de87u; else y ^= 0x82bcc347u;
    y -= x >> 7;
    y *= 0x3dc8f775u;
    return y ^ (y >> 16);
}
unsigned f4919(unsigned x)
{
    unsigned y = x * 0x6a60385fu + 0x12d8d43fu;
    y ^= y >> 5;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00800000u) y += 0x3eb7c10du; else y ^= 0x0c570a55u;
    y -= x >> 2;
    y *= 0x58f37c6bu;
    return y ^ (y >> 16);
}
unsigned f4920(unsigned x)
{
    unsigned y = x * 0x4f5325a5u + 0xdcb72f0du;
    y ^= y >> 14;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0x7b632ec3u; else y ^= 0x2d8634d3u;
    y -= x >> 5;
    y *= 0xb46ef811u;
    return y ^ (y >> 16);
}
unsigned f4921(unsigned x)
{
    unsigned y = x * 0x561bd41bu + 0xca956b4bu;
    y ^= y >> 15;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xcf51b929u; else y ^= 0x89263641u;
    y -= x >> 7;
    y *= 0x811317e7u;
    return y ^ (y >> 16);
}
unsigned f4922(unsigned x)
{
    unsigned y = x * 0xe6788541u + 0x296a6c79u;
    y ^= y >> 3;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0xadf33dbfu; else y ^= 0x2c555e1fu;
    y -= x >> 2;
    y *= 0x8e00b56du;
    return y ^ (y >> 16);
}
unsigned f4923(unsigned x)
{
    unsigned y = x * 0x0b474697u + 0x32def217u;
    y ^= y >> 10;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xab7a4605u; else y ^= 0x6f7d37edu;
    y -= x >> 4;
    y *= 0x0da93623u;
    return y ^ (y >> 16);
}
unsigned f4924(unsigned x)
{
    unsigned y = x * 0x1852519du + 0x2a9277a5u;
    y ^= y >> 7;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x2f6f677bu; else y ^= 0x26526b2bu;
    y -= x >> 6;
    y *= 0x3c00eb89u;
    return y ^ (y >> 16);
}
unsigned f4925(unsigned x)
{
    unsigned y = x * 0xefef6bd3u + 0xd23714a3u;
    y ^= y >> 5;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xa2cfa3a1u; else y ^= 0xc4039b59u;
    y -= x >> 2;
    y *= 0x4eb4731fu;
    return y ^ (y >> 16);
}
unsigned f4926(unsigned x)
{
    unsigned y = x * 0x4a8a46b9u + 0x48bc5c91u;
    y ^= y >> 14;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0xc58dc7f7u; else y ^= 0x6e8f47f7u;
    y -= x >> 1;
    y *= 0x1af91665u;
    return y ^ (y >> 16);
}
unsigned f4927(unsigned x)
{
    unsigned y = x * 0x4ef1dfcfu + 0xb6813eefu;
    y ^= y >> 5;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x720ecdfdu; else y ^= 0x5ff8ac85u;
    y -= x >> 3;
    y *= 0xd5502adbu;
    return y ^ (y >> 16);
}
unsigned f4928(unsigned x)
{
    unsigned y = x * 0xfd00e095u + 0x4444e73du;
    y ^= y >> 7;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x65f93b33u; else y ^= 0xd5d3a083u;
    y -= x >> 5;
    y *= 0xee557201u;
    return y ^ (y >> 16);
}
unsigned f4929(unsigned x)
{
    unsigned y = x * 0x94f8fe8bu + 0x344e9cfbu;
    y ^= y >> 8;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x5e6f8119u; else y ^= 0x1f5f7771u;
    y -= x >> 7;
    y *= 0x84707957u;
    return y ^ (y >> 16);
}
unsigned f4930(unsigned x)
{
    unsigned y = x * 0xf4a95b31u + 0x7d04a3a9u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x228d5d2fu; else y ^= 0x8828e0cfu;
    y -= x >> 3;
    y *= 0xdd00fa5du;
    return y ^ (y >> 16);
}
unsigned f4931(unsigned x)
{
    unsigned y = x * 0x0837e407u + 0x69ea1ac7u;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xa9c038f5u; else y ^= 0xd8eac81du;
    y -= x >> 4;
    y *= 0x085e3a93u;
    return y ^ (y >> 16);
}
unsigned f4932(unsigned x)
{
    unsigned y = x * 0x9725b28du + 0x7bbbddd5u;
    y ^= y >> 7;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x945289ebu; else y ^= 0x622634dbu;
    y -= x >> 3;
    y *= 0xeac16b79u;
    return y ^ (y >> 16);
}
unsigned f4933(unsigned x)
{
    unsigned y = x * 0x16e66c43u + 0x72246453u;
    y ^= y >> 7;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x5b423191u; else y ^= 0xeba92a89u;
    y -= x >> 2;
    y *= 0x90f30a8fu;
    return y ^ (y >> 16);
}
unsigned f4934(unsigned x)
{
    unsigned y = x * 0x7322a2a9u + 0x093ea1c1u;
    y ^= y >> 6;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x02000000u) y += 0x2139dd67u; else y ^= 0xe9fc88a7u;
    y -= x >> 3;
    y *= 0xaa534155u;
    return y ^ (y >> 16);
}
unsigned f4935(unsigned x)
{
    unsigned y = x * 0x187d333fu + 0xf2dfe59fu;
    y ^= y >> 15;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0x994566edu; else y ^= 0xee70eab5u;
    y -= x >> 3;
    y *= 0x6a95454bu;
    return y ^ (y >> 16);
}
unsigned f4936(unsigned x)
{
    unsigned y = x * 0xb173a785u + 0xdf60bb6du;
    y ^= y >> 15;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x389933a3u; else y ^= 0xd8428833u;
    y -= x >> 3;
    y *= 0xa445b7f1u;
    return y ^ (y >> 16);
}
unsigned f4937(unsigned x)
{
    unsigned y = x * 0x1db194fbu + 0x735ccaabu;
    y ^= y >> 7;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0x8f849509u; else y ^= 0xcd0c14a1u;
    y -= x >> 1;
    y *= 0xd1f406c7u;
    return y ^ (y >> 16);
}
unsigned f4938(unsigned x)
{
    unsigned y = x * 0xeaeefd21u + 0xbfa1b6d9u;
    y ^= y >> 4;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x6267289fu; else y ^= 0xdc809f7fu;
    y -= x >> 1;
    y *= 0xae96cb4du;
    return y ^ (y >> 16);
}
unsigned f4939(unsigned x)
{
    unsigned y = x * 0x2b31ad77u + 0xa644ff77u;
    y ^= y >> 12;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00008000u) y += 0x9e4137e5u; else y ^= 0x5f24744du;
    y -= x >> 7;
    y *= 0x1e832b03u;
    return y ^ (y >> 16);
}
unsigned f4940(unsigned x)
{
    unsigned y = x * 0x9f099f7du + 0x7b98e005u;
    y ^= y >> 13;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xbd37185bu; else y ^= 0x097cfa8bu;
    y -= x >> 7;
    y *= 0x310f3769u;
    return y ^ (y >> 16);
}
unsigned f4941(unsigned x)
{
    unsigned y = x * 0xfb2058b3u + 0x93783003u;
    y ^= y >> 6;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x4e1f8b81u; else y ^= 0x44ef95b9u;
    y -= x >> 3;
    y *= 0x1fb74dffu;
    return y ^ (y >> 16);
}
unsigned f4942(unsigned x)
{
    unsigned y = x * 0x47334a99u + 0x3b2142f1u;
    y ^= y >> 6;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000200u) y += 0x46f51ed7u; else y ^= 0x15478557u;
    y -= x >> 6;
    y *= 0x125e7845u;
    return y ^ (y >> 16);
}
unsigned f4943(unsigned x)
{
    unsigned y = x * 0x215132afu + 0x4d97c84fu;
    y ^= y >> 7;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0x44c28bddu; else y ^= 0x959ac4e5u;
    y -= x >> 6;
    y *= 0x4901cbbbu;
    return y ^ (y >> 16);
}
unsigned f4944(unsigned x)
{
    unsigned y = x * 0xc2f27a75u + 0x0c45ab9du;
    y ^= y >> 6;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x0c621813u; else y ^= 0x5905ebe3u;
    y -= x >> 6;
    y *= 0xc9f6c9e1u;
    return y ^ (y >> 16);
}
unsigned f4945(unsigned x)
{
    unsigned y = x * 0x2e44976bu + 0x9f52f45bu;
    y ^= y >> 7;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x3627f4f9u; else y ^= 0xab770dd1u;
    y -= x >> 7;
    y *= 0x088cc037u;
    return y ^ (y >> 16);
}
unsigned f4946(unsigned x)
{
    unsigned y = x * 0x98c06b11u + 0x88eca609u;
    y ^= y >> 6;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x1b4fa00fu; else y ^= 0x3c7f9a2fu;
    y -= x >> 3;
    y *= 0xd2a9283du;
    return y ^ (y >> 16);
}
unsigned f4947(unsigned x)
{
    unsigned y = x * 0x2ce3a2e7u + 0xdc72a027u;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x8ec442d5u; else y ^= 0x19e53c7du;
    y -= x >> 4;
    y *= 0x64b70773u;
    return y ^ (y >> 16);
}
unsigned f4948(unsigned x)
{
    unsigned y = x * 0x47a5186du + 0x1e447e35u;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0xd39c12cbu; else y ^= 0x7969bc3bu;
    y -= x >> 4;
    y *= 0x7a014f59u;
    return y ^ (y >> 16);
}
unsigned f4949(unsigned x)
{
    unsigned y = x * 0x96fc3123u + 0xc2a577b3u;
    y ^= y >> 7;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0x525eb171u; else y ^= 0x9901dce9u;
    y -= x >> 1;
    y *= 0xbc503d6fu;
    return y ^ (y >> 16);
}
unsigned f4950(unsigned x)
{
    unsigned y = x * 0xa5933e89u + 0x41ef4021u;
    y ^= y >> 15;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xf2ee8c47u; else y ^= 0x62733e07u;
    y -= x >> 2;
    y *= 0xc861bb35u;
    return y ^ (y >> 16);
}
unsigned f4951(unsigned x)
{
    unsigned y = x * 0x9c7cde1fu + 0x160be6ffu;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00800000u) y += 0x6bad3ccdu; else y ^= 0x73113b15u;
    y -= x >> 4;
    y *= 0x4594be2bu;
    return y ^ (y >> 16);
}
unsigned f4952(unsigned x)
{
    unsigned y = x * 0x06845965u + 0xa0eeb7cdu;
    y ^= y >> 3;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x7732e883u; else y ^= 0x1a10cb93u;
    y -= x >> 2;
    y *= 0xfddfa7d1u;
    return y ^ (y >> 16);
}
unsigned f4953(unsigned x)
{
    unsigned y = x * 0x597105dbu + 0x65841a0bu;
    y ^= y >> 12;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x68b0a0e9u; else y ^= 0xbfab6301u;
    y -= x >> 7;
    y *= 0xa7e9a5a7u;
    return y ^ (y >> 16);
}
unsigned f4954(unsigned x)
{
    unsigned y = x * 0xa854a501u + 0x14507139u;
    y ^= y >> 8;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00020000u) y += 0x33d5c37fu; else y ^= 0x6508d0dfu;
    y -= x >> 7;
    y *= 0xdfdf112du;
    return y ^ (y >> 16);
}
unsigned f4955(unsigned x)
{
    unsigned y = x * 0x56bcc457u + 0x22b5fcd7u;
    y ^= y >> 9;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x5fd059c5u; else y ^= 0x78a820adu;
    y -= x >> 1;
    y *= 0xcc58cfe3u;
    return y ^ (y >> 16);
}
unsigned f4956(unsigned x)
{
    unsigned y = x * 0x9f5f1d5du + 0xe799b865u;
    y ^= y >> 7;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x20000000u) y += 0xb5c0793bu; else y ^= 0x84bf79ebu;
    y -= x >> 1;
    y *= 0xd36eb349u;
    return y ^ (y >> 16);
}
unsigned f4957(unsigned x)
{
    unsigned y = x * 0x7198f593u + 0xf9df3b63u;
    y ^= y >> 12;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x79b6a361u; else y ^= 0x34cb0019u;
    y -= x >> 4;
    y *= 0xc0ccd8dfu;
    return y ^ (y >> 16);
}
unsigned f4958(unsigned x)
{
    unsigned y = x * 0x3fd97e79u + 0xbcf39951u;
    y ^= y >> 7;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xd21525b7u; else y ^= 0x4542b2b7u;
    y -= x >> 3;
    y *= 0x80640a25u;
    return y ^ (y >> 16);
}
unsigned f4959(unsigned x)
{
    unsigned y = x * 0x05cf358fu + 0x155f41afu;
    y ^= y >> 14;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x5bec79bdu; else y ^= 0x142f4d45u;
    y -= x >> 3;
    y *= 0x4a0d1c9bu;
    return y ^ (y >> 16);
}
unsigned f4960(unsigned x)
{
    unsigned y = x * 0xbff04455u + 0x1b16dffdu;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xfbaaa4f3u; else y ^= 0x2b162743u;
    y -= x >> 6;
    y *= 0x793751c1u;
    return y ^ (y >> 16);
}
unsigned f4961(unsigned x)
{
    unsigned y = x * 0xf6b5e04bu + 0xb9033bbbu;
    y ^= y >> 4;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x703598d9u; else y ^= 0x2a741431u;
    y -= x >> 4;
    y *= 0x8079b717u;
    return y ^ (y >> 16);
}
unsigned f4962(unsigned x)
{
    unsigned y = x * 0x8ea2aaf1u + 0x70f81869u;
    y ^= y >> 3;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0x3b4892efu; else y ^= 0x6cbf438fu;
    y -= x >> 2;
    y *= 0x239f861du;
    return y ^ (y >> 16);
}
unsigned f4963(unsigned x)
{
    unsigned y = x * 0xf2ec11c7u + 0x61121587u;
    y ^= y >> 9;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0xc4ac7cb5u; else y ^= 0x72a820ddu;
    y -= x >> 6;
    y *= 0x93878453u;
    return y ^ (y >> 16);
}
unsigned f4964(unsigned x)
{
    unsigned y = x * 0x9b5eae4du + 0x1b338e95u;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0x66a34babu; else y ^= 0x2411339bu;
    y -= x >> 7;
    y *= 0xddee6339u;
    return y ^ (y >> 16);
}
unsigned f4965(unsigned x)
{
    unsigned y = x * 0x0ed5a603u + 0x51187b13u;
    y ^= y >> 10;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x009e6151u; else y ^= 0x18f5ff49u;
    y -= x >> 3;
    y *= 0x8ffc204fu;
    return y ^ (y >> 16);
}
unsigned f4966(unsigned x)
{
    unsigned y = x * 0x8a5d0a69u + 0xb7394e81u;
    y ^= y >> 10;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xf217eb27u; else y ^= 0xe338e367u;
    y -= x >> 3;
    y *= 0x1d2c6515u;
    return y ^ (y >> 16);
}
unsigned f4967(unsigned x)
{
    unsigned y = x * 0x91d738ffu + 0x3e74d85fu;
    y ^= y >> 15;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0xaa2742adu; else y ^= 0xa60ffb75u;
    y -= x >> 5;
    y *= 0xc4e9e70bu;
    return y ^ (y >> 16);
}
unsigned f4968(unsigned x)
{
    unsigned y = x * 0x91bd3b45u + 0xd039242du;
    y ^= y >> 4;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x79284d63u; else y ^= 0x9988fef3u;
    y -= x >> 7;
    y *= 0xfff4c7b1u;
    return y ^ (y >> 16);
}
unsigned f4969(unsigned x)
{
    unsigned y = x * 0x925226bbu + 0x82a3596bu;
    y ^= y >> 5;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0xb88ddcc9u; else y ^= 0x585c2161u;
    y -= x >> 6;
    y *= 0x236bf487u;
    return y ^ (y >> 16);
}
unsigned f4970(unsigned x)
{
    unsigned y = x * 0x7b617ce1u + 0xb1ce9b99u;
    y ^= y >> 11;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0xd9b70e5fu; else y ^= 0x7405f23fu;
    y -= x >> 6;
    y *= 0x9211870du;
    return y ^ (y >> 16);
}
unsigned f4971(unsigned x)
{
    unsigned y = x * 0xbc608b37u + 0x0149ea37u;
    y ^= y >> 4;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x2f5faba5u; else y ^= 0xb6e03d0du;
    y -= x >> 2;
    y *= 0xb52224c3u;
    return y ^ (y >> 16);
}
unsigned f4972(unsigned x)
{
    unsigned y = x * 0x078acb3du + 0xec6d00c5u;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x20000000u) y += 0x7e038a1bu; else y ^= 0x25b1e94bu;
    y -= x >> 4;
    y *= 0xbcd75f29u;
    return y ^ (y >> 16);
}
unsigned f4973(unsigned x)
{
    unsigned y = x * 0x5f514273u + 0xae0436c3u;
    y ^= y >> 10;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x3e4ceb41u; else y ^= 0x29edda79u;
    y -= x >> 3;
    y *= 0x056d13bfu;
    return y ^ (y >> 16);
}
unsigned f4974(unsigned x)
{
    unsigned y = x * 0xac34e259u + 0xd78b5fb1u;
    y ^= y >> 12;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x3165dc97u; else y ^= 0xc398d017u;
    y -= x >> 3;
    y *= 0xa041cc05u;
    return y ^ (y >> 16);
}
unsigned f4975(unsigned x)
{
    unsigned y = x * 0x9de3e86fu + 0x5defab0fu;
    y ^= y >> 10;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x21c4979du; else y ^= 0x258e45a5u;
    y -= x >> 7;
    y *= 0x196a1d7bu;
    return y ^ (y >> 16);
}
unsigned f4976(unsigned x)
{
    unsigned y = x * 0x6d323e35u + 0x1d90845du;
    y ^= y >> 10;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x9bcae1d3u; else y ^= 0x209c52a3u;
    y -= x >> 7;
    y *= 0xd0cf09a1u;
    return y ^ (y >> 16);
}
unsigned f4977(unsigned x)
{
    unsigned y = x * 0x5d44d92bu + 0x50f7731bu;
    y ^= y >> 3;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0xc0506cb9u; else y ^= 0x31ae8a91u;
    y -= x >> 2;
    y *= 0x52af5df7u;
    return y ^ (y >> 16);
}
unsigned f4978(unsigned x)
{
    unsigned y = x * 0x49081ad1u + 0x1d7efac9u;
    y ^= y >> 6;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0x3ff035cfu; else y ^= 0x54ffdcefu;
    y -= x >> 7;
    y *= 0xb61c13fdu;
    return y ^ (y >> 16);
}
unsigned f4979(unsigned x)
{
    unsigned y = x * 0x4ec930a7u + 0x9ee07ae7u;
    y ^= y >> 13;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0xc0b0e695u; else y ^= 0xdc0b753du;
    y -= x >> 6;
    y *= 0x58c7b133u;
    return y ^ (y >> 16);
}
unsigned f4980(unsigned x)
{
    unsigned y = x * 0x768a742du + 0xae610ef5u;
    y ^= y >> 10;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x9860348bu; else y ^= 0xddb49afbu;
    y -= x >> 7;
    y *= 0x0640a719u;
    return y ^ (y >> 16);
}
unsigned f4981(unsigned x)
{
    unsigned y = x * 0x306acae3u + 0x74156e73u;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x94b94131u; else y ^= 0x5fdd91a9u;
    y -= x >> 3;
    y *= 0xe56eb32fu;
    return y ^ (y >> 16);
}
unsigned f4982(unsigned x)
{
    unsigned y = x * 0x6f380649u + 0x9074cce1u;
    y ^= y >> 9;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x02000000u) y += 0xaf2dfa07u; else y ^= 0x7f6578c7u;
    y -= x >> 5;
    y *= 0x19eb3ef5u;
    return y ^ (y >> 16);
}
unsigned f4983(unsigned x)
{
    unsigned y = x * 0x200443dfu + 0xca32b9bfu;
    y ^= y >> 6;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0xb4eb788du; else y ^= 0x8f452bd5u;
    y -= x >> 5;
    y *= 0x0f8cbfebu;
    return y ^ (y >> 16);
}
unsigned f4984(unsigned x)
{
    unsigned y = x * 0x82564d25u + 0x9818008du;
    y ^= y >> 5;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x4c716243u; else y ^= 0xd9432253u;
    y -= x >> 2;
    y *= 0x953d1791u;
    return y ^ (y >> 16);
}
unsigned f4985(unsigned x)
{
    unsigned y = x * 0x9d4cf79bu + 0x085288cbu;
    y ^= y >> 8;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x08d448a9u; else y ^= 0x4a764fc1u;
    y -= x >> 1;
    y *= 0x70f2f367u;
    return y ^ (y >> 16);
}
unsigned f4986(unsigned x)
{
    unsigned y = x * 0x6ccd84c1u + 0x5e7435f9u;
    y ^= y >> 10;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x9783093fu; else y ^= 0x5390039fu;
    y -= x >> 7;
    y *= 0xa1662cedu;
    return y ^ (y >> 16);
}
unsigned f4987(unsigned x)
{
    unsigned y = x * 0x96950217u + 0xb718c797u;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x38272d85u; else y ^= 0x90a4c96du;
    y -= x >> 5;
    y *= 0x42d729a3u;
    return y ^ (y >> 16);
}
unsigned f4988(unsigned x)
{
    unsigned y = x * 0x31c4a91du + 0x03eab925u;
    y ^= y >> 6;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x20000000u) y += 0xc6f84afbu; else y ^= 0xd5ec48abu;
    y -= x >> 2;
    y *= 0xb3013b09u;
    return y ^ (y >> 16);
}
unsigned f4989(unsigned x)
{
    unsigned y = x * 0x9c413f53u + 0x347f2223u;
    y ^= y >> 14;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x609a6321u; else y ^= 0xf6b024d9u;
    y -= x >> 4;
    y *= 0x4d0ffe9fu;
    return y ^ (y >> 16);
}
unsigned f4990(unsigned x)
{
    unsigned y = x * 0x2ffd7639u + 0x50409611u;
    y ^= y >> 9;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x3b5f4377u; else y ^= 0x7161dd77u;
    y -= x >> 6;
    y *= 0x992fbde5u;
    return y ^ (y >> 16);
}
unsigned f4991(unsigned x)
{
    unsigned y = x * 0x17074b4fu + 0x1361046fu;
    y ^= y >> 6;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x6c82e57du; else y ^= 0x0f8fae05u;
    y -= x >> 4;
    y *= 0x4410ce5bu;
    return y ^ (y >> 16);
}
unsigned f4992(unsigned x)
{
    unsigned y = x * 0x2ff06815u + 0x3c8a98bdu;
    y ^= y >> 8;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00200000u) y += 0x20baceb3u; else y ^= 0xea306e03u;
    y -= x >> 4;
    y *= 0x5175f181u;
    return y ^ (y >> 16);
}
unsigned f4993(unsigned x)
{
    unsigned y = x * 0x1ce9820bu + 0x92c79a7bu;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x06307099u; else y ^= 0x127e70f1u;
    y -= x >> 5;
    y *= 0xf1a5b4d7u;
    return y ^ (y >> 16);
}
unsigned f4994(unsigned x)
{
    unsigned y = x * 0xe6a8bab1u + 0xb2d94d29u;
    y ^= y >> 4;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x72be88afu; else y ^= 0xcd59664fu;
    y -= x >> 6;
    y *= 0xdc56d1ddu;
    return y ^ (y >> 16);
}
unsigned f4995(unsigned x)
{
    unsigned y = x * 0x40f2ff87u + 0x58f5d047u;
    y ^= y >> 3;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0xe4098075u; else y ^= 0xcae7399du;
    y -= x >> 6;
    y *= 0x446f8e13u;
    return y ^ (y >> 16);
}
unsigned f4996(unsigned x)
{
    unsigned y = x * 0x29606a0du + 0x0fa4ff55u;
    y ^= y >> 5;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xffcacd6bu; else y ^= 0x7debf25bu;
    y -= x >> 3;
    y *= 0x0eb01af9u;
    return y ^ (y >> 16);
}
unsigned f4997(unsigned x)
{
    unsigned y = x * 0x79b39fc3u + 0x5e3451d3u;
    y ^= y >> 15;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xe9675111u; else y ^= 0x9e109409u;
    y -= x >> 1;
    y *= 0x221ff60fu;
    return y ^ (y >> 16);
}
unsigned f4998(unsigned x)
{
    unsigned y = x * 0xcddc3229u + 0xb0f9bb41u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0xc6a8b8e7u; else y ^= 0x6610fe27u;
    y -= x >> 1;
    y *= 0x1bd648d5u;
    return y ^ (y >> 16);
}
unsigned f4999(unsigned x)
{
    unsigned y = x * 0xfa7bfebfu + 0xb35d8b1fu;
    y ^= y >> 9;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x5831de6du; else y ^= 0x3288cc35u;
    y -= x >> 4;
    y *= 0x987548cbu;
    return y ^ (y >> 16);
}
