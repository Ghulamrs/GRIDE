// AboutEmblem.h - GRIDE's emblem at the head of About (Setup 1.10.47), the art of common\gride.ico in two layers of
// 128 x 128: the still one (the tile, the orbit's ring, the three compilers' discs, the core's star, the sparkle) and
// the moving one (the three outlooks' moons, the three targets' diamonds, the six spokes with their nodes). When the
// box opens the moving layer turns about the centre and comes to rest, upright, in two seconds (the user, 2026-12-24:
// "a little animation, initially rotating and coming to rest in 2 sec"); with Windows' animations off it is at rest
// from the start. The layers are PNGs written here as base64, so the header needs no resource of the outlook's.
// C++/CLI, header only, plain ASCII, included by AboutBox.h; every name is spelt out in full, as there, since White
// has <windows.h> in the same translation unit.
#pragma once

namespace GrideAbout
{
    public ref class EmblemArt abstract sealed
    {
    public:
        static System::Drawing::Image^ Still() { return Decode(StillParts()); }
        static System::Drawing::Image^ Moving() { return Decode(MovingParts()); }

    private:
        // the bytes are the stream's, which an Image from a stream keeps using: a Bitmap of its own instead
        static System::Drawing::Image^ Decode(array<System::String^>^ parts)
        {
            array<unsigned char>^ bytes = System::Convert::FromBase64String(System::String::Concat(parts));
            System::IO::MemoryStream^ ms = gcnew System::IO::MemoryStream(bytes);
            try
            {
                System::Drawing::Image^ read = System::Drawing::Image::FromStream(ms);
                try { return gcnew System::Drawing::Bitmap(read); }
                finally { delete read; }
            }
            finally { delete ms; }
        }

        static array<System::String^>^ StillParts()
        {
            return gcnew array<System::String^> {
            "iVBORw0KGgoAAAANSUhEUgAAAIAAAACACAYAAADDPmHLAAA7HElEQVR42u2891tVZ6L27z/wfc+UM5k0I4qK0ZgQS+wC9oICIioCgiAgRUSwUjdV",
            "QQUE6b0qduzdxFTTTC/GzGSSzJw53/c9o1ExM+8v93vdzyp7rbXXLiDJmXNO9nV9rmHYa6/1PPfnXs9ae7PNoEG/PH55/PL45fHL45fHL49fHj/D",
            "Y+qsRO+psxL9p85KtEwTbDCQZJk2W2K6YKMJyXaZMXvTT4qjY5uP1TofMTeb+SZapkowE+//hsIT/KfOSmieOivh5tRZiSATp8fA86VweL4UIXhR",
            "sFbPpEiVcYIoO6wzZbwgeoBYZ/c49scVqZuDzfzkuUuEi0yUfKSsRGb+/0Wlx3vLE7gzyWs9Rnuugpv7Yjz+pA9+9evJ+DX5DZkiMxW/UZmmYTp+",
            "S36rMEPDTJV/VfFyAW8nuLIP6Xi/1aEdmzze30wXc9DPSZrnrwXK/KVMmA0zYlbMjNkxQynLeO//IuLjr02dlYDRL6zEYLf5+NWvX8Kvfj1JYCt+",
            "in3xDqQ7Fm4Q+q/e+F0/4WtdK4ixELZlsF+EKSZFmCTzksiQWTJTKdt/wiJMmRXvJg9ODPZ3v5+uE+/4rHdNvH3p9mT7DDD2SuGoDK4Vwd5qoC0C",
            "M5WKEC+KwMz/WeQnT50Vf+e5cas14h2d9WbLfV/FG4XbkzZrgLBfCn0h+lsER5cFawmUIjBrZs7s//PE+8T/asqs+OOTvGIx2G0e/uXXE53KNxX/",
            "G0fi+yJdL+0xldmPiLQf56VwXAbTIvzGXhEcl4BZM3NmTwd08XPLd5syK/7muMkRopG28l251vdNvDPpjmXPUXni9/MxdGgAhrkvg7t7oIA/83d8",
            "Truto1I4LUMfiuC4BFIRrJcEawmYPR3QBZ38XPI9p8yKvzP6hRX4zb9yUBNdXPIdLfd2xJue7Vrp5rKHDFmKMWPXYPKMJPguL8CKiHLEbT2I5Owe",
            "bC04jx1Fl5G++xoy9r4s4M/8HZ/jNtyWr+FruQ/ui/u0Vwr7ZdCuCo6KYH5ZcH5JmCgc0AWd0M3PceYL+f1e8k3Fz3RZvO2ZTuF+GDcxBouX5SMm",
            "tQvbd11CbsWb2Fn7HooaPngkuA/ui/vkvnkMHovHtC1EX4ow07QI/b0kaErg9lNe82/2V/5vf+PsrDdb6u1Ld3Pzx3SfFKyJqxdy8qveRlHDTXOJ",
            "de+L5y3lbyBj7yvYUXQF23ZewtbCCwL+zN/xOW7Dbfka81LcFM/zmDw2x8CxuFYGs0uDyWrwaCW4+ZPcE/Bmg9cbadl3RX7fznqzM94o/onH52Pc",
            "xGiExNSIJbvQ5AwvqHkHmXtfQXL2SYTE1GLJ8p2YOnMTxk2IgYdHMEYMXwl39yAMfnopHv/dAgF/5u/4HLfhtnwNX8t9cF/cJ/dtPB7HwLFwTBwb",
            "x2heBLN7hL6tBs5KQDfyPcHxAX+rxztO6W2eo2u+q0u+o+Xe9vo++GlfeM/bhoQdh5FXeUMnYFfd+8guew1J6cfhv2o3Jk3dgBEjVkpyHzOyUPCE",
            "HR5XMbzudwvEPrlvHoPH4jF3GVYJjo1j5Fg5ZvP7BMeXBaUEXl5rndwXmN8T0JH87iB5ID/kuaN/qzcw8l0RP3thGlJzz+jO9l31N2HZ9zrWbzmI",
            "OYsy8OzoUBvR5pIXuYi9cliPwWPy2BwDx8IxaVcFjpljd6kIJiVISyt3sBLYL4HyFlH+nODR7wf4qRM/ePip5WuXey6jM2alIiXntO5Gjj9vLbgg",
            "zsKxz6/VCXFN9GKVJw08ocN5MbTH5lg4Jo7NOF7OgXPRXxocl+DFF1fi7t37Ti4Hjksgf1h0bSA+27f5hK8v8s2XfHtn/Rx4jo9C7OYuFFRbr7eF",
            "Ne9iU/YpzFqQjiGD/V2QbitYwhdP/t4J3MZuQRyXgWPjGDlWjlm9L6l+R8yJc9PeLBpXA+WScPbMq+DDugr0pQTWTwzlj429H+ns5+fP9uU7uuHr",
            "21nPpdJvZRGyy17V3L1LZ5DPvB145mk/k+XdKsS56CU6njLwpA2Oi2FWBuUywbFyzGIFq7OuCJwb56i/LFhL4D5sCQ4cOAftI12UYGYfbwwlX/Lf",
            "Dq49wtmfYPjDzk8hfw7GekaImyflrRevp2nFV7HQLxfPDHYkXiPdIPspG5b2EbOCaAthtjIYijDYT8yBc1HuEThHzpVzVlYDH+8Y1NYcwbff/hvM",
            "Ht/+6d9QVNSEYUMXOi2B9hNDaRVI6N8qwL9BW89++bo/YPKt13reKGWWvKKeJXyPvSauASM9gg3iTc52u9KNMv10PG2Hp2wwL4X9MuhXBaUInAvn",
            "JH1WIc2Tc+bclXuD4e5LUVzcKq79Ovnf/hsSE3ca3iY6K4H1fkD+U3JzfwpwR/p7vvamz+xDHsfXfKt8/fWey+DKtRXIr35bPeu377yEGbM246kn",
            "Fhuu8fbE25OuEfs48e8nxnI4KYNNEaz3CJwT58Y5KqsB584MtJcErgZKCT7++Cu4D/M1vEMwuycwfFikuSmkQ7rs89e4+G0U5zd9/ZM/dNgyxKZ2",
            "qUs+3zZFb+rEyJHBfRRvIt1GYoDKYBd5Wodhf3bK4GoROEfOVXlbywyYBTNR8tmQWCQK4OMdbedtonkJ7N0Uyt8s8u/b8u+5yul13/atnnP5Y8aG",
            "ISnjuHoW5O5/C8tW78VTT/hq5Buu8XbFm0k3yl72iBhL4agMtkUw3iNIq4GvmDPnrqx+zITZKDm9/toHmncI+hLYfmLo+H6ALvt0GeCXEvm9NPOl",
            "X/vZvtn7fPvyx74Qji3559TrYFbJdXG3bHat19/NOxOvla6VF6jyzBNaltvBuo32tcZC2JTBUREe87VZDZR7A86dGSh5MBtmxKz8/VIMbxO1JTB8",
            "bGzvfkAuAF3SaV++ui2+nKhd+u1f9+3J97GRzz+3KpPl5+cTXoozWfL1Z70z8fakm4sOchHbYjgug6MimK0G1ksCM2AWSi7MiFmNHxei+azAx0kJ",
            "7N0PSJcCuqTTvnxv37D0uyLfy+ZDHu2yrz3z+Re4F16MspGvv9Zrz3pn4hXp5rKHCFb0EfulsC2DoyJoVwPtvYG1BMyCmWhXAu3lwPbDIi+nJdDe",
            "D9Cl/JVzb1cK4M/vqNtd+h3e9NnK580Nr29a+c97Rtpc77VLvs1Zr97J24rXn+n2hK+UeNJFlO3tFsK4MpgVwc5qYHpJWCAy0ZaAmWlvDHUlcHhT",
            "aH4pkP/dgb8rBbDwHyr07ezXX/eVD3n49oZ3uMoNH5c6/ZmvkW+y5Nue9fbF66VbZboJVvUTYymMZTAvgu1qYO+SoC8Bs1EuB8yM2VnfIrpyP2B/",
            "FaBTunVagGmiABEmZ3/f5PMDDr7HVd7q8WZHf813JF+75GvPeqv4IT4xcIvbBre47XArK8JQHcUYmpKJoet3wM0nDm7Dw+D2ZLBgqGC1HYLV7Ya5",
            "RcJjfBae9+2AZ+BRTIx5W+YGJsiM9W3HWN82jBiXblIEzWpgc0mwXwJmpNwYMjtmaP1DUn9KIHmk02muFWCDWgB7d/3Or/tzxKdcyoc8fLuj3O2b",
            "yzdc73VLvnRWPfNcKIaEp8Bt3y4MPV9nzjmJYefqbaktxdCUbAx9PgpDnwoxZbjHBngGHsOkxE8wPftun5hmuStKMWZeDYaOiDFZDezfFxhLwKyU",
            "t4jMkFkqHxs7vh+w/65AKsAG1wrwoihAf5Z++Y7fM0L9eJcfePA9r+kNn6l8aelUzvpnvNfBbWcehl6oxdAL9sUPM4o/64DS3RgWtBnDngoVPOdd",
            "gZei38H0rLvm9LEIZFz4NYwYl6ZZDaR5OS6B9caQmSkfFjFL6W8HxvsB1y8FL/atAGtduPGzf93nHzuU6xg/9ZI+5DGT72tX/jMvhUtn+0CKP1MP",
            "9zMNKs9Vd2Ha9k8xw574fpZBKYGyKrg/t9FBCXxtSsCsmBmzU+6fmKlr9wPmN4R02s8CGM9+R3f9c8SfO5XrPj/31n+8a+9uXy9/SGoa3IR4O/Jd",
            "Fa+RrWXEmVbMOPkFFvY8EMxtvYcZOXcxI+uOgf4XYZqhCM8HHnZcgseMJZA+NmaGyv0AszW9FJh+SqhfBfpQgCS5AH05+6WliV94UP6ez7988Y8f",
            "+uu+9X2+qXye9fV7XJDvQLzhLNdxugGjTx/B/J6/YeGJBzoWHL0Pr513MSPzjkkRJPpVBE0JJiZ+hGFjNjoogf7DImbHDJW/IjJb6Uslzi4FtquA",
            "VIAkFwowW1sAO2e/yY0f71T5rRdl6eefP/kXMLObPrMbPiH/eKV9+cYbPFfO9tN6Xjx5BQtP3HfIrLIfpBJoecQiaEswZcdfNCXws1MC600hM2SW",
            "yqWAGSvvCuzdEJqtAqIAs10twKTIPp/9/N6b8jUufgFC+Xu++U2f/n3+M8sThXhH8ofZk28840/bMvx0I8ZR/vH7LmFaApMy9LcEZJTXXpvPCcxu",
            "CpXvEzBT5etlzLqvqwCdulSA6WoBnJ39+hs/fv1J+RoXvwVju/Trr/uK/MHeUS7INz/rHYmn9OGnJPoi36USZDq4T+hDCYaP22EogfV+wHgpYKbK",
            "18uYtdkNoaNVgE6nu1aAjaIA5u/7zc9+vk9Vvg3LwUlf47K96zde9we/tMbpst/Xs16RruDZc16Seuw+FrkIt+VrfPbcdbEEd/p3OUjj5SDJwf2A",
            "9V0BM1VPstr35M8GXFwF1AJsdK0A/O/b2H/fL11ztGc/vwOvfHvX+IGP7dIvX/eHBcGts0xz9vdDvgPxw0824tmTBzH/2N/MRR81YFaEw/fhlXcH",
            "MzLuuFQEVy4JxncHk1Jv45lnVuvuB+xdCpit8m1jZq5fBYzvCPSfC4zrWwGi1AI4O/v5r2CUDyz4dWjp27v2b/yUpX9IZpZ+6bd3zXdhyTeKV5h9",
            "/Dtz2a5y7D7md9zDzIw7AodF6MNKYLwUeAaftnMpsN4QilXgaT+RsfIBG7N3bRWYLv7DVX0sgP2zX3vnr3zow2WJ34l3fvb34brvRL72Oq8VP+Jk",
            "EyaeeNVW6BEt9wxonjO8bnb5D/oSZAx8CYaP2667FNhbBZixcrll9qbvCExWgUcogP2bP/5jSOXf6vFfxUj/aMP+tV85+/u89Jss+2ZnPcWP6GmC",
            "R0875h/9D430e7YcNmC2jVyGhYfuwSv7jlqCmT9BCXgpcLwKSPcCzJhZK/8WkQ5cuRnsQwGS1QI4Xv7niH8Rq7zv5z+NcuXst3nLN1Dye5pUJh1/",
            "y1b84T5iKMKc/T/oCjAQJbB9a7jHpVWAWSufC9CB7aeDtpcBqQDJzgswc84my4Qp0fjd77zxmMAHj/1uFn7/2GyZOXj8sbkYNmwZ0oqviEHwH0fy",
            "Cw1PPr4ITz2+GE897ounH1+Cp59YisFP+GHwE/545okAPPPkMrh1lVnPfMPZb/yEz/2s82VfOesVRp3owIIj/2Ff+iEn2CnDwu578Mq6Y1OCmRn2",
            "CnBXxe4qYJFQCjCZN4RPLhNZMTNmxwyZJTNltsyYWTNz6TOXK8IFndCN4onOJHfewiWd0q3TAnjP32yZNG09nnhiDp58Yq7MPDz1xHw89eQCwdNP",
            "LoT33K3i8+nixg8Qv+0wnnlqqWDI034Y8rQ/3J4OgNvTy+A2OBBDBy/H0MFBGDonFkMv1kloCjDsfL2ELN/9nCxfUwAhXiN/xKkmSb5cgJE9zRh5",
            "ohkTjl+Vzv7D97BY4VA/kV8vleA+ZpfchZdJAWZmKvBt412dfEG2FaN8I6NeypCyGrxcZCcyfDpAZMpslZyZObOnA7qgE8UPXdGZ4o8u6ZRunRZg",
            "9sJtlikzEzD46QUyfA+6CM8MXowhAl8MGbwEkRtaUNz4oWjhIv9cDH0mAMOGLMOwIYFwH7Ic7kOC4O62AsPdVmK42yqMcAvGMEuOrgDDBPW6Arif",
            "a5CQCzD8TKOEXAAhXiNfiFc40Yw5R77D4sP3zcV3u4hpEe5jQfs9eKXfESVQsBbgrpUsCbMCCFThP+jJ+QHjw86LrJgZs2OGIsshy0W2zJhZM3Nm",
            "Twd0QSeSm8XCFZ3RneKRTunWaQHm+u6wTPdOgtuQxXAb4ouhxG0JhrotxTA3P8GY0auRvvsqdjd9iJzyNzBhQiyGDw3CiGFkBUYOW4mRw1bBwz0Y",
            "Hu6r4eEeglHuoRjWUyXkD7soi1c4Xw/38xr5cgGGn23UFWDE6Sa1ACNPNkvI8j1OtGDM8UPm8o2CD0r4yij/32ER5BL45NzVFcAr4y68tPI1BVCL",
            "oCvAD5hh0aPIJ9PS/yqyYmZSdsEiS2bKbJkxs2bmzJ4O6IJOFD90JZwN8RUO6ZJO6dZpAeYvzbDMnJ0M92FL4T7MD8OH+WO4OwnACPdlGOEeiJk+",
            "KeKtyO6mj5Cacxoew1di1PBVGDUiGKNGrMazghCMHhmK0SPDMHrkGjw7K94q/2K9rgDu5xskZPlCvMKZRow40yTJP21fPpl47JpUAI14X4WDfUR+",
            "na4Ih+9jzl7zAigY5c/MVvjBVL4gR0IpwfOT0kRmUnahIktmOkoQLLJm5syeDuiCTuiGjuhKOBvmLxzSJZ3SrdMCLPTPsvjMTcXIEQEYOWIZPEYE",
            "wmPEcniMXI5RI4MwauQKrAgrFQcmqyMrMdpjNUZ7hGCMRyjGjArDc6PWCMaOCsfYZyMw9tm1GBWXjmGX6iX5cgHcBQ26Agw/50T+qWa1AB49LRJy",
            "AWYe+QS+h+7D95Ad8QdcxKQIYp+H7mN+7Q/wTr8D7wxy16YAXlkS1gL8oMeOfC0T/FtFZiK7UeFqnsyWGTNrZs7sFQ90Qjd0RFfC2YhA4ZAu6ZRu",
            "nRZg8TKLZfb8LXh2VJBg9KgVGD1qpWDMs6sw5tlgbEw/hj3NH6Oo/ibmL8rE2NFhGDt6DZ4fHY7nR0fghTFkLV4YEwnPMVHwHLMOHgWFugK4X5Tl",
            "awog5GsKIOTLBRh5ulmSLxfA46RV/qgTrRh1vBVzD39nLl8rt+se4o58g5RjtxDYfkXAn/k7PmdaBE0JFrXdkwtw14pJASR+MC2Agm0B7gkmr70i",
            "MmN2zFDKMkJky4yZNTNn9nRAF3RCN3Sk+KI7xSOd0q3TAixZnmuZu3A7nhu9Cs+NWYWxY4IxdsxqwfNjQjBxQjSySl4RB+V/P2/qlER4PhcBz7Fr",
            "4Tk2Ei8KojBu7DqMez4a456PwfjnYzGypkQtgPvFBgm5AMMp/3yjWoARlH+2SS2AkK8pgCq/R5YvF0Cc/Qb5EYf/gtIzN3Dm8kl8dL0V379Rie9f",
            "J1WIaVkv4M/id29Uim24LV/D19qW4L5pAbxtCvCDRLaEUb4gh9xTxQty72HahpsiM2YnMhy7TmTKbD0Fa0XmzJ4O6IJO6IaOFF90R4d0Sad067QA",
            "fkH5lvmL0/DC2NV4YWwIXhgbCs/nw2TWwGf2ZhRWvyOWne2FFzHuhUiMeyEK419YJ5jgGY0JnjGY4BmLiZ7rMdEzDi+9GA/3kzVwv6SRLxdg+AVZ",
            "vlyAEedk+XIBRp5pVgvgociXCzCqxyr/2eNtagFWHPo/KDvzJm683I4/v16O71+T+O5VUoFvr1fgs6sl8NjtJ+DP/B2f4zbK9nwt98F9cZ9KAXzS",
            "78LHpAACE/lqCXQFuCfka6F8Qea/i8yYHTNkllKm0WrOzJzZ0wFd0And0JHii+4kh6tBp3TrtAABKwstC5dk4EXPMIzzXINxnuGC8Z4RGP/iWiwJ",
            "yENR3U0UN3yI9Zs6MfHFaEwcR2Lw0rhYvDRuPSaNi8Ok8fGYND4BkwWJkvxLDRJyAYT8C41qAYT8c01qAYR8uQAeogAtagFU+Sck+eOOnsWKw/8H",
            "dWev4fb1Cvz51b34/vpefP9KCb57uQTfkmul+BO5Woqq7i14smChgD/zd3yO23Bbvoav5T64L+6T++Yx5uyUCqCgL8APArMCeFnIPVP5glwJloCZ",
            "MbtJgniRKbNlxsxaZP5itHBAF3RCN3REV4o3OqRLOqVbpwUIDN5lWeyXhQnjIjBh3FpMHE8iMXF8FF4avw5hUdUoqvtAELauBpMmxGLyhPWYPCEO",
            "kyfGY8rEBMHUiYmYOnEDpk5MwrSXNlrlywUYflGWLzOCBTjfpBZg5NlmtQBC/ukWtQCjTraqBXj2RJsoQMLhs/j65RL85ZVd+PPLu/D9tSJ8d7UI",
            "314pxp/I5WJ8c2m34I8Xd2NR2So8kTNfwJ/5O+V5bsvX8LXcB/fFfXLfPEbyvq91BfBRC/CDWgCBiXwFe/IVmBmzkzJMVHNlxiLrCetF9nSg+oiq",
            "Fo7oSnK2VjikSzqlW6cFCAoptiwJsGDSxCiZdZg8MRqTX4oRRG9oxa6amyisfh8By3dh6qR4TJ2UgGmTEmU2YPqkJEyfvBHTJydjxuRNmDE5Be6X",
            "rQUQ8i82SlD+BVm+XAAhX1cAWf4pWb5cAMqfdOQIsur/iKPNn+MvV/Pw5yv5+P5yPr67VIBvLxXgTxcL8c2FQvzx/E7BH87txOsnsvF41lwd/B2f",
            "U7bja/ha7oP74j65bx6jpuELJO1+gIXZP6gF8KF8kwKoJdDI98qxYiZ/Zu59kRmzY4Yiy0lJIlslZ2bO7OmALuiEbhRPdEZ3ikc6pVunBVgZtsfi",
            "F5iLKZNiMHUyiZVZj2mT47ApoweFVe8jr+JtLFmai+lTNmCGIAkzpmzEzKnJmDl1E7wEKfCamgrvqZvVAgwXNKoFEPIvNKkFGMkCnLMWwONMi1qA",
            "Uac08nvaMO/QWeyv/hvqK++jo/Z7/PlSNr6/mI3vLljw7fkc/OlcDr45m4s/ns3FH87k4evTebh9Kh9p1evw+/TZOvg7PsdtuC1fw9dyH9wX98l9",
            "8xjFVX9B1r5epJX1wj/3nloAgUG+xD142ymAQCNekHdfZMbspAw3iUyZLTOWst4gsqcDuqATuqEjurJ6ixEu6ZRunRYgeE2JJSAoH9Onrsf0qXGC",
            "GVPjMWNqAmZMS8DWnPMoqHwPlpI3sGB+OrymbYTX9GR4T98kkwKf6anwmb4ZPjO2YNaMrQKPIzVW+XIBRlyU5csFGHleli8XQMiXCzDqdKtagGd7",
            "WrH8wMtoqLov5JO6/ffx/bl0fHcuHd+ezcCfzmTgm9OZ+OOpLPzhZBa+7snG7RMW3DySgReyF+H322fp4O/4HLfhtnwNX8t9cF/cJ/fNY2SW9SKL",
            "7OtFVnkvVhXcU+UrGOUrmMn3yr0vUArglfadmhszFFlOTxXZKjkzc2ZPB3RBJ3RDR8LV1HjVH13SKd06LcDqiDJL4MpCzJyeAC8yIxFeMzYIfLyS",
            "sT3/MvIr3kFG0XVxcJ+ZKZglSMWsmZsxe+YWzPYiWzHHaxvmeG3HHK8deK5xP4ZfblQLIORfbDIUoFktgIeDAiw/SPkPdAWo339fSHvrSDKCdgVg",
            "Qf5SPLbFe0DgvrhP7vv2ySybAkgluK8rgI8i31AAb10B7qvyVXj2p3wqMpOy2yayFJnO3CIylrJOEdnTAV3QCd3QkeJLuJueIFzSKd06LUBo5D5L",
            "UPAu+HhReBJ8vDZiliAZC+bvQFrhVeTue1v876IFGZjjvRlzvLdgjvdWzPUh2zDXZzvm+eyQScN8n3SMLywxFKDJygVZvq4ALRJnZPlyAZYcuoTG",
            "6gemBfjgUDn+dCIVFzviMC1zAX6XMnNA4L64T+77RneFSQEeIrviIZbna0qQfU+gky8XwDvnvsBMPpkVc01kxuyUHJmplO1WkbWU+WbhQOuEjuiK",
            "znwEScIlndKt0wKsiaqwrAwpxmyfZMwRbMIcnxTMmZWCxYt4sGvIKb2B7XmXsXBeGubN2op5s7dh/uztmD97h2DB7DQsmJ2OBbMzsHBOpmDapmK1",
            "ACMuNUnIBRjJAlxoVkvgca5FLcAoTQFmHutBVe0dTQEeoEFTgOttB/HN0ST88chGfHhwAwJzfPGvG6c/EtwH98V9ct9nWrsl+SYFSC9/iCW591T5",
            "AjvyvXMljPLJ3NBDam7MUMoyTc2XWTNzZk8HdEEndENHdCWcCXfJwiWd0q3TAkREV1qCw/Zg3uwUzJuTinlzNmO+YAuW+GZhR8FVWPa+hW05l7Bg",
            "7nYsnLsDC+emyaRj0dwMLJqbiUXzMrF4XhYWz8vG4nkWzA/KFwUYcVlfgJEXZflyATxsCtAqcboVuxr/jMaaB6IAjSYFOFH/Fr45FI8/dCfg64OJ",
            "uH1wA7YVLcdvE6f2C76W++C+uE/uu6HmhlW+XIBsuQBkc1mvTQHUEijyNQXwNinAoqWlIjMpuyyRpch0bobI2Jr3DuGALuiEbuiIruhsniBVuKRT",
            "unVagLWx1ZaQNSVYMG+LYOE8tmybwG+pBTvyriJ795vYarmIxfPTsHh+OhbPz8Di+ZnwJQuy4LsgG0sWWGRysHRBLpYuyMPoY3UYcbnJUIBmQwFa",
            "pAKca8EoTQGiut5BU00vmpQCKKtA5QO1AHUV9/HHAzH4w4FYfN0Vi9ud63GrIw4H96/BkMTp+O36KS7Bbfkavpb74L64T+47s/SB/QLsl4gofqCT",
            "L7AjX8Drft4DeOU9gE/GX0RWzIzZKTkyU5Ht/EyRtZR5unBAF3RCN3Sk+KI7xSOd0q3TAkStr7GERZRh0YJtWLxgu8wO+C5MQ4BfLrblXEZm0evY",
            "mn0Rfr4WLFmYiSULs7B0UTaWLrII/BblwG9Rrkwe/Bflw39RAabll0sFkEsw8pJcALkEHheMBWgVTOo5gqbaXrsFaJALQG40l+IPHZG43R6Fr9rW",
            "4VZrNL5sicG1mrV4Jm4qfhM9ySHchtvyNXwt98F9cZ8vN5Uiq0xfgGwWoEJfAEvlj1iYe1+Wf1/IV7ApgCxfYUHsFZEVM2N21hxz1HyZNTNn9nRA",
            "F3RCN3REV3Sm+KNLOqVbpwWIjq+zhEeWY8miNInF6VgqyEBgQJ44WMbO17A1+xKWBxSKAfgLcuDvm4sAQR4CfPMR4FuAZWRJIZYt2YklIcVqAYT8",
            "S81qAYT8Cy1SAc63YJSmADkt36CZBZBLoBRAdxmQC3C85jV83RqG2y1r8FVzOG41R+DLprW4VhWGX0dOdAluy9fwtdwH98V9NlS+bnP91y7/Qv7+",
            "H0UBksseSvINBfDJlZAK8EAnn/gvrxRZicx8C0SGUpZ5Ilt/QY7InNnTAV1ITi4KR3RFZ3SneKRTunVagJiEBkvEuv3wW5IBvyWZ8BdkCQL8LNic",
            "cR7pBa9ia/ZlrFhehGVLc7FsaZ4gcGk+ApcWyBRiud9OmV1Y7leEIL9iTKirwUgW4HKzVAC5BB4XWwwFaBV49fSgua5XVwC1BFW2l4H6ivv4tDER",
            "t5tW46vGENxqCMWX9WHYm78Uvwof7xLclq/ha7kP7uvDxkRklZqc/eW2Z7+g6kcsyX9gKt8n94HAKH9e6sciI2YlZSblxyytueareTN7OqALOqEb",
            "OlJ80Z2fIAN0SrdOC7B+Q6MlMroKAX5ZWOaXLWPBMr8cBPrlYNP209iRdx3bLFcQvHIPlvvnY7l/gSDIvxBB/jsRFEB2YUVAEVYEFAtWBuzGyoA9",
            "WJy4z6YAHtoCXGjBKBbgvFSA1M7P1AI0GwuglKBSLoG8CpyqOo/b9UH4qm4FbtWtxJe1q7B040z8S+iLLsFt+Rq+lvvgvlr3n3fh7NcXIK7kIWbZ",
            "FECS75MnoRYg/wEC1nSJjJiVkhszZJYiU2brX6jmzezpgC7ohG7oaJnAovqjSzqlW6cFiNvYbFkXW4PlATkyuYKgZXmCpM0nsD33FWyzXMWasAqs",
            "WFaIFct2YuWyXRKBRVgZWIxVgt1YFbhHEBy4F8GBJYIplbVSAeQSeFySC3BRKUCrwPNMF1rqH6Kl7qFtCaptV4EGzSpws2YjvqoJwK3qZfiyOhBP",
            "hY3DvwR7qvD/Z6fNFZg9x9fwtdzH29Ubza/95fblk5zqHzEv1758tQT5D7Ao5X01H2al5CZlWCwyFdnKOTNzZk8HdEEndKN4UrwpHumUbp0WICG5",
            "1RITV4sVgXlYEZiPlctJgUwh4hK7sM1yDVuzr2Ht2lqsWl6EYBJULLMbq4P2yOzF6qASQUhQKUKCygRBkRUYfVZaBYT8Sy1qAUaxABekAgQdfUUt",
            "gCiBYRUwLYG8ChzefwNfVfniVuUSnCpagP+14nkV7+iXcGW3Lz4rDxDwZ/5Ouw1fw9dyH5X73rYvv0KWL1/7lQLkiAL8HcFFvZiliDcrQP4DzMr5",
            "G1aFNKr5MCslNylDKU9mq+a8vEhkTwd0QSd0Q0dWX/nCIV3SKd06LcCGlDbL+oR6rAoqQPCKQpmdMrsQG9eGLVlXBbFx7QhZuVtmj8xehK4skSlF",
            "6MoyhAn2IWxluUwF5uVLq4DHZbkAcglGXbQWIL3jNlpZAHUVsFOCKvNLwbWKCtyqWIDUlKn4/wKfw5Mrnkf21hn4fN9ifF5mYN9i8Ry34bZ8DV97",
            "srzCoXyzsz9HPvtZgA37fhQFmGVHvk9+LwISropMrPnsE5mFCkrVPJmtNWcpdzqw+mgTjqy+JH90Sad067QASakdlrjERoSs2iVTJFOM0FXFiIqq",
            "w+b0y9iccQUJSd0IC94rU4Kw4FKsEZTJ7MOa4HKECypk9iM8uBIRwZWYXt0Aj8sthgK0SgW40Iq6ph90BZBWAbkEulXAtgQN+6Ui3Ny3DuNDX4B3",
            "uCeu7fTBF6VzJUrm4XMZ/qz8nttwW77mRtk6vfx9duTbOftJZtXf1QLM0i39vUL+ks0fiizCBfs1OZWL7KQMlTxLRcZS1lLudEAXdEI3dBQiULxJ",
            "HumUbp0WIHlLlyUhqRlhq4tldgvWrN4jiIyoxKbtF5CadhlJqScRHlIqU4aIkH0y5TIVWBuyX6ZSpgqRIdWCNZE1GHeoSS3BqEtyAS62YtLZI2ht",
            "+BGtDQ9NStDrcgma9/8VGSneuLV3Jr7c6yX4Yo+3Kcrz3DZtkzfyy/7d9sx3cekX1EgsKugV8hUU+fMzvkfEmiY1D2ZjzUnKjRla85TyZdZK7nRA",
            "F3RCN4onxZvikU7p1mkBNm09YNmQ3ILw0D0ID90riBCUICKsBJHh5di4+TQ2bb+E5C1nERVRhbVh5YLIsAqZ/TKViBJUISqsWqYG69aQWqxbU4eI",
            "qHqMP9QsSiAKcEkqwPyT59AmCvCjKIArK4H2ctCoKcGBig/x2Z55uLV7Gr4UTLfDNLHNJ3vmoazsI81Zb7jmuyJfLkBuzd+xbJdSgF6J/F4syPwe",
            "kREtIgMpixqRjTWnKpFdpEDJU8pXyZvZ0wFd0And0JFwJbuT2AM6pVunBUjd3m1J2tSGtfzocE0pIkl4mcw+QeLGo0jeegHJW84jNroJUeH7sU5Q",
            "KVMliA6vloioQXRErUwdYgT1Mg2IjG7E+MP6AkQffhdtjT/alkAuQEttH0pQ+QAHKz7E53vm4taeqRK7Dci//3TPXCE/uw/ycxzIz639OyJLftTJ",
            "X5j5Z6yLbBNzt+ZQJ7Kx5lSj5qfkac13v8ic2dMBXdCJ4kf1taZUOKRLOqVbpwXYvOOQJTm1A1ER+7COrCXlMhWIXluBuPgObNx8XhAf34WYtVUy",
            "1TI1gtjIWpk6mXrERjZgvaBRpkmwLrYZkzvlAlxqRfQRawH6U4KmKn0RSMf+r3GzJBRf7Zliytt7Q1G87w+ydP2SbxVvR36Vufzc2n9YC5DfC9/0",
            "bxCzrkOdtzWHBpGNlJGSl5Sfkqc1XylvZq94oBO6WSdQfEkO6ZJO6dZpAbamH7GkbOlCTGQFYqLIfpXYqEpBXGwTNqScxYaUc0jceBzro2pkaiXW",
            "1Qni1tXLNMg0CuLXNck0y7QgPqpVsLBMKkDMkXfRzgL0sQTN2hKoRbCWobXyr3itLBu3907WcaE0GwXl/79Vula82ZLvTH6NJF8UoPRHIX/F5nfV",
            "eYo5q/OX8lDyseYl5afkqeYr583s6YAu6ETxo3UmHEZWgE7p1mkBtmUctWzeegDroytlqmSqEacQU4fEjT1ITD6LxI2nEB/bhPjoOsTH1Ms0IEHQ",
            "KNMk0yxIjGmRaZVpQ2I0aReEprcjteE9UQCbEtQr6EugFqHGfhGsZehFT8UFfFrihw9L/NCw76L+7t5GvOGsd7bsa+Tn1v0D8UV/ReSG8+r8xFw5",
            "Z3X+Uh5KPta8lPwaRKZqvsw6tklkLznoEU4UP+sFijfJI53SrdMC7Mg6btmyvRvxsdUyNYKE2FoNdUhIPIyEpNMS8Z1IXN+AxPWNMk3YoNIs0yLT",
            "Kkha3ybTLhHbIdMpKFz7Ppo3P0RbpeMStNb1sQjKfUJFL5q3/RXlW/+KnFKNcJ10B+IN8nNN5BeW/x0VqT+KuSjzUuepzFvOQcnFmpOSm5RjokDJ",
            "t0FkruZPF3SicaR4UzzSKd06LUBa9gnLtrTDSIyrRWJcnWCDoF6mQZAY34H4xFOISzyFhISjSIpvQlJ8s8rG+BaZVpk2mXZBcnyHTKdEXJeGA9gZ",
            "+T6aQnrRGNIritC6V18CXRHqNEWoNRbBUIayXtRveYDasPuoXS1RHXYfJam9yNsrC1fQire35Gvly9f8omJJPMfOOXAunJNujsq85RyUXKw5KblJ",
            "OWqzZdbMnNnTAV0oXqye6lR/dEmndOu0ABk5Jy070o8gKaEeSQkNgo2CRpkmmRbEJRzH+viTiIvvwcaEdiQntiA5sRWbBG0y7TIdGjqRIuiSOYCU",
            "BHJQphsF695BU+hDQaNchKaoh2je/hAtux6irca11YA0FfWiYUsv6mMeoG61wn0D0u8rox+gdHMvdhY+tD3j7YjP3/93FBf8iH1bf0RdlGa88vg5",
            "F87JOr8D0pzV+XeKTPQZKbkpObaKbJkxs2bmIvuE48KF1YviqUH1R5d0SrdOC5CZe8qSlnkMyRsakbyhCZsEzRpasCmpBSlJLUhIOITYuB5BIieY",
            "1IaUpHakCjpkOjV0yRzAZsFBKxu6ZQ4JsuOuqAGqRQjtVcMVhPeiKaEXjQm9aE5/iCZBLxqTetEQ34uGyAeoXy1R10eU19VE9qIyrhcVG3pRsuMh",
            "SmUq4x+iKv4h6sMNYwrttRk356LMS52ndu5JB0Qm1ny0mSk5totsmTGzVnKnA7qgE+FG56pJOKRLOqVbpwXIzj9jycg6gZSNLUhVadXQhtTkNmxO",
            "bkNyUhdiYo8jOvYE1q8/htSNndic3Iktgi4NB2QOaujGVsEhiY3ksMwR7EjqQbMhSKkEMprQG0yoV3lgy2o7mG0r78fsGHrx0riM4+UcOBfOyTq/",
            "Q9Z5J3eLLPTZKHlpM5SyZcbMmpkzezqgCzoRbnSuJH90Sad067QAloKzlkxLDzZvasMWlXYrKR3YKrNlUyfi1h/Buuhjgo0burE15QC2qRyU6dZw",
            "SOawYLvgCLZvIkc1HENd+H+YlkBXhFDHRbAthFk5bJ9ztC/t2W5PvCKfc+Bc9HM7Is1ZzkBCyUWblZKflCezZcZK3syeDlQfwonGleyPLumUbp0W",
            "ILfwvCU79xS2pXZo6JTYTLqwXeUAkpO6ERV1VBAbcwTbUruxY7PCIQ2HZY5oOIo0hdRjGo4LSmO+QHPYjyJI50WQyxDqvAz9wSq8V3dMe+IFYT+K",
            "OSjz0c1RnvcOgTYTJSdtdlKezJYZK3kzezpQfGwTdFp9aRzSKd06LUDerguWnLwz2LGlS+aAla0HkLb1oIZu7NjSjZjow1i79ggi1x7BpqTDSN+q",
            "cETDUQ3HNBxHBtlCTmjowc6kN6UCKDgogm0ZNIUI7YfwUHPhjQ6OrxWvwDlwLvq5SXNOF2iz0GakzU7Kk9kyY2bNzJk9HWid0JHOmeyRTunWaQEK",
            "ii5ZcgvOIn3bQZluie3kEDJ0HBZwYGvDDyMi/DBi1h0WE8jcrnBMw3ENJzT0IHNbD7IEJzWcQn3EHbRoS6Apg+tFsF8MR6L7JN4wPo6ZY+cc9HOS",
            "5irmrMtAm402MylHZspsmTGzZuZK/lon6YJuqzfZI53SrdMCFO6+bMkvPI/MHYdkDkukHUZW2hEDRwUcYHTUIYSHdSM87BA2bTiC7LTjMic09Bg4",
            "aWXHKQ2nYZEpS/hMhKnQbIp9Oa4Vom/ChfSwh6Zj0Y6VY1fmkS3QzFE7d5tctJlJOTJTZsuMmTUzV/I3eqEr1ZvskU7p1mkBdu25aincdQHZ6Udk",
            "jkpkHIUl45iB4ypbNh1FeOhBhIUcRGR4NzK2n0BORo/MSQ2nNJzWk35Gw1lB3o6LaAq/rwvWfhEkmlgIJ6XoE/L+HB3TOD6OmWNX5qGbm3Heuky0",
            "WUn5MUtmymyZMbPWZm/0QleqN9kjndKt0wIUlVyz7Cy+hJzMY8jJPG4l6zhys04Y6FHJyezB+nWHEBp8QJAQexi5maeQl0VOGzij4ayVTHLOwHmU",
            "b/gCLWv+bhOysyJYC6Hw0EWk7V3Zt9mYOFaOmWO3nc9Z/Zx1WRhzOiUyZJZKrsyYWWuzN3qhK527zGOgU7p1WoDdpa9YinZfQV72CeRl96jkW8hJ",
            "A6d0pG/rwZqQAwhZ2YWw4C5sSzmBAssZmbMGzmk4L5GtcEHHzswraI54gFaWQKGfZRgI7EknHCPHyjEb56HOT5mvLgNjPlJuzJBZMlNmy4yNudt6",
            "6dG5o0s6pVunBdhTdt1SvPcqCnJOoiDnlEphLjlt4IyOnblnsSnxKFav6ERwUAciQg8gJ4O/PydzXsMFW3IuGrikUrr1fRGuQosNP10hbGX/aHN8",
            "7dg4Vu3YbeZlNnddNlJezI4ZMktmymyZsTF3Wy+ndO7okk7p1mkBSspfs+wpeRk7805jZ94ZlV355KyBczqK8s+jMOccoiO6sSqwXRAbeUhMqij/",
            "AoryLxq4pCePXDbhiqAm8Vtd0PbLYCjGGjtnrSPWmIu2J12BY1TGaz6XS7bztslFKgSzU3JkpsyWGRtzt/VyRueOLumUbp0WoLTidUtJ2XUUFZzT",
            "UVxIzhu4YOAidhdehCXjDEJXdmJlQBtWLWtHcsIx7C68JHPZhCsSBQpXTbiGvbnX0RjzN9PgXS9E/3F2XI6NY+RYzecgz0+Zr2kWUk7MjNkxQ2bJ",
            "TJltscCYu9HLORt/dEq3TgtQVvmmpXTfq9i984LKHrLrogmXbNi767JgW8pJMfggv1asWtaGHamnsHfXFZmrJlzD3p1GXrahJP81tKztRduafzgV",
            "0p9y9GefHAvHxLGZjdlmXpyraQZSPsyKmTE7ZsgslVzNMjd1o/FH6JRunRagvOoty76K17G36JJKieAySoqNXLGhtPiqYG/RFSStP4qgpS1YvqQF",
            "qwPbYUk/h9LiazIvm/AKSovMuK6jIuc9tLIE4f/Q0drPUvSNf9ged22vGJNxnKZz4RxN5y7lwoyYFTNjdsyQWSq5mmVu44WuNP4IndKt0wJUVN+w",
            "lO9/A6W7r6iUCa6ibI+Razbs2/OyClsdHd6NQN8mBC5uQsjyduRnX8S+Pa/IXLdlN3nVDq+pVBS8g+bYOzYybOSYYiKWvzPZ1tn+OQaORTs2++O/",
            "bj5nOQ9mw4yYFTNjdsxQm6lZ5jZe6Erjj9Ap3TotQGXtO/77q29g395rKuWClyVKtLxiQ4XgusqendewdnUXAhY2CkKD2lFouYyKkldlXtOzV+F1",
            "J7yB/cU30LTh351K+qngsTkGjsX5eOV5Gecr58BMmI2SEzNjdtosK0zyltA4UTxp/BE6pVunBaiqe9e7qu49VJS+Itivct1KmcKrNlQKXtOxK+8K",
            "Qpe3w39+gyAksA07c66gsux1mTeslBp50yn1aV+jLfIh2n8G6eIYkQ/FMV0Zm818tHOV588smImSD7NiZsYcK03ylpB9aB3J3hSPdEq3g1x51DS8",
            "j6qK11G571VUCV6zpZy8bkp1+Rs2FOVdRciyNvjNq4PfvHoE+7eiIPsyqsvf1PAWqvfZ44ZDaopvonnj/xaC7NEXyfbgMXgsZ+OxOw/OUTNnZsAs",
            "mAmzYUbMyixDe3kLF2aO9r0qOax4HXQ6yNVHbePNmzXVN1DNFwreMGf/m6bUCt6yoTj/mpjgkjm1gqDFTcjceh61+29YqXjbBd6xS33h52hJ/t9o",
            "j/i/Awr3yX07OrZLY9fMlXNnBkoezIYZmWVXaydrgT0/Fa9LDqtvgE5dLkBd04fNdfXvobbyTdQJ3rLDDdRVmVNf9bYpe3e+gvAVHfCdVSMImF+P",
            "lPgeEU591Tuor1R4tw+8p6Nu/3toKPkYzVl/Qlv8vX5L52u5D+6L+zQep29jlOdVJRWFc+bclRyYCbOxl5u9nIUDu37elBzWvwc6dbkADS0f+Tc0",
            "f4SG6htoqH7bAe9YqbGlseZdU3htXBd6EEtm14rJL51Th5iwbnEz1Vj9noH3+0wDqbqp0lj2CZoLb6Ml/c9oS7ojaI/6ER0R/1fAn5Xfcxtuy9do",
            "99HQj3FI6OfDOXKunDPnzgyYBTOxl5dZtrrsHTq6AeGy5SP/QX15NLZ+cqex4X001b7rgPdsqbPSXPe+Xeoq38GmuBPwn1ePJbNqRRC8FuZnXhHB",
            "NdfeNPCBSzRpqRkgNPtsdhn9+Dknzo1z5Fw5Z86dGTALR1lpMzXN3IEjOqTLQX19NLd92tzc8hFa6t93wE3HNNxEa8MHdmEwlh2XsMK3WQpldi0C",
            "5jdgw7pjqCp7G631H9rhI7u0GKl7RAz7a3WI+Xg5F86Jc1PmyTlz7szAUUbM0GnODhzRIV32uQAtHZ97t3R8jtamD9HW+IEdPnSBj9BOmuxTvudN",
            "RIUcFMuiFFAdVvm1ImvrRXEGtjd+7IRPBG2OaOgjDvbVruJ4XBw758C5cE6cG+fIuXLOjjJhZm0CVzI290N3dEiXg/rzaOv84lpb+2foaP7IDh+7",
            "yCfodEJL3YdISzmPILEa1GHp7Dr4za1H+IouFGRdE2djZ/OnDumw4TNzmuxgb3vDfp2Ng2PlmDl2zmGpkF8n5sY5cq7O8ugQuJqvuR+6o8NB/X20",
            "d93ybj9wC51tn6Kr9RMTPnWRz1QOOKFi7w2sjzgilkueLcR/XgPWrjyAgqyX0drwMQ60fm5D18+M2Rg4No6RY+WYlfFzLpwT5+Zs/l06XM3X1g2d",
            "0R0dDnqUR8fBr651dt3CwfbPDHzeR75Q6XYCA96d/xoiRJD1miLUI2x5JzI2X0TNvvfQ3f6l4OB/EsrxORaOiWMzjpdz4Fw4J2fzPqijr/nq/dAZ",
            "3Q161Edn9223zu7bdw52fYnujs/R3fFFH/lScKgfdDZ/hsLsVxCxokt3RvnNqccK3xbERRwVzzdUfYBDHbd+VnhMHptj4Fg4Ju2KxTHzec6hP3Pv",
            "Vulr3p+DruiM7gYNxKOz+3Zy18HbONj5xc9eAqUIu3KuIybsMAIXNqlBizLMrceKJS1YF3IImVsuYV/xDTTXfjzgwrlP7pvH4LF4THF914yFY+MY",
            "Odb+in9k+Z1fgK7obNBAPjq7bx/vOviVeqC+D+7Ri3Cg7Qvs3/s2UhNOIySgXbcqaK+3q5a2IjL4oNgue9tllOx8E5Ul76Kp5iO01H6M1vpP0NXy",
            "uSqXP/N3fI7bcFu+hq/lPrgv7lN7X6I92zkWbsexcYw/v3irEzqiq0ED/ejsvv2rzu7bNw8cuCUf7D+nBAp8q7an4HUkrz+J0GUdWLag0UaOKmlu",
            "vXg+aHGzeEtGYaGBHeKaTfgzf8fnuA239Tec3Vr4PI/JY3MMHMujzufR5X8OuqEjuhr0UzyU+4GBKsFAFIG0N34qzj7L9iuIX3tUyFm+qEl3Q9Zf",
            "uA/ui/vkvnkMHovHHIixdw+s/IG77jsogae1BI9yOfhiQEtgLERtxfso2SUt49s2nsX68CNiKecZz7M92L8NwX4y/m3id3yO23BbvkZcPna9KfY1",
            "UMIH7qy3Zq+R7zno53jIK8FNXm+sN4b/fEWw5RYOtn2B1vqP0VKnh787KK7ft37ycQyMeOWG7ytl2Xcb9HM+5HuC4+LdgfoW8dFL8PMU4T+H7oGU",
            "3/Wlcrd//Ce75rv6FpHLT9eBrx7hbeJ/7yIMjHjN27wDXylLfvKgf4aHfEm41tl9W1yPpCJ88T++CAMn/guRqXyth5y126B/tkdn921vaxG+ki8N",
            "/7PKMJDShfiuL0WWGvHeg/7ZH3IRmsWlQVOGg51fDlgRuv9ppX/5iGf6l6r0Lkn6HTnLf37xdsrgL0/gptTir8XNC+9erdzWceC/KV026DNgNvKZ",
            "flPOzH/Qf7eHtDp87d/Z/bVFS9f/MDpt8f8ve5b/8vjl8cvjl8cvj18evzz+yz3+H9nCcxQ+roPGAAAAAElFTkSuQmCC"
            };
        }

        static array<System::String^>^ MovingParts()
        {
            return gcnew array<System::String^> {
            "iVBORw0KGgoAAAANSUhEUgAAAIAAAACACAYAAADDPmHLAAAGwUlEQVR42u2da0xTdxjG/WriB8UbVlSCw8VLlF3YzDbiZRNd3AJzZuPT4MM+SNQt",
            "YzPMOFdMHVFW5VIQKR7LRREmQsGzdaBC0K4aHXNzeGEYQTSu9QbsAgU/vMuLp+TYllqd1nLO80ue0LT/Jv/zvM//cg4np6NGAQAAAAAAAAAAAACg",
            "dAasiVEsOKHe4ndJQghUWnyShBCouPgIgcoC0O6l+C61wyHMAAB7AICzAIDrAEDhaB2UyYITCABAAAACAFQXgMMsOKHe0U+SMAuoMACNsgA0whH1",
            "BSBeFoB4OAIAAAAAAMCjIoh2jSDaZ7oER564vzNl0gRTx+YJon2TINr1xqpWY355cwW/FkS7ThDtsYJoH43yPba3oyUP2Ut9Y/PtiurjN42Sv+z5",
            "vGfdwYTCmg5DbnG9LWt3Wc/OvCJyKbuwqq3g4O8lgmhPCarEjqwZNcVy6lbJdUd3W2/vX+RSd09Pz4X2u7YDRxwGrsGz6mAsFz9PqHQIpYfItL+K",
            "dgkHSB4CVt6+4xYpBJgJHm3kp/x88Y6lr+9v6uv7Z1DyELBud/U4pBDEBrqDITwN5RRWdhaVVVOtpYG+r2+iskqRDAX7PELAS0PAOzmyAxDLUz0X",
            "3+n8l/r7+6i/v9drCOy3uzulJSEkkB2M47U+O7+E9n93mI402qjJeoYqa+oob0+ZRwByhNoWXsdQWr/91XXc6G7hAHDhBwacgyFwOj0DwOK9Adck",
            "kB1MNhTV2zJ3FZNQWkmHauvJLB6lkvIayt5d6hEAlpRS7AX8W/v194vrmgF6B/9yILwFgPcDXJOABiDLeLCTC5uVX0z5e8upwFRBOQXeiy8LAE4P",
            "/Tvd08sLfL/w3os/uAzcGlwGAhuAnQVVLduzCslfIQCPFoC7d2+Sv/qj42ZLoAOQkLX3qEWXkUv+KD1zr0MKAM4E/DsD0F++ctVx7VoH+aPjzdct",
            "AT0d5AsQxuorBu03Wc7Nuh30MG2rPn0n+1RPsdZBY1Bi37BH7FXVb3/eaW09Tw/TxUsXnPt+vGEI+EUhnnL0e46aUzenky9ptxnbck52n9x69d4p",
            "6R68JOl2rCSUe6joQ56wR+wVe/bT6XNtZ8+eIV8Smy6bAzr9u10L0GUU1Js/36hzfpaaRu7SZhQ1S1N/tNZBUVoHmbQOuie7E2cxik+LZX7ckzyK",
            "Ys/Yu/qmX5qt1iZy1wnrCaf52CWzdJk45Jl0XlqvkrmjW3OqLV9vL7axtuwobzAcOGeUOhctO9hw2cESZoGh0S/3JFzmL4dAt++HdmN1XXNDTd1p",
            "G6uq7leLNLCSg2JfJe1cE6QOsZIE0R7jrXNaB6W5bsTUOmgsAkBjZTeopg0zyGIkT13+JuCMCgAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
            "AAAAAAAAAAAAAAAAAAAATxQ8JMrDD58PiVLaweIxcZ6eDPuYOKUdKB4U6d0Xrw+KHJEHM2BNjBqwJma6HWCo1kE6aZrDo2KHnwWGHhUrecWehbr5",
            "m8keB3PxuwasiTRgTTTJiu86oCQ8LNqvMIyRvHINmFDJX5PkbVfQhcCt+OQWghXuSQZ+BYEHzwq34lPQhWCY4j8QAvC//DUN421whEBal8hHJ8NR",
            "xsf2NtzH4CL3/VawpbQraDcsI29j3RX0s6tbCFD8pxsCU7B21ITiP/UQmIK9o1jz4S0AAAAAAAAAAABA8KB1ULzsTpx4OKK+ADTKAtAIR9QXgExZ",
            "ADLhiDpDwLdcHYYT6p4FMPrVhvSL3NEZ5/uqWNLPtI+GM+oofJwg2vVbchuM63NrW1n8mt+TPkMQFFz8lA3plSXzX1rUGaqZThMnTx3SnAWvd25I",
            "P1jCbRACZQYgJekTvXn+C684Fy15i2IWLaXI5+c+EALNtAhn4vpvzdwWjimr+NE7S88ZIiLnOpevWElr131Ka5LX0ZI3Y0kTFu4RAm7L34FzChr9",
            "y+I+toVHzKJ341bRlxu/oi82pNLyt9+hsOkRDwSAxW0xCygrAHpe43ndf3XhG7Tq/Q8o/r3V9OLLC2nylGkeAeC2/B04p6AAaMIinFzcKVNn0HOz",
            "5tDMyNnkvhEcWgbCIpwIgMICMHvBa50TJmnIH3FbBEBhe4CYZR82j584hfwRt8UeQFkBiEkzHDNO1sxwhkwIJV/iNtyWvwPnlBOAwYtAq5M2WcaN",
            "n0S+xG1wMUiZIdAIol330drt5qnTI3vGhUwkufg9/ozbcFs4pswQhAiiPZk3eGtSd1csXZloY/Fr6X8B/FkInFLHbBAriPYESbEY9QAAAAAAAAB1",
            "8B9RGZ2YTKcTTQAAAABJRU5ErkJggg=="
            };
        }
    };

