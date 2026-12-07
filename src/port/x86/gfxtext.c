/* gfxtext.c: replaces src/gfx/GFXTEXT.ASM (GFXTEXT, 12B0..16E3 of its
   segment). Written by tools/asm2c.py from the assembly and the bytes it assembles to; do not
   edit by hand: change the tool, or its OVERRIDES, and run it again. Each instruction is the
   C below its source line; the comments before a routine are the .ASM file's. */
#include "x86/asmrt.h"

static int asm_jcc(uint8_t op)
{
    switch (op & 0x0F) {
    case 0x0: return OF; case 0x1: return !OF; case 0x2: return CF; case 0x3: return !CF;
    case 0x4: return ZF; case 0x5: return !ZF; case 0x6: return CF || ZF; case 0x7: return !CF && !ZF;
    case 0x8: return SF; case 0x9: return !SF; case 0xC: return SF != OF; case 0xD: return SF == OF;
    case 0xE: return ZF || SF != OF; case 0xF: return !ZF && SF == OF;
    default: port_halt("a patched jump on the parity flag");
    }
}

uint32_t asm_mod_GFXTEXT(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x12B0: goto L12B0;
    case 0x12B1: goto L12B1;
    case 0x12B2: goto L12B2;
    case 0x12B3: goto L12B3;
    case 0x12B4: goto L12B4;
    case 0x12B5: goto L12B5;
    case 0x12B8: goto L12B8;
    case 0x12BA: goto L12BA;
    case 0x12BD: goto L12BD;
    case 0x12C0: goto L12C0;
    case 0x12C2: goto L12C2;
    case 0x12C4: goto L12C4;
    case 0x12C7: goto L12C7;
    case 0x12C9: goto L12C9;
    case 0x12CB: goto L12CB;
    case 0x12CF: goto L12CF;
    case 0x12D0: goto L12D0;
    case 0x12D1: goto L12D1;
    case 0x12D2: goto L12D2;
    case 0x12D3: goto L12D3;
    case 0x12D4: goto L12D4;
    case 0x12D5: goto L12D5;
    case 0x12D6: goto L12D6;
    case 0x12D7: goto L12D7;
    case 0x12D8: goto L12D8;
    case 0x12D9: goto L12D9;
    case 0x12DA: goto L12DA;
    case 0x12DB: goto L12DB;
    case 0x12DE: goto L12DE;
    case 0x12E0: goto L12E0;
    case 0x12E3: goto L12E3;
    case 0x12E6: goto L12E6;
    case 0x12E8: goto L12E8;
    case 0x12EA: goto L12EA;
    case 0x12EC: goto L12EC;
    case 0x12EF: goto L12EF;
    case 0x12F1: goto L12F1;
    case 0x12F3: goto L12F3;
    case 0x12F4: goto L12F4;
    case 0x12F7: goto L12F7;
    case 0x12F9: goto L12F9;
    case 0x12FB: goto L12FB;
    case 0x12FD: goto L12FD;
    case 0x12FF: goto L12FF;
    case 0x1301: goto L1301;
    case 0x1303: goto L1303;
    case 0x1307: goto L1307;
    case 0x1309: goto L1309;
    case 0x130A: goto L130A;
    case 0x130B: goto L130B;
    case 0x130C: goto L130C;
    case 0x130D: goto L130D;
    case 0x130E: goto L130E;
    case 0x1310: goto L1310;
    case 0x1311: goto L1311;
    case 0x1312: goto L1312;
    case 0x1313: goto L1313;
    case 0x1314: goto L1314;
    case 0x1315: goto L1315;
    case 0x1316: goto L1316;
    case 0x1319: goto L1319;
    case 0x131B: goto L131B;
    case 0x131F: goto L131F;
    case 0x1321: goto L1321;
    case 0x1325: goto L1325;
    case 0x1326: goto L1326;
    case 0x1327: goto L1327;
    case 0x1328: goto L1328;
    case 0x1329: goto L1329;
    case 0x132A: goto L132A;
    case 0x132B: goto L132B;
    case 0x132C: goto L132C;
    case 0x132D: goto L132D;
    case 0x132E: goto L132E;
    case 0x132F: goto L132F;
    case 0x1330: goto L1330;
    case 0x1333: goto L1333;
    case 0x1335: goto L1335;
    case 0x1339: goto L1339;
    case 0x133C: goto L133C;
    case 0x133F: goto L133F;
    case 0x1342: goto L1342;
    case 0x1344: goto L1344;
    case 0x1346: goto L1346;
    case 0x134A: goto L134A;
    case 0x134C: goto L134C;
    case 0x134F: goto L134F;
    case 0x1350: goto L1350;
    case 0x1351: goto L1351;
    case 0x1352: goto L1352;
    case 0x1353: goto L1353;
    case 0x1354: goto L1354;
    case 0x1355: goto L1355;
    case 0x1356: goto L1356;
    case 0x1357: goto L1357;
    case 0x1358: goto L1358;
    case 0x1359: goto L1359;
    case 0x135A: goto L135A;
    case 0x135D: goto L135D;
    case 0x135F: goto L135F;
    case 0x1362: goto L1362;
    case 0x1363: goto L1363;
    case 0x1364: goto L1364;
    case 0x1365: goto L1365;
    case 0x1366: goto L1366;
    case 0x1367: goto L1367;
    case 0x1368: goto L1368;
    case 0x1369: goto L1369;
    case 0x136A: goto L136A;
    case 0x136B: goto L136B;
    case 0x136C: goto L136C;
    case 0x136D: goto L136D;
    case 0x1370: goto L1370;
    case 0x1372: goto L1372;
    case 0x1375: goto L1375;
    case 0x1376: goto L1376;
    case 0x1377: goto L1377;
    case 0x1378: goto L1378;
    case 0x1379: goto L1379;
    case 0x137A: goto L137A;
    case 0x137B: goto L137B;
    case 0x137C: goto L137C;
    case 0x137D: goto L137D;
    case 0x137E: goto L137E;
    case 0x137F: goto L137F;
    case 0x1380: goto L1380;
    case 0x1383: goto L1383;
    case 0x1385: goto L1385;
    case 0x1388: goto L1388;
    case 0x138B: goto L138B;
    case 0x138C: goto L138C;
    case 0x138F: goto L138F;
    case 0x1392: goto L1392;
    case 0x1395: goto L1395;
    case 0x1398: goto L1398;
    case 0x139B: goto L139B;
    case 0x139C: goto L139C;
    case 0x139F: goto L139F;
    case 0x13A2: goto L13A2;
    case 0x13A3: goto L13A3;
    case 0x13A6: goto L13A6;
    case 0x13A8: goto L13A8;
    case 0x13A9: goto L13A9;
    case 0x13AC: goto L13AC;
    case 0x13AF: goto L13AF;
    case 0x13B2: goto L13B2;
    case 0x13B3: goto L13B3;
    case 0x13B6: goto L13B6;
    case 0x13B7: goto L13B7;
    case 0x13B8: goto L13B8;
    case 0x13B9: goto L13B9;
    case 0x13BA: goto L13BA;
    case 0x13BB: goto L13BB;
    case 0x13BC: goto L13BC;
    case 0x13BD: goto L13BD;
    case 0x13BE: goto L13BE;
    case 0x13BF: goto L13BF;
    case 0x13C0: goto L13C0;
    case 0x13C1: goto L13C1;
    case 0x13C2: goto L13C2;
    case 0x13C5: goto L13C5;
    case 0x13C7: goto L13C7;
    case 0x13CA: goto L13CA;
    case 0x13CD: goto L13CD;
    case 0x13CF: goto L13CF;
    case 0x13D1: goto L13D1;
    case 0x13D4: goto L13D4;
    case 0x13D6: goto L13D6;
    case 0x13DA: goto L13DA;
    case 0x13DC: goto L13DC;
    case 0x13E0: goto L13E0;
    case 0x13E2: goto L13E2;
    case 0x13E6: goto L13E6;
    case 0x13E7: goto L13E7;
    case 0x13E8: goto L13E8;
    case 0x13E9: goto L13E9;
    case 0x13EA: goto L13EA;
    case 0x13EB: goto L13EB;
    case 0x13EC: goto L13EC;
    case 0x13ED: goto L13ED;
    case 0x13EE: goto L13EE;
    case 0x13EF: goto L13EF;
    case 0x13F0: goto L13F0;
    case 0x13F1: goto L13F1;
    case 0x13F2: goto L13F2;
    case 0x13F4: goto L13F4;
    case 0x13F6: goto L13F6;
    case 0x13F8: goto L13F8;
    case 0x13FA: goto L13FA;
    case 0x13FC: goto L13FC;
    case 0x13FD: goto L13FD;
    case 0x1400: goto L1400;
    case 0x1401: goto L1401;
    case 0x1403: goto L1403;
    case 0x1404: goto L1404;
    case 0x1405: goto L1405;
    case 0x1406: goto L1406;
    case 0x1407: goto L1407;
    case 0x1408: goto L1408;
    case 0x1409: goto L1409;
    case 0x140A: goto L140A;
    case 0x140B: goto L140B;
    case 0x140C: goto L140C;
    case 0x140D: goto L140D;
    case 0x140E: goto L140E;
    case 0x1411: goto L1411;
    case 0x1413: goto L1413;
    case 0x1416: goto L1416;
    case 0x1418: goto L1418;
    case 0x141C: goto L141C;
    case 0x141D: goto L141D;
    case 0x141E: goto L141E;
    case 0x141F: goto L141F;
    case 0x1420: goto L1420;
    case 0x1421: goto L1421;
    case 0x1422: goto L1422;
    case 0x1423: goto L1423;
    case 0x1424: goto L1424;
    case 0x1425: goto L1425;
    case 0x1426: goto L1426;
    case 0x1427: goto L1427;
    case 0x142A: goto L142A;
    case 0x142C: goto L142C;
    case 0x142F: goto L142F;
    case 0x1433: goto L1433;
    case 0x1437: goto L1437;
    case 0x143B: goto L143B;
    case 0x143C: goto L143C;
    case 0x143D: goto L143D;
    case 0x143E: goto L143E;
    case 0x143F: goto L143F;
    case 0x1440: goto L1440;
    case 0x1441: goto L1441;
    case 0x1442: goto L1442;
    case 0x1443: goto L1443;
    case 0x1444: goto L1444;
    case 0x1445: goto L1445;
    case 0x1446: goto L1446;
    case 0x1449: goto L1449;
    case 0x144B: goto L144B;
    case 0x144F: goto L144F;
    case 0x1452: goto L1452;
    case 0x1453: goto L1453;
    case 0x1454: goto L1454;
    case 0x1455: goto L1455;
    case 0x1456: goto L1456;
    case 0x1457: goto L1457;
    case 0x1458: goto L1458;
    case 0x1459: goto L1459;
    case 0x145A: goto L145A;
    case 0x145B: goto L145B;
    case 0x145C: goto L145C;
    case 0x145D: goto L145D;
    case 0x1460: goto L1460;
    case 0x1462: goto L1462;
    case 0x1465: goto L1465;
    case 0x1466: goto L1466;
    case 0x1467: goto L1467;
    case 0x1468: goto L1468;
    case 0x1469: goto L1469;
    case 0x146A: goto L146A;
    case 0x146B: goto L146B;
    case 0x146C: goto L146C;
    case 0x146D: goto L146D;
    case 0x146E: goto L146E;
    case 0x146F: goto L146F;
    case 0x1470: goto L1470;
    case 0x1471: goto L1471;
    case 0x1473: goto L1473;
    case 0x1475: goto L1475;
    case 0x1477: goto L1477;
    case 0x1479: goto L1479;
    case 0x147B: goto L147B;
    case 0x147D: goto L147D;
    case 0x147E: goto L147E;
    case 0x1481: goto L1481;
    case 0x1483: goto L1483;
    case 0x1484: goto L1484;
    case 0x1486: goto L1486;
    case 0x1488: goto L1488;
    case 0x1489: goto L1489;
    case 0x148A: goto L148A;
    case 0x148B: goto L148B;
    case 0x148C: goto L148C;
    case 0x148D: goto L148D;
    case 0x148E: goto L148E;
    case 0x1491: goto L1491;
    case 0x1495: goto L1495;
    case 0x1498: goto L1498;
    case 0x149C: goto L149C;
    case 0x149E: goto L149E;
    case 0x14A0: goto L14A0;
    case 0x14A5: goto L14A5;
    case 0x14A8: goto L14A8;
    case 0x14AD: goto L14AD;
    case 0x14B0: goto L14B0;
    case 0x14B2: goto L14B2;
    case 0x14B4: goto L14B4;
    case 0x14B7: goto L14B7;
    case 0x14B9: goto L14B9;
    case 0x14BC: goto L14BC;
    case 0x14BE: goto L14BE;
    case 0x14C1: goto L14C1;
    case 0x14C3: goto L14C3;
    case 0x14C6: goto L14C6;
    case 0x14C9: goto L14C9;
    case 0x14CB: goto L14CB;
    case 0x14CD: goto L14CD;
    case 0x14D2: goto L14D2;
    case 0x14D3: goto L14D3;
    case 0x14D6: goto L14D6;
    case 0x14D8: goto L14D8;
    case 0x14DA: goto L14DA;
    case 0x14DC: goto L14DC;
    case 0x14DE: goto L14DE;
    case 0x14E0: goto L14E0;
    case 0x14E3: goto L14E3;
    case 0x14E5: goto L14E5;
    case 0x14E7: goto L14E7;
    case 0x14E9: goto L14E9;
    case 0x14EB: goto L14EB;
    case 0x14ED: goto L14ED;
    case 0x14EE: goto L14EE;
    case 0x14EF: goto L14EF;
    case 0x14F2: goto L14F2;
    case 0x14F5: goto L14F5;
    case 0x14F8: goto L14F8;
    case 0x14FA: goto L14FA;
    case 0x14FD: goto L14FD;
    case 0x14FF: goto L14FF;
    case 0x1503: goto L1503;
    case 0x1508: goto L1508;
    case 0x150B: goto L150B;
    case 0x150D: goto L150D;
    case 0x1510: goto L1510;
    case 0x1513: goto L1513;
    case 0x1515: goto L1515;
    case 0x1519: goto L1519;
    case 0x151C: goto L151C;
    case 0x151E: goto L151E;
    case 0x1522: goto L1522;
    case 0x1524: goto L1524;
    case 0x1527: goto L1527;
    case 0x1529: goto L1529;
    case 0x152D: goto L152D;
    case 0x152E: goto L152E;
    case 0x152F: goto L152F;
    case 0x1530: goto L1530;
    case 0x1531: goto L1531;
    case 0x1532: goto L1532;
    case 0x1536: goto L1536;
    case 0x1538: goto L1538;
    case 0x153A: goto L153A;
    case 0x153C: goto L153C;
    case 0x153E: goto L153E;
    case 0x153F: goto L153F;
    case 0x1543: goto L1543;
    case 0x1545: goto L1545;
    case 0x1549: goto L1549;
    case 0x154B: goto L154B;
    case 0x154D: goto L154D;
    case 0x154F: goto L154F;
    case 0x1551: goto L1551;
    case 0x1552: goto L1552;
    case 0x1556: goto L1556;
    case 0x1558: goto L1558;
    case 0x1559: goto L1559;
    case 0x155B: goto L155B;
    case 0x155C: goto L155C;
    case 0x155D: goto L155D;
    case 0x155E: goto L155E;
    case 0x155F: goto L155F;
    case 0x1560: goto L1560;
    case 0x1561: goto L1561;
    case 0x1562: goto L1562;
    case 0x1563: goto L1563;
    case 0x1564: goto L1564;
    case 0x1565: goto L1565;
    case 0x1566: goto L1566;
    case 0x1567: goto L1567;
    case 0x1568: goto L1568;
    case 0x156B: goto L156B;
    case 0x156E: goto L156E;
    case 0x1571: goto L1571;
    case 0x1573: goto L1573;
    case 0x1575: goto L1575;
    case 0x1577: goto L1577;
    case 0x1579: goto L1579;
    case 0x157C: goto L157C;
    case 0x157F: goto L157F;
    case 0x1582: goto L1582;
    case 0x1584: goto L1584;
    case 0x1585: goto L1585;
    case 0x1586: goto L1586;
    case 0x1587: goto L1587;
    case 0x1588: goto L1588;
    case 0x1589: goto L1589;
    case 0x158A: goto L158A;
    case 0x158B: goto L158B;
    case 0x158C: goto L158C;
    case 0x158D: goto L158D;
    case 0x158E: goto L158E;
    case 0x1591: goto L1591;
    case 0x1594: goto L1594;
    case 0x1598: goto L1598;
    case 0x159C: goto L159C;
    case 0x159E: goto L159E;
    case 0x15A0: goto L15A0;
    case 0x15A4: goto L15A4;
    case 0x15A7: goto L15A7;
    case 0x15AA: goto L15AA;
    case 0x15AD: goto L15AD;
    case 0x15AE: goto L15AE;
    case 0x15B1: goto L15B1;
    case 0x15B3: goto L15B3;
    case 0x15B5: goto L15B5;
    case 0x15B8: goto L15B8;
    case 0x15BB: goto L15BB;
    case 0x15BC: goto L15BC;
    case 0x15BD: goto L15BD;
    case 0x15BE: goto L15BE;
    case 0x15BF: goto L15BF;
    case 0x15C0: goto L15C0;
    case 0x15C1: goto L15C1;
    case 0x15C2: goto L15C2;
    case 0x15C3: goto L15C3;
    case 0x15C4: goto L15C4;
    case 0x15C5: goto L15C5;
    case 0x15C6: goto L15C6;
    case 0x15C8: goto L15C8;
    case 0x15CA: goto L15CA;
    case 0x15CC: goto L15CC;
    case 0x15CE: goto L15CE;
    case 0x15D0: goto L15D0;
    case 0x15D2: goto L15D2;
    case 0x15D4: goto L15D4;
    case 0x15D6: goto L15D6;
    case 0x15D9: goto L15D9;
    case 0x15DB: goto L15DB;
    case 0x15DD: goto L15DD;
    case 0x15DE: goto L15DE;
    case 0x15E0: goto L15E0;
    case 0x15E2: goto L15E2;
    case 0x15E5: goto L15E5;
    case 0x15E8: goto L15E8;
    case 0x15EA: goto L15EA;
    case 0x15EC: goto L15EC;
    case 0x15EF: goto L15EF;
    case 0x15F0: goto L15F0;
    case 0x15F2: goto L15F2;
    case 0x15F5: goto L15F5;
    case 0x15F7: goto L15F7;
    case 0x15FA: goto L15FA;
    case 0x15FC: goto L15FC;
    case 0x15FD: goto L15FD;
    case 0x15FE: goto L15FE;
    case 0x15FF: goto L15FF;
    case 0x1600: goto L1600;
    case 0x1601: goto L1601;
    case 0x1602: goto L1602;
    case 0x1603: goto L1603;
    case 0x1604: goto L1604;
    case 0x1605: goto L1605;
    case 0x1606: goto L1606;
    case 0x1607: goto L1607;
    case 0x160A: goto L160A;
    case 0x160D: goto L160D;
    case 0x160F: goto L160F;
    case 0x1612: goto L1612;
    case 0x1613: goto L1613;
    case 0x1616: goto L1616;
    case 0x1618: goto L1618;
    case 0x161A: goto L161A;
    case 0x161C: goto L161C;
    case 0x161E: goto L161E;
    case 0x1620: goto L1620;
    case 0x1622: goto L1622;
    case 0x1624: goto L1624;
    case 0x1626: goto L1626;
    case 0x1628: goto L1628;
    case 0x1629: goto L1629;
    case 0x162B: goto L162B;
    case 0x162C: goto L162C;
    case 0x162F: goto L162F;
    case 0x1631: goto L1631;
    case 0x1633: goto L1633;
    case 0x1634: goto L1634;
    case 0x1635: goto L1635;
    case 0x1637: goto L1637;
    case 0x1639: goto L1639;
    case 0x163B: goto L163B;
    case 0x163F: goto L163F;
    case 0x1641: goto L1641;
    case 0x1643: goto L1643;
    case 0x1647: goto L1647;
    case 0x1649: goto L1649;
    case 0x164B: goto L164B;
    case 0x164D: goto L164D;
    case 0x164F: goto L164F;
    case 0x1651: goto L1651;
    case 0x1654: goto L1654;
    case 0x1656: goto L1656;
    case 0x165A: goto L165A;
    case 0x165C: goto L165C;
    case 0x165F: goto L165F;
    case 0x1662: goto L1662;
    case 0x1666: goto L1666;
    case 0x1668: goto L1668;
    case 0x166C: goto L166C;
    case 0x1670: goto L1670;
    case 0x1672: goto L1672;
    case 0x1674: goto L1674;
    case 0x1677: goto L1677;
    case 0x167B: goto L167B;
    case 0x167C: goto L167C;
    case 0x167F: goto L167F;
    case 0x1681: goto L1681;
    case 0x1682: goto L1682;
    case 0x1684: goto L1684;
    case 0x1685: goto L1685;
    case 0x1688: goto L1688;
    case 0x168A: goto L168A;
    case 0x168B: goto L168B;
    case 0x168E: goto L168E;
    case 0x1690: goto L1690;
    case 0x1691: goto L1691;
    case 0x1693: goto L1693;
    case 0x1695: goto L1695;
    case 0x1699: goto L1699;
    case 0x169C: goto L169C;
    case 0x16A0: goto L16A0;
    case 0x16A2: goto L16A2;
    case 0x16A8: goto L16A8;
    case 0x16AB: goto L16AB;
    case 0x16AD: goto L16AD;
    case 0x16AF: goto L16AF;
    case 0x16B1: goto L16B1;
    case 0x16B3: goto L16B3;
    case 0x16B5: goto L16B5;
    case 0x16B7: goto L16B7;
    case 0x16B9: goto L16B9;
    case 0x16BB: goto L16BB;
    case 0x16BD: goto L16BD;
    case 0x16C0: goto L16C0;
    case 0x16C2: goto L16C2;
    case 0x16C4: goto L16C4;
    case 0x16C6: goto L16C6;
    case 0x16C8: goto L16C8;
    case 0x16CA: goto L16CA;
    case 0x16CC: goto L16CC;
    case 0x16CE: goto L16CE;
    case 0x16D0: goto L16D0;
    case 0x16D2: goto L16D2;
    case 0x16D4: goto L16D4;
    case 0x16D6: goto L16D6;
    case 0x16D8: goto L16D8;
    case 0x16DA: goto L16DA;
    case 0x16DD: goto L16DD;
    case 0x16E0: goto L16E0;
    case 0x16E1: goto L16E1;
    case 0x16E2: goto L16E2;
    default: asm_bad_entry("GFXTEXT.ASM", entry);
    }
