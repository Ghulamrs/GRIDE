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
unsigned f1500(unsigned x)
{
    unsigned y = x * 0x6696a85du + 0x2899e765u;
    y ^= y >> 9;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0xcb267c3bu; else y ^= 0x0818c0ebu;
    y -= x >> 7;
    y *= 0xde13ee49u;
    return y ^ (y >> 16);
}
unsigned f1501(unsigned x)
{
    unsigned y = x * 0xa75c5893u + 0xf83a6263u;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xb6683e61u; else y ^= 0x0ba3ff19u;
    y -= x >> 7;
    y *= 0x92e36bdfu;
    return y ^ (y >> 16);
}
unsigned f1502(unsigned x)
{
    unsigned y = x * 0x97c37979u + 0x980d7851u;
    y ^= y >> 15;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x780b18b7u; else y ^= 0xd10529b7u;
    y -= x >> 1;
    y *= 0x4c72b525u;
    return y ^ (y >> 16);
}
unsigned f1503(unsigned x)
{
    unsigned y = x * 0x7030888fu + 0x3a1998afu;
    y ^= y >> 8;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x0fc584bdu; else y ^= 0x4af2fc45u;
    y -= x >> 4;
    y *= 0x94b09f9bu;
    return y ^ (y >> 16);
}
unsigned f1504(unsigned x)
{
    unsigned y = x * 0x7e7faf55u + 0xb2c16efdu;
    y ^= y >> 5;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x20db87f3u; else y ^= 0x7810ce43u;
    y -= x >> 3;
    y *= 0xc8d26cc1u;
    return y ^ (y >> 16);
}
unsigned f1505(unsigned x)
{
    unsigned y = x * 0x4ec0234bu + 0x27cbc2bbu;
    y ^= y >> 15;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x1eb913d9u; else y ^= 0xa9e97331u;
    y -= x >> 2;
    y *= 0x02652a17u;
    return y ^ (y >> 16);
}
unsigned f1506(unsigned x)
{
    unsigned y = x * 0xc4ba85f1u + 0x1fda5769u;
    y ^= y >> 8;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0x5acf65efu; else y ^= 0x1f711a8fu;
    y -= x >> 5;
    y *= 0xb2da111du;
    return y ^ (y >> 16);
}
unsigned f1507(unsigned x)
{
    unsigned y = x * 0x9c1a44c7u + 0xef47cc87u;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x394d67b5u; else y ^= 0xe4c62fddu;
    y -= x >> 3;
    y *= 0xece5e753u;
    return y ^ (y >> 16);
}
unsigned f1508(unsigned x)
{
    unsigned y = x * 0xafd1f94du + 0xf3247d95u;
    y ^= y >> 6;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x9b0b0eabu; else y ^= 0xe3a93a9bu;
    y -= x >> 6;
    y *= 0x2dcb5e39u;
    return y ^ (y >> 16);
}
unsigned f1509(unsigned x)
{
    unsigned y = x * 0x8a12c903u + 0x7cca6213u;
    y ^= y >> 10;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x79bfbc51u; else y ^= 0x37e3be49u;
    y -= x >> 4;
    y *= 0xe568734fu;
    return y ^ (y >> 16);
}
unsigned f1510(unsigned x)
{
    unsigned y = x * 0xc4eec569u + 0xb03fed81u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xf85b9e27u; else y ^= 0xa0961a67u;
    y -= x >> 6;
    y *= 0xae9ed015u;
    return y ^ (y >> 16);
}
unsigned f1511(unsigned x)
{
    unsigned y = x * 0xe07e4bffu + 0x5561ef5fu;
    y ^= y >> 4;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x741c0dadu; else y ^= 0x3b246a75u;
    y -= x >> 4;
    y *= 0x526f2a0bu;
    return y ^ (y >> 16);
}
unsigned f1512(unsigned x)
{
    unsigned y = x * 0x16206645u + 0xa78c732du;
    y ^= y >> 4;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0xa3b2f063u; else y ^= 0x063a65f3u;
    y -= x >> 1;
    y *= 0xfedfa2b1u;
    return y ^ (y >> 16);
}
unsigned f1513(unsigned x)
{
    unsigned y = x * 0x892e29bbu + 0xf93aa06bu;
    y ^= y >> 4;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x389917c9u; else y ^= 0xeb1e4061u;
    y -= x >> 5;
    y *= 0xbf852787u;
    return y ^ (y >> 16);
}
unsigned f1514(unsigned x)
{
    unsigned y = x * 0xb43917e1u + 0x78d59a99u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00020000u) y += 0xf363a15fu; else y ^= 0xa94a893fu;
    y -= x >> 3;
    y *= 0xf047d20du;
    return y ^ (y >> 16);
}
unsigned f1515(unsigned x)
{
    unsigned y = x * 0x46ac7e37u + 0xf9aa6137u;
    y ^= y >> 10;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x5eb456a5u; else y ^= 0xec070c0du;
    y -= x >> 4;
    y *= 0x43ba47c3u;
    return y ^ (y >> 16);
}
unsigned f1516(unsigned x)
{
    unsigned y = x * 0x8169d63du + 0x47beafc5u;
    y ^= y >> 7;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x9d1d0d1bu; else y ^= 0x7b78b04bu;
    y -= x >> 4;
    y *= 0xbd1c1a29u;
    return y ^ (y >> 16);
}
unsigned f1517(unsigned x)
{
    unsigned y = x * 0xb1b82573u + 0xaefcddc3u;
    y ^= y >> 6;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x950e0641u; else y ^= 0xd2605979u;
    y -= x >> 3;
    y *= 0xdadf26bfu;
    return y ^ (y >> 16);
}
unsigned f1518(unsigned x)
{
    unsigned y = x * 0x609e5d59u + 0xedeebeb1u;
    y ^= y >> 9;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0x7aa74f97u; else y ^= 0xd780c717u;
    y -= x >> 2;
    y *= 0xd147f705u;
    return y ^ (y >> 16);
}
unsigned f1519(unsigned x)
{
    unsigned y = x * 0x5980bb6fu + 0x39ff820fu;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xf205229du; else y ^= 0xfd6374a5u;
    y -= x >> 2;
    y *= 0x4d81207bu;
    return y ^ (y >> 16);
}
unsigned f1520(unsigned x)
{
    unsigned y = x * 0x7d992935u + 0x36fc935du;
    y ^= y >> 3;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00200000u) y += 0xf55f44d3u; else y ^= 0x0cf479a3u;
    y -= x >> 4;
    y *= 0x7839a4a1u;
    return y ^ (y >> 16);
}
unsigned f1521(unsigned x)
{
    unsigned y = x * 0xa2a29c2bu + 0x3d4d7a1bu;
    y ^= y >> 4;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x011367b9u; else y ^= 0x4f2d6991u;
    y -= x >> 7;
    y *= 0x03a650f7u;
    return y ^ (y >> 16);
}
unsigned f1522(unsigned x)
{
    unsigned y = x * 0x29cf75d1u + 0xf21ab9c9u;
    y ^= y >> 5;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0xf47288cfu; else y ^= 0x17c733efu;
    y -= x >> 2;
    y *= 0xab7e1efdu;
    return y ^ (y >> 16);
}
unsigned f1523(unsigned x)
{
    unsigned y = x * 0xc0e2e3a7u + 0x7a5bb1e7u;
    y ^= y >> 11;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x48e95195u; else y ^= 0xceab043du;
    y -= x >> 2;
    y *= 0xde499433u;
    return y ^ (y >> 16);
}
unsigned f1524(unsigned x)
{
    unsigned y = x * 0x8a053f2du + 0x65837df5u;
    y ^= y >> 3;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xe9db778bu; else y ^= 0xef9a21fbu;
    y -= x >> 4;
    y *= 0xfe1d2219u;
    return y ^ (y >> 16);
}
unsigned f1525(unsigned x)
{
    unsigned y = x * 0xe7ab6de3u + 0x3e44d573u;
    y ^= y >> 3;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xc64a1c31u; else y ^= 0xff44d0a9u;
    y -= x >> 3;
    y *= 0xf396862fu;
    return y ^ (y >> 16);
}
unsigned f1526(unsigned x)
{
    unsigned y = x * 0x10a94149u + 0x6fa4ebe1u;
    y ^= y >> 3;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x5a1d2d07u; else y ^= 0x9ac82fc7u;
    y -= x >> 2;
    y *= 0x60b529f5u;
    return y ^ (y >> 16);
}
unsigned f1527(unsigned x)
{
    unsigned y = x * 0x8d46d6dfu + 0x4a5550bfu;
    y ^= y >> 8;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x97a7c38du; else y ^= 0x7a4b1ad5u;
    y -= x >> 5;
    y *= 0xc9e582ebu;
    return y ^ (y >> 16);
}
unsigned f1528(unsigned x)
{
    unsigned y = x * 0x80f0f825u + 0x620ccf8du;
    y ^= y >> 9;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0xfabf8543u; else y ^= 0xf1320953u;
    y -= x >> 1;
    y *= 0x3a577291u;
    return y ^ (y >> 16);
}
unsigned f1529(unsigned x)
{
    unsigned y = x * 0x5cdc7a9bu + 0xa4574fcbu;
    y ^= y >> 10;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0xd57f03a9u; else y ^= 0x1621eec1u;
    y -= x >> 6;
    y *= 0x6d77a667u;
    return y ^ (y >> 16);
}
unsigned f1530(unsigned x)
{
    unsigned y = x * 0xf6b49fc1u + 0x6214b4f9u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x438b1c3fu; else y ^= 0xbaca1a9fu;
    y -= x >> 6;
    y *= 0x1223f7edu;
    return y ^ (y >> 16);
}
unsigned f1531(unsigned x)
{
    unsigned y = x * 0x332c7517u + 0x7a9ebe97u;
    y ^= y >> 10;
    y += tab7[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x53735885u; else y ^= 0xa72d186du;
    y -= x >> 2;
    y *= 0x7cf2cca3u;
    return y ^ (y >> 16);
}
unsigned f1532(unsigned x)
{
    unsigned y = x * 0x2f0b341du + 0xdb4de825u;
    y ^= y >> 15;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x0e854dfbu; else y ^= 0x95e08fabu;
    y -= x >> 4;
    y *= 0xc5a57609u;
    return y ^ (y >> 16);
}
unsigned f1533(unsigned x)
{
    unsigned y = x * 0x420ba253u + 0x07d54923u;
    y ^= y >> 5;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xc62afe21u; else y ^= 0x267c23d9u;
    y -= x >> 4;
    y *= 0x089d919fu;
    return y ^ (y >> 16);
}
unsigned f1534(unsigned x)
{
    unsigned y = x * 0x0da67139u + 0x4fad7511u;
    y ^= y >> 5;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0xa2ac3677u; else y ^= 0xd12f5477u;
    y -= x >> 4;
    y *= 0x07ed68e5u;
    return y ^ (y >> 16);
}
unsigned f1535(unsigned x)
{
    unsigned y = x * 0x369f9e4fu + 0x22865b6fu;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x89eaf07du; else y ^= 0xca365d05u;
    y -= x >> 1;
    y *= 0xe05b515bu;
    return y ^ (y >> 16);
}
unsigned f1536(unsigned x)
{
    unsigned y = x * 0x1aeed315u + 0x917827bdu;
    y ^= y >> 8;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x4572b1b3u; else y ^= 0x25a61503u;
    y -= x >> 7;
    y *= 0xa5700c81u;
    return y ^ (y >> 16);
}
unsigned f1537(unsigned x)
{
    unsigned y = x * 0xfe5ac50bu + 0xe46b217bu;
    y ^= y >> 12;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x05f2eb99u; else y ^= 0x5bc6cff1u;
    y -= x >> 4;
    y *= 0xac6827d7u;
    return y ^ (y >> 16);
}
unsigned f1538(unsigned x)
{
    unsigned y = x * 0x76df95b1u + 0x32ee8c29u;
    y ^= y >> 4;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0x2efc5bafu; else y ^= 0xfbf63d4fu;
    y -= x >> 1;
    y *= 0xc8a05cddu;
    return y ^ (y >> 16);
}
unsigned f1539(unsigned x)
{
    unsigned y = x * 0x86b83287u + 0x95768747u;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x80000000u) y += 0x68996b75u; else y ^= 0xd7c8489du;
    y -= x >> 1;
    y *= 0xecd4f113u;
    return y ^ (y >> 16);
}
unsigned f1540(unsigned x)
{
    unsigned y = x * 0x7ca2b50du + 0xb7b8ee55u;
    y ^= y >> 3;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x7d19906bu; else y ^= 0xa9def95bu;
    y -= x >> 2;
    y *= 0x3b4c15f9u;
    return y ^ (y >> 16);
}
unsigned f1541(unsigned x)
{
    unsigned y = x * 0x93b7c2c3u + 0xc6a138d3u;
    y ^= y >> 8;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x3827ac11u; else y ^= 0x23b15309u;
    y -= x >> 5;
    y *= 0xbbc3490fu;
    return y ^ (y >> 16);
}
unsigned f1542(unsigned x)
{
    unsigned y = x * 0x12eced29u + 0xd4135a41u;
    y ^= y >> 5;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x81036be7u; else y ^= 0xd3393527u;
    y -= x >> 7;
    y *= 0x60b7b3d5u;
    return y ^ (y >> 16);
}
unsigned f1543(unsigned x)
{
    unsigned y = x * 0x891a11bfu + 0x4875a21fu;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0xf475a96du; else y ^= 0x65403b35u;
    y -= x >> 7;
    y *= 0xee618bcbu;
    return y ^ (y >> 16);
}
unsigned f1544(unsigned x)
{
    unsigned y = x * 0x6519ba05u + 0xc5b99bedu;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000020u) y += 0x83d7ca23u; else y ^= 0xdac39cb3u;
    y -= x >> 3;
    y *= 0x647a7271u;
    return y ^ (y >> 16);
}
unsigned f1545(unsigned x)
{
    unsigned y = x * 0xc25c7b7bu + 0x695bef2bu;
    y ^= y >> 12;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xc5461f89u; else y ^= 0x47a70d21u;
    y -= x >> 5;
    y *= 0xf0a6d547u;
    return y ^ (y >> 16);
}
unsigned f1546(unsigned x)
{
    unsigned y = x * 0x810757a1u + 0x92933f59u;
    y ^= y >> 12;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xddd5471fu; else y ^= 0x0eae9bffu;
    y -= x >> 6;
    y *= 0xda1a4dcdu;
    return y ^ (y >> 16);
}
unsigned f1547(unsigned x)
{
    unsigned y = x * 0xd5751bf7u + 0xa7a60bf7u;
    y ^= y >> 9;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0xf1628a65u; else y ^= 0x3a7794cdu;
    y -= x >> 7;
    y *= 0x77cf0183u;
    return y ^ (y >> 16);
}
unsigned f1548(unsigned x)
{
    unsigned y = x * 0x15b2c1fdu + 0xb91f9085u;
    y ^= y >> 15;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0xfc573edbu; else y ^= 0xfce85f0bu;
    y -= x >> 7;
    y *= 0xc96801e9u;
    return y ^ (y >> 16);
}
unsigned f1549(unsigned x)
{
    unsigned y = x * 0xdc4ecf33u + 0xc35ba483u;
    y ^= y >> 8;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x9a772601u; else y ^= 0x764f5e39u;
    y -= x >> 1;
    y *= 0xe796ac7fu;
    return y ^ (y >> 16);
}
unsigned f1550(unsigned x)
{
    unsigned y = x * 0x4e93b519u + 0x9ea19b71u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0xb291cd57u; else y ^= 0x1b28d1d7u;
    y -= x >> 4;
    y *= 0xe39b0ac5u;
    return y ^ (y >> 16);
}
unsigned f1551(unsigned x)
{
    unsigned y = x * 0xa105312fu + 0xdbc624cfu;
    y ^= y >> 15;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xf9aeee5du; else y ^= 0x5343b565u;
    y -= x >> 2;
    y *= 0x0637323bu;
    return y ^ (y >> 16);
}
unsigned f1552(unsigned x)
{
    unsigned y = x * 0x87b8acf5u + 0xc70c2c1du;
    y ^= y >> 7;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xf10dce93u; else y ^= 0xaebda063u;
    y -= x >> 1;
    y *= 0x5d2da461u;
    return y ^ (y >> 16);
}
unsigned f1553(unsigned x)
{
    unsigned y = x * 0x48e09debu + 0x04bcb8dbu;
    y ^= y >> 4;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0x190f9f79u; else y ^= 0x3d0da651u;
    y -= x >> 3;
    y *= 0x5b22aeb7u;
    return y ^ (y >> 16);
}
unsigned f1554(unsigned x)
{
    unsigned y = x * 0x56a2e591u + 0xa2adce89u;
    y ^= y >> 7;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0xbfe4de8fu; else y ^= 0xa01636afu;
    y -= x >> 6;
    y *= 0xa878cabdu;
    return y ^ (y >> 16);
}
unsigned f1555(unsigned x)
{
    unsigned y = x * 0xda123167u + 0x7fb04ca7u;
    y ^= y >> 8;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x80000000u) y += 0xc595b555u; else y ^= 0x50f5fcfdu;
    y -= x >> 1;
    y *= 0x547ffdf3u;
    return y ^ (y >> 16);
}
unsigned f1556(unsigned x)
{
    unsigned y = x * 0x23e25aedu + 0x7d9cceb5u;
    y ^= y >> 3;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0x17bd594bu; else y ^= 0xa60fc0bbu;
    y -= x >> 7;
    y *= 0x0d1039d9u;
    return y ^ (y >> 16);
}
unsigned f1557(unsigned x)
{
    unsigned y = x * 0xb82fc7a3u + 0x84778c33u;
    y ^= y >> 11;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0x36106bf1u; else y ^= 0x71814569u;
    y -= x >> 5;
    y *= 0x0f66bbefu;
    return y ^ (y >> 16);
}
unsigned f1558(unsigned x)
{
    unsigned y = x * 0x5171c909u + 0xdce338a1u;
    y ^= y >> 3;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xf5865ac7u; else y ^= 0xf5012a87u;
    y -= x >> 3;
    y *= 0xd7de6db5u;
    return y ^ (y >> 16);
}
unsigned f1559(unsigned x)
{
    unsigned y = x * 0xf36ffc9fu + 0x45dae37fu;
    y ^= y >> 4;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00800000u) y += 0xa2bdbf4du; else y ^= 0x5bdbcb95u;
    y -= x >> 5;
    y *= 0x5edb44abu;
    return y ^ (y >> 16);
}
unsigned f1560(unsigned x)
{
    unsigned y = x * 0xa9d2abe5u + 0x556ad84du;
    y ^= y >> 7;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xc4f3bf03u; else y ^= 0x5d872013u;
    y -= x >> 4;
    y *= 0xa000a251u;
    return y ^ (y >> 16);
}
unsigned f1561(unsigned x)
{
    unsigned y = x * 0x06a62c5bu + 0x9de07e8bu;
    y ^= y >> 6;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xc9a66b69u; else y ^= 0x0b059b81u;
    y -= x >> 5;
    y *= 0x6d8ab427u;
    return y ^ (y >> 16);
}
unsigned f1562(unsigned x)
{
    unsigned y = x * 0x93e93f81u + 0xa8a939b9u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xfdba21ffu; else y ^= 0x87100d5fu;
    y -= x >> 7;
    y *= 0xdc62d3adu;
    return y ^ (y >> 16);
}
unsigned f1563(unsigned x)
{
    unsigned y = x * 0x5ffe72d7u + 0x8dd84957u;
    y ^= y >> 11;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0x1bb9ec45u; else y ^= 0x74be812du;
    y -= x >> 3;
    y *= 0x1646e663u;
    return y ^ (y >> 16);
}
unsigned f1564(unsigned x)
{
    unsigned y = x * 0x47987fddu + 0xb30ba8e5u;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x8f8adfbbu; else y ^= 0xb2281e6bu;
    y -= x >> 7;
    y *= 0xc61bbdc9u;
    return y ^ (y >> 16);
}
unsigned f1565(unsigned x)
{
    unsigned y = x * 0xd079ac13u + 0x7e27efe3u;
    y ^= y >> 15;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0x0eaa7de1u; else y ^= 0x6c320899u;
    y -= x >> 3;
    y *= 0xcf42775fu;
    return y ^ (y >> 16);
}
unsigned f1566(unsigned x)
{
    unsigned y = x * 0xff1e28f9u + 0x782331d1u;
    y ^= y >> 3;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x78d01437u; else y ^= 0x2e853f37u;
    y -= x >> 6;
    y *= 0x4388dca5u;
    return y ^ (y >> 16);
}
unsigned f1567(unsigned x)
{
    unsigned y = x * 0xbe29740fu + 0xe9d6de2fu;
    y ^= y >> 15;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000080u) y += 0xcf891c3du; else y ^= 0x36637dc5u;
    y -= x >> 1;
    y *= 0xc40cc31bu;
    return y ^ (y >> 16);
}
unsigned f1568(unsigned x)
{
    unsigned y = x * 0xe12eb6d5u + 0x5890a07du;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00200000u) y += 0xa4289b73u; else y ^= 0x70d31bc3u;
    y -= x >> 7;
    y *= 0x582a6c41u;
    return y ^ (y >> 16);
}
unsigned f1569(unsigned x)
{
    unsigned y = x * 0xb52c26cbu + 0xe1da403bu;
    y ^= y >> 3;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x52218359u; else y ^= 0x1c59ecb1u;
    y -= x >> 6;
    y *= 0x7a4de597u;
    return y ^ (y >> 16);
}
unsigned f1570(unsigned x)
{
    unsigned y = x * 0x1fd16571u + 0x3db080e9u;
    y ^= y >> 5;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xe8a4116fu; else y ^= 0x743f200fu;
    y -= x >> 1;
    y *= 0x553f689du;
    return y ^ (y >> 16);
}
unsigned f1571(unsigned x)
{
    unsigned y = x * 0xb368e047u + 0x94210207u;
    y ^= y >> 11;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x79162f35u; else y ^= 0x070c215du;
    y -= x >> 3;
    y *= 0x1d42bad3u;
    return y ^ (y >> 16);
}
unsigned f1572(unsigned x)
{
    unsigned y = x * 0x87fc30cdu + 0x47071f15u;
    y ^= y >> 6;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0xc8bed22bu; else y ^= 0xd3c4781bu;
    y -= x >> 2;
    y *= 0xc7218db9u;
    return y ^ (y >> 16);
}
unsigned f1573(unsigned x)
{
    unsigned y = x * 0x4b0b7c83u + 0xc25fcf93u;
    y ^= y >> 7;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xd2bc5bd1u; else y ^= 0xf10ca7c9u;
    y -= x >> 1;
    y *= 0x4bf8decfu;
    return y ^ (y >> 16);
}
unsigned f1574(unsigned x)
{
    unsigned y = x * 0x7defd4e9u + 0x456c8701u;
    y ^= y >> 10;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x4c1df9a7u; else y ^= 0xc7380fe7u;
    y -= x >> 7;
    y *= 0xdb615795u;
    return y ^ (y >> 16);
}
unsigned f1575(unsigned x)
{
    unsigned y = x * 0x77c0977fu + 0xd49d14dfu;
    y ^= y >> 8;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x26b8052du; else y ^= 0xb9f5cbf5u;
    y -= x >> 1;
    y *= 0x064aad8bu;
    return y ^ (y >> 16);
}
unsigned f1576(unsigned x)
{
    unsigned y = x * 0x2253cdc5u + 0x0ff884adu;
    y ^= y >> 10;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x100b63e3u; else y ^= 0xf0149373u;
    y -= x >> 1;
    y *= 0xbba20231u;
    return y ^ (y >> 16);
}
unsigned f1577(unsigned x)
{
    unsigned y = x * 0xc2b18d3bu + 0xf37cfdebu;
    y ^= y >> 10;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xd057e749u; else y ^= 0xa79599e1u;
    y -= x >> 7;
    y *= 0x149b4307u;
    return y ^ (y >> 16);
}
unsigned f1578(unsigned x)
{
    unsigned y = x * 0x1c125761u + 0x7eaea419u;
    y ^= y >> 12;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00020000u) y += 0x6ab1acdfu; else y ^= 0xa2066ebfu;
    y -= x >> 3;
    y *= 0x1935898du;
    return y ^ (y >> 16);
}
unsigned f1579(unsigned x)
{
    unsigned y = x * 0x114079b7u + 0x564d76b7u;
    y ^= y >> 10;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00008000u) y += 0xa1b17e25u; else y ^= 0xa0d9dd8du;
    y -= x >> 3;
    y *= 0x06527b43u;
    return y ^ (y >> 16);
}
unsigned f1580(unsigned x)
{
    unsigned y = x * 0x42f46dbdu + 0x96ea3145u;
    y ^= y >> 14;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x3d18309bu; else y ^= 0x1337cdcbu;
    y -= x >> 7;
    y *= 0xe578a9a9u;
    return y ^ (y >> 16);
}
unsigned f1581(unsigned x)
{
    unsigned y = x * 0x3a8438f3u + 0xb0d22b43u;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xcb7d05c1u; else y ^= 0xee7c22f9u;
    y -= x >> 5;
    y *= 0xa318f23fu;
    return y ^ (y >> 16);
}
unsigned f1582(unsigned x)
{
    unsigned y = x * 0x26fdccd9u + 0x358a3831u;
    y ^= y >> 8;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0xcfdf0b17u; else y ^= 0xa05c9c97u;
    y -= x >> 6;
    y *= 0xf2eede85u;
    return y ^ (y >> 16);
}
unsigned f1583(unsigned x)
{
    unsigned y = x * 0x3f8466efu + 0x6cd0878fu;
    y ^= y >> 9;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x05b17a1du; else y ^= 0x0d6db625u;
    y -= x >> 2;
    y *= 0x6ad403fbu;
    return y ^ (y >> 16);
}
unsigned f1584(unsigned x)
{
    unsigned y = x * 0x3088f0b5u + 0x42dd84ddu;
    y ^= y >> 7;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00200000u) y += 0xd6bb1853u; else y ^= 0x107e8723u;
    y -= x >> 3;
    y *= 0xfb1e6421u;
    return y ^ (y >> 16);
}
unsigned f1585(unsigned x)
{
    unsigned y = x * 0xc2355fabu + 0x1b5bb79bu;
    y ^= y >> 13;
    y += tab1[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xf4e09739u; else y ^= 0xdf03a311u;
    y -= x >> 4;
    y *= 0x8061cc77u;
    return y ^ (y >> 16);
}
unsigned f1586(unsigned x)
{
    unsigned y = x * 0xd5231551u + 0x3c4ea349u;
    y ^= y >> 10;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x76b1f44fu; else y ^= 0x8488f96fu;
    y -= x >> 4;
    y *= 0x452c367du;
    return y ^ (y >> 16);
}
unsigned f1587(unsigned x)
{
    unsigned y = x * 0x17343f27u + 0x49e0a767u;
    y ^= y >> 10;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x8852d915u; else y ^= 0x42e2b5bdu;
    y -= x >> 5;
    y *= 0x1b1527b3u;
    return y ^ (y >> 16);
}
unsigned f1588(unsigned x)
{
    unsigned y = x * 0x1d2836adu + 0x9fcfdf75u;
    y ^= y >> 3;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xeb15fb0bu; else y ^= 0x7e951f7bu;
    y -= x >> 1;
    y *= 0xe9381199u;
    return y ^ (y >> 16);
}
unsigned f1589(unsigned x)
{
    unsigned y = x * 0x0e42e163u + 0xa6f202f3u;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xcce37bb1u; else y ^= 0xe6ab7a29u;
    y -= x >> 4;
    y *= 0x5af1b1afu;
    return y ^ (y >> 16);
}
unsigned f1590(unsigned x)
{
    unsigned y = x * 0x761f10c9u + 0x85074561u;
    y ^= y >> 7;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x25424887u; else y ^= 0x2cf5e547u;
    y -= x >> 1;
    y *= 0x6c787175u;
    return y ^ (y >> 16);
}
unsigned f1591(unsigned x)
{
    unsigned y = x * 0x4d83e25fu + 0x22d4363fu;
    y ^= y >> 12;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x709c7b0du; else y ^= 0xd7663c55u;
    y -= x >> 6;
    y *= 0x1ba7c66bu;
    return y ^ (y >> 16);
}
unsigned f1592(unsigned x)
{
    unsigned y = x * 0x8dd51fa5u + 0x703aa10du;
    y ^= y >> 5;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0x8316b8c3u; else y ^= 0xe503f6d3u;
    y -= x >> 7;
    y *= 0x32169211u;
    return y ^ (y >> 16);
}
unsigned f1593(unsigned x)
{
    unsigned y = x * 0xdb769e1bu + 0x77c96d4bu;
    y ^= y >> 15;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0xf3129329u; else y ^= 0x20af0841u;
    y -= x >> 2;
    y *= 0x225081e7u;
    return y ^ (y >> 16);
}
unsigned f1594(unsigned x)
{
    unsigned y = x * 0xb23a9f41u + 0x2afb7e79u;
    y ^= y >> 10;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x7833e7bfu; else y ^= 0x79a9c01fu;
    y -= x >> 6;
    y *= 0xfcca6f6du;
    return y ^ (y >> 16);
}
unsigned f1595(unsigned x)
{
    unsigned y = x * 0x33b33097u + 0x461d9417u;
    y ^= y >> 15;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x3e814005u; else y ^= 0x85a1a9edu;
    y -= x >> 1;
    y *= 0xc1e9c023u;
    return y ^ (y >> 16);
}
unsigned f1596(unsigned x)
{
    unsigned y = x * 0xf1fe8b9du + 0x2e9329a5u;
    y ^= y >> 15;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xc5f7317bu; else y ^= 0xd9af6d2bu;
    y -= x >> 7;
    y *= 0x7d36c589u;
    return y ^ (y >> 16);
}
unsigned f1597(unsigned x)
{
    unsigned y = x * 0x026675d3u + 0xaff256a3u;
    y ^= y >> 12;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x25a6bda1u; else y ^= 0x1f85ad59u;
    y -= x >> 3;
    y *= 0xd2921d1fu;
    return y ^ (y >> 16);
}
unsigned f1598(unsigned x)
{
    unsigned y = x * 0xf9eaa0b9u + 0xec2eae91u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000200u) y += 0x9e36b1f7u; else y ^= 0x21c6e9f7u;
    y -= x >> 2;
    y *= 0xa9051065u;
    return y ^ (y >> 16);
}
unsigned f1599(unsigned x)
{
    unsigned y = x * 0x628e09cfu + 0x20cb20efu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0x026007fdu; else y ^= 0x6e3a5e85u;
    y -= x >> 4;
    y *= 0x9784f4dbu;
    return y ^ (y >> 16);
}
unsigned f1600(unsigned x)
{
    unsigned y = x * 0x6aff5a95u + 0xfecad93du;
    y ^= y >> 4;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xccbd4533u; else y ^= 0x0e57e283u;
    y -= x >> 5;
    y *= 0x56c18c01u;
    return y ^ (y >> 16);
}
unsigned f1601(unsigned x)
{
    unsigned y = x * 0x3af4488bu + 0xacd91efbu;
    y ^= y >> 9;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x7104db19u; else y ^= 0x2662c971u;
    y -= x >> 3;
    y *= 0xefd66357u;
    return y ^ (y >> 16);
}
unsigned f1602(unsigned x)
{
    unsigned y = x * 0x254ff531u + 0x12e035a9u;
    y ^= y >> 4;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000002u) y += 0xc386872fu; else y ^= 0x790bc2cfu;
    y -= x >> 6;
    y *= 0x5a77345du;
    return y ^ (y >> 16);
}
unsigned f1603(unsigned x)
{
    unsigned y = x * 0x15ec4e07u + 0x34073cc7u;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0xe483b2f5u; else y ^= 0xc951ba1du;
    y -= x >> 4;
    y *= 0xedef4493u;
    return y ^ (y >> 16);
}
unsigned f1604(unsigned x)
{
    unsigned y = x * 0xc39e6c8du + 0x0fcf0fd5u;
    y ^= y >> 8;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0x25bad3ebu; else y ^= 0x4e19b6dbu;
    y -= x >> 6;
    y *= 0x1f0bc579u;
    return y ^ (y >> 16);
}
unsigned f1605(unsigned x)
{
    unsigned y = x * 0x8fcdf643u + 0x34c62653u;
    y ^= y >> 4;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x8f3dcb91u; else y ^= 0xd2b5bc89u;
    y -= x >> 5;
    y *= 0xb1c9348fu;
    return y ^ (y >> 16);
}
unsigned f1606(unsigned x)
{
    unsigned y = x * 0x43b77ca9u + 0xcf0b73c1u;
    y ^= y >> 4;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x2d6b4767u; else y ^= 0x2552aaa7u;
    y -= x >> 6;
    y *= 0x785bbb55u;
    return y ^ (y >> 16);
}
unsigned f1607(unsigned x)
{
    unsigned y = x * 0x3831dd3fu + 0xfa98479fu;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xdca320edu; else y ^= 0x08051cb5u;
    y -= x >> 2;
    y *= 0x21ea8f4bu;
    return y ^ (y >> 16);
}
unsigned f1608(unsigned x)
{
    unsigned y = x * 0x978ea185u + 0x6d092d6du;
    y ^= y >> 10;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x080dbda3u; else y ^= 0x6aed4a33u;
    y -= x >> 1;
    y *= 0x2a1651f1u;
    return y ^ (y >> 16);
}
unsigned f1609(unsigned x)
{
    unsigned y = x * 0x81ed5efbu + 0x945dccabu;
    y ^= y >> 14;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x778e6f09u; else y ^= 0x35a9e6a1u;
    y -= x >> 5;
    y *= 0xdf2270c7u;
    return y ^ (y >> 16);
}
unsigned f1610(unsigned x)
{
    unsigned y = x * 0x9b1a1721u + 0xffe7c8d9u;
    y ^= y >> 6;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x05b8d29fu; else y ^= 0xc412017fu;
    y -= x >> 3;
    y *= 0x5f59854du;
    return y ^ (y >> 16);
}
unsigned f1611(unsigned x)
{
    unsigned y = x * 0x1dce9777u + 0xbe60a177u;
    y ^= y >> 14;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0x996131e5u; else y ^= 0x65ede64du;
    y -= x >> 3;
    y *= 0x8f04b503u;
    return y ^ (y >> 16);
}
unsigned f1612(unsigned x)
{
    unsigned y = x * 0xaaeed97du + 0x3fde9205u;
    y ^= y >> 12;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x371fe25bu; else y ^= 0x1b26fc8bu;
    y -= x >> 1;
    y *= 0x0f0e1169u;
    return y ^ (y >> 16);
}
unsigned f1613(unsigned x)
{
    unsigned y = x * 0xdc1862b3u + 0xac207203u;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0x1ddfa581u; else y ^= 0x5da6a7b9u;
    y -= x >> 4;
    y *= 0x5925f7ffu;
    return y ^ (y >> 16);
}
unsigned f1614(unsigned x)
{
    unsigned y = x * 0xd79ca499u + 0x6d6894f1u;
    y ^= y >> 10;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0xd64f08d7u; else y ^= 0x7fdc2757u;
    y -= x >> 4;
    y *= 0x09037245u;
    return y ^ (y >> 16);
}
unsigned f1615(unsigned x)
{
    unsigned y = x * 0xf0be5cafu + 0x5ddeaa4fu;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0x97ccc5ddu; else y ^= 0xeaa176e5u;
    y -= x >> 4;
    y *= 0x331795bbu;
    return y ^ (y >> 16);
}
unsigned f1616(unsigned x)
{
    unsigned y = x * 0x71c9f475u + 0x81309d9du;
    y ^= y >> 6;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0x96272213u; else y ^= 0xc6f72de3u;
    y -= x >> 3;
    y *= 0x27cbe3e1u;
    return y ^ (y >> 16);
}
unsigned f1617(unsigned x)
{
    unsigned y = x * 0x3660e16bu + 0xedea765bu;
    y ^= y >> 12;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00080000u) y += 0x62464ef9u; else y ^= 0x4fcf5fd1u;
    y -= x >> 6;
    y *= 0x5723aa37u;
    return y ^ (y >> 16);
}
unsigned f1618(unsigned x)
{
    unsigned y = x * 0x6b100511u + 0x71bd3809u;
    y ^= y >> 13;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000002u) y += 0xb499ca0fu; else y ^= 0x95df7c2fu;
    y -= x >> 1;
    y *= 0xe358623du;
    return y ^ (y >> 16);
}
unsigned f1619(unsigned x)
{
    unsigned y = x * 0xcc090ce7u + 0x01acc227u;
    y ^= y >> 9;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x6ae0bcd5u; else y ^= 0xdb312e7du;
    y -= x >> 7;
    y *= 0x01c91173u;
    return y ^ (y >> 16);
}
unsigned f1620(unsigned x)
{
    unsigned y = x * 0xc796d26du + 0x1adcb035u;
    y ^= y >> 7;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x6ba55ccbu; else y ^= 0x45ea3e3bu;
    y -= x >> 4;
    y *= 0x4054a959u;
    return y ^ (y >> 16);
}
unsigned f1621(unsigned x)
{
    unsigned y = x * 0x29a4bb23u + 0x4a7439b3u;
    y ^= y >> 11;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x30834b71u; else y ^= 0x71836ee9u;
    y -= x >> 2;
    y *= 0x51f7676fu;
    return y ^ (y >> 16);
}
unsigned f1622(unsigned x)
{
    unsigned y = x * 0x1c711889u + 0x12d11221u;
    y ^= y >> 13;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x1d10f647u; else y ^= 0xcb666007u;
    y -= x >> 7;
    y *= 0xd8433535u;
    return y ^ (y >> 16);
}
unsigned f1623(unsigned x)
{
    unsigned y = x * 0x8742881fu + 0xc20148ffu;
    y ^= y >> 15;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00800000u) y += 0x3303f6cdu; else y ^= 0x9baa6d15u;
    y -= x >> 6;
    y *= 0xe80b082bu;
    return y ^ (y >> 16);
}
unsigned f1624(unsigned x)
{
    unsigned y = x * 0xd6b85365u + 0x793c29cdu;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000020u) y += 0x54e87283u; else y ^= 0x8c688d93u;
    y -= x >> 4;
    y *= 0x765941d1u;
    return y ^ (y >> 16);
}
unsigned f1625(unsigned x)
{
    unsigned y = x * 0x330dcfdbu + 0x0ed21c0bu;
    y ^= y >> 5;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0xcf837ae9u; else y ^= 0x61de3501u;
    y -= x >> 5;
    y *= 0x9f890fa7u;
    return y ^ (y >> 16);
}
unsigned f1626(unsigned x)
{
    unsigned y = x * 0xc768bf01u + 0x8bcb8339u;
    y ^= y >> 8;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x7eb86d7fu; else y ^= 0xd35732dfu;
    y -= x >> 3;
    y *= 0x851acb2du;
    return y ^ (y >> 16);
}
unsigned f1627(unsigned x)
{
    unsigned y = x * 0x320aae57u + 0x3c2e9ed7u;
    y ^= y >> 9;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x458953c5u; else y ^= 0x009692adu;
    y -= x >> 5;
    y *= 0x7f9b59e3u;
    return y ^ (y >> 16);
}
unsigned f1628(unsigned x)
{
    unsigned y = x * 0x2ffd575du + 0x8ca46a65u;
    y ^= y >> 7;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xe98a433bu; else y ^= 0x49367bebu;
    y -= x >> 1;
    y *= 0x48b68d49u;
    return y ^ (y >> 16);
}
unsigned f1629(unsigned x)
{
    unsigned y = x * 0x4791ff93u + 0xb1f47d63u;
    y ^= y >> 13;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x60dfbd61u; else y ^= 0x43371219u;
    y -= x >> 5;
    y *= 0xbe4c82dfu;
    return y ^ (y >> 16);
}
unsigned f1630(unsigned x)
{
    unsigned y = x * 0x4bcbd879u + 0x468feb51u;
    y ^= y >> 12;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x76a00fb7u; else y ^= 0xa3b454b7u;
    y -= x >> 7;
    y *= 0xa2220425u;
    return y ^ (y >> 16);
}
unsigned f1631(unsigned x)
{
    unsigned y = x * 0x3f8d5f8fu + 0x182323afu;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x042fb3bdu; else y ^= 0x107aff45u;
    y -= x >> 7;
    y *= 0x7283e69bu;
    return y ^ (y >> 16);
}
unsigned f1632(unsigned x)
{
    unsigned y = x * 0x1220be55u + 0x3ae6d1fdu;
    y ^= y >> 5;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x0ef0aef3u; else y ^= 0x72f46943u;
    y -= x >> 2;
    y *= 0xd6f56bc1u;
    return y ^ (y >> 16);
}
unsigned f1633(unsigned x)
{
    unsigned y = x * 0x17732a4bu + 0x9227bdbbu;
    y ^= y >> 14;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x905cf2d9u; else y ^= 0x74a16631u;
    y -= x >> 6;
    y *= 0x50c1a117u;
    return y ^ (y >> 16);
}
unsigned f1634(unsigned x)
{
    unsigned y = x * 0xad1b44f1u + 0x453daa69u;
    y ^= y >> 11;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xbb63bcefu; else y ^= 0xbb1c258fu;
    y -= x >> 5;
    y *= 0x9a07c01du;
    return y ^ (y >> 16);
}
unsigned f1635(unsigned x)
{
    unsigned y = x * 0x62027bc7u + 0x7de93787u;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0xe4a1f6b5u; else y ^= 0x355912ddu;
    y -= x >> 1;
    y *= 0x8e9a8e53u;
    return y ^ (y >> 16);
}
unsigned f1636(unsigned x)
{
    unsigned y = x * 0xe149684du + 0x40d0c095u;
    y ^= y >> 8;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xfbcd95abu; else y ^= 0xc59eb59bu;
    y -= x >> 7;
    y *= 0x50cabd39u;
    return y ^ (y >> 16);
}
unsigned f1637(unsigned x)
{
    unsigned y = x * 0x01bf3003u + 0xa2943d13u;
    y ^= y >> 6;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x736bfb51u; else y ^= 0xbb6c9149u;
    y -= x >> 2;
    y *= 0xc8f44a4fu;
    return y ^ (y >> 16);
}
unsigned f1638(unsigned x)
{
    unsigned y = x * 0x6203e469u + 0xfbb02081u;
    y ^= y >> 5;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0xb8ab5527u; else y ^= 0x56490567u;
    y -= x >> 5;
    y *= 0x5166df15u;
    return y ^ (y >> 16);
}
unsigned f1639(unsigned x)
{
    unsigned y = x * 0x162de2ffu + 0x7b273a5fu;
    y ^= y >> 11;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xa7f6fcadu; else y ^= 0xde2e2d75u;
    y -= x >> 2;
    y *= 0x8901310bu;
    return y ^ (y >> 16);
}
unsigned f1640(unsigned x)
{
    unsigned y = x * 0xce8a3545u + 0x83ab962du;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xeb9ed763u; else y ^= 0x300dc0f3u;
    y -= x >> 1;
    y *= 0x959761b1u;
    return y ^ (y >> 16);
}
unsigned f1641(unsigned x)
{
    unsigned y = x * 0xb7cff0bbu + 0x08be5b6bu;
    y ^= y >> 15;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x98a9b6c9u; else y ^= 0xdca3f361u;
    y -= x >> 2;
    y *= 0xc3fc5e87u;
    return y ^ (y >> 16);
}
unsigned f1642(unsigned x)
{
    unsigned y = x * 0xd3de96e1u + 0x98fead99u;
    y ^= y >> 11;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00020000u) y += 0xdaaab85fu; else y ^= 0x9591543fu;
    y -= x >> 3;
    y *= 0x1e46410du;
    return y ^ (y >> 16);
}
unsigned f1643(unsigned x)
{
    unsigned y = x * 0xdedf7537u + 0x589f8c37u;
    y ^= y >> 15;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0xc231a5a5u; else y ^= 0x9073af0du;
    y -= x >> 6;
    y *= 0x71a5aec3u;
    return y ^ (y >> 16);
}
unsigned f1644(unsigned x)
{
    unsigned y = x * 0xaf62053du + 0xd2bcb2c5u;
    y ^= y >> 13;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x822e541bu; else y ^= 0x3175eb4bu;
    y -= x >> 4;
    y *= 0x03e83929u;
    return y ^ (y >> 16);
}
unsigned f1645(unsigned x)
{
    unsigned y = x * 0x90cb4c73u + 0xaa0678c3u;
    y ^= y >> 14;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x475f0541u; else y ^= 0xa68eec79u;
    y -= x >> 4;
    y *= 0x157dbdbfu;
    return y ^ (y >> 16);
}
unsigned f1646(unsigned x)
{
    unsigned y = x * 0x0e303c59u + 0xc0fcb1b1u;
    y ^= y >> 6;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x89a1c697u; else y ^= 0x92677217u;
    y -= x >> 5;
    y *= 0xef98c605u;
    return y ^ (y >> 16);
}
unsigned f1647(unsigned x)
{
    unsigned y = x * 0x3073126fu + 0xdfb08d0fu;
    y ^= y >> 12;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xf1c0d19du; else y ^= 0x699ef7a5u;
    y -= x >> 2;
    y *= 0xd6c1e77bu;
    return y ^ (y >> 16);
}
unsigned f1648(unsigned x)
{
    unsigned y = x * 0x053bb835u + 0x18c5765du;
    y ^= y >> 14;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0xdf11ebd3u; else y ^= 0x26e794a3u;
    y -= x >> 4;
    y *= 0x78f623a1u;
    return y ^ (y >> 16);
}
unsigned f1649(unsigned x)
{
    unsigned y = x * 0x8d23232bu + 0xa928f51bu;
    y ^= y >> 9;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xef00c6b9u; else y ^= 0x6a30dc91u;
    y -= x >> 4;
    y *= 0x832847f7u;
    return y ^ (y >> 16);
}
unsigned f1650(unsigned x)
{
    unsigned y = x * 0x9e29b4d1u + 0xb5b98cc9u;
    y ^= y >> 3;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0xd55c5fcfu; else y ^= 0x64d9beefu;
    y -= x >> 2;
    y *= 0xa4bd4dfdu;
    return y ^ (y >> 16);
}
unsigned f1651(unsigned x)
{
    unsigned y = x * 0x0c509aa7u + 0x8fd49ce7u;
    y ^= y >> 7;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x06ff6095u; else y ^= 0x10a1673du;
    y -= x >> 6;
    y *= 0x985bbb33u;
    return y ^ (y >> 16);
}
unsigned f1652(unsigned x)
{
    unsigned y = x * 0x34ee2e2du + 0xfd8340f5u;
    y ^= y >> 12;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00002000u) y += 0x612b7e8bu; else y ^= 0x88cf1cfbu;
    y -= x >> 1;
    y *= 0x80260119u;
    return y ^ (y >> 16);
}
unsigned f1653(unsigned x)
{
    unsigned y = x * 0x0a1554e3u + 0xd3be3073u;
    y ^= y >> 13;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0xc6afdb31u; else y ^= 0xe4c923a9u;
    y -= x >> 4;
    y *= 0x3037dd2fu;
    return y ^ (y >> 16);
}
unsigned f1654(unsigned x)
{
    unsigned y = x * 0xa227e049u + 0xf1009ee1u;
    y ^= y >> 6;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xd0b26407u; else y ^= 0x19129ac7u;
    y -= x >> 7;
    y *= 0x94feb8f5u;
    return y ^ (y >> 16);
}
unsigned f1655(unsigned x)
{
    unsigned y = x * 0x4c6beddfu + 0xc4221bbfu;
    y ^= y >> 10;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xdbb4328du; else y ^= 0x17685dd5u;
    y -= x >> 7;
    y *= 0x6bc509ebu;
    return y ^ (y >> 16);
}
unsigned f1656(unsigned x)
{
    unsigned y = x * 0xee3c4725u + 0xf72f728du;
    y ^= y >> 5;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000020u) y += 0x1a28ec43u; else y ^= 0x1874e453u;
    y -= x >> 1;
    y *= 0xb288b191u;
    return y ^ (y >> 16);
}
unsigned f1657(unsigned x)
{
    unsigned y = x * 0x252bc19bu + 0xffba8acbu;
    y ^= y >> 8;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x9cb922a9u; else y ^= 0x995321c1u;
    y -= x >> 2;
    y *= 0xb8f45d67u;
    return y ^ (y >> 16);
}
unsigned f1658(unsigned x)
{
    unsigned y = x * 0x09339ec1u + 0x2dd947f9u;
    y ^= y >> 10;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00020000u) y += 0x9d07b33fu; else y ^= 0x94d8659fu;
    y -= x >> 6;
    y *= 0x4713e6edu;
    return y ^ (y >> 16);
}
unsigned f1659(unsigned x)
{
    unsigned y = x * 0x9ec4ec17u + 0xc8cb6997u;
    y ^= y >> 11;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x7a922785u; else y ^= 0xcc5d3b6du;
    y -= x >> 2;
    y *= 0x0f1bb3a3u;
    return y ^ (y >> 16);
}
unsigned f1660(unsigned x)
{
    unsigned y = x * 0xc354e31du + 0xcbff6b25u;
    y ^= y >> 4;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xf20414fbu; else y ^= 0xfd7d4aabu;
    y -= x >> 3;
    y *= 0x465b1509u;
    return y ^ (y >> 16);
}
unsigned f1661(unsigned x)
{
    unsigned y = x * 0xcfbc4953u + 0x58ee6423u;
    y ^= y >> 9;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0xd6157d21u; else y ^= 0x9a0636d9u;
    y -= x >> 2;
    y *= 0xfe31a89fu;
    return y ^ (y >> 16);
}
unsigned f1662(unsigned x)
{
    unsigned y = x * 0x0281d039u + 0xe206e811u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x25cc2d77u; else y ^= 0x6d0d7f77u;
    y -= x >> 5;
    y *= 0x589fb7e5u;
    return y ^ (y >> 16);
}
unsigned f1663(unsigned x)
{
    unsigned y = x * 0x30e7754fu + 0xe09ee66fu;
    y ^= y >> 11;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x76b81f7du; else y ^= 0x7be56005u;
    y -= x >> 1;
    y *= 0x2cc9985bu;
    return y ^ (y >> 16);
}
unsigned f1664(unsigned x)
{
    unsigned y = x * 0xf052e215u + 0x83a48abdu;
    y ^= y >> 6;
    y += tab8[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x7a82d8b3u; else y ^= 0xd368b003u;
    y -= x >> 5;
    y *= 0xce860b81u;
    return y ^ (y >> 16);
}
unsigned f1665(unsigned x)
{
    unsigned y = x * 0x9268cc0bu + 0x9e861c7bu;
    y ^= y >> 11;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0x9de9ca99u; else y ^= 0xc1d5c2f1u;
    y -= x >> 4;
    y *= 0xa0cf9ed7u;
    return y ^ (y >> 16);
}
unsigned f1666(unsigned x)
{
    unsigned y = x * 0x9cf354b1u + 0x2788df29u;
    y ^= y >> 12;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x8bfbb2afu; else y ^= 0xab30484fu;
    y -= x >> 1;
    y *= 0x95b10bddu;
    return y ^ (y >> 16);
}
unsigned f1667(unsigned x)
{
    unsigned y = x * 0x0b6b6987u + 0x3a86f247u;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x7330fa75u; else y ^= 0x21e22b9du;
    y -= x >> 1;
    y *= 0xef049813u;
    return y ^ (y >> 16);
}
unsigned f1668(unsigned x)
{
    unsigned y = x * 0x52bd240du + 0xc8cc3155u;
    y ^= y >> 5;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0x72b7176bu; else y ^= 0xa713745bu;
    y -= x >> 3;
    y *= 0x2a1e74f9u;
    return y ^ (y >> 16);
}
unsigned f1669(unsigned x)
{
    unsigned y = x * 0x009f29c3u + 0x508a13d3u;
    y ^= y >> 4;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x4506eb11u; else y ^= 0x5df12609u;
    y -= x >> 2;
    y *= 0x2d3a200fu;
    return y ^ (y >> 16);
}
unsigned f1670(unsigned x)
{
    unsigned y = x * 0x96950c29u + 0x161a8d41u;
    y ^= y >> 10;
    y += tab2[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x419e22e7u; else y ^= 0x82db2027u;
    y -= x >> 3;
    y *= 0x4042c2d5u;
    return y ^ (y >> 16);
}
unsigned f1671(unsigned x)
{
    unsigned y = x * 0x1d74a8bfu + 0xd709ed1fu;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0xda73986du; else y ^= 0x8b30fe35u;
    y -= x >> 5;
    y *= 0x434e92cbu;
    return y ^ (y >> 16);
}
unsigned f1672(unsigned x)
{
    unsigned y = x * 0x91068905u + 0xba9fbeedu;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xfa7eb123u; else y ^= 0xe435f7b3u;
    y -= x >> 2;
    y *= 0xa3e53171u;
    return y ^ (y >> 16);
}
unsigned f1673(unsigned x)
{
    unsigned y = x * 0xdc19427bu + 0xcd5eaa2bu;
    y ^= y >> 6;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000008u) y += 0xd169be89u; else y ^= 0x4743c021u;
    y -= x >> 3;
    y *= 0xf6e90c47u;
    return y ^ (y >> 16);
}
unsigned f1674(unsigned x)
{
    unsigned y = x * 0x5c1fd6a1u + 0x8cb35259u;
    y ^= y >> 5;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xd5475e1fu; else y ^= 0xf74466ffu;
    y -= x >> 6;
    y *= 0x87bbbccdu;
    return y ^ (y >> 16);
}
unsigned f1675(unsigned x)
{
    unsigned y = x * 0xf83312f7u + 0x5dca36f7u;
    y ^= y >> 4;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xc5e2d965u; else y ^= 0xe72b37cdu;
    y -= x >> 5;
    y *= 0xcdf56883u;
    return y ^ (y >> 16);
}
unsigned f1676(unsigned x)
{
    unsigned y = x * 0x720df0fdu + 0x2e449385u;
    y ^= y >> 9;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x760385dbu; else y ^= 0x32e49a0bu;
    y -= x >> 7;
    y *= 0x41c720e9u;
    return y ^ (y >> 16);
}
unsigned f1677(unsigned x)
{
    unsigned y = x * 0xe85cf633u + 0x5f443f83u;
    y ^= y >> 5;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x08000000u) y += 0xbdbb2501u; else y ^= 0x6bf4f139u;
    y -= x >> 3;
    y *= 0xa3e0437fu;
    return y ^ (y >> 16);
}
unsigned f1678(unsigned x)
{
    unsigned y = x * 0x38789419u + 0x6b068e71u;
    y ^= y >> 3;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x6d974457u; else y ^= 0x70be7cd7u;
    y -= x >> 6;
    y *= 0x306ed9c5u;
    return y ^ (y >> 16);
}
unsigned f1679(unsigned x)
{
    unsigned y = x * 0x3a62882fu + 0xe3062fcfu;
    y ^= y >> 5;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x154d9d5du; else y ^= 0xc9263865u;
    y -= x >> 7;
    y *= 0x8d92f93bu;
    return y ^ (y >> 16);
}
unsigned f1680(unsigned x)
{
    unsigned y = x * 0x649e3bf5u + 0x605c0f1du;
    y ^= y >> 6;
    y += tab0[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x213b7593u; else y ^= 0x450fbb63u;
    y -= x >> 7;
    y *= 0x445d2361u;
    return y ^ (y >> 16);
}
unsigned f1681(unsigned x)
{
    unsigned y = x * 0x6e3c24ebu + 0x39d733dbu;
    y ^= y >> 13;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0xe8cffe79u; else y ^= 0xc8e81951u;
    y -= x >> 2;
    y *= 0x682fa5b7u;
    return y ^ (y >> 16);
}
unsigned f1682(unsigned x)
{
    unsigned y = x * 0xb4302491u + 0x3b03a189u;
    y ^= y >> 4;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000002u) y += 0xf4b9b58fu; else y ^= 0x4237c1afu;
    y -= x >> 4;
    y *= 0x6b1af9bdu;
    return y ^ (y >> 16);
}
unsigned f1683(unsigned x)
{
    unsigned y = x * 0xabcae867u + 0x9d1837a7u;
    y ^= y >> 7;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0xb66ec455u; else y ^= 0x99f35ffdu;
    y -= x >> 3;
    y *= 0x2e8d24f3u;
    return y ^ (y >> 16);
}
unsigned f1684(unsigned x)
{
    unsigned y = x * 0x36ee49edu + 0x168391b5u;
    y ^= y >> 12;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x5368604bu; else y ^= 0x9403bbbbu;
    y -= x >> 1;
    y *= 0xd66c18d9u;
    return y ^ (y >> 16);
}
unsigned f1685(unsigned x)
{
    unsigned y = x * 0x6f54aea3u + 0x678fe733u;
    y ^= y >> 3;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000800u) y += 0xb5292af1u; else y ^= 0xd33c9869u;
    y -= x >> 7;
    y *= 0xf17312efu;
    return y ^ (y >> 16);
}
unsigned f1686(unsigned x)
{
    unsigned y = x * 0x25036809u + 0x4a55eba1u;
    y ^= y >> 13;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xf3e691c7u; else y ^= 0x1eba9587u;
    y -= x >> 7;
    y *= 0xdc6afcb5u;
    return y ^ (y >> 16);
}
unsigned f1687(unsigned x)
{
    unsigned y = x * 0x08c0139fu + 0x89f6ae7fu;
    y ^= y >> 4;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x1c6d2e4du; else y ^= 0x79600e95u;
    y -= x >> 2;
    y *= 0x0e95cbabu;
    return y ^ (y >> 16);
}
unsigned f1688(unsigned x)
{
    unsigned y = x * 0xfe20fae5u + 0x30d47b4du;
    y ^= y >> 12;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x72982603u; else y ^= 0x0de8fb13u;
    y -= x >> 4;
    y *= 0xec64e151u;
    return y ^ (y >> 16);
}
unsigned f1689(unsigned x)
{
    unsigned y = x * 0x8990735bu + 0xa742b98bu;
    y ^= y >> 7;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000008u) y += 0x58738a69u; else y ^= 0x51cdce81u;
    y -= x >> 3;
    y *= 0x02526b27u;
    return y ^ (y >> 16);
}
unsigned f1690(unsigned x)
{
    unsigned y = x * 0x6d5b3e81u + 0x33e4ccb9u;
    y ^= y >> 5;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x1ee1b8ffu; else y ^= 0x7eed585fu;
    y -= x >> 3;
    y *= 0xd475c2adu;
    return y ^ (y >> 16);
}
unsigned f1691(unsigned x)
{
    unsigned y = x * 0x7da1e9d7u + 0x04b3f457u;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00008000u) y += 0xe75bbb45u; else y ^= 0x8fb5a42du;
    y -= x >> 3;
    y *= 0xf02acd63u;
    return y ^ (y >> 16);
}
unsigned f1692(unsigned x)
{
    unsigned y = x * 0x2dc52eddu + 0xab642be5u;
    y ^= y >> 10;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x20000000u) y += 0x9724a6bbu; else y ^= 0xb343d96bu;
    y -= x >> 5;
    y *= 0x53e45cc9u;
    return y ^ (y >> 16);
}
unsigned f1693(unsigned x)
{
    unsigned y = x * 0x8aa55313u + 0x39a00ae3u;
    y ^= y >> 10;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x5b07fce1u; else y ^= 0xa6b31b99u;
    y -= x >> 5;
    y *= 0xbe018e5fu;
    return y ^ (y >> 16);
}
unsigned f1694(unsigned x)
{
    unsigned y = x * 0xebcc87f9u + 0xd953a4d1u;
    y ^= y >> 5;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x8f7b0b37u; else y ^= 0xf6926a37u;
    y -= x >> 2;
    y *= 0xb63e2ba5u;
    return y ^ (y >> 16);
}
unsigned f1695(unsigned x)
{
    unsigned y = x * 0xd25c4b0fu + 0x4afe692fu;
    y ^= y >> 14;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xbbb94b3du; else y ^= 0xcf3980c5u;
    y -= x >> 2;
    y *= 0x5e160a1bu;
    return y ^ (y >> 16);
}
unsigned f1696(unsigned x)
{
    unsigned y = x * 0xdf55c5d5u + 0x0fc4037du;
    y ^= y >> 3;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xdf33c273u; else y ^= 0x2474b6c3u;
    y -= x >> 7;
    y *= 0xf3336b41u;
    return y ^ (y >> 16);
}
unsigned f1697(unsigned x)
{
    unsigned y = x * 0xb3952dcbu + 0x9eb43b3bu;
    y ^= y >> 7;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00080000u) y += 0x476b6259u; else y ^= 0x88bfdfb1u;
    y -= x >> 7;
    y *= 0xa3c05c97u;
    return y ^ (y >> 16);
}
unsigned f1698(unsigned x)
{
    unsigned y = x * 0x9a982471u + 0xcc81d3e9u;
    y ^= y >> 11;
    y += tab6[(y >> 4) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000002u) y += 0xb10e686fu; else y ^= 0x7a082b0fu;
    y -= x >> 6;
    y *= 0x8f33179du;
    return y ^ (y >> 16);
}
unsigned f1699(unsigned x)
{
    unsigned y = x * 0x45e71747u + 0xf2a06d07u;
    y ^= y >> 6;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x49f0be35u; else y ^= 0x25ad045du;
    y -= x >> 7;
    y *= 0xbeed61d3u;
    return y ^ (y >> 16);
}
unsigned f1700(unsigned x)
{
    unsigned y = x * 0x49b99fcdu + 0x56816215u;
    y ^= y >> 13;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0x7237592bu; else y ^= 0x1f37f31bu;
    y -= x >> 1;
    y *= 0x38c6ecb9u;
    return y ^ (y >> 16);
}
unsigned f1701(unsigned x)
{
    unsigned y = x * 0xac2de383u + 0x4367aa93u;
    y ^= y >> 7;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000800u) y += 0x89ce9ad1u; else y ^= 0x2d037ac9u;
    y -= x >> 7;
    y *= 0x3a5ab5cfu;
    return y ^ (y >> 16);
}
unsigned f1702(unsigned x)
{
    unsigned y = x * 0x5f2af3e9u + 0x290aba01u;
    y ^= y >> 9;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xdc03b0a7u; else y ^= 0x93c8fae7u;
    y -= x >> 6;
    y *= 0xdeaf6695u;
    return y ^ (y >> 16);
}
unsigned f1703(unsigned x)
{
    unsigned y = x * 0x19c62e7fu + 0x4f005fdfu;
    y ^= y >> 3;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00800000u) y += 0x85d8f42du; else y ^= 0x1dcd8ef5u;
    y -= x >> 5;
    y *= 0x1892b48bu;
    return y ^ (y >> 16);
}
unsigned f1704(unsigned x)
{
    unsigned y = x * 0x68c39cc5u + 0x38a5a7adu;
    y ^= y >> 14;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000020u) y += 0x346d4ae3u; else y ^= 0xec25ee73u;
    y -= x >> 4;
    y *= 0xbabfc131u;
    return y ^ (y >> 16);
}
unsigned f1705(unsigned x)
{
    unsigned y = x * 0x2689543bu + 0x1efeb8ebu;
    y ^= y >> 15;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x7f8e8649u; else y ^= 0xe0494ce1u;
    y -= x >> 3;
    y *= 0x6ba87a07u;
    return y ^ (y >> 16);
}
unsigned f1706(unsigned x)
{
    unsigned y = x * 0x899dd661u + 0xddc5b719u;
    y ^= y >> 15;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xa14ec3dfu; else y ^= 0x89eb39bfu;
    y -= x >> 1;
    y *= 0x8d79f88du;
    return y ^ (y >> 16);
}
unsigned f1707(unsigned x)
{
    unsigned y = x * 0xcd8970b7u + 0xc6a0a1b7u;
    y ^= y >> 3;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0x0e34cd25u; else y ^= 0xf0d4808du;
    y -= x >> 4;
    y *= 0x83b3e243u;
    return y ^ (y >> 16);
}
unsigned f1708(unsigned x)
{
    unsigned y = x * 0xd4b29cbdu + 0xf1363445u;
    y ^= y >> 7;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x20000000u) y += 0x2a5f779bu; else y ^= 0xbc3308cbu;
    y -= x >> 7;
    y *= 0x066ac8a9u;
    return y ^ (y >> 16);
}
unsigned f1709(unsigned x)
{
    unsigned y = x * 0x328d5ff3u + 0x4099c643u;
    y ^= y >> 5;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x08000000u) y += 0xb6b404c1u; else y ^= 0x1098b5f9u;
    y -= x >> 2;
    y *= 0x900d893fu;
    return y ^ (y >> 16);
}
unsigned f1710(unsigned x)
{
    unsigned y = x * 0x8435abd9u + 0x66462b31u;
    y ^= y >> 5;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0xc5ef8217u; else y ^= 0x73a14797u;
    y -= x >> 2;
    y *= 0x1545ad85u;
    return y ^ (y >> 16);
}
unsigned f1711(unsigned x)
{
    unsigned y = x * 0x0a4cbdefu + 0x189f928fu;
    y ^= y >> 12;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0xc433291du; else y ^= 0x07f73925u;
    y -= x >> 3;
    y *= 0x4f4acafbu;
    return y ^ (y >> 16);
}
unsigned f1712(unsigned x)
{
    unsigned y = x * 0xc9b17fb5u + 0x6eb467ddu;
    y ^= y >> 7;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x8c63bf53u; else y ^= 0xf62fa223u;
    y -= x >> 2;
    y *= 0x9fc0e321u;
    return y ^ (y >> 16);
}
unsigned f1713(unsigned x)
{
    unsigned y = x * 0x416be6abu + 0x4cb5329bu;
    y ^= y >> 8;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x5d73f639u; else y ^= 0xc6b51611u;
    y -= x >> 1;
    y *= 0x29f9c377u;
    return y ^ (y >> 16);
}
unsigned f1714(unsigned x)
{
    unsigned y = x * 0xb2e35451u + 0xf45b7649u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xee71cb4fu; else y ^= 0x3eb9846fu;
    y -= x >> 6;
    y *= 0xd831657du;
    return y ^ (y >> 16);
}
unsigned f1715(unsigned x)
{
    unsigned y = x * 0x3e37f627u + 0x92379267u;
    y ^= y >> 8;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x80000000u) y += 0x92eee815u; else y ^= 0xede718bdu;
    y -= x >> 5;
    y *= 0xd41d4eb3u;
    return y ^ (y >> 16);
}
unsigned f1716(unsigned x)
{
    unsigned y = x * 0x5f5725adu + 0xf49da275u;
    y ^= y >> 6;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x8a1c020bu; else y ^= 0x74481a7bu;
    y -= x >> 2;
    y *= 0x30e6f099u;
    return y ^ (y >> 16);
}
unsigned f1717(unsigned x)
{
    unsigned y = x * 0xd922c863u + 0xeaa95df3u;
    y ^= y >> 14;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000800u) y += 0xe1af3ab1u; else y ^= 0x8f9dcd29u;
    y -= x >> 7;
    y *= 0x516908afu;
    return y ^ (y >> 16);
}
unsigned f1718(unsigned x)
{
    unsigned y = x * 0x82c3afc9u + 0x0990f861u;
    y ^= y >> 4;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0xfa6d7f87u; else y ^= 0xa51e5047u;
    y -= x >> 1;
    y *= 0xa8480075u;
    return y ^ (y >> 16);
}
unsigned f1719(unsigned x)
{
    unsigned y = x * 0xe7fef95fu + 0x343f013fu;
    y ^= y >> 13;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00800000u) y += 0x66eeea0du; else y ^= 0xb0517f55u;
    y -= x >> 2;
    y *= 0xf83d4d6bu;
    return y ^ (y >> 16);
}
unsigned f1720(unsigned x)
{
    unsigned y = x * 0xf0266ea5u + 0x2ceb440du;
    y ^= y >> 11;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0xbdf61fc3u; else y ^= 0xb184d1d3u;
    y -= x >> 4;
    y *= 0xe9add111u;
    return y ^ (y >> 16);
}
unsigned f1721(unsigned x)
{
    unsigned y = x * 0xf7fbe51bu + 0x222aa84bu;
    y ^= y >> 11;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000008u) y += 0xc072b229u; else y ^= 0xd60e3b41u;
    y -= x >> 7;
    y *= 0xcf6338e7u;
    return y ^ (y >> 16);
}
unsigned f1722(unsigned x)
{
    unsigned y = x * 0xa99f9e41u + 0x80ae1179u;
    y ^= y >> 6;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00020000u) y += 0x10067ebfu; else y ^= 0x12560b1fu;
    y -= x >> 7;
    y *= 0x7f005e6du;
    return y ^ (y >> 16);
}
unsigned f1723(unsigned x)
{
    unsigned y = x * 0x9261a797u + 0xc8a83f17u;
    y ^= y >> 9;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x55a60f05u; else y ^= 0xb15fccedu;
    y -= x >> 3;
    y *= 0x6288a723u;
    return y ^ (y >> 16);
}
unsigned f1724(unsigned x)
{
    unsigned y = x * 0xb10e3a9du + 0xa992aca5u;
    y ^= y >> 3;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x20000000u) y += 0x50abf87bu; else y ^= 0xe74a282bu;
    y -= x >> 5;
    y *= 0x0f126489u;
    return y ^ (y >> 16);
}
unsigned f1725(unsigned x)
{
    unsigned y = x * 0x280d1cd3u + 0xa8c971a3u;
    y ^= y >> 10;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x08000000u) y += 0x85773ca1u; else y ^= 0xabfdc059u;
    y -= x >> 4;
    y *= 0xe97c341fu;
    return y ^ (y >> 16);
}
unsigned f1726(unsigned x)
{
    unsigned y = x * 0x956bffb9u + 0x07362191u;
    y ^= y >> 14;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0x576ca8f7u; else y ^= 0x790314f7u;
    y -= x >> 4;
    y *= 0x64bd5f65u;
    return y ^ (y >> 16);
}
unsigned f1727(unsigned x)
{
    unsigned y = x * 0x7fabe0cfu + 0xe801abefu;
    y ^= y >> 4;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xf4f336fdu; else y ^= 0xe9376185u;
    y -= x >> 3;
    y *= 0x5e293bdbu;
    return y ^ (y >> 16);
}
unsigned f1728(unsigned x)
{
    unsigned y = x * 0x78e96995u + 0xd6053c3du;
    y ^= y >> 10;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0xccc36c33u; else y ^= 0x1ad87d83u;
    y -= x >> 6;
    y *= 0xbabd8b01u;
    return y ^ (y >> 16);
}
unsigned f1729(unsigned x)
{
    unsigned y = x * 0x42b84f8bu + 0x1f7219fbu;
    y ^= y >> 7;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0xfaa1ba19u; else y ^= 0x041fbc71u;
    y -= x >> 5;
    y *= 0xdd53da57u;
    return y ^ (y >> 16);
}
unsigned f1730(unsigned x)
{
    unsigned y = x * 0x0bc9b431u + 0x06e888a9u;
    y ^= y >> 5;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000002u) y += 0x665bde2fu; else y ^= 0x1863cdcfu;
    y -= x >> 7;
    y *= 0x884de35du;
    return y ^ (y >> 16);
}
unsigned f1731(unsigned x)
{
    unsigned y = x * 0x05358507u + 0xeef5a7c7u;
    y ^= y >> 11;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x80000000u) y += 0xe2a141f5u; else y ^= 0x97799d1du;
    y -= x >> 6;
    y *= 0x6e14eb93u;
    return y ^ (y >> 16);
}
unsigned f1732(unsigned x)
{
    unsigned y = x * 0xb7fedb8du + 0x58b052d5u;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xa20e5aebu; else y ^= 0x1acc31dbu;
    y -= x >> 2;
    y *= 0xca842479u;
    return y ^ (y >> 16);
}
unsigned f1733(unsigned x)
{
    unsigned y = x * 0xe42b5d43u + 0x3fed0153u;
    y ^= y >> 8;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x87830a91u; else y ^= 0x5b638f89u;
    y -= x >> 4;
    y *= 0x0c160b8fu;
    return y ^ (y >> 16);
}
unsigned f1734(unsigned x)
{
    unsigned y = x * 0xf9859ba9u + 0xff40a6c1u;
    y ^= y >> 10;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0x5b9bfe67u; else y ^= 0x31d295a7u;
    y -= x >> 7;
    y *= 0x866cca55u;
    return y ^ (y >> 16);
}
unsigned f1735(unsigned x)
{
    unsigned y = x * 0x96e2743fu + 0xe3ca929fu;
    y ^= y >> 13;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0x7be70fedu; else y ^= 0x64c3dfb5u;
    y -= x >> 1;
    y *= 0x908d964bu;
    return y ^ (y >> 16);
}
unsigned f1736(unsigned x)
{
    unsigned y = x * 0x9f817085u + 0xe47d506du;
    y ^= y >> 11;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x592aa4a3u; else y ^= 0x6c9da533u;
    y -= x >> 3;
    y *= 0xffe710f1u;
    return y ^ (y >> 16);
}
unsigned f1737(unsigned x)
{
    unsigned y = x * 0x8ee025fbu + 0xfa5e87abu;
    y ^= y >> 11;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0xc0d80e09u; else y ^= 0xd27499a1u;
    y -= x >> 6;
    y *= 0xd5faa7c7u;
    return y ^ (y >> 16);
}
unsigned f1738(unsigned x)
{
    unsigned y = x * 0x72189621u + 0x4ef5dbd9u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xaa80e99fu; else y ^= 0xae45cc7fu;
    y -= x >> 6;
    y *= 0xe140f44du;
    return y ^ (y >> 16);
}
unsigned f1739(unsigned x)
{
    unsigned y = x * 0x82a28e77u + 0x4be2cc77u;
    y ^= y >> 9;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0xc4e780e5u; else y ^= 0xf42f894du;
    y -= x >> 4;
    y *= 0x32a11c03u;
    return y ^ (y >> 16);
}
unsigned f1740(unsigned x)
{
    unsigned y = x * 0x7910087du + 0x7a519505u;
    y ^= y >> 10;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0x7702295bu; else y ^= 0x2a21378bu;
    y -= x >> 4;
    y *= 0x4f933069u;
    return y ^ (y >> 16);
}
unsigned f1741(unsigned x)
{
    unsigned y = x * 0x7f1c89b3u + 0x82c70d03u;
    y ^= y >> 6;
    y += tab1[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x2809a481u; else y ^= 0xb73a3ab9u;
    y -= x >> 4;
    y *= 0x25c58effu;
    return y ^ (y >> 16);
}
unsigned f1742(unsigned x)
{
    unsigned y = x * 0xdf278399u + 0x6d7b87f1u;
    y ^= y >> 9;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x966a7fd7u; else y ^= 0xb3cfd257u;
    y -= x >> 3;
    y *= 0xa7dd4145u;
    return y ^ (y >> 16);
}
unsigned f1743(unsigned x)
{
    unsigned y = x * 0x5bf1b3afu + 0xf13cb54fu;
    y ^= y >> 13;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x803174ddu; else y ^= 0xe4d1f9e5u;
    y -= x >> 3;
    y *= 0xd3a95cbbu;
    return y ^ (y >> 16);
}
unsigned f1744(unsigned x)
{
    unsigned y = x * 0x2e358375u + 0x1a8e809du;
    y ^= y >> 3;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x104ac913u; else y ^= 0xcf0748e3u;
    y -= x >> 7;
    y *= 0x60e162e1u;
    return y ^ (y >> 16);
}
unsigned f1745(unsigned x)
{
    unsigned y = x * 0x2e72686bu + 0x4e82f15bu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00080000u) y += 0x1aacadf9u; else y ^= 0x7e57d2d1u;
    y -= x >> 3;
    y *= 0xac46a137u;
    return y ^ (y >> 16);
}
unsigned f1746(unsigned x)
{
    unsigned y = x * 0x60034411u + 0x94810b09u;
    y ^= y >> 5;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0x5e44a10fu; else y ^= 0x2b1f072fu;
    y -= x >> 4;
    y *= 0x4dc0913du;
    return y ^ (y >> 16);
}
unsigned f1747(unsigned x)
{
    unsigned y = x * 0x1757c3e7u + 0x97f2ad27u;
    y ^= y >> 7;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x763fcbd5u; else y ^= 0x433c917du;
    y -= x >> 1;
    y *= 0x58cc3873u;
    return y ^ (y >> 16);
}
unsigned f1748(unsigned x)
{
    unsigned y = x * 0xffe8c16du + 0xe6917335u;
    y ^= y >> 11;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0x0d0663cbu; else y ^= 0xf65c393bu;
    y -= x >> 7;
    y *= 0x3d568859u;
    return y ^ (y >> 16);
}
unsigned f1749(unsigned x)
{
    unsigned y = x * 0x873fa223u + 0x01ca94b3u;
    y ^= y >> 3;
    y += tab9[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xf2020a71u; else y ^= 0x2cacc1e9u;
    y -= x >> 3;
    y *= 0xcbd9be6fu;
    return y ^ (y >> 16);
}
unsigned f1750(unsigned x)
{
    unsigned y = x * 0x5928b789u + 0xd971c521u;
    y ^= y >> 3;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x02000000u) y += 0x18072d47u; else y ^= 0x34fdcb07u;
    y -= x >> 4;
    y *= 0xb255c435u;
    return y ^ (y >> 16);
}
unsigned f1751(unsigned x)
{
    unsigned y = x * 0xd5e89f1fu + 0xa3bb13ffu;
    y ^= y >> 3;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xecf965cdu; else y ^= 0x6afcb015u;
    y -= x >> 2;
    y *= 0x107b8f2bu;
    return y ^ (y >> 16);
}
unsigned f1752(unsigned x)
{
    unsigned y = x * 0x6e0ca265u + 0xb233cccdu;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x1c02d983u; else y ^= 0x08086893u;
    y -= x >> 1;
    y *= 0x302380d1u;
    return y ^ (y >> 16);
}
unsigned f1753(unsigned x)
{
    unsigned y = x * 0xc82e16dbu + 0x4d32570bu;
    y ^= y >> 4;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000008u) y += 0x527699e9u; else y ^= 0x30d46801u;
    y -= x >> 5;
    y *= 0x33e6c6a7u;
    return y ^ (y >> 16);
}
unsigned f1754(unsigned x)
{
    unsigned y = x * 0x33c0be01u + 0xb6f51639u;
    y ^= y >> 9;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0x3c36047fu; else y ^= 0x8fd27ddfu;
    y -= x >> 1;
    y *= 0x5873ba2du;
    return y ^ (y >> 16);
}
unsigned f1755(unsigned x)
{
    unsigned y = x * 0x60c42557u + 0xad6849d7u;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x4f3122c5u; else y ^= 0x581bb5adu;
    y -= x >> 1;
    y *= 0x65f540e3u;
    return y ^ (y >> 16);
}
unsigned f1756(unsigned x)
{
    unsigned y = x * 0x4ef0065du + 0x054aed65u;
    y ^= y >> 7;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0x565a0a3bu; else y ^= 0xd65036ebu;
    y -= x >> 4;
    y *= 0xd5a52c49u;
    return y ^ (y >> 16);
}
unsigned f1757(unsigned x)
{
    unsigned y = x * 0x17b3a693u + 0xbb2a9863u;
    y ^= y >> 8;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x08000000u) y += 0xab233c61u; else y ^= 0xaca62519u;
    y -= x >> 5;
    y *= 0x2c6199dfu;
    return y ^ (y >> 16);
}
unsigned f1758(unsigned x)
{
    unsigned y = x * 0x4d203779u + 0x066e5e51u;
    y ^= y >> 14;
    y += tab6[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xe16106b7u; else y ^= 0xed1f7fb7u;
    y -= x >> 5;
    y *= 0xcddd5325u;
    return y ^ (y >> 16);
}
unsigned f1759(unsigned x)
{
    unsigned y = x * 0x5496368fu + 0x0868aeafu;
    y ^= y >> 15;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x0425e2bdu; else y ^= 0x689f0245u;
    y -= x >> 7;
    y *= 0x44c32d9bu;
    return y ^ (y >> 16);
}
unsigned f1760(unsigned x)
{
    unsigned y = x * 0x16cdcd55u + 0x8d2834fdu;
    y ^= y >> 3;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00200000u) y += 0x92f1d5f3u; else y ^= 0x2b540443u;
    y -= x >> 3;
    y *= 0x5ae46ac1u;
    return y ^ (y >> 16);
}
unsigned f1761(unsigned x)
{
    unsigned y = x * 0xc792314bu + 0x6d7fb8bbu;
    y ^= y >> 7;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xe54cd1d9u; else y ^= 0x2eb55931u;
    y -= x >> 3;
    y *= 0x914a1817u;
    return y ^ (y >> 16);
}
unsigned f1762(unsigned x)
{
    unsigned y = x * 0x164803f1u + 0x697cfd69u;
    y ^= y >> 4;
    y += tab10[(y >> 5) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xa7a413efu; else y ^= 0x3703308fu;
    y -= x >> 4;
    y *= 0x42c16f1du;
    return y ^ (y >> 16);
}
unsigned f1763(unsigned x)
{
    unsigned y = x * 0xfd16b2c7u + 0x3846a287u;
    y ^= y >> 13;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x80000000u) y += 0x770285b5u; else y ^= 0x8e07f5ddu;
    y -= x >> 6;
    y *= 0x2c3b3553u;
    return y ^ (y >> 16);
}
unsigned f1764(unsigned x)
{
    unsigned y = x * 0x4f4cd74du + 0xfe190395u;
    y ^= y >> 14;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x69fc1cabu; else y ^= 0x4690309bu;
    y -= x >> 5;
    y *= 0xed161c39u;
    return y ^ (y >> 16);
}
unsigned f1765(unsigned x)
{
    unsigned y = x * 0x48579703u + 0xcada1813u;
    y ^= y >> 5;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x43e43a51u; else y ^= 0xdbd16449u;
    y -= x >> 3;
    y *= 0x7e2c214fu;
    return y ^ (y >> 16);
}
unsigned f1766(unsigned x)
{
    unsigned y = x * 0x63650369u + 0x237c5381u;
    y ^= y >> 5;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0x54270c27u; else y ^= 0xc5b7f067u;
    y -= x >> 1;
    y *= 0x513aee15u;
    return y ^ (y >> 16);
}
unsigned f1767(unsigned x)
{
    unsigned y = x * 0xe08979ffu + 0x5628855fu;
    y ^= y >> 7;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00800000u) y += 0x4e5debadu; else y ^= 0xeed3f075u;
    y -= x >> 5;
    y *= 0xf2ff380bu;
    return y ^ (y >> 16);
}
unsigned f1768(unsigned x)
{
    unsigned y = x * 0x3f000445u + 0x64e6b92du;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000020u) y += 0xe876be63u; else y ^= 0x4a5d1bf3u;
    y -= x >> 7;
    y *= 0x591b20b1u;
    return y ^ (y >> 16);
}
unsigned f1769(unsigned x)
{
    unsigned y = x * 0xccddb7bbu + 0x1c3e166bu;
    y ^= y >> 11;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000008u) y += 0x730655c9u; else y ^= 0x0885a661u;
    y -= x >> 4;
    y *= 0xa99f9587u;
    return y ^ (y >> 16);
}
unsigned f1770(unsigned x)
{
    unsigned y = x * 0xeb5015e1u + 0x6303c099u;
    y ^= y >> 12;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x1c9dcf5fu; else y ^= 0x85141f3fu;
    y -= x >> 5;
    y *= 0xf4d0b00du;
    return y ^ (y >> 16);
}
unsigned f1771(unsigned x)
{
    unsigned y = x * 0xfb3e6c37u + 0x6650b737u;
    y ^= y >> 7;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0xd3baf4a5u; else y ^= 0xf7fc520du;
    y -= x >> 1;
    y *= 0x3a7d15c3u;
    return y ^ (y >> 16);
}
unsigned f1772(unsigned x)
{
    unsigned y = x * 0xc0e6343du + 0xe856b5c5u;
    y ^= y >> 9;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x20000000u) y += 0xf3ab9b1bu; else y ^= 0x996f264bu;
    y -= x >> 6;
    y *= 0xdb005829u;
    return y ^ (y >> 16);
}
unsigned f1773(unsigned x)
{
    unsigned y = x * 0x9dca7373u + 0x1a8c13c3u;
    y ^= y >> 10;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x08000000u) y += 0xc77c0441u; else y ^= 0x42997f79u;
    y -= x >> 1;
    y *= 0x70c854bfu;
    return y ^ (y >> 16);
}
unsigned f1774(unsigned x)
{
    unsigned y = x * 0xf70e1b59u + 0xfb66a4b1u;
    y ^= y >> 12;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000200u) y += 0xa2c83d97u; else y ^= 0x0a0a1d17u;
    y -= x >> 5;
    y *= 0xb1f59505u;
    return y ^ (y >> 16);
}
unsigned f1775(unsigned x)
{
    unsigned y = x * 0xab11696fu + 0x9d9d980fu;
    y ^= y >> 14;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0x8b08809du; else y ^= 0xde767aa5u;
    y -= x >> 5;
    y *= 0x926eae7bu;
    return y ^ (y >> 16);
}
unsigned f1776(unsigned x)
{
    unsigned y = x * 0x4bea4735u + 0xfaaa595du;
    y ^= y >> 8;
    y += tab0[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00200000u) y += 0x5cb092d3u; else y ^= 0x2456afa3u;
    y -= x >> 6;
    y *= 0x1d7ea2a1u;
    return y ^ (y >> 16);
}
unsigned f1777(unsigned x)
{
    unsigned y = x * 0x1d0faa2bu + 0x6c00701bu;
    y ^= y >> 13;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00080000u) y += 0xae3a25b9u; else y ^= 0xca904f91u;
    y -= x >> 7;
    y *= 0x92d63ef7u;
    return y ^ (y >> 16);
}
unsigned f1778(unsigned x)
{
    unsigned y = x * 0x414ff3d1u + 0x8e345fc9u;
    y ^= y >> 5;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000002u) y += 0x9ff236cfu; else y ^= 0x982849efu;
    y -= x >> 2;
    y *= 0xed887cfdu;
    return y ^ (y >> 16);
}
unsigned f1779(unsigned x)
{
    unsigned y = x * 0x4aea51a7u + 0x970987e7u;
    y ^= y >> 14;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x80000000u) y += 0xfa216f95u; else y ^= 0x90b3ca3du;
    y -= x >> 4;
    y *= 0x4c59e233u;
    return y ^ (y >> 16);
}
unsigned f1780(unsigned x)
{
    unsigned y = x * 0x2a631d2du + 0xfb1f03f5u;
    y ^= y >> 3;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00002000u) y += 0xa3e7858bu; else y ^= 0xa70017fbu;
    y -= x >> 1;
    y *= 0x697ae019u;
    return y ^ (y >> 16);
}
unsigned f1781(unsigned x)
{
    unsigned y = x * 0x796b3be3u + 0x11b38b73u;
    y ^= y >> 10;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x4be19a31u; else y ^= 0x7d2976a9u;
    y -= x >> 7;
    y *= 0x9c85342fu;
    return y ^ (y >> 16);
}
unsigned f1782(unsigned x)
{
    unsigned y = x * 0x05f27f49u + 0x24b851e1u;
    y ^= y >> 5;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x40739b07u; else y ^= 0x171905c7u;
    y -= x >> 6;
    y *= 0x745447f5u;
    return y ^ (y >> 16);
}
unsigned f1783(unsigned x)
{
    unsigned y = x * 0x7e3d04dfu + 0x792ae6bfu;
    y ^= y >> 10;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0xa04ca18du; else y ^= 0x1821a0d5u;
    y -= x >> 1;
    y *= 0xff1090ebu;
    return y ^ (y >> 16);
}
unsigned f1784(unsigned x)
{
    unsigned y = x * 0xe1939625u + 0x476e158du;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0x6c7e5343u; else y ^= 0xd633bf53u;
    y -= x >> 2;
    y *= 0x0585f091u;
    return y ^ (y >> 16);
}
unsigned f1785(unsigned x)
{
    unsigned y = x * 0x11e7089bu + 0xc519c5cbu;
    y ^= y >> 11;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0x4c3f41a9u; else y ^= 0x2ce054c1u;
    y -= x >> 5;
    y *= 0x039d1467u;
    return y ^ (y >> 16);
}
unsigned f1786(unsigned x)
{
    unsigned y = x * 0x417e9dc1u + 0x3979daf9u;
    y ^= y >> 12;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x2f304a3fu; else y ^= 0xf822b09fu;
    y -= x >> 4;
    y *= 0x328fd5edu;
    return y ^ (y >> 16);
}
unsigned f1787(unsigned x)
{
    unsigned y = x * 0x2c896317u + 0x0bb41497u;
    y ^= y >> 13;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00008000u) y += 0x1dbcf685u; else y ^= 0x6aa95e6du;
    y -= x >> 1;
    y *= 0xba309aa3u;
    return y ^ (y >> 16);
}
unsigned f1788(unsigned x)
{
    unsigned y = x * 0xc92a921du + 0xbd4cee25u;
    y ^= y >> 11;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x9feedbfbu; else y ^= 0x7d1605abu;
    y -= x >> 5;
    y *= 0xc55cb409u;
    return y ^ (y >> 16);
}
unsigned f1789(unsigned x)
{
    unsigned y = x * 0x8958f053u + 0x45837f23u;
    y ^= y >> 13;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0xe1cbfc21u; else y ^= 0x6b6c49d9u;
    y -= x >> 1;
    y *= 0xf271bf9fu;
    return y ^ (y >> 16);
}
unsigned f1790(unsigned x)
{
    unsigned y = x * 0x20a92f39u + 0x31bc5b11u;
    y ^= y >> 14;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x51182477u; else y ^= 0x0ba7aa77u;
    y -= x >> 2;
    y *= 0x1b5e06e5u;
    return y ^ (y >> 16);
}
unsigned f1791(unsigned x)
{
    unsigned y = x * 0x2cdb4c4fu + 0xbcf3716fu;
    y ^= y >> 13;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000080u) y += 0x8b114e7du; else y ^= 0xac306305u;
    y -= x >> 6;
    y *= 0xe9a3df5bu;
    return y ^ (y >> 16);
}
unsigned f1792(unsigned x)
{
    unsigned y = x * 0xd2c2f115u + 0xabecedbdu;
    y ^= y >> 7;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00200000u) y += 0x417effb3u; else y ^= 0x8aa74b03u;
    y -= x >> 2;
    y *= 0xc9680a81u;
    return y ^ (y >> 16);
}
unsigned f1793(unsigned x)
{
    unsigned y = x * 0x89e2d30bu + 0x959d177bu;
    y ^= y >> 9;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xf52ca999u; else y ^= 0xc340b5f1u;
    y -= x >> 4;
    y *= 0xc36315d7u;
    return y ^ (y >> 16);
}
unsigned f1794(unsigned x)
{
    unsigned y = x * 0x9fd313b1u + 0x46ff3229u;
    y ^= y >> 3;
    y += tab6[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x30a709afu; else y ^= 0x46a6534fu;
    y -= x >> 6;
    y *= 0x404dbaddu;
    return y ^ (y >> 16);
}
unsigned f1795(unsigned x)
{
    unsigned y = x * 0xa14aa087u + 0x97535d47u;
    y ^= y >> 3;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x80000000u) y += 0x00d48975u; else y ^= 0xe0180e9du;
    y -= x >> 7;
    y *= 0xe9203f13u;
    return y ^ (y >> 16);
}
unsigned f1796(unsigned x)
{
    unsigned y = x * 0x8163930du + 0x357b7455u;
    y ^= y >> 5;
    y += tab8[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00002000u) y += 0xf1c09e6bu; else y ^= 0x0f43ef5bu;
    y -= x >> 7;
    y *= 0x6e3cd3f9u;
    return y ^ (y >> 16);
}
unsigned f1797(unsigned x)
{
    unsigned y = x * 0x387290c3u + 0x28eeeed3u;
    y ^= y >> 15;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x84b22a11u; else y ^= 0x610cf909u;
    y -= x >> 4;
    y *= 0x2c5cf70fu;
    return y ^ (y >> 16);
}
unsigned f1798(unsigned x)
{
    unsigned y = x * 0x5a892b29u + 0xe07dc041u;
    y ^= y >> 8;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x02000000u) y += 0x1964d9e7u; else y ^= 0x78390b27u;
    y -= x >> 3;
    y *= 0x18d9d1d5u;
    return y ^ (y >> 16);
}
unsigned f1799(unsigned x)
{
    unsigned y = x * 0x027b3fbfu + 0x26da381fu;
    y ^= y >> 7;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x4efd876du; else y ^= 0x0abdc135u;
    y -= x >> 5;
    y *= 0x47a799cbu;
    return y ^ (y >> 16);
}
unsigned f1800(unsigned x)
{
    unsigned y = x * 0x10ff5805u + 0x20a1e1edu;
    y ^= y >> 10;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000020u) y += 0x22119823u; else y ^= 0x2a2452b3u;
    y -= x >> 7;
    y *= 0x6c1bf071u;
    return y ^ (y >> 16);
}
unsigned f1801(unsigned x)
{
    unsigned y = x * 0x5842097bu + 0x015d652bu;
    y ^= y >> 12;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000008u) y += 0x33d95d89u; else y ^= 0x2d3c7321u;
    y -= x >> 3;
    y *= 0x1a574347u;
    return y ^ (y >> 16);
}
unsigned f1802(unsigned x)
{
    unsigned y = x * 0x8b0455a1u + 0x5caf6559u;
    y ^= y >> 11;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0xe365751fu; else y ^= 0xef1631ffu;
    y -= x >> 4;
    y *= 0xf9e92bcdu;
    return y ^ (y >> 16);
}
unsigned f1803(unsigned x)
{
    unsigned y = x * 0xdb1d09f7u + 0x4eaa61f7u;
    y ^= y >> 10;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0xe46f2865u; else y ^= 0xc2fadacdu;
    y -= x >> 1;
    y *= 0xbb07cf83u;
    return y ^ (y >> 16);
}
unsigned f1804(unsigned x)
{
    unsigned y = x * 0xcdf51ffdu + 0x1a059685u;
    y ^= y >> 5;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xf81bccdbu; else y ^= 0xe6dcd50bu;
    y -= x >> 4;
    y *= 0x26723fe9u;
    return y ^ (y >> 16);
}
unsigned f1805(unsigned x)
{
    unsigned y = x * 0x1e571d33u + 0xbca8da83u;
    y ^= y >> 15;
    y += tab5[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x0acb2401u; else y ^= 0x55768439u;
    y -= x >> 2;
    y *= 0x3cd5da7fu;
    return y ^ (y >> 16);
}
unsigned f1806(unsigned x)
{
    unsigned y = x * 0x39a97319u + 0x4ac78171u;
    y ^= y >> 4;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000200u) y += 0x6ec8bb57u; else y ^= 0x0f1027d7u;
    y -= x >> 6;
    y *= 0xbd4ea8c5u;
    return y ^ (y >> 16);
}
unsigned f1807(unsigned x)
{
    unsigned y = x * 0x336bdf2fu + 0x0e823acfu;
    y ^= y >> 5;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000080u) y += 0xe6784c5du; else y ^= 0x33a4bb65u;
    y -= x >> 4;
    y *= 0xc35ac03bu;
    return y ^ (y >> 16);
}
unsigned f1808(unsigned x)
{
    unsigned y = x * 0x9c8fcaf5u + 0x65c7f21du;
    y ^= y >> 6;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0xe1551c93u; else y ^= 0x0addd663u;
    y -= x >> 5;
    y *= 0x2b58a261u;
    return y ^ (y >> 16);
}
unsigned f1809(unsigned x)
{
    unsigned y = x * 0xb503abebu + 0x91edaedbu;
    y ^= y >> 9;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0x65dc5d79u; else y ^= 0x461e8c51u;
    y -= x >> 4;
    y *= 0x41689cb7u;
    return y ^ (y >> 16);
}
unsigned f1810(unsigned x)
{
    unsigned y = x * 0x9c896391u + 0x14357489u;
    y ^= y >> 15;
    y += tab10[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000002u) y += 0xcf3a8c8fu; else y ^= 0xd6954cafu;
    y -= x >> 4;
    y *= 0x994928bdu;
    return y ^ (y >> 16);
}
unsigned f1811(unsigned x)
{
    unsigned y = x * 0xacaf9f67u + 0x383c22a7u;
    y ^= y >> 6;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x80000000u) y += 0x7853d355u; else y ^= 0x8d0cc2fdu;
    y -= x >> 1;
    y *= 0xfe864bf3u;
    return y ^ (y >> 16);
}
unsigned f1812(unsigned x)
{
    unsigned y = x * 0xb08638edu + 0x010654b5u;
    y ^= y >> 14;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00002000u) y += 0xd67f674bu; else y ^= 0xd2f3b6bbu;
    y -= x >> 4;
    y *= 0xe313f7d9u;
    return y ^ (y >> 16);
}
unsigned f1813(unsigned x)
{
    unsigned y = x * 0x6f6595a3u + 0x3f244233u;
    y ^= y >> 7;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000800u) y += 0x150de9f1u; else y ^= 0x13d3eb69u;
    y -= x >> 2;
    y *= 0xbf2b69efu;
    return y ^ (y >> 16);
}
unsigned f1814(unsigned x)
{
    unsigned y = x * 0xa6e10709u + 0x16249ea1u;
    y ^= y >> 5;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x2772c8c7u; else y ^= 0x54300087u;
    y -= x >> 5;
    y *= 0x28038bb5u;
    return y ^ (y >> 16);
}
unsigned f1815(unsigned x)
{
    unsigned y = x * 0x4cbc2a9fu + 0x154e797fu;
    y ^= y >> 6;
    y += tab3[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00800000u) y += 0x32a89d4du; else y ^= 0xe6805195u;
    y -= x >> 1;
    y *= 0x2bbc52abu;
    return y ^ (y >> 16);
}
unsigned f1816(unsigned x)
{
    unsigned y = x * 0x747b49e5u + 0x335a1e4du;
    y ^= y >> 3;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x4f288d03u; else y ^= 0xa0c6d613u;
    y -= x >> 2;
    y *= 0x6f952051u;
    return y ^ (y >> 16);
}
unsigned f1817(unsigned x)
{
    unsigned y = x * 0xace6ba5bu + 0xe6a0f48bu;
    y ^= y >> 10;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000008u) y += 0xab8ca969u; else y ^= 0x54f20181u;
    y -= x >> 4;
    y *= 0xd2462227u;
    return y ^ (y >> 16);
}
unsigned f1818(unsigned x)
{
    unsigned y = x * 0xc8993d81u + 0x2afc5fb9u;
    y ^= y >> 4;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00020000u) y += 0x34b54fffu; else y ^= 0x0c06a35fu;
    y -= x >> 6;
    y *= 0x9f14b1adu;
    return y ^ (y >> 16);
}
unsigned f1819(unsigned x)
{
    unsigned y = x * 0xf97160d7u + 0xfc4b9f57u;
    y ^= y >> 12;
    y += tab7[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00008000u) y += 0xcb098a45u; else y ^= 0x8fc8c72du;
    y -= x >> 7;
    y *= 0xdefab463u;
    return y ^ (y >> 16);
}
unsigned f1820(unsigned x)
{
    unsigned y = x * 0xa17dddddu + 0x9058aee5u;
    y ^= y >> 6;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0xe52a6dbbu; else y ^= 0x985b946bu;
    y -= x >> 4;
    y *= 0xbbf8fbc9u;
    return y ^ (y >> 16);
}
unsigned f1821(unsigned x)
{
    unsigned y = x * 0x6cbcfa13u + 0xdc9425e3u;
    y ^= y >> 9;
    y += tab9[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0xff317be1u; else y ^= 0x6b102e99u;
    y -= x >> 5;
    y *= 0x676ca55fu;
    return y ^ (y >> 16);
}
unsigned f1822(unsigned x)
{
    unsigned y = x * 0xddc6e6f9u + 0xa3e017d1u;
    y ^= y >> 11;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000200u) y += 0x8a520237u; else y ^= 0x4d5b9537u;
    y -= x >> 2;
    y *= 0x36ff7aa5u;
    return y ^ (y >> 16);
}
unsigned f1823(unsigned x)
{
    unsigned y = x * 0xa43b220fu + 0xd661f42fu;
    y ^= y >> 4;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0xeb757a3du; else y ^= 0xd2ab83c5u;
    y -= x >> 1;
    y *= 0xe48b511bu;
    return y ^ (y >> 16);
}
unsigned f1824(unsigned x)
{
    unsigned y = x * 0x8688d4d5u + 0x6913667du;
    y ^= y >> 5;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00200000u) y += 0xa82ae973u; else y ^= 0x2d9251c3u;
    y -= x >> 6;
    y *= 0xbc086a41u;
    return y ^ (y >> 16);
}
unsigned f1825(unsigned x)
{
    unsigned y = x * 0x916a34cbu + 0x648a363bu;
    y ^= y >> 3;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00080000u) y += 0xd8014159u; else y ^= 0x3c81d2b1u;
    y -= x >> 7;
    y *= 0x375ed397u;
    return y ^ (y >> 16);
}
unsigned f1826(unsigned x)
{
    unsigned y = x * 0x4e2ae371u + 0xb22f26e9u;
    y ^= y >> 6;
    y += tab2[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000002u) y += 0x7d24bf6fu; else y ^= 0x780d360fu;
    y -= x >> 1;
    y *= 0xc2b2c69du;
    return y ^ (y >> 16);
}
unsigned f1827(unsigned x)
{
    unsigned y = x * 0x25914e47u + 0x94dbd807u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x39d74d35u; else y ^= 0x2469e75du;
    y -= x >> 1;
    y *= 0x548408d3u;
    return y ^ (y >> 16);
}
unsigned f1828(unsigned x)
{
    unsigned y = x * 0x80030ecdu + 0xad97a515u;
    y ^= y >> 8;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00002000u) y += 0x211be02bu; else y ^= 0xa1a76e1bu;
    y -= x >> 7;
    y *= 0xdbb84bb9u;
    return y ^ (y >> 16);
}
unsigned f1829(unsigned x)
{
    unsigned y = x * 0xd43c4a83u + 0x5eeb8593u;
    y ^= y >> 8;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xcfacd9d1u; else y ^= 0x5dd64dc9u;
    y -= x >> 1;
    y *= 0x72688ccfu;
    return y ^ (y >> 16);
}
unsigned f1830(unsigned x)
{
    unsigned y = x * 0x5cb212e9u + 0x4104ed01u;
    y ^= y >> 5;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0xbf1567a7u; else y ^= 0x3215e5e7u;
    y -= x >> 3;
    y *= 0x77097595u;
    return y ^ (y >> 16);
}
unsigned f1831(unsigned x)
{
    unsigned y = x * 0xc877c57fu + 0x969faadfu;
    y ^= y >> 13;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0x8f85e32du; else y ^= 0xc74151f5u;
    y -= x >> 1;
    y *= 0x5646bb8bu;
    return y ^ (y >> 16);
}
unsigned f1832(unsigned x)
{
    unsigned y = x * 0x9f3f6bc5u + 0x3e6ecaadu;
    y ^= y >> 9;
    y += tab8[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x05bb31e3u; else y ^= 0x70b34973u;
    y -= x >> 6;
    y *= 0x9ea98031u;
    return y ^ (y >> 16);
}
unsigned f1833(unsigned x)
{
    unsigned y = x * 0x68cd1b3bu + 0xe67c73ebu;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x61112549u; else y ^= 0xab58ffe1u;
    y -= x >> 4;
    y *= 0x1be1b107u;
    return y ^ (y >> 16);
}
unsigned f1834(unsigned x)
{
    unsigned y = x * 0xa6f55561u + 0x3eb8ca19u;
    y ^= y >> 3;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00020000u) y += 0xaa97dadfu; else y ^= 0x8d0c04bfu;
    y -= x >> 2;
    y *= 0xe24a678du;
    return y ^ (y >> 16);
}
unsigned f1835(unsigned x)
{
    unsigned y = x * 0x85fe67b7u + 0xfdafccb7u;
    y ^= y >> 5;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x60c41c25u; else y ^= 0xdbeb238du;
    y -= x >> 5;
    y *= 0x94014943u;
    return y ^ (y >> 16);
}
unsigned f1836(unsigned x)
{
    unsigned y = x * 0x81fccbbdu + 0xae1e3745u;
    y ^= y >> 9;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x9c12be9bu; else y ^= 0xaf2a43cbu;
    y -= x >> 6;
    y *= 0x6fa8e7a9u;
    return y ^ (y >> 16);
}
unsigned f1837(unsigned x)
{
    unsigned y = x * 0x508286f3u + 0xdddd6143u;
    y ^= y >> 13;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x08000000u) y += 0x27b703c1u; else y ^= 0x529148f9u;
    y -= x >> 4;
    y *= 0x15ae203fu;
    return y ^ (y >> 16);
}
unsigned f1838(unsigned x)
{
    unsigned y = x * 0xd4b98ad9u + 0x565e1e31u;
    y ^= y >> 15;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000200u) y += 0x3e2bf917u; else y ^= 0x1ba1f297u;
    y -= x >> 7;
    y *= 0x13a87c85u;
    return y ^ (y >> 16);
}
unsigned f1839(unsigned x)
{
    unsigned y = x * 0xf0c114efu + 0xf4aa9d8fu;
    y ^= y >> 4;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x5440d81du; else y ^= 0xe31cbc25u;
    y -= x >> 4;
    y *= 0x5e2d91fbu;
    return y ^ (y >> 16);
}
unsigned f1840(unsigned x)
{
    unsigned y = x * 0x59e60eb5u + 0x72a74addu;
    y ^= y >> 13;
    y += tab4[(y >> 0) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0xcdf86653u; else y ^= 0x575cbd23u;
    y -= x >> 7;
    y *= 0xa02f6221u;
    return y ^ (y >> 16);
}
unsigned f1841(unsigned x)
{
    unsigned y = x * 0x5e0e6dabu + 0x6d0aad9bu;
    y ^= y >> 13;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00080000u) y += 0x4f535539u; else y ^= 0x4bc28911u;
    y -= x >> 7;
    y *= 0xdbbdba77u;
    return y ^ (y >> 16);
}
unsigned f1842(unsigned x)
{
    unsigned y = x * 0x776f9351u + 0x19444949u;
    y ^= y >> 7;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0xc7dda24fu; else y ^= 0xf7260f6fu;
    y -= x >> 3;
    y *= 0xf2c2947du;
    return y ^ (y >> 16);
}
unsigned f1843(unsigned x)
{
    unsigned y = x * 0xd067ad27u + 0xe44a7d67u;
    y ^= y >> 13;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x0a96f715u; else y ^= 0xaf077bbdu;
    y -= x >> 3;
    y *= 0x7f1175b3u;
    return y ^ (y >> 16);
}
unsigned f1844(unsigned x)
{
    unsigned y = x * 0x241214adu + 0x87076575u;
    y ^= y >> 9;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00002000u) y += 0xec8e090bu; else y ^= 0x86f7157bu;
    y -= x >> 6;
    y *= 0x97e1cf99u;
    return y ^ (y >> 16);
}
unsigned f1845(unsigned x)
{
    unsigned y = x * 0xe8eeaf63u + 0x6edcb8f3u;
    y ^= y >> 14;
    y += tab9[(y >> 1) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000800u) y += 0x3346f9b1u; else y ^= 0x436c2029u;
    y -= x >> 1;
    y *= 0xef8c5fafu;
    return y ^ (y >> 16);
}
unsigned f1846(unsigned x)
{
    unsigned y = x * 0x19b44ec9u + 0x9876ab61u;
    y ^= y >> 4;
    y += tab10[(y >> 7) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x02000000u) y += 0x40c4b687u; else y ^= 0xb502bb47u;
    y -= x >> 3;
    y *= 0xc7238f75u;
    return y ^ (y >> 16);
}
unsigned f1847(unsigned x)
{
    unsigned y = x * 0x6d26105fu + 0x98e5cc3fu;
    y ^= y >> 12;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0x15cd590du; else y ^= 0xc4d8c255u;
    y -= x >> 1;
    y *= 0xbe3ed46bu;
    return y ^ (y >> 16);
}
unsigned f1848(unsigned x)
{
    unsigned y = x * 0x1083bda5u + 0x7cb7e70du;
    y ^= y >> 13;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000020u) y += 0x23c186c3u; else y ^= 0xac81acd3u;
    y -= x >> 2;
    y *= 0x34111011u;
    return y ^ (y >> 16);
}
unsigned f1849(unsigned x)
{
    unsigned y = x * 0x30ed2c1bu + 0xce87e34bu;
    y ^= y >> 5;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00000008u) y += 0x2e1ed129u; else y ^= 0xf3c96e41u;
    y -= x >> 4;
    y *= 0xf3a1efe7u;
    return y ^ (y >> 16);
}
unsigned f1850(unsigned x)
{
    unsigned y = x * 0x7ed09d41u + 0x6e3ca479u;
    y ^= y >> 7;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x588515bfu; else y ^= 0x4c3e561fu;
    y -= x >> 4;
    y *= 0xefc24d6du;
    return y ^ (y >> 16);
}
unsigned f1851(unsigned x)
{
    unsigned y = x * 0x8b3c1e97u + 0x57eeea17u;
    y ^= y >> 4;
    y += tab3[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0x20d6de05u; else y ^= 0x2e39efedu;
    y -= x >> 1;
    y *= 0x14138e23u;
    return y ^ (y >> 16);
}
unsigned f1852(unsigned x)
{
    unsigned y = x * 0x19a9e99du + 0xfd2e2fa5u;
    y ^= y >> 14;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x20000000u) y += 0x9dccbf7bu; else y ^= 0xa4e0e32bu;
    y -= x >> 6;
    y *= 0x573a0389u;
    return y ^ (y >> 16);
}
unsigned f1853(unsigned x)
{
    unsigned y = x * 0x719fc3d3u + 0xd51c8ca3u;
    y ^= y >> 11;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x08000000u) y += 0x9913bba1u; else y ^= 0xee51d359u;
    y -= x >> 5;
    y *= 0x77124b1fu;
    return y ^ (y >> 16);
}
unsigned f1854(unsigned x)
{
    unsigned y = x * 0x12395eb9u + 0x37999491u;
    y ^= y >> 7;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x30ce9ff7u; else y ^= 0xeafb3ff7u;
    y -= x >> 7;
    y *= 0xca81ae65u;
    return y ^ (y >> 16);
}
unsigned f1855(unsigned x)
{
    unsigned y = x * 0x1675b7cfu + 0xe57436efu;
    y ^= y >> 8;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x471265fdu; else y ^= 0xbad06485u;
    y -= x >> 7;
    y *= 0x8d3982dbu;
    return y ^ (y >> 16);
}
unsigned f1856(unsigned x)
{
    unsigned y = x * 0xcbdf7895u + 0xbb5b9f3du;
    y ^= y >> 11;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x56b59333u; else y ^= 0xc8d51883u;
    y -= x >> 6;
    y *= 0xa8858a01u;
    return y ^ (y >> 16);
}
unsigned f1857(unsigned x)
{
    unsigned y = x * 0xa5e8568bu + 0x670714fbu;
    y ^= y >> 15;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0xfb8a9919u; else y ^= 0xd538af71u;
    y -= x >> 6;
    y *= 0x70fd5157u;
    return y ^ (y >> 16);
}
unsigned f1858(unsigned x)
{
    unsigned y = x * 0x870f7331u + 0x7dccdba9u;
    y ^= y >> 5;
    y += tab10[(y >> 3) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xc8dd352fu; else y ^= 0xbbf7d8cfu;
    y -= x >> 1;
    y *= 0xcbb0925du;
    return y ^ (y >> 16);
}
unsigned f1859(unsigned x)
{
    unsigned y = x * 0x7daabc07u + 0x79a012c7u;
    y ^= y >> 15;
    y += tab11[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x9bcad0f5u; else y ^= 0xb1bd801du;
    y -= x >> 4;
    y *= 0xde269293u;
    return y ^ (y >> 16);
}
unsigned f1860(unsigned x)
{
    unsigned y = x * 0x3ceb4a8du + 0xd52d95d5u;
    y ^= y >> 11;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00002000u) y += 0x9fcde1ebu; else y ^= 0xea7aacdbu;
    y -= x >> 4;
    y *= 0x83488379u;
    return y ^ (y >> 16);
}
unsigned f1861(unsigned x)
{
    unsigned y = x * 0xfb74c443u + 0x318fdc53u;
    y ^= y >> 3;
    y += tab1[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000800u) y += 0x6a944991u; else y ^= 0x04ed6289u;
    y -= x >> 3;
    y *= 0x6c0ee28fu;
    return y ^ (y >> 16);
}
unsigned f1862(unsigned x)
{
    unsigned y = x * 0xa79fbaa9u + 0x0fd1d9c1u;
    y ^= y >> 4;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x02000000u) y += 0x18f8b567u; else y ^= 0x9c0e80a7u;
    y -= x >> 7;
    y *= 0xc589d955u;
    return y ^ (y >> 16);
}
unsigned f1863(unsigned x)
{
    unsigned y = x * 0xbe3f0b3fu + 0xa638dd9fu;
    y ^= y >> 10;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00800000u) y += 0xe1b6feedu; else y ^= 0xf31ea2b5u;
    y -= x >> 6;
    y *= 0xa69c9d4bu;
    return y ^ (y >> 16);
}
unsigned f1864(unsigned x)
{
    unsigned y = x * 0x33803f85u + 0xa50d736du;
    y ^= y >> 8;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000020u) y += 0x53338ba3u; else y ^= 0x42ca0033u;
    y -= x >> 4;
    y *= 0x1683cff1u;
    return y ^ (y >> 16);
}
unsigned f1865(unsigned x)
{
    unsigned y = x * 0xf63eecfbu + 0xc85b42abu;
    y ^= y >> 14;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x186dad09u; else y ^= 0xad9b4ca1u;
    y -= x >> 4;
    y *= 0x61fedec7u;
    return y ^ (y >> 16);
}
unsigned f1866(unsigned x)
{
    unsigned y = x * 0x54e31521u + 0xcbdfeed9u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0xddf5009fu; else y ^= 0xbfb5977fu;
    y -= x >> 1;
    y *= 0x5fb4634du;
    return y ^ (y >> 16);
}
unsigned f1867(unsigned x)
{
    unsigned y = x * 0x1fa28577u + 0x2c20f777u;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x7279cfe5u; else y ^= 0x898d2c4du;
    y -= x >> 7;
    y *= 0x65298303u;
    return y ^ (y >> 16);
}
unsigned f1868(unsigned x)
{
    unsigned y = x * 0x7ebd377du + 0x03609805u;
    y ^= y >> 15;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x20000000u) y += 0xb750705bu; else y ^= 0x4f17728bu;
    y -= x >> 7;
    y *= 0xb4644f69u;
    return y ^ (y >> 16);
}
unsigned f1869(unsigned x)
{
    unsigned y = x * 0x440cb0b3u + 0xb2e9a803u;
    y ^= y >> 8;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x13ffa381u; else y ^= 0x5ca9cdb9u;
    y -= x >> 7;
    y *= 0x471125ffu;
    return y ^ (y >> 16);
}
unsigned f1870(unsigned x)
{
    unsigned y = x * 0xb5fe6299u + 0xd8ea7af1u;
    y ^= y >> 7;
    y += tab10[(y >> 4) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000200u) y += 0x14b1f6d7u; else y ^= 0x487f7d57u;
    y -= x >> 5;
    y *= 0xbec31045u;
    return y ^ (y >> 16);
}
unsigned f1871(unsigned x)
{
    unsigned y = x * 0x9ed10aafu + 0xc0d6c04fu;
    y ^= y >> 3;
    y += tab11[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000080u) y += 0x562223ddu; else y ^= 0xab9e7ce5u;
    y -= x >> 6;
    y *= 0x1aa723bbu;
    return y ^ (y >> 16);
}
unsigned f1872(unsigned x)
{
    unsigned y = x * 0x7dad1275u + 0xf808639du;
    y ^= y >> 11;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x125a7013u; else y ^= 0x9e9363e3u;
    y -= x >> 6;
    y *= 0x51c2e1e1u;
    return y ^ (y >> 16);
}
unsigned f1873(unsigned x)
{
    unsigned y = x * 0x3fefef6bu + 0x6a176c5bu;
    y ^= y >> 14;
    y += tab1[(y >> 0) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00080000u) y += 0x385f0cf9u; else y ^= 0xf63c45d1u;
    y -= x >> 2;
    y *= 0x45959837u;
    return y ^ (y >> 16);
}
unsigned f1874(unsigned x)
{
    unsigned y = x * 0x97c28311u + 0x5020de09u;
    y ^= y >> 6;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x259b780fu; else y ^= 0xca9a922fu;
    y -= x >> 1;
    y *= 0x5bb4c03du;
    return y ^ (y >> 16);
}
unsigned f1875(unsigned x)
{
    unsigned y = x * 0x09d27ae7u + 0xc3f49827u;
    y ^= y >> 5;
    y += tab3[(y >> 2) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x80000000u) y += 0x8aaadad5u; else y ^= 0x2d63f47du;
    y -= x >> 6;
    y *= 0x9dbb5f73u;
    return y ^ (y >> 16);
}
unsigned f1876(unsigned x)
{
    unsigned y = x * 0xd6c6b06du + 0xdbe23635u;
    y ^= y >> 5;
    y += tab4[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00002000u) y += 0xedd36acbu; else y ^= 0x8fca343bu;
    y -= x >> 4;
    y *= 0x35a46759u;
    return y ^ (y >> 16);
}
unsigned f1877(unsigned x)
{
    unsigned y = x * 0x25c68923u + 0x459cefb3u;
    y ^= y >> 5;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x4c4cc971u; else y ^= 0x1eb214e9u;
    y -= x >> 7;
    y *= 0xa968156fu;
    return y ^ (y >> 16);
}
unsigned f1878(unsigned x)
{
    unsigned y = x * 0xfc2c5689u + 0x566e7821u;
    y ^= y >> 5;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xc0296447u; else y ^= 0xc2513607u;
    y -= x >> 4;
    y *= 0x0b745335u;
    return y ^ (y >> 16);
}
unsigned f1879(unsigned x)
{
    unsigned y = x * 0xcb3ab61fu + 0xe4b0deffu;
    y ^= y >> 15;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00800000u) y += 0x7b7ad4cdu; else y ^= 0x61eaf315u;
    y -= x >> 5;
    y *= 0x9e58162bu;
    return y ^ (y >> 16);
}
unsigned f1880(unsigned x)
{
    unsigned y = x * 0x5f6cf165u + 0xea476fcdu;
    y ^= y >> 4;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000020u) y += 0x0a094083u; else y ^= 0xfe244393u;
    y -= x >> 3;
    y *= 0xd8b9bfd1u;
    return y ^ (y >> 16);
}
unsigned f1881(unsigned x)
{
    unsigned y = x * 0xf5ba5ddbu + 0x598e920bu;
    y ^= y >> 3;
    y += tab9[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000008u) y += 0x51b5b8e9u; else y ^= 0x14269b01u;
    y -= x >> 3;
    y *= 0x7b707da7u;
    return y ^ (y >> 16);
}
unsigned f1882(unsigned x)
{
    unsigned y = x * 0xd9e4bd01u + 0xa5faa939u;
    y ^= y >> 8;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0x665f9b7fu; else y ^= 0xf989c8dfu;
    y -= x >> 1;
    y *= 0x3658a92du;
    return y ^ (y >> 16);
}
unsigned f1883(unsigned x)
{
    unsigned y = x * 0x65a99c57u + 0xb75df4d7u;
    y ^= y >> 11;
    y += tab11[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00008000u) y += 0xa8e4f1c5u; else y ^= 0x6cbcd8adu;
    y -= x >> 5;
    y *= 0x593b27e3u;
    return y ^ (y >> 16);
}
unsigned f1884(unsigned x)
{
    unsigned y = x * 0x336eb55du + 0x428d7065u;
    y ^= y >> 11;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x20000000u) y += 0x0195d13bu; else y ^= 0xdf65f1ebu;
    y -= x >> 1;
    y *= 0xf4dfcb49u;
    return y ^ (y >> 16);
}
unsigned f1885(unsigned x)
{
    unsigned y = x * 0x07c14d93u + 0x43dcb363u;
    y ^= y >> 5;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x08000000u) y += 0x0532bb61u; else y ^= 0xf7f13819u;
    y -= x >> 6;
    y *= 0xcd22b0dfu;
    return y ^ (y >> 16);
}
unsigned f1886(unsigned x)
{
    unsigned y = x * 0x0bc09679u + 0x87a8d151u;
    y ^= y >> 15;
    y += tab2[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0xa84dfdb7u; else y ^= 0xdd46aab7u;
    y -= x >> 4;
    y *= 0x3fa4a225u;
    return y ^ (y >> 16);
}
unsigned f1887(unsigned x)
{
    unsigned y = x * 0x9f4b0d8fu + 0x3aea39afu;
    y ^= y >> 3;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00000080u) y += 0x7fa811bdu; else y ^= 0x035f0545u;
    y -= x >> 2;
    y *= 0xfb6e749bu;
    return y ^ (y >> 16);
}
unsigned f1888(unsigned x)
{
    unsigned y = x * 0xfc86dc55u + 0x598597fdu;
    y ^= y >> 10;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00200000u) y += 0x9cdefcf3u; else y ^= 0xd12f9f43u;
    y -= x >> 7;
    y *= 0xc49f69c1u;
    return y ^ (y >> 16);
}
unsigned f1889(unsigned x)
{
    unsigned y = x * 0x4f1d384bu + 0xe9d3b3bbu;
    y ^= y >> 7;
    y += tab5[(y >> 5) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00080000u) y += 0x8d88b0d9u; else y ^= 0x88254c31u;
    y -= x >> 2;
    y *= 0xb3fe8f17u;
    return y ^ (y >> 16);
}
unsigned f1890(unsigned x)
{
    unsigned y = x * 0x7040c2f1u + 0x3c985069u;
    y ^= y >> 7;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000002u) y += 0x0f906aefu; else y ^= 0xc3263b8fu;
    y -= x >> 1;
    y *= 0x1d071e1du;
    return y ^ (y >> 16);
}
unsigned f1891(unsigned x)
{
    unsigned y = x * 0x5d56e9c7u + 0x4e600d87u;
    y ^= y >> 12;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x606f14b5u; else y ^= 0x9ed2d8ddu;
    y -= x >> 2;
    y *= 0xb5c7dc53u;
    return y ^ (y >> 16);
}
unsigned f1892(unsigned x)
{
    unsigned y = x * 0x69dc464du + 0xdafd4695u;
    y ^= y >> 9;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00002000u) y += 0xd596a3abu; else y ^= 0x967dab9bu;
    y -= x >> 7;
    y *= 0x72ad7b39u;
    return y ^ (y >> 16);
}
unsigned f1893(unsigned x)
{
    unsigned y = x * 0x4ddbfe03u + 0x259bf313u;
    y ^= y >> 11;
    y += tab9[(y >> 2) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000800u) y += 0x5b287951u; else y ^= 0x49123749u;
    y -= x >> 2;
    y *= 0xf50ff84fu;
    return y ^ (y >> 16);
}
unsigned f1894(unsigned x)
{
    unsigned y = x * 0x39122269u + 0xd7a48681u;
    y ^= y >> 14;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xbacec327u; else y ^= 0x1ee2db67u;
    y -= x >> 7;
    y *= 0x1e1afd15u;
    return y ^ (y >> 16);
}
unsigned f1895(unsigned x)
{
    unsigned y = x * 0x2f9110ffu + 0x1665d05fu;
    y ^= y >> 14;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xd750daadu; else y ^= 0x1d15b375u;
    y -= x >> 5;
    y *= 0x80693f0bu;
    return y ^ (y >> 16);
}
unsigned f1896(unsigned x)
{
    unsigned y = x * 0xd781d345u + 0xfb3ddc2du;
    y ^= y >> 6;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x8a3aa563u; else y ^= 0x852876f3u;
    y -= x >> 5;
    y *= 0xb96adfb1u;
    return y ^ (y >> 16);
}
unsigned f1897(unsigned x)
{
    unsigned y = x * 0xb8577ebbu + 0x63b9d16bu;
    y ^= y >> 5;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0x37aef4c9u; else y ^= 0x1ec35961u;
    y -= x >> 3;
    y *= 0x606ecc87u;
    return y ^ (y >> 16);
}
unsigned f1898(unsigned x)
{
    unsigned y = x * 0x6a8d94e1u + 0x86e4d399u;
    y ^= y >> 10;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00020000u) y += 0xa93ce65fu; else y ^= 0xa7d2ea3fu;
    y -= x >> 1;
    y *= 0xe3e71f0du;
    return y ^ (y >> 16);
}
unsigned f1899(unsigned x)
{
    unsigned y = x * 0x8bc96337u + 0x52bde237u;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00008000u) y += 0x035043a5u; else y ^= 0xd2a0f50du;
    y -= x >> 7;
    y *= 0x8e407cc3u;
    return y ^ (y >> 16);
}
unsigned f1900(unsigned x)
{
    unsigned y = x * 0x25f6633du + 0x388cb8c5u;
    y ^= y >> 15;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0xe194e21bu; else y ^= 0xe364614bu;
    y -= x >> 3;
    y *= 0xb2647729u;
    return y ^ (y >> 16);
}
unsigned f1901(unsigned x)
{
    unsigned y = x * 0xc8b59a73u + 0x308daec3u;
    y ^= y >> 7;
    y += tab5[(y >> 1) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x85650341u; else y ^= 0x56801279u;
    y -= x >> 3;
    y *= 0xdcbeebbfu;
    return y ^ (y >> 16);
}
unsigned f1902(unsigned x)
{
    unsigned y = x * 0x8b37fa59u + 0x4d2c97b1u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0xb61ab497u; else y ^= 0x6e68c817u;
    y -= x >> 2;
    y *= 0x885e6405u;
    return y ^ (y >> 16);
}
unsigned f1903(unsigned x)
{
    unsigned y = x * 0xb95bc06fu + 0xa3c6a30fu;
    y ^= y >> 13;
    y += tab7[(y >> 2) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x00000080u) y += 0x2ddc2f9du; else y ^= 0x0be9fda5u;
    y -= x >> 1;
    y *= 0x7087757bu;
    return y ^ (y >> 16);
}
unsigned f1904(unsigned x)
{
    unsigned y = x * 0xc1a4d635u + 0x8cab3c5du;
    y ^= y >> 9;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00200000u) y += 0x5e3b39d3u; else y ^= 0x3541caa3u;
    y -= x >> 7;
    y *= 0xd5d321a1u;
    return y ^ (y >> 16);
}
unsigned f1905(unsigned x)
{
    unsigned y = x * 0x4268312bu + 0xb5d3eb1bu;
    y ^= y >> 7;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0xaebf84b9u; else y ^= 0x204bc291u;
    y -= x >> 5;
    y *= 0x22b035f7u;
    return y ^ (y >> 16);
}
unsigned f1906(unsigned x)
{
    unsigned y = x * 0x834232d1u + 0x2b8b32c9u;
    y ^= y >> 9;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000002u) y += 0x44340dcfu; else y ^= 0xe1b2d4efu;
    y -= x >> 2;
    y *= 0xf5dfabfdu;
    return y ^ (y >> 16);
}
unsigned f1907(unsigned x)
{
    unsigned y = x * 0x6cb008a7u + 0xbffa72e7u;
    y ^= y >> 6;
    y += tab11[(y >> 1) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x80000000u) y += 0x924f7e95u; else y ^= 0xfee22d3du;
    y -= x >> 5;
    y *= 0xea440933u;
    return y ^ (y >> 16);
}
unsigned f1908(unsigned x)
{
    unsigned y = x * 0xda640c2du + 0x0e56c6f5u;
    y ^= y >> 8;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00002000u) y += 0xa20f8c8bu; else y ^= 0x7a2d12fbu;
    y -= x >> 4;
    y *= 0x2a1bbf19u;
    return y ^ (y >> 16);
}
unsigned f1909(unsigned x)
{
    unsigned y = x * 0x25ad22e3u + 0x2824e673u;
    y ^= y >> 3;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000800u) y += 0xc5df5931u; else y ^= 0x7865c9a9u;
    y -= x >> 7;
    y *= 0x287e8b2fu;
    return y ^ (y >> 16);
}
unsigned f1910(unsigned x)
{
    unsigned y = x * 0xac091e49u + 0xbacc04e1u;
    y ^= y >> 6;
    y += tab2[(y >> 6) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x02000000u) y += 0x9960d207u; else y ^= 0xc4db70c7u;
    y -= x >> 1;
    y *= 0x6eb5d6f5u;
    return y ^ (y >> 16);
}
unsigned f1911(unsigned x)
{
    unsigned y = x * 0x12ba1bdfu + 0x996fb1bfu;
    y ^= y >> 8;
    y += tab3[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00800000u) y += 0x5571108du; else y ^= 0x2c76e3d5u;
    y -= x >> 2;
    y *= 0x73c817ebu;
    return y ^ (y >> 16);
}
unsigned f1912(unsigned x)
{
    unsigned y = x * 0xcaf6e525u + 0x02c8b88du;
    y ^= y >> 9;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000020u) y += 0xe1bfba43u; else y ^= 0x5a6e9a53u;
    y -= x >> 1;
    y *= 0xa34f2f91u;
    return y ^ (y >> 16);
}
unsigned f1913(unsigned x)
{
    unsigned y = x * 0x130e4f9bu + 0x247500cbu;
    y ^= y >> 15;
    y += tab5[(y >> 7) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0x541160a9u; else y ^= 0x80c987c1u;
    y -= x >> 3;
    y *= 0x3d71cb67u;
    return y ^ (y >> 16);
}
unsigned f1914(unsigned x)
{
    unsigned y = x * 0x0f959cc1u + 0x34f66df9u;
    y ^= y >> 5;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00020000u) y += 0xea04e13fu; else y ^= 0x14a8fb9fu;
    y -= x >> 6;
    y *= 0x4497c4edu;
    return y ^ (y >> 16);
}
unsigned f1915(unsigned x)
{
    unsigned y = x * 0xcc79da17u + 0x7358bf97u;
    y ^= y >> 12;
    y += tab7[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00008000u) y += 0xacf3c585u; else y ^= 0x3211816du;
    y -= x >> 7;
    y *= 0x6e3181a3u;
    return y ^ (y >> 16);
}
unsigned f1916(unsigned x)
{
    unsigned y = x * 0xb08c411du + 0x5f367125u;
    y ^= y >> 3;
    y += tab8[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x20000000u) y += 0x0845a2fbu; else y ^= 0x44aac0abu;
    y -= x >> 3;
    y *= 0xb2aa5309u;
    return y ^ (y >> 16);
}
unsigned f1917(unsigned x)
{
    unsigned y = x * 0x5ee19753u + 0xfd949a23u;
    y ^= y >> 5;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x08000000u) y += 0x594e7b21u; else y ^= 0x4aae5cd9u;
    y -= x >> 5;
    y *= 0xd55dd69fu;
    return y ^ (y >> 16);
}
unsigned f1918(unsigned x)
{
    unsigned y = x * 0xd81c8e39u + 0xeecdce11u;
    y ^= y >> 4;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000200u) y += 0x14901b77u; else y ^= 0xdcfdd577u;
    y -= x >> 5;
    y *= 0xc02855e5u;
    return y ^ (y >> 16);
}
unsigned f1919(unsigned x)
{
    unsigned y = x * 0x1a7b234fu + 0xe783fc6fu;
    y ^= y >> 15;
    y += tab11[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000080u) y += 0x36f67d7du; else y ^= 0x0b176605u;
    y -= x >> 6;
    y *= 0x06ea265bu;
    return y ^ (y >> 16);
}
unsigned f1920(unsigned x)
{
    unsigned y = x * 0x323f0015u + 0xba5150bdu;
    y ^= y >> 9;
    y += tab0[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00200000u) y += 0x8a6726b3u; else y ^= 0x7b61e603u;
    y -= x >> 5;
    y *= 0x06160981u;
    return y ^ (y >> 16);
}
unsigned f1921(unsigned x)
{
    unsigned y = x * 0xd4c8da0bu + 0xf9b0127bu;
    y ^= y >> 11;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00080000u) y += 0x7bbb8899u; else y ^= 0x1007a8f1u;
    y -= x >> 5;
    y *= 0x04228cd7u;
    return y ^ (y >> 16);
}
unsigned f1922(unsigned x)
{
    unsigned y = x * 0xef7ed2b1u + 0x41518529u;
    y ^= y >> 10;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000002u) y += 0x0cfe60afu; else y ^= 0xfe585e4fu;
    y -= x >> 5;
    y *= 0x387669ddu;
    return y ^ (y >> 16);
}
unsigned f1923(unsigned x)
{
    unsigned y = x * 0x3855d787u + 0xdbdbc847u;
    y ^= y >> 13;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x80000000u) y += 0x81841875u; else y ^= 0xc269f19du;
    y -= x >> 6;
    y *= 0xcb27e613u;
    return y ^ (y >> 16);
}
unsigned f1924(unsigned x)
{
    unsigned y = x * 0x7896020du + 0xadc6b755u;
    y ^= y >> 10;
    y += tab4[(y >> 6) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00002000u) y += 0xea36256bu; else y ^= 0x12706a5bu;
    y -= x >> 2;
    y *= 0x77a732f9u;
    return y ^ (y >> 16);
}
unsigned f1925(unsigned x)
{
    unsigned y = x * 0x2b31f7c3u + 0x7fcfc9d3u;
    y ^= y >> 6;
    y += tab5[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000800u) y += 0x67296911u; else y ^= 0xdd04cc09u;
    y -= x >> 5;
    y *= 0xa92bce0fu;
    return y ^ (y >> 16);
}
unsigned f1926(unsigned x)
{
    unsigned y = x * 0xcec94a29u + 0xe33cf341u;
    y ^= y >> 6;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0xf85790e7u; else y ^= 0xe352f627u;
    y -= x >> 7;
    y *= 0x5a7ce0d5u;
    return y ^ (y >> 16);
}
unsigned f1927(unsigned x)
{
    unsigned y = x * 0x282dd6bfu + 0x67e6831fu;
    y ^= y >> 12;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00800000u) y += 0xc213766du; else y ^= 0x93e68435u;
    y -= x >> 6;
    y *= 0xeb6ca0cbu;
    return y ^ (y >> 16);
}
unsigned f1928(unsigned x)
{
    unsigned y = x * 0x55042705u + 0xa7c004edu;
    y ^= y >> 8;
    y += tab8[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000020u) y += 0xea907f23u; else y ^= 0xdc8eadb3u;
    y -= x >> 4;
    y *= 0x2d1eaf71u;
    return y ^ (y >> 16);
}
unsigned f1929(unsigned x)
{
    unsigned y = x * 0x26d6d07bu + 0x3558202bu;
    y ^= y >> 13;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00000008u) y += 0x5c94fc89u; else y ^= 0xa9912621u;
    y -= x >> 6;
    y *= 0x4af17a47u;
    return y ^ (y >> 16);
}
unsigned f1930(unsigned x)
{
    unsigned y = x * 0x7db4d4a1u + 0xb2877859u;
    y ^= y >> 7;
    y += tab10[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00020000u) y += 0xf82f8c1fu; else y ^= 0x2623fcffu;
    y -= x >> 2;
    y *= 0xa0a29acdu;
    return y ^ (y >> 16);
}
unsigned f1931(unsigned x)
{
    unsigned y = x * 0x6e3300f7u + 0xaa468cf7u;
    y ^= y >> 14;
    y += tab11[(y >> 6) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00008000u) y += 0xbd077765u; else y ^= 0x7de67dcdu;
    y -= x >> 3;
    y *= 0x2f063683u;
    return y ^ (y >> 16);
}
unsigned f1932(unsigned x)
{
    unsigned y = x * 0x99684efdu + 0x2c629985u;
    y ^= y >> 5;
    y += tab0[(y >> 3) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0x72a013dbu; else y ^= 0x48d1100bu;
    y -= x >> 5;
    y *= 0xe7695ee9u;
    return y ^ (y >> 16);
}
unsigned f1933(unsigned x)
{
    unsigned y = x * 0x6e3d4433u + 0x0b897583u;
    y ^= y >> 8;
    y += tab1[(y >> 1) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0xf1a72301u; else y ^= 0xe2d41739u;
    y -= x >> 4;
    y *= 0xa277717fu;
    return y ^ (y >> 16);
}
unsigned f1934(unsigned x)
{
    unsigned y = x * 0xc2265219u + 0xede47471u;
    y ^= y >> 3;
    y += tab2[(y >> 7) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000200u) y += 0xa6263257u; else y ^= 0x261dd2d7u;
    y -= x >> 7;
    y *= 0xfa3a77c5u;
    return y ^ (y >> 16);
}
unsigned f1935(unsigned x)
{
    unsigned y = x * 0x7c21362fu + 0x8e3a45cfu;
    y ^= y >> 7;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000080u) y += 0xdd2efb5du; else y ^= 0x42bf3e65u;
    y -= x >> 6;
    y *= 0x978e873bu;
    return y ^ (y >> 16);
}
unsigned f1936(unsigned x)
{
    unsigned y = x * 0x9f8d59f5u + 0x874fd51du;
    y ^= y >> 5;
    y += tab4[(y >> 3) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x215ac393u; else y ^= 0x3027f163u;
    y -= x >> 5;
    y *= 0x82202161u;
    return y ^ (y >> 16);
}
unsigned f1937(unsigned x)
{
    unsigned y = x * 0x0d3732ebu + 0x3d0029dbu;
    y ^= y >> 14;
    y += tab5[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00080000u) y += 0x0034bc79u; else y ^= 0x64b0ff51u;
    y -= x >> 3;
    y *= 0xd6cd93b7u;
    return y ^ (y >> 16);
}
unsigned f1938(unsigned x)
{
    unsigned y = x * 0x7faea291u + 0xde434789u;
    y ^= y >> 12;
    y += tab6[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000002u) y += 0x3f67638fu; else y ^= 0x8d2ed7afu;
    y -= x >> 7;
    y *= 0xa30357bdu;
    return y ^ (y >> 16);
}
unsigned f1939(unsigned x)
{
    unsigned y = x * 0xccc05667u + 0x811c0da7u;
    y ^= y >> 10;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x80000000u) y += 0x7b44e255u; else y ^= 0xda4225fdu;
    y -= x >> 1;
    y *= 0xb46b72f3u;
    return y ^ (y >> 16);
}
unsigned f1940(unsigned x)
{
    unsigned y = x * 0x00aa27edu + 0xed2517b5u;
    y ^= y >> 3;
    y += tab8[(y >> 2) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x91026e4bu; else y ^= 0x92dfb1bbu;
    y -= x >> 1;
    y *= 0xa307d6d9u;
    return y ^ (y >> 16);
}
unsigned f1941(unsigned x)
{
    unsigned y = x * 0xa8627ca3u + 0x3b349d33u;
    y ^= y >> 6;
    y += tab9[(y >> 8) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000800u) y += 0xc5bea8f1u; else y ^= 0xe3473e69u;
    y -= x >> 2;
    y *= 0x688fc0efu;
    return y ^ (y >> 16);
}
unsigned f1942(unsigned x)
{
    unsigned y = x * 0x470aa609u + 0xf04f51a1u;
    y ^= y >> 3;
    y += tab10[(y >> 6) & 32767u];
    y = (y << 10) | (y >> 22);
    if (y & 0x02000000u) y += 0x802affc7u; else y ^= 0xc5616b87u;
    y -= x >> 7;
    y *= 0x2aa81ab5u;
    return y ^ (y >> 16);
}
unsigned f1943(unsigned x)
{
    unsigned y = x * 0xaf64419fu + 0x17e2447fu;
    y ^= y >> 15;
    y += tab11[(y >> 2) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00800000u) y += 0x55700c4du; else y ^= 0x533c9495u;
    y -= x >> 1;
    y *= 0xa64ed9abu;
    return y ^ (y >> 16);
}
unsigned f1944(unsigned x)
{
    unsigned y = x * 0x7ce198e5u + 0x0cfbc14du;
    y ^= y >> 5;
    y += tab0[(y >> 7) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x4aa4f403u; else y ^= 0x4620b113u;
    y -= x >> 1;
    y *= 0x99915f51u;
    return y ^ (y >> 16);
}
unsigned f1945(unsigned x)
{
    unsigned y = x * 0x60a9015bu + 0x8bfb2f8bu;
    y ^= y >> 6;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000008u) y += 0x32f1c869u; else y ^= 0xc4723481u;
    y -= x >> 6;
    y *= 0xcd65d927u;
    return y ^ (y >> 16);
}
unsigned f1946(unsigned x)
{
    unsigned y = x * 0x15a33c81u + 0x3deff2b9u;
    y ^= y >> 9;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 24) | (y >> 8);
    if (y & 0x00020000u) y += 0x2f34e6ffu; else y ^= 0x5e5bee5fu;
    y -= x >> 2;
    y *= 0xac3fa0adu;
    return y ^ (y >> 16);
}
unsigned f1947(unsigned x)
{
    unsigned y = x * 0xc36cd7d7u + 0xa49f4a57u;
    y ^= y >> 9;
    y += tab3[(y >> 1) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00008000u) y += 0x36c35945u; else y ^= 0x24f7ea2du;
    y -= x >> 3;
    y *= 0xd2b69b63u;
    return y ^ (y >> 16);
}
unsigned f1948(unsigned x)
{
    unsigned y = x * 0x12c28cddu + 0x11e931e5u;
    y ^= y >> 12;
    y += tab4[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x20000000u) y += 0x699c34bbu; else y ^= 0x916f4f6bu;
    y -= x >> 4;
    y *= 0x6e599ac9u;
    return y ^ (y >> 16);
}
unsigned f1949(unsigned x)
{
    unsigned y = x * 0x66c0a113u + 0x970440e3u;
    y ^= y >> 3;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x08000000u) y += 0x6b26fae1u; else y ^= 0x69494199u;
    y -= x >> 1;
    y *= 0xbb83bc5fu;
    return y ^ (y >> 16);
}
unsigned f1950(unsigned x)
{
    unsigned y = x * 0x450d45f9u + 0x87c88ad1u;
    y ^= y >> 15;
    y += tab6[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000200u) y += 0x5954f937u; else y ^= 0x62e0c037u;
    y -= x >> 5;
    y *= 0x35ccc9a5u;
    return y ^ (y >> 16);
}
unsigned f1951(unsigned x)
{
    unsigned y = x * 0x23c5f90fu + 0xbc017f2fu;
    y ^= y >> 7;
    y += tab7[(y >> 7) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00000080u) y += 0xcebda93du; else y ^= 0xf0b986c5u;
    y -= x >> 3;
    y *= 0x476c981bu;
    return y ^ (y >> 16);
}
unsigned f1952(unsigned x)
{
    unsigned y = x * 0x46c7e3d5u + 0x147ec97du;
    y ^= y >> 13;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00200000u) y += 0xef0e1073u; else y ^= 0xbc2becc3u;
    y -= x >> 7;
    y *= 0x22a96941u;
    return y ^ (y >> 16);
}
unsigned f1953(unsigned x)
{
    unsigned y = x * 0x3eab3bcbu + 0x635c313bu;
    y ^= y >> 4;
    y += tab9[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00080000u) y += 0x73e32059u; else y ^= 0xe79fc5b1u;
    y -= x >> 4;
    y *= 0x25294a97u;
    return y ^ (y >> 16);
}
unsigned f1954(unsigned x)
{
    unsigned y = x * 0xaa89a271u + 0x9eb879e9u;
    y ^= y >> 14;
    y += tab10[(y >> 2) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000002u) y += 0x3ce7166fu; else y ^= 0x9e4e410fu;
    y -= x >> 7;
    y *= 0x5fbe759du;
    return y ^ (y >> 16);
}
unsigned f1955(unsigned x)
{
    unsigned y = x * 0x42678547u + 0xaad34307u;
    y ^= y >> 15;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x80000000u) y += 0xb8c9dc35u; else y ^= 0xb342ca5du;
    y -= x >> 1;
    y *= 0xce06afd3u;
    return y ^ (y >> 16);
}
unsigned f1956(unsigned x)
{
    unsigned y = x * 0x9ad87dcdu + 0xfc49e815u;
    y ^= y >> 6;
    y += tab0[(y >> 0) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0xc56c672bu; else y ^= 0x8b12e91bu;
    y -= x >> 3;
    y *= 0x1ff5aab9u;
    return y ^ (y >> 16);
}
unsigned f1957(unsigned x)
{
    unsigned y = x * 0xb336b183u + 0x44eb6093u;
    y ^= y >> 14;
    y += tab1[(y >> 6) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00000800u) y += 0x145718d1u; else y ^= 0x338520c9u;
    y -= x >> 3;
    y *= 0xe42263cfu;
    return y ^ (y >> 16);
}
unsigned f1958(unsigned x)
{
    unsigned y = x * 0xe68531e9u + 0x3d5b2001u;
    y ^= y >> 5;
    y += tab2[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x02000000u) y += 0xe5531ea7u; else y ^= 0xd21ed0e7u;
    y -= x >> 1;
    y *= 0x146f8495u;
    return y ^ (y >> 16);
}
unsigned f1959(unsigned x)
{
    unsigned y = x * 0x73d55c7fu + 0xdb7af5dfu;
    y ^= y >> 4;
    y += tab3[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0xb3bed22du; else y ^= 0x665114f5u;
    y -= x >> 5;
    y *= 0xaf66c28bu;
    return y ^ (y >> 16);
}
unsigned f1960(unsigned x)
{
    unsigned y = x * 0x35c73ac5u + 0xd153edadu;
    y ^= y >> 15;
    y += tab4[(y >> 8) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00000020u) y += 0x73f518e3u; else y ^= 0xadbca473u;
    y -= x >> 4;
    y *= 0xd75f3f31u;
    return y ^ (y >> 16);
}
unsigned f1961(unsigned x)
{
    unsigned y = x * 0x797ce23bu + 0x79f62eebu;
    y ^= y >> 9;
    y += tab5[(y >> 6) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000008u) y += 0xe4dfc449u; else y ^= 0xb8c4b2e1u;
    y -= x >> 4;
    y *= 0x1546e807u;
    return y ^ (y >> 16);
}
unsigned f1962(unsigned x)
{
    unsigned y = x * 0xe418d461u + 0x5187dd19u;
    y ^= y >> 8;
    y += tab6[(y >> 0) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00020000u) y += 0x768cf1dfu; else y ^= 0xdb68cfbfu;
    y -= x >> 3;
    y *= 0x87a6d68du;
    return y ^ (y >> 16);
}
unsigned f1963(unsigned x)
{
    unsigned y = x * 0x2a9f5eb7u + 0x2b7af7b7u;
    y ^= y >> 3;
    y += tab7[(y >> 0) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00008000u) y += 0x095f6b25u; else y ^= 0x121dc68du;
    y -= x >> 4;
    y *= 0x273ab043u;
    return y ^ (y >> 16);
}
unsigned f1964(unsigned x)
{
    unsigned y = x * 0xbad2fabdu + 0x7da23a45u;
    y ^= y >> 13;
    y += tab8[(y >> 6) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x20000000u) y += 0x8232059bu; else y ^= 0x1c1d7ecbu;
    y -= x >> 3;
    y *= 0x913306a9u;
    return y ^ (y >> 16);
}
unsigned f1965(unsigned x)
{
    unsigned y = x * 0x8463adf3u + 0xb89cfc43u;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x08000000u) y += 0x8e8602c1u; else y ^= 0x6465dbf9u;
    y -= x >> 7;
    y *= 0x23fab73fu;
    return y ^ (y >> 16);
}
unsigned f1966(unsigned x)
{
    unsigned y = x * 0x888969d9u + 0xb5d21131u;
    y ^= y >> 5;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x28947017u; else y ^= 0xc85e9d97u;
    y -= x >> 7;
    y *= 0x5e174b85u;
    return y ^ (y >> 16);
}
unsigned f1967(unsigned x)
{
    unsigned y = x * 0xe2e16befu + 0x30f1a88fu;
    y ^= y >> 11;
    y += tab11[(y >> 4) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000080u) y += 0x25da871du; else y ^= 0x4ede3f25u;
    y -= x >> 6;
    y *= 0x877c58fbu;
    return y ^ (y >> 16);
}
unsigned f1968(unsigned x)
{
    unsigned y = x * 0x51269db5u + 0xfeb62dddu;
    y ^= y >> 10;
    y += tab0[(y >> 1) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00200000u) y += 0x8b790d53u; else y ^= 0x6405d823u;
    y -= x >> 4;
    y *= 0x6c69e121u;
    return y ^ (y >> 16);
}
unsigned f1969(unsigned x)
{
    unsigned y = x * 0x081cf4abu + 0xac5c289bu;
    y ^= y >> 6;
    y += tab1[(y >> 4) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00080000u) y += 0x3a7eb439u; else y ^= 0x1e2bfc11u;
    y -= x >> 3;
    y *= 0x85adb177u;
    return y ^ (y >> 16);
}
unsigned f1970(unsigned x)
{
    unsigned y = x * 0x92c7d251u + 0x5b091c49u;
    y ^= y >> 10;
    y += tab2[(y >> 0) & 32767u];
    y = (y << 18) | (y >> 14);
    if (y & 0x00000002u) y += 0xf2f5794fu; else y ^= 0xddce9a6fu;
    y -= x >> 5;
    y *= 0x04dfc37du;
    return y ^ (y >> 16);
}
unsigned f1971(unsigned x)
{
    unsigned y = x * 0xbdc36427u + 0x70196867u;
    y ^= y >> 3;
    y += tab3[(y >> 0) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x80000000u) y += 0x5f4b0615u; else y ^= 0x3643debdu;
    y -= x >> 5;
    y *= 0x0bf19cb3u;
    return y ^ (y >> 16);
}
unsigned f1972(unsigned x)
{
    unsigned y = x * 0xdb5903adu + 0x070d2875u;
    y ^= y >> 6;
    y += tab4[(y >> 4) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00002000u) y += 0x026c100bu; else y ^= 0xe6a2107bu;
    y -= x >> 3;
    y *= 0x8e28ae99u;
    return y ^ (y >> 16);
}
unsigned f1973(unsigned x)
{
    unsigned y = x * 0x2da69663u + 0x638c13f3u;
    y ^= y >> 12;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000800u) y += 0x31aab8b1u; else y ^= 0xb2167329u;
    y -= x >> 5;
    y *= 0x255bb6afu;
    return y ^ (y >> 16);
}
unsigned f1974(unsigned x)
{
    unsigned y = x * 0xaaf0edc9u + 0xe1b85e61u;
    y ^= y >> 10;
    y += tab6[(y >> 2) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x02000000u) y += 0xe847ed87u; else y ^= 0x8ca32647u;
    y -= x >> 3;
    y *= 0x390b1e75u;
    return y ^ (y >> 16);
}
unsigned f1975(unsigned x)
{
    unsigned y = x * 0xccf9275fu + 0x80c8973fu;
    y ^= y >> 9;
    y += tab7[(y >> 3) & 32767u];
    y = (y << 20) | (y >> 12);
    if (y & 0x00800000u) y += 0xed37c80du; else y ^= 0xc4fc0555u;
    y -= x >> 1;
    y *= 0x5dac5b6bu;
    return y ^ (y >> 16);
}
unsigned f1976(unsigned x)
{
    unsigned y = x * 0x5eed0ca5u + 0x0fa08a0du;
    y ^= y >> 13;
    y += tab8[(y >> 4) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000020u) y += 0xa478edc3u; else y ^= 0x05fa87d3u;
    y -= x >> 1;
    y *= 0x81404f11u;
    return y ^ (y >> 16);
}
unsigned f1977(unsigned x)
{
    unsigned y = x * 0x764a731bu + 0xace11e4bu;
    y ^= y >> 7;
    y += tab9[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000008u) y += 0xac16f029u; else y ^= 0x29e0a141u;
    y -= x >> 5;
    y *= 0x7f0ca6e7u;
    return y ^ (y >> 16);
}
unsigned f1978(unsigned x)
{
    unsigned y = x * 0xa1cd9c41u + 0xa3a73779u;
    y ^= y >> 11;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x00020000u) y += 0x41afacbfu; else y ^= 0x5762a11fu;
    y -= x >> 7;
    y *= 0xbf103c6du;
    return y ^ (y >> 16);
}
unsigned f1979(unsigned x)
{
    unsigned y = x * 0x0e429597u + 0x23f19517u;
    y ^= y >> 14;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 14) | (y >> 18);
    if (y & 0x00008000u) y += 0x1013ad05u; else y ^= 0xac3012edu;
    y -= x >> 3;
    y *= 0xc68a7523u;
    return y ^ (y >> 16);
}
unsigned f1980(unsigned x)
{
    unsigned y = x * 0x9bd1989du + 0xd965b2a5u;
    y ^= y >> 3;
    y += tab0[(y >> 6) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x20000000u) y += 0x9d59867bu; else y ^= 0x42739e2bu;
    y -= x >> 6;
    y *= 0xc5ada289u;
    return y ^ (y >> 16);
}
unsigned f1981(unsigned x)
{
    unsigned y = x * 0xcf1e6ad3u + 0x64eba7a3u;
    y ^= y >> 6;
    y += tab1[(y >> 5) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x08000000u) y += 0xd07c3aa1u; else y ^= 0x9681e659u;
    y -= x >> 3;
    y *= 0x6b54621fu;
    return y ^ (y >> 16);
}
unsigned f1982(unsigned x)
{
    unsigned y = x * 0xe052bdb9u + 0x2d590791u;
    y ^= y >> 11;
    y += tab2[(y >> 3) & 32767u];
    y = (y << 2) | (y >> 30);
    if (y & 0x00000200u) y += 0x1a5c96f7u; else y ^= 0xa7af6af7u;
    y -= x >> 7;
    y *= 0x4a51fd65u;
    return y ^ (y >> 16);
}
unsigned f1983(unsigned x)
{
    unsigned y = x * 0x16eb8ecfu + 0x4922c1efu;
    y ^= y >> 12;
    y += tab3[(y >> 4) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00000080u) y += 0x68bd94fdu; else y ^= 0x93056785u;
    y -= x >> 4;
    y *= 0x14b5c9dbu;
    return y ^ (y >> 16);
}
unsigned f1984(unsigned x)
{
    unsigned y = x * 0xd3e18795u + 0x5ece023du;
    y ^= y >> 10;
    y += tab4[(y >> 1) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00200000u) y += 0x5a93ba33u; else y ^= 0x484db383u;
    y -= x >> 1;
    y *= 0x90198901u;
    return y ^ (y >> 16);
}
unsigned f1985(unsigned x)
{
    unsigned y = x * 0x54845d8bu + 0xb3980ffbu;
    y ^= y >> 8;
    y += tab5[(y >> 3) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00080000u) y += 0xe3bf7819u; else y ^= 0x49ada271u;
    y -= x >> 3;
    y *= 0x9ad2c857u;
    return y ^ (y >> 16);
}
unsigned f1986(unsigned x)
{
    unsigned y = x * 0x07213231u + 0x278d2ea9u;
    y ^= y >> 3;
    y += tab6[(y >> 7) & 32767u];
    y = (y << 12) | (y >> 20);
    if (y & 0x00000002u) y += 0xdb0a8c2fu; else y ^= 0x93c7e3cfu;
    y -= x >> 1;
    y *= 0x949f415du;
    return y ^ (y >> 16);
}
unsigned f1987(unsigned x)
{
    unsigned y = x * 0x6f4bf307u + 0x04067dc7u;
    y ^= y >> 3;
    y += tab7[(y >> 1) & 32767u];
    y = (y << 4) | (y >> 28);
    if (y & 0x80000000u) y += 0x80005ff5u; else y ^= 0xc81d631du;
    y -= x >> 3;
    y *= 0x2e243993u;
    return y ^ (y >> 16);
}
unsigned f1988(unsigned x)
{
    unsigned y = x * 0xc263b98du + 0x3546d8d5u;
    y ^= y >> 12;
    y += tab8[(y >> 7) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x00002000u) y += 0x0ef968ebu; else y ^= 0xed2527dbu;
    y -= x >> 1;
    y *= 0xb958e279u;
    return y ^ (y >> 16);
}
unsigned f1989(unsigned x)
{
    unsigned y = x * 0xc5aa2b43u + 0x39aeb753u;
    y ^= y >> 11;
    y += tab9[(y >> 5) & 32767u];
    y = (y << 6) | (y >> 26);
    if (y & 0x00000800u) y += 0xa8718891u; else y ^= 0x7f533589u;
    y -= x >> 7;
    y *= 0xc1b3b98fu;
    return y ^ (y >> 16);
}
unsigned f1990(unsigned x)
{
    unsigned y = x * 0xbe05d9a9u + 0xb0bf0cc1u;
    y ^= y >> 14;
    y += tab10[(y >> 8) & 32767u];
    y = (y << 8) | (y >> 24);
    if (y & 0x02000000u) y += 0x55816c67u; else y ^= 0x94066ba7u;
    y -= x >> 2;
    y *= 0xa5b2e855u;
    return y ^ (y >> 16);
}
unsigned f1991(unsigned x)
{
    unsigned y = x * 0x9e47a23fu + 0x71e3289fu;
    y ^= y >> 10;
    y += tab11[(y >> 5) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00800000u) y += 0x7e12ededu; else y ^= 0x631565b5u;
    y -= x >> 6;
    y *= 0x5417a44bu;
    return y ^ (y >> 16);
}
unsigned f1992(unsigned x)
{
    unsigned y = x * 0xc38b0e85u + 0x5eb9966du;
    y ^= y >> 12;
    y += tab0[(y >> 4) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000020u) y += 0xe62872a3u; else y ^= 0x1d725b33u;
    y -= x >> 4;
    y *= 0xddec8ef1u;
    return y ^ (y >> 16);
}
unsigned f1993(unsigned x)
{
    unsigned y = x * 0xa809b3fbu + 0x2e53fdabu;
    y ^= y >> 14;
    y += tab1[(y >> 2) & 32767u];
    y = (y << 26) | (y >> 6);
    if (y & 0x00000008u) y += 0xee4f4c09u; else y ^= 0x771dffa1u;
    y -= x >> 1;
    y *= 0x732f15c7u;
    return y ^ (y >> 16);
}
unsigned f1994(unsigned x)
{
    unsigned y = x * 0xb3799421u + 0x26a601d9u;
    y ^= y >> 7;
    y += tab2[(y >> 2) & 32767u];
    y = (y << 30) | (y >> 2);
    if (y & 0x00020000u) y += 0x9015179fu; else y ^= 0x2861627fu;
    y -= x >> 5;
    y *= 0x4ab3d24du;
    return y ^ (y >> 16);
}
unsigned f1995(unsigned x)
{
    unsigned y = x * 0xe4ce7c77u + 0x8f1b2277u;
    y ^= y >> 15;
    y += tab3[(y >> 5) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x00008000u) y += 0x12181ee5u; else y ^= 0xd606cf4du;
    y -= x >> 7;
    y *= 0x169dea03u;
    return y ^ (y >> 16);
}
unsigned f1996(unsigned x)
{
    unsigned y = x * 0x2bf6667du + 0x8b0b9b05u;
    y ^= y >> 8;
    y += tab4[(y >> 7) & 32767u];
    y = (y << 22) | (y >> 10);
    if (y & 0x20000000u) y += 0xe80ab75bu; else y ^= 0xba09ad8bu;
    y -= x >> 4;
    y *= 0xad816e69u;
    return y ^ (y >> 16);
}
unsigned f1997(unsigned x)
{
    unsigned y = x * 0x1ae8d7b3u + 0x6c884303u;
    y ^= y >> 8;
    y += tab5[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x08000000u) y += 0x51c1a281u; else y ^= 0xfdf560b9u;
    y -= x >> 5;
    y *= 0xad08bcffu;
    return y ^ (y >> 16);
}
unsigned f1998(unsigned x)
{
    unsigned y = x * 0xcc214199u + 0x5fb56df1u;
    y ^= y >> 11;
    y += tab6[(y >> 8) & 32767u];
    y = (y << 16) | (y >> 16);
    if (y & 0x00000200u) y += 0x41256dd7u; else y ^= 0x6deb2857u;
    y -= x >> 6;
    y *= 0xbdb4df45u;
    return y ^ (y >> 16);
}
unsigned f1999(unsigned x)
{
    unsigned y = x * 0xa95c61afu + 0xfcaccb4fu;
    y ^= y >> 4;
    y += tab7[(y >> 4) & 32767u];
    y = (y << 28) | (y >> 4);
    if (y & 0x00000080u) y += 0x899ed2ddu; else y ^= 0xef06ffe5u;
    y -= x >> 7;
    y *= 0xf810eabbu;
    return y ^ (y >> 16);
}