    // The emblem itself: the still layer, and over it the moving one turned by the angle of the moment. Start() sets
    // it turning: one and a half turns, clockwise, slowing to rest (an ease-out: fast at first, still at the end).
    public ref class EmblemView : public System::Windows::Forms::Control
    {
    public:
        EmblemView(int side)
        {
            SetStyle(System::Windows::Forms::ControlStyles::AllPaintingInWmPaint | System::Windows::Forms::ControlStyles::UserPaint |
                     System::Windows::Forms::ControlStyles::OptimizedDoubleBuffer | System::Windows::Forms::ControlStyles::ResizeRedraw |
                     System::Windows::Forms::ControlStyles::SupportsTransparentBackColor, true);
            BackColor = System::Drawing::Color::Transparent;
            Size = System::Drawing::Size(side, side);
            TabStop = false;
            still = EmblemArt::Still();
            moving = EmblemArt::Moving();
            angle = 0.0f;
            clock = gcnew System::Diagnostics::Stopwatch();
            timer = gcnew System::Windows::Forms::Timer();
            timer->Interval = 15;
            timer->Tick += gcnew System::EventHandler(this, &EmblemView::Tick);
        }

        void Start()
        {
            if (!System::Windows::Forms::SystemInformation::UIEffectsEnabled) return;
            angle = static_cast<float>(-Turn);
            clock->Restart();
            timer->Start();
            Invalidate();
        }

    protected:
        ~EmblemView()
        {
            timer->Stop();
            delete timer;
            delete still;
            delete moving;
        }

        virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override
        {
            System::Drawing::Graphics^ g = e->Graphics;
            g->InterpolationMode = System::Drawing::Drawing2D::InterpolationMode::HighQualityBicubic;
            g->PixelOffsetMode = System::Drawing::Drawing2D::PixelOffsetMode::HighQuality;
            g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
            System::Drawing::Rectangle all = ClientRectangle;
            g->DrawImage(still, all);
            float half = all.Width / 2.0f;
            g->TranslateTransform(half, all.Height / 2.0f);
            g->RotateTransform(angle);
            g->TranslateTransform(-half, -all.Height / 2.0f);
            g->DrawImage(moving, all);
            g->ResetTransform();
        }

    private:
        literal double Turn = 540.0;             // degrees, at the start
        literal double Seconds = 2.0;            // to rest
        System::Drawing::Image^ still;
        System::Drawing::Image^ moving;
        float angle;
        System::Diagnostics::Stopwatch^ clock;
        System::Windows::Forms::Timer^ timer;

        void Tick(System::Object^, System::EventArgs^)
        {
            double p = clock->Elapsed.TotalSeconds / Seconds;
            if (p >= 1.0) { angle = 0.0f; timer->Stop(); }
            else { double q = 1.0 - p; angle = static_cast<float>(-Turn * q * q * q); }
            Invalidate();
        }
    };
}