L12B0: /* _text_char_w_far */
    /* 12B0  push	di */
    push16(DI);
L12B1:
    /* 12B1  push	si */
    push16(SI);
L12B2:
    /* 12B2  push	bp */
    push16(BP);
L12B3:
    /* 12B3  push	ds */
    push16(asm_ds);
L12B4:
    /* 12B4  push	es */
    push16(asm_es);
L12B5:
    /* 12B5  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L12B8:
    /* 12B8  mov	ds,bx */
    SET_DS(BX);
L12BA:
    /* 12BA  mov	di,offset DGROUP:_text_font */
    DI = 0x68A2;
L12BD:
    /* 12BD  mov	bx,[di+2] */
    BX = rw(pDS, DI + 0x2);
L12C0:
    /* 12C0  mov	es,bx */
    SET_ES(BX);
L12C2:
    /* 12C2  mov	di,[di] */
    DI = rw(pDS, DI);
L12C4:
    /* 12C4  call	near ptr _font_glyph_ptr */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x14D3), 0x12C7)) != 0) return c;
L12C7:
    /* 12C7  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L12C9:
    /* 12C9  mov	al,[si] */
    AL = rb(pDS, SI);
L12CB:
    /* 12CB  add	al,es:[di+FONT_SPACING] */
    AL = add8(AL, rb(pES, DI + 0x4), 0);
L12CF:
    /* 12CF  pop	es */
    SET_ES(pop16());
L12D0:
    /* 12D0  pop	ds */
    SET_DS(pop16());
L12D1:
    /* 12D1  pop	bp */
    BP = pop16();
L12D2:
    /* 12D2  pop	si */
    SI = pop16();
L12D3:
    /* 12D3  pop	di */
    DI = pop16();
L12D4:
    /* 12D4  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L12D5: /* _text_widest_char_far */
    /* 12D5  push	di */
    push16(DI);
L12D6:
    /* 12D6  push	si */
    push16(SI);
L12D7:
    /* 12D7  push	bp */
    push16(BP);
L12D8:
    /* 12D8  push	ds */
    push16(asm_ds);
L12D9:
    /* 12D9  push	es */
    push16(asm_es);
L12DA:
    /* 12DA  cld */
    DF = 0;
L12DB:
    /* 12DB  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L12DE:
    /* 12DE  mov	ds,bx */
    SET_DS(BX);
L12E0:
    /* 12E0  mov	di,offset DGROUP:_text_font */
    DI = 0x68A2;
L12E3:
    /* 12E3  mov	bx,[di+2] */
    BX = rw(pDS, DI + 0x2);
L12E6:
    /* 12E6  mov	es,bx */
    SET_ES(BX);
L12E8:
    /* 12E8  mov	di,[di] */
    DI = rw(pDS, DI);
L12EA:
    /* 12EA  xor	dl,dl */
    DL = (uint8_t)(DL ^ DL);
L12EC:
    /* 12EC  mov	al,es:[di] */
    AL = rb(pES, DI);
L12EF:
    /* 12EF  mov	cl,al */
    CL = AL;
L12F1: /* widest_next */
    /* 12F1  mov	dh,al */
    DH = AL;
L12F3:
    /* 12F3  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L12F4:
    /* 12F4  call	near ptr _text_char_w_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x12B0), 0x0AB9 + PORT_LOAD_SEG, 0x12F7)) != 0) return c;
L12F7:
    /* 12F7  cmp	al,dl */
    sub8(AL, DL, 0);
L12F9:
    /* 12F9  jbe	short widest_keep */
    if (CF || ZF) goto L12FF;
L12FB:
    /* 12FB  mov	dl,al */
    DL = AL;
L12FD:
    /* 12FD  mov	cl,dh */
    CL = DH;
L12FF: /* widest_keep */
    /* 12FF  mov	al,dh */
    AL = DH;
L1301:
    /* 1301  inc	al */
    AL = (uint8_t)(AL + 1);
L1303:
    /* 1303  cmp	al,es:[di+FONT_LAST_CHAR] */
    sub8(AL, rb(pES, DI + 0x1), 0);
L1307:
    /* 1307  jbe	widest_next */
    if (CF || ZF) goto L12F1;
L1309:
    /* 1309  pop	es */
    SET_ES(pop16());
L130A:
    /* 130A  pop	ds */
    SET_DS(pop16());
L130B:
    /* 130B  pop	bp */
    BP = pop16();
L130C:
    /* 130C  pop	si */
    SI = pop16();
L130D:
    /* 130D  pop	di */
    DI = pop16();
L130E:
    /* 130E  mov	al,cl */
    AL = CL;
L1310:
    /* 1310  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L1311: /* _text_colors_set_far */
    /* 1311  push	di */
    push16(DI);
L1312:
    /* 1312  push	si */
    push16(SI);
L1313:
    /* 1313  push	bp */
    push16(BP);
L1314:
    /* 1314  push	ds */
    push16(asm_ds);
L1315:
    /* 1315  push	es */
    push16(asm_es);
L1316:
    /* 1316  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1319:
    /* 1319  mov	ds,bx */
    SET_DS(BX);
L131B:
    /* 131B  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L131F:
    /* 131F  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L1321:
    /* 1321  call	word ptr [bx+_text_color_fns] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BX + 0x6946)), 0x1325)) != 0) return c;
L1325:
    /* 1325  pop	es */
    SET_ES(pop16());
L1326:
    /* 1326  pop	ds */
    SET_DS(pop16());
L1327:
    /* 1327  pop	bp */
    BP = pop16();
L1328:
    /* 1328  pop	si */
    SI = pop16();
L1329:
    /* 1329  pop	di */
    DI = pop16();
L132A:
    /* 132A  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L132B: /* _font_set_far */
    /* 132B  push	di */
    push16(DI);
L132C:
    /* 132C  push	si */
    push16(SI);
L132D:
    /* 132D  push	bp */
    push16(BP);
L132E:
    /* 132E  push	ds */
    push16(asm_ds);
L132F:
    /* 132F  push	es */
    push16(asm_es);
L1330:
    /* 1330  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1333:
    /* 1333  mov	ds,bx */
    SET_DS(BX);
L1335:
    /* 1335  mov	ds:_text_font_seg,dx */
    ww(pDS, 0x68A4, DX);
L1339:
    /* 1339  mov	ds:_text_font,ax */
    ww(pDS, 0x68A2, AX);
L133C:
    /* 133C  mov	di,offset DGROUP:_text_font */
    DI = 0x68A2;
L133F:
    /* 133F  mov	bx,[di+2] */
    BX = rw(pDS, DI + 0x2);
L1342:
    /* 1342  mov	es,bx */
    SET_ES(BX);
L1344:
    /* 1344  mov	di,[di] */
    DI = rw(pDS, DI);
L1346:
    /* 1346  mov	al,es:[di+FONT_HEIGHT] */
    AL = rb(pES, DI + 0x3);
L134A:
    /* 134A  add	al,2 */
    AL = add8(AL, 0x2, 0);
L134C:
    /* 134C  mov	byte ptr ds:_text_line_h,al */
    wb(pDS, 0x693E, AL);
L134F:
    /* 134F  pop	es */
    SET_ES(pop16());
L1350:
    /* 1350  pop	ds */
    SET_DS(pop16());
L1351:
    /* 1351  pop	bp */
    BP = pop16();
L1352:
    /* 1352  pop	si */
    SI = pop16();
L1353:
    /* 1353  pop	di */
    DI = pop16();
L1354:
    /* 1354  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L1355: /* _text_x_get_far */
    /* 1355  push	di */
    push16(DI);
L1356:
    /* 1356  push	si */
    push16(SI);
L1357:
    /* 1357  push	bp */
    push16(BP);
L1358:
    /* 1358  push	ds */
    push16(asm_ds);
L1359:
    /* 1359  push	es */
    push16(asm_es);
L135A:
    /* 135A  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L135D:
    /* 135D  mov	ds,ax */
    SET_DS(AX);
L135F:
    /* 135F  mov	ax,ds:_text_x */
    AX = rw(pDS, 0x6942);
L1362:
    /* 1362  pop	es */
    SET_ES(pop16());
L1363:
    /* 1363  pop	ds */
    SET_DS(pop16());
L1364:
    /* 1364  pop	bp */
    BP = pop16();
L1365:
    /* 1365  pop	si */
    SI = pop16();
L1366:
    /* 1366  pop	di */
    DI = pop16();
L1367:
    /* 1367  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L1368: /* _text_y_get_far */
    /* 1368  push	di */
    push16(DI);
L1369:
    /* 1369  push	si */
    push16(SI);
L136A:
    /* 136A  push	bp */
    push16(BP);
L136B:
    /* 136B  push	ds */
    push16(asm_ds);
L136C:
    /* 136C  push	es */
    push16(asm_es);
L136D:
    /* 136D  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1370:
    /* 1370  mov	ds,ax */
    SET_DS(AX);
L1372:
    /* 1372  mov	ax,ds:_text_y */
    AX = rw(pDS, 0x6944);
L1375:
    /* 1375  pop	es */
    SET_ES(pop16());
L1376:
    /* 1376  pop	ds */
    SET_DS(pop16());
L1377:
    /* 1377  pop	bp */
    BP = pop16();
L1378:
    /* 1378  pop	si */
    SI = pop16();
L1379:
    /* 1379  pop	di */
    DI = pop16();
L137A:
    /* 137A  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L137B: /* _text_reset_far */
    /* 137B  push	di */
    push16(DI);
L137C:
    /* 137C  push	si */
    push16(SI);
L137D:
    /* 137D  push	bp */
    push16(BP);
L137E:
    /* 137E  push	ds */
    push16(asm_ds);
L137F:
    /* 137F  push	es */
    push16(asm_es);
L1380:
    /* 1380  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1383:
    /* 1383  mov	ds,ax */
    SET_DS(AX);
L1385:
    /* 1385  mov	ax,0Ah */
    AX = 0xA;
L1388:
    /* 1388  mov	dx,0Ah */
    DX = 0xA;
L138B:
    /* 138B  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L138C:
    /* 138C  call	near ptr _text_goto_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1441), 0x0AB9 + PORT_LOAD_SEG, 0x138F)) != 0) return c;
L138F:
    /* 138F  mov	ax,0 */
    AX = 0x0;
L1392:
    /* 1392  mov	bx,0 */
    BX = 0x0;
L1395:
    /* 1395  mov	cx,TEXT_WIN_X_MAX */
    CX = 0x13F;
L1398:
    /* 1398  mov	dx,TEXT_WIN_Y_MAX */
    DX = 0xC7;
L139B:
    /* 139B  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L139C:
    /* 139C  call	near ptr _text_window_set_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1422), 0x0AB9 + PORT_LOAD_SEG, 0x139F)) != 0) return c;
L139F:
    /* 139F  mov	bx,0 */
    BX = 0x0;
L13A2:
    /* 13A2  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L13A3:
    /* 13A3  call	near ptr _text_page_set_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1409), 0x0AB9 + PORT_LOAD_SEG, 0x13A6)) != 0) return c;
L13A6:
    /* 13A6  mov	al,8 */
    AL = 0x8;
L13A8:
    /* 13A8  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L13A9:
    /* 13A9  call	near ptr _text_line_h_set_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1458), 0x0AB9 + PORT_LOAD_SEG, 0x13AC)) != 0) return c;
L13AC:
    /* 13AC  mov	ax,0Fh */
    AX = 0xF;
L13AF:
    /* 13AF  mov	dx,0 */
    DX = 0x0;
L13B2:
    /* 13B2  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L13B3:
    /* 13B3  call	near ptr _text_colors_set_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1311), 0x0AB9 + PORT_LOAD_SEG, 0x13B6)) != 0) return c;
L13B6:
    /* 13B6  pop	es */
    SET_ES(pop16());
L13B7:
    /* 13B7  pop	ds */
    SET_DS(pop16());
L13B8:
    /* 13B8  pop	bp */
    BP = pop16();
L13B9:
    /* 13B9  pop	si */
    SI = pop16();
L13BA:
    /* 13BA  pop	di */
    DI = pop16();
L13BB:
    /* 13BB  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L13BC: /* _text_putc_far */
    /* 13BC  push	di */
    push16(DI);
L13BD:
    /* 13BD  push	si */
    push16(SI);
L13BE:
    /* 13BE  push	bp */
    push16(BP);
L13BF:
    /* 13BF  push	ds */
    push16(asm_ds);
L13C0:
    /* 13C0  push	es */
    push16(asm_es);
L13C1:
    /* 13C1  cld */
    DF = 0;
L13C2:
    /* 13C2  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L13C5:
    /* 13C5  mov	ds,bx */
    SET_DS(BX);
L13C7:
    /* 13C7  mov	di,offset DGROUP:_text_font */
    DI = 0x68A2;
L13CA:
    /* 13CA  mov	bx,[di+2] */
    BX = rw(pDS, DI + 0x2);
L13CD:
    /* 13CD  mov	es,bx */
    SET_ES(BX);
L13CF:
    /* 13CF  mov	di,[di] */
    DI = rw(pDS, DI);
L13D1:
    /* 13D1  cmp	al,es:[di] */
    sub8(AL, rb(pES, DI), 0);
L13D4:
    /* 13D4  jb	short putc_done */
    if (CF) goto L13E6;
L13D6:
    /* 13D6  cmp	al,es:[di+FONT_LAST_CHAR] */
    sub8(AL, rb(pES, DI + 0x1), 0);
L13DA:
    /* 13DA  jae	short putc_done */
    if (!CF) goto L13E6;
L13DC:
    /* 13DC  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L13E0:
    /* 13E0  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L13E2:
    /* 13E2  call	word ptr [bx+_text_char_fns] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BX + 0x6952)), 0x13E6)) != 0) return c;
L13E6: /* putc_done */
    /* 13E6  pop	es */
    SET_ES(pop16());
L13E7:
    /* 13E7  pop	ds */
    SET_DS(pop16());
L13E8:
    /* 13E8  pop	bp */
    BP = pop16();
L13E9:
    /* 13E9  pop	si */
    SI = pop16();
L13EA:
    /* 13EA  pop	di */
    DI = pop16();
L13EB:
    /* 13EB  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L13EC: /* _text_print_far */
    /* 13EC  push	di */
    push16(DI);
L13ED:
    /* 13ED  push	si */
    push16(SI);
L13EE:
    /* 13EE  push	bp */
    push16(BP);
L13EF:
    /* 13EF  push	ds */
    push16(asm_ds);
L13F0:
    /* 13F0  push	es */
    push16(asm_es);
L13F1:
    /* 13F1  cld */
    DF = 0;
L13F2:
    /* 13F2  mov	ds,dx */
    SET_DS(DX);
L13F4:
    /* 13F4  mov	si,ax */
    SI = AX;
L13F6: /* print_next */
    /* 13F6  mov	al,[si] */
    AL = rb(pDS, SI);
L13F8:
    /* 13F8  cmp	al,0 */
    sub8(AL, 0x0, 0);
L13FA:
    /* 13FA  je	short print_done */
    if (ZF) goto L1403;
L13FC:
    /* 13FC  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L13FD:
    /* 13FD  call	near ptr _text_putc_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x13BC), 0x0AB9 + PORT_LOAD_SEG, 0x1400)) != 0) return c;
L1400:
    /* 1400  inc	si */
    SI = (uint16_t)(SI + 1);
L1401:
    /* 1401  jmp	print_next */
    goto L13F6;
L1403: /* print_done */
    /* 1403  pop	es */
    SET_ES(pop16());
L1404:
    /* 1404  pop	ds */
    SET_DS(pop16());
L1405:
    /* 1405  pop	bp */
    BP = pop16();
L1406:
    /* 1406  pop	si */
    SI = pop16();
L1407:
    /* 1407  pop	di */
    DI = pop16();
L1408:
    /* 1408  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L1409: /* _text_page_set_far */
    /* 1409  push	di */
    push16(DI);
L140A:
    /* 140A  push	si */
    push16(SI);
L140B:
    /* 140B  push	bp */
    push16(BP);
L140C:
    /* 140C  push	ds */
    push16(asm_ds);
L140D:
    /* 140D  push	es */
    push16(asm_es);
L140E:
    /* 140E  cmp	bx,1 */
    sub16(BX, 0x1, 0);
L1411:
    /* 1411  jg	short page_set_done */
    if (!ZF && SF == OF) goto L141C;
L1413:
    /* 1413  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1416:
    /* 1416  mov	ds,ax */
    SET_DS(AX);
L1418:
    /* 1418  mov	ds:_text_page,bx */
    ww(pDS, 0x6940, BX);
L141C: /* page_set_done */
    /* 141C  pop	es */
    SET_ES(pop16());
L141D:
    /* 141D  pop	ds */
    SET_DS(pop16());
L141E:
    /* 141E  pop	bp */
    BP = pop16();
L141F:
    /* 141F  pop	si */
    SI = pop16();
L1420:
    /* 1420  pop	di */
    DI = pop16();
L1421:
    /* 1421  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L1422: /* _text_window_set_far */
    /* 1422  push	di */
    push16(DI);
L1423:
    /* 1423  push	si */
    push16(SI);
L1424:
    /* 1424  push	bp */
    push16(BP);
L1425:
    /* 1425  push	ds */
    push16(asm_ds);
L1426:
    /* 1426  push	es */
    push16(asm_es);
L1427:
    /* 1427  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L142A:
    /* 142A  mov	ds,bp */
    SET_DS(BP);
L142C:
    /* 142C  mov	ds:_text_win_x0,ax */
    ww(pDS, 0x6936, AX);
L142F:
    /* 142F  mov	ds:_text_win_y0,bx */
    ww(pDS, 0x6938, BX);
L1433:
    /* 1433  mov	ds:_text_win_x1,cx */
    ww(pDS, 0x693A, CX);
L1437:
    /* 1437  mov	ds:_text_win_y1,dx */
    ww(pDS, 0x693C, DX);
L143B:
    /* 143B  pop	es */
    SET_ES(pop16());
L143C:
    /* 143C  pop	ds */
    SET_DS(pop16());
L143D:
    /* 143D  pop	bp */
    BP = pop16();
L143E:
    /* 143E  pop	si */
    SI = pop16();
L143F:
    /* 143F  pop	di */
    DI = pop16();
L1440:
    /* 1440  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L1441: /* _text_goto_far */
    /* 1441  push	di */
    push16(DI);
L1442:
    /* 1442  push	si */
    push16(SI);
L1443:
    /* 1443  push	bp */
    push16(BP);
L1444:
    /* 1444  push	ds */
    push16(asm_ds);
L1445:
    /* 1445  push	es */
    push16(asm_es);
L1446:
    /* 1446  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1449:
    /* 1449  mov	ds,bx */
    SET_DS(BX);
L144B:
    /* 144B  mov	ds:_text_y,dx */
    ww(pDS, 0x6944, DX);
L144F:
    /* 144F  mov	ds:_text_x,ax */
    ww(pDS, 0x6942, AX);
L1452:
    /* 1452  pop	es */
    SET_ES(pop16());
L1453:
    /* 1453  pop	ds */
    SET_DS(pop16());
L1454:
    /* 1454  pop	bp */
    BP = pop16();
L1455:
    /* 1455  pop	si */
    SI = pop16();
L1456:
    /* 1456  pop	di */
    DI = pop16();
L1457:
    /* 1457  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L1458: /* _text_line_h_set_far */
    /* 1458  push	di */
    push16(DI);
L1459:
    /* 1459  push	si */
    push16(SI);
L145A:
    /* 145A  push	bp */
    push16(BP);
L145B:
    /* 145B  push	ds */
    push16(asm_ds);
L145C:
    /* 145C  push	es */
    push16(asm_es);
L145D:
    /* 145D  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1460:
    /* 1460  mov	ds,bx */
    SET_DS(BX);
L1462:
    /* 1462  mov	byte ptr ds:_text_line_h,al */
    wb(pDS, 0x693E, AL);
L1465:
    /* 1465  pop	es */
    SET_ES(pop16());
L1466:
    /* 1466  pop	ds */
    SET_DS(pop16());
L1467:
    /* 1467  pop	bp */
    BP = pop16();
L1468:
    /* 1468  pop	si */
    SI = pop16();
L1469:
    /* 1469  pop	di */
    DI = pop16();
L146A:
    /* 146A  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L146B: /* _text_str_w_far */
    /* 146B  push	di */
    push16(DI);
L146C:
    /* 146C  push	si */
    push16(SI);
L146D:
    /* 146D  push	bp */
    push16(BP);
L146E:
    /* 146E  push	ds */
    push16(asm_ds);
L146F:
    /* 146F  push	es */
    push16(asm_es);
L1470:
    /* 1470  cld */
    DF = 0;
L1471:
    /* 1471  mov	ds,dx */
    SET_DS(DX);
L1473:
    /* 1473  mov	si,ax */
    SI = AX;
L1475:
    /* 1475  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L1477: /* str_w_next */
    /* 1477  mov	al,[si] */
    AL = rb(pDS, SI);
L1479:
    /* 1479  cmp	al,0 */
    sub8(AL, 0x0, 0);
L147B:
    /* 147B  je	short str_w_done */
    if (ZF) goto L1486;
L147D:
    /* 147D  push	cs */
    push16((uint16_t)(0x0AB9 + PORT_LOAD_SEG));
L147E:
    /* 147E  call	near ptr _text_char_w_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x12B0), 0x0AB9 + PORT_LOAD_SEG, 0x1481)) != 0) return c;
L1481:
    /* 1481  add	cx,ax */
    CX = (uint16_t)(CX + AX);
L1483:
    /* 1483  inc	si */
    SI = (uint16_t)(SI + 1);
L1484:
    /* 1484  jmp	str_w_next */
    goto L1477;
L1486: /* str_w_done */
    /* 1486  mov	ax,cx */
    AX = CX;
L1488:
    /* 1488  pop	es */
    SET_ES(pop16());
L1489:
    /* 1489  pop	ds */
    SET_DS(pop16());
L148A:
    /* 148A  pop	bp */
    BP = pop16();
L148B:
    /* 148B  pop	si */
    SI = pop16();
L148C:
    /* 148C  pop	di */
    DI = pop16();
L148D:
    /* 148D  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L148E: /* _text_glyph_blit */
    /* 148E  mov	si,offset DGROUP:_page_blit_req */
    SI = 0x695E;
L1491:
    /* 1491  mov	word ptr [si+BLITD_SRC],offset DGROUP:_text_glyph_buf */
    ww(pDS, SI, 0x68B6);
L1495:
    /* 1495  mov	word ptr [si+BLITD_SRC+2],ds */
    ww(pDS, SI + 0x2, asm_ds);
L1498:
    /* 1498  mov	bp,ds:_text_page */
    BP = rw(pDS, 0x6940);
L149C:
    /* 149C  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L149E:
    /* 149E  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L14A0:
    /* 14A0  add	ax,word ptr ds:[bp+_screen_pages] */
    AX = (uint16_t)(AX + rw(pDS, BP + 0x5415));
L14A5:
    /* 14A5  mov	word ptr [si+BLITD_DST],ax */
    ww(pDS, SI + 0x8, AX);
L14A8:
    /* 14A8  mov	ax,word ptr ds:[bp+_screen_pages_seg] */
    AX = rw(pDS, BP + 0x5417);
L14AD:
    /* 14AD  mov	word ptr [si+BLITD_DST+2],ax */
    ww(pDS, SI + 0xA, AX);
L14B0:
    /* 14B0  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L14B2:
    /* 14B2  mov	al,bl */
    AL = BL;
L14B4:
    /* 14B4  mov	[si+BLITD_SRC_STRIDE],ax */
    ww(pDS, SI + 0xC, AX);
L14B7:
    /* 14B7  mov	al,bh */
    AL = BH;
L14B9:
    /* 14B9  mov	[si+BLITD_DST_STRIDE],ax */
    ww(pDS, SI + 0xE, AX);
L14BC:
    /* 14BC  mov	al,cl */
    AL = CL;
L14BE:
    /* 14BE  mov	[si+BLITD_WIDTH],ax */
    ww(pDS, SI + 0x10, AX);
L14C1:
    /* 14C1  mov	al,ch */
    AL = CH;
L14C3:
    /* 14C3  mov	[si+BLITD_ROWS],ax */
    ww(pDS, SI + 0x12, AX);
L14C6:
    /* 14C6  mov	[si+BLITD_SHIFT],dl */
    wb(pDS, SI + 0x16, DL);
L14C9:
    /* 14C9  mov	dx,ds */
    DX = asm_ds;
L14CB:
    /* 14CB  mov	ax,si */
    AX = SI;
L14CD:
    /* 14CD  call	far ptr _blit_desc_draw_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2D15), 0x0AB9 + PORT_LOAD_SEG, 0x14D2)) != 0) return c;
L14D2:
    /* 14D2  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L14D3: /* _font_glyph_ptr */
    /* 14D3  sub	al,es:[di] */
    AL = (uint8_t)(AL - rb(pES, DI));
L14D6:
    /* 14D6  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L14D8:
    /* 14D8  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L14DA:
    /* 14DA  mov	bx,es */
    BX = asm_es;
L14DC:
    /* 14DC  mov	ds,bx */
    SET_DS(BX);
L14DE:
    /* 14DE  mov	si,di */
    SI = DI;
L14E0:
    /* 14E0  add	si,6 */
    SI = (uint16_t)(SI + 0x6);
L14E3:
    /* 14E3  add	si,ax */
    SI = (uint16_t)(SI + AX);
L14E5:
    /* 14E5  mov	ax,[si] */
    AX = rw(pDS, SI);
L14E7:
    /* 14E7  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L14E9:
    /* 14E9  add	ax,di */
    AX = add16(AX, DI, 0);
L14EB:
    /* 14EB  mov	si,ax */
    SI = AX;
L14ED:
    /* 14ED  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L14EE: /* text_color_cga */
    /* 14EE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L14EF: /* _text_colors_planar */
    /* 14EF  mov	si,offset DGROUP:_text_fg_planes */
    SI = 0x68A6;
L14F2:
    /* 14F2  call	near ptr _text_color_to_planes */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x14FF), 0x14F5)) != 0) return c;
L14F5:
    /* 14F5  mov	si,offset DGROUP:_text_bg_planes */
    SI = 0x68AE;
L14F8:
    /* 14F8  mov	ax,dx */
    AX = DX;
L14FA:
    /* 14FA  call	near ptr _text_color_to_planes */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x14FF), 0x14FD)) != 0) return c;
L14FD:
    /* 14FD  jmp	short planes_done */
    goto L152D;
L14FF: /* _text_color_to_planes */
    /* 14FF  mov	word ptr [si],0 */
    ww(pDS, SI, 0x0);
L1503:
    /* 1503  mov	word ptr [si+2],0 */
    ww(pDS, SI + 0x2, 0x0);
L1508:
    /* 1508  test	ax,1 */
    logic16((uint16_t)(AX & 0x1));
L150B:
    /* 150B  je	short planes_bit1 */
    if (ZF) goto L1510;
L150D:
    /* 150D  mov	byte ptr [si],0FFh */
    wb(pDS, SI, 0xFF);
L1510: /* planes_bit1 */
    /* 1510  test	ax,2 */
    logic16((uint16_t)(AX & 0x2));
L1513:
    /* 1513  je	short planes_bit2 */
    if (ZF) goto L1519;
L1515:
    /* 1515  mov	byte ptr [si+1],0FFh */
    wb(pDS, SI + 0x1, 0xFF);
L1519: /* planes_bit2 */
    /* 1519  test	ax,4 */
    logic16((uint16_t)(AX & 0x4));
L151C:
    /* 151C  je	short planes_bit3 */
    if (ZF) goto L1524;
L151E:
    /* 151E  mov	byte ptr [si+2],0FFh */
    wb(pDS, SI + 0x2, 0xFF);
L1522:
    /* 1522  je	short planes_bit3 */
    if (ZF) goto L1524;
L1524: /* planes_bit3 */
    /* 1524  test	ax,8 */
    logic16((uint16_t)(AX & 0x8));
L1527:
    /* 1527  je	short planes_done */
    if (ZF) goto L152D;
L1529:
    /* 1529  mov	byte ptr [si+3],0FFh */
    wb(pDS, SI + 0x3, 0xFF);
L152D: /* planes_done */
    /* 152D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L152E: /* text_color_mcga */
    /* 152E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L152F: /* text_color_tandy */
    /* 152F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1530: /* _text_clip_test */
    /* 1530  push	ax */
    push16(AX);
L1531:
    /* 1531  push	dx */
    push16(DX);
L1532:
    /* 1532  cmp	ax,ds:_text_win_x0 */
    sub16(AX, rw(pDS, 0x6936), 0);
L1536:
    /* 1536  jl	short clip_out */
    if (SF != OF) goto L155B;
L1538:
    /* 1538  add	al,bh */
    AL = add8(AL, BH, 0);
L153A:
    /* 153A  jae	short clip_x_end */
    if (!CF) goto L153E;
L153C:
    /* 153C  inc	ah */
    AH = (uint8_t)(AH + 1);
L153E: /* clip_x_end */
    /* 153E  dec	ax */
    AX = (uint16_t)(AX - 1);
L153F:
    /* 153F  cmp	ax,ds:_text_win_x1 */
    sub16(AX, rw(pDS, 0x693A), 0);
L1543:
    /* 1543  jg	short clip_out */
    if (!ZF && SF == OF) goto L155B;
L1545:
    /* 1545  cmp	dx,ds:_text_win_y0 */
    sub16(DX, rw(pDS, 0x6938), 0);
L1549:
    /* 1549  jl	short clip_out */
    if (SF != OF) goto L155B;
L154B:
    /* 154B  add	dl,bl */
    DL = add8(DL, BL, 0);
L154D:
    /* 154D  jae	short clip_y_end */
    if (!CF) goto L1551;
L154F:
    /* 154F  inc	dh */
    DH = (uint8_t)(DH + 1);
L1551: /* clip_y_end */
    /* 1551  dec	dx */
    DX = (uint16_t)(DX - 1);
L1552:
    /* 1552  cmp	dx,ds:_text_win_y1 */
    sub16(DX, rw(pDS, 0x693C), 0);
L1556:
    /* 1556  jg	short clip_out */
    if (!ZF && SF == OF) goto L155B;
L1558:
    /* 1558  clc */
    CF = 0;
L1559:
    /* 1559  jmp	short clip_ret */
    goto L155C;
L155B: /* clip_out */
    /* 155B  stc */
    CF = 1;
L155C: /* clip_ret */
    /* 155C  pop	dx */
    DX = pop16();
L155D:
    /* 155D  pop	ax */
    AX = pop16();
L155E:
    /* 155E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L155F: /* _text_glyph_buf_clear */
    /* 155F  push	ax */
    push16(AX);
L1560:
    /* 1560  push	bx */
    push16(BX);
L1561:
    /* 1561  push	cx */
    push16(CX);
L1562:
    /* 1562  push	dx */
    push16(DX);
L1563:
    /* 1563  push	bp */
    push16(BP);
L1564:
    /* 1564  push	di */
    push16(DI);
L1565:
    /* 1565  push	si */
    push16(SI);
L1566:
    /* 1566  push	ds */
    push16(asm_ds);
L1567:
    /* 1567  push	es */
    push16(asm_es);
L1568:
    /* 1568  mov	si,offset DGROUP:_text_bg_planes */
    SI = 0x68AE;
L156B:
    /* 156B  mov	di,offset DGROUP:_text_glyph_buf */
    DI = 0x68B6;
L156E:
    /* 156E  mov	cx,80h */
    CX = 0x80;
L1571:
    /* 1571  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L1573:
    /* 1573  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L1575: /* gbuf_fill */
    /* 1575  mov	ax,[si] */
    AX = rw(pDS, SI);
L1577:
    /* 1577  mov	[di],ax */
    ww(pDS, DI, AX);
L1579:
    /* 1579  mov	ax,[si+2] */
    AX = rw(pDS, SI + 0x2);
L157C:
    /* 157C  mov	[di+2],ax */
    ww(pDS, DI + 0x2, AX);
L157F:
    /* 157F  add	di,4 */
    DI = add16(DI, 0x4, 0);
L1582:
    /* 1582  loop	gbuf_fill */
    if (--CX) goto L1575;
L1584:
    /* 1584  pop	es */
    SET_ES(pop16());
L1585:
    /* 1585  pop	ds */
    SET_DS(pop16());
L1586:
    /* 1586  pop	si */
    SI = pop16();
L1587:
    /* 1587  pop	di */
    DI = pop16();
L1588:
    /* 1588  pop	bp */
    BP = pop16();
L1589:
    /* 1589  pop	dx */
    DX = pop16();
L158A:
    /* 158A  pop	cx */
    CX = pop16();
L158B:
    /* 158B  pop	bx */
    BX = pop16();
L158C:
    /* 158C  pop	ax */
    AX = pop16();
L158D:
    /* 158D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L158E: /* _text_glyph_setup */
    /* 158E  call	near ptr _text_glyph_buf_clear */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x155F), 0x1591)) != 0) return c;
L1591:
    /* 1591  call	near ptr _font_glyph_ptr */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x14D3), 0x1594)) != 0) return c;
L1594:
    /* 1594  mov	al,es:[di+2] */
    AL = rb(pES, DI + 0x2);
L1598:
    /* 1598  mov	bl,es:[di+FONT_HEIGHT] */
    BL = rb(pES, DI + 0x3);
L159C:
    /* 159C  mov	bh,[si] */
    BH = rb(pDS, SI);
L159E:
    /* 159E  mov	cl,bh */
    CL = BH;
L15A0:
    /* 15A0  add	bh,es:[di+FONT_SPACING] */
    BH = (uint8_t)(BH + rb(pES, DI + 0x4));
L15A4:
    /* 15A4  mov	dl,[si+1] */
    DL = rb(pDS, SI + 0x1);
L15A7:
    /* 15A7  mov	dh,[si+2] */
    DH = rb(pDS, SI + 0x2);
L15AA:
    /* 15AA  add	si,GLYPH_HEADER_SIZE */
    SI = add16(SI, 0x3, 0);
L15AD:
    /* 15AD  push	ds */
    push16(asm_ds);
L15AE:
    /* 15AE  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L15B1:
    /* 15B1  mov	ds,bp */
    SET_DS(BP);
L15B3:
    /* 15B3  mov	es,bp */
    SET_ES(BP);
L15B5:
    /* 15B5  mov	bp,offset DGROUP:_text_fg_planes */
    BP = 0x68A6;
L15B8:
    /* 15B8  mov	di,offset DGROUP:_text_glyph_buf */
    DI = 0x68B6;
L15BB:
    /* 15BB  pop	ds */
    SET_DS(pop16());
L15BC:
    /* 15BC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L15BD: /* _text_glyph_edge_mask */
    /* 15BD  push	ax */
    push16(AX);
L15BE:
    /* 15BE  push	bx */
    push16(BX);
L15BF:
    /* 15BF  push	cx */
    push16(CX);
L15C0:
    /* 15C0  push	dx */
    push16(DX);
L15C1:
    /* 15C1  push	bp */
    push16(BP);
L15C2:
    /* 15C2  push	di */
    push16(DI);
L15C3:
    /* 15C3  push	si */
    push16(SI);
L15C4:
    /* 15C4  push	ds */
    push16(asm_ds);
L15C5:
    /* 15C5  push	es */
    push16(asm_es);
L15C6:
    /* 15C6  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L15C8:
    /* 15C8  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L15CA:
    /* 15CA  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L15CC:
    /* 15CC  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L15CE:
    /* 15CE  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L15D0:
    /* 15D0  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L15D2:
    /* 15D2  add	di,cx */
    DI = (uint16_t)(DI + CX);
L15D4:
    /* 15D4  mov	cl,bh */
    CL = BH;
L15D6:
    /* 15D6  and	cl,7 */
    CL = (uint8_t)(CL & 0x7);
L15D9:
    /* 15D9  xor	al,al */
    AL = logic8((uint8_t)(AL ^ AL));
L15DB:
    /* 15DB  jcxz	short edge_done */
    if (!CX) goto L15FC;
L15DD: /* edge_mask_bit */
    /* 15DD  stc */
    CF = 1;
L15DE:
    /* 15DE  rcr	al,1 */
    AL = rcr8(AL, 1);
L15E0:
    /* 15E0  loop	edge_mask_bit */
    if (--CX) goto L15DD;
L15E2:
    /* 15E2  mov	cx,4 */
    CX = 0x4;
L15E5: /* edge_row */
    /* 15E5  cmp	bl,0 */
    sub8(BL, 0x0, 0);
L15E8:
    /* 15E8  je	short edge_done */
    if (ZF) goto L15FC;
L15EA:
    /* 15EA  dec	bl */
    BL = (uint8_t)(BL - 1);
L15EC: /* edge_plane */
    /* 15EC  and	es:[di],al */
    wb(pES, DI, (uint8_t)(rb(pES, DI) & AL));
L15EF:
    /* 15EF  inc	di */
    DI = (uint16_t)(DI + 1);
L15F0:
    /* 15F0  loop	edge_plane */
    if (--CX) goto L15EC;
L15F2:
    /* 15F2  mov	cx,4 */
    CX = 0x4;
L15F5:
    /* 15F5  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L15F7:
    /* 15F7  add	di,8 */
    DI = (uint16_t)(DI + 0x8);
L15FA:
    /* 15FA  jmp	edge_row */
    goto L15E5;
L15FC: /* edge_done */
    /* 15FC  pop	es */
    SET_ES(pop16());
L15FD:
    /* 15FD  pop	ds */
    SET_DS(pop16());
L15FE:
    /* 15FE  pop	si */
    SI = pop16();
L15FF:
    /* 15FF  pop	di */
    DI = pop16();
L1600:
    /* 1600  pop	bp */
    BP = pop16();
L1601:
    /* 1601  pop	dx */
    DX = pop16();
L1602:
    /* 1602  pop	cx */
    CX = pop16();
L1603:
    /* 1603  pop	bx */
    BX = pop16();
L1604:
    /* 1604  pop	ax */
    AX = pop16();
L1605:
    /* 1605  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1606: /* text_char_cga */
    /* 1606  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1607: /* _text_char_planar */
    /* 1607  call	near ptr _text_glyph_setup */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x158E), 0x160A)) != 0) return c;
L160A:
    /* 160A  cmp	cl,0 */
    sub8(CL, 0x0, 0);
L160D:
    /* 160D  jne $+5 */
    if (!ZF) goto L1612;
L160F:
    /* 160F  jmp	char_done */
    goto L16DD;
L1612: /* char_build */
    /* 1612  push	ax */
    push16(AX);
L1613:
    /* 1613  call	near ptr _text_glyph_edge_mask */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x15BD), 0x1616)) != 0) return c;
L1616:
    /* 1616  mov	al,8 */
    AL = 0x8;
L1618:
    /* 1618  mul	dh */
    mul8(DH);
L161A:
    /* 161A  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L161C:
    /* 161C  add	di,ax */
    DI = (uint16_t)(DI + AX);
L161E:
    /* 161E  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L1620:
    /* 1620  dec	cl */
    CL = (uint8_t)(CL - 1);
L1622:
    /* 1622  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L1624:
    /* 1624  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L1626:
    /* 1626  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L1628:
    /* 1628  inc	cx */
    CX = (uint16_t)(CX + 1);
L1629:
    /* 1629  mov	dh,cl */
    DH = CL;
L162B:
    /* 162B  push	bx */
    push16(BX);
L162C: /* char_row */
    /* 162C  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L162F:
    /* 162F  je	short char_rows_done */
    if (ZF) goto L168A;
L1631:
    /* 1631  dec	dl */
    DL = (uint8_t)(DL - 1);
L1633:
    /* 1633  push	di */
    push16(DI);
L1634:
    /* 1634  push	dx */
    push16(DX);
L1635: /* char_byte */
    /* 1635  mov	al,[si] */
    AL = rb(pDS, SI);
L1637:
    /* 1637  mov	bl,al */
    BL = AL;
L1639:
    /* 1639  mov	bh,al */
    BH = AL;
L163B:
    /* 163B  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L163F:
    /* 163F  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L1641:
    /* 1641  mov	dx,ax */
    DX = AX;
L1643:
    /* 1643  mov	ax,es:[bp+2] */
    AX = rw(pES, BP + 0x2);
L1647:
    /* 1647  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L1649:
    /* 1649  or	dx,ax */
    DX = (uint16_t)(DX | AX);
L164B:
    /* 164B  or	dh,dl */
    DH = (uint8_t)(DH | DL);
L164D:
    /* 164D  mov	dl,dh */
    DL = DH;
L164F:
    /* 164F  not	dx */
    DX = (uint16_t)~DX;
L1651:
    /* 1651  cmp	dx,-1 */
    sub16(DX, 0xFFFF, 0);
L1654:
    /* 1654  je	short char_byte_clear */
    if (ZF) goto L1672;
L1656:
    /* 1656  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L165A:
    /* 165A  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L165C:
    /* 165C  and	es:[di],dx */
    ww(pES, DI, (uint16_t)(rw(pES, DI) & DX));
L165F:
    /* 165F  or	es:[di],ax */
    ww(pES, DI, (uint16_t)(rw(pES, DI) | AX));
L1662:
    /* 1662  mov	ax,es:[bp+2] */
    AX = rw(pES, BP + 0x2);
L1666:
    /* 1666  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L1668:
    /* 1668  and	es:[di+2],dx */
    ww(pES, DI + 0x2, (uint16_t)(rw(pES, DI + 0x2) & DX));
L166C:
    /* 166C  or	es:[di+2],ax */
    ww(pES, DI + 0x2, (uint16_t)(rw(pES, DI + 0x2) | AX));
L1670:
    /* 1670  jmp	short char_byte_next */
    goto L167B;
L1672: /* char_byte_clear */
    /* 1672  not	bx */
    BX = (uint16_t)~BX;
L1674:
    /* 1674  and	es:[di],bx */
    ww(pES, DI, (uint16_t)(rw(pES, DI) & BX));
L1677:
    /* 1677  and	es:[di+2],bx */
    ww(pES, DI + 0x2, (uint16_t)(rw(pES, DI + 0x2) & BX));
L167B: /* char_byte_next */
    /* 167B  inc	si */
    SI = (uint16_t)(SI + 1);
L167C:
    /* 167C  add	di,4 */
    DI = (uint16_t)(DI + 0x4);
L167F:
    /* 167F  loop	char_byte */
    if (--CX) goto L1635;
L1681:
    /* 1681  pop	dx */
    DX = pop16();
L1682:
    /* 1682  mov	cl,dh */
    CL = DH;
L1684:
    /* 1684  pop	di */
    DI = pop16();
L1685:
    /* 1685  add	di,8 */
    DI = (uint16_t)(DI + 0x8);
L1688:
    /* 1688  jmp	char_row */
    goto L162C;

    /* the box: x = _text_x (before the advance), y = _text_y - the value pushed above (font byte +2),
       BH = advance, BL = font height */
L168A: /* char_rows_done */
    /* 168A  pop	bx */
    BX = pop16();
L168B:
    /* 168B  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L168E:
    /* 168E  mov	ds,ax */
    SET_DS(AX);
L1690:
    /* 1690  pop	dx */
    DX = pop16();
L1691:
    /* 1691  xor	dh,dh */
    DH = (uint8_t)(DH ^ DH);
L1693:
    /* 1693  neg	dx */
    DX = (uint16_t)-DX;
L1695:
    /* 1695  add	dx,ds:_text_y */
    DX = (uint16_t)(DX + rw(pDS, 0x6944));
L1699:
    /* 1699  mov	ax,ds:_text_x */
    AX = rw(pDS, 0x6942);
L169C:
    /* 169C  add	byte ptr ds:_text_x,bh */
    wb(pDS, 0x6942, add8(rb(pDS, 0x6942), BH, 0));
L16A0:
    /* 16A0  jae	short char_clip */
    if (!CF) goto L16A8;
L16A2:
    /* 16A2  add	word ptr ds:_text_x,100h */
    ww(pDS, 0x6942, (uint16_t)(rw(pDS, 0x6942) + 0x100));
L16A8: /* char_clip */
    /* 16A8  call	near ptr _text_clip_test */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x1530), 0x16AB)) != 0) return c;
L16AB:
    /* 16AB  jb	short char_done */
    if (CF) goto L16DD;
L16AD:
    /* 16AD  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L16AF:
    /* 16AF  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L16B1:
    /* 16B1  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L16B3:
    /* 16B3  mov	cx,dx */
    CX = DX;
L16B5:
    /* 16B5  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L16B7:
    /* 16B7  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L16B9:
    /* 16B9  add	cx,dx */
    CX = (uint16_t)(CX + DX);
L16BB:
    /* 16BB  mov	dx,ax */
    DX = AX;
L16BD:
    /* 16BD  and	dx,7 */
    DX = (uint16_t)(DX & 0x7);
L16C0:
    /* 16C0  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L16C2:
    /* 16C2  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L16C4:
    /* 16C4  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L16C6:
    /* 16C6  add	ax,cx */
    AX = (uint16_t)(AX + CX);
L16C8:
    /* 16C8  dec	bh */
    BH = (uint8_t)(BH - 1);
L16CA:
    /* 16CA  shr	bh,1 */
    BH = (uint8_t)(BH >> 1);
L16CC:
    /* 16CC  shr	bh,1 */
    BH = (uint8_t)(BH >> 1);
L16CE:
    /* 16CE  shr	bh,1 */
    BH = (uint8_t)(BH >> 1);
L16D0:
    /* 16D0  inc	bh */
    BH = (uint8_t)(BH + 1);
L16D2:
    /* 16D2  mov	cl,bh */
    CL = BH;
L16D4:
    /* 16D4  mov	ch,bl */
    CH = BL;
L16D6:
    /* 16D6  mov	bl,2 */
    BL = 0x2;
L16D8:
    /* 16D8  mov	bh,28h */
    BH = 0x28;
L16DA:
    /* 16DA  call	near ptr _text_glyph_blit */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x148E), 0x16DD)) != 0) return c;
L16DD: /* char_done */
    /* 16DD  call	_text_char_end_nop */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x065F), 0x16E0)) != 0) return c;
L16E0:
    /* 16E0  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L16E1: /* text_char_mcga */
    /* 16E1  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L16E2: /* text_char_tandy */
    /* 16E2  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
