//
// copy protection script for Secret of Monkey Island
//

// regions and fingerprints for matching the copy protection screen
SCREEN_MATCH_RGN = DAAOa@@@@AAqP@@0fYmQpqmnD
SCREEN_MATCH_FP = [[[,
    tN556eUxmIv01uoTI8xRl9L0GxPxD4RTMxeNdZC8F#va0O35#@@W5T // Hercules mode (EGA)
    oaSFmfdM0bP0hcOGg9pZ9PH04t4hL4vYw4eNVZrjN@owYKz4HRFi9S // CGA/Tandy/EGA/MCGA/VGA mode (EGA/VGA)
    FinmWfRnKOj0MfrOg9K1h4L05GuTv4ju1PON213UB@6RhvH4LnAVtS // EGA mode (VGA)
]]]

// regions and colors for grabbing the strings
STRING_RGN = CAAC4@@HXAAHs@@MK
STRING_COLOR = $(STRING_COLOR_$(CPID))
STRING_COLOR_HRC16 = 5          // assumes transform=1
STRING_COLOR_CGA16 = 2
STRING_COLOR_TAN16 = [ 0x30, 0x03 ] // MCGA/VGA needs 0x30 as well as 0x03
STRING_COLOR_EGA256 = 0x33         // assumes transform=1
STRING_COLOR_VGA256 = [ 0x30, 0x03 ]

// top face fingerprints
FACETOP_MATCH_RGN = BczR7macK
FACETOP_MATCH_FP = [[[,
    // Hercules mode (EGA)
    UI@fyeQqcpT1qKqKI8kF1ZD1rZLxv5brhbqMFajHZ#@nKv@5MvZ5pT = 2
    usK3ye#HVTH1Zy#Ms81ug2@1Vk6X@5hdObeMj@p65#7pJq34flWz5T = 3
    7tCV#e@tlTv05u8mc8qQveT1iBqzD4jCO26M8O4AZ#F#ZEX4W0cj5T = 5
    HeZGSegGeDH10A2os8FoRT71runFz5VBKMGMhOi#N#lZslz44KPI5S = 6
    qnoy6eRutif14BomI8ZrkHP1tAs6j5P5wFuM@ugDZ#kU#gj4fiePRT = 7
    y#ca#eJwdan1zu@4k8KakYL13Uciv4jrw0WM#vi4t#incHr5UEkY9S = 8
    wXY5CeDcM5@1bdpes8LjSQf1vjR2T4ff#dCMVyBqt#tVhxv4h4@xBS = 9
    uDO4qe2cfbn1bdpes8o9mKz1SjSar4T3YvaMAIZ7J#K#lKf456TL9T = 12
    buZzWeAgb9r1K5CeA83Vg0v1jbB6z4DxOQKMRnVsh@cQneT4rbsuZT = 13

    // CGA mode (EGA)
    p3F0efYSYFf0X1Qhk9wFjrr0wE4VT7L0FGCNR7wJB8FWdWr5kaPdlR = 2
    5NnIOfl@gwb03lZ009lTQ#T1#LWYP7DCmgGMS#Gix#gRg7b6BP2OdT = 3
    zcgk2fbZ3uH0dtzjo9jrFbP1xdN4X7rO#oiMpMfd18gAoHD42@PGFR = 5
    aLDAqeuibiL3LRPUo#XraEb149kNj7C1Qc#Oabbn9#kkEOb6q9yURQ = 6
    yUc7OfpT21@0W8opg9jarnn1P2w575mqHoqM@WtYF8tPvnH5On87BR = 7
    mV4t#fZWJn@0g@5YY9mGkUn2@7WRb605TsaOkrF6h#oAjYj4DRPZBT = 8
    vGNhmfZrZvf0Ts#DQ9aHxDP3ZA3MH7gOa5qMVD9t9934RpL6x0@xhT = 9
    uW11qf4y6rP0ynoeo96HknD1qER1v6S872eMPKjPR9LI6gT7PEW@5Q = 12
    NjriWfxys0v0Du5BU9A#Ki@3I@lfH6CjmdyOcJgKp#tQXbz6o4TxRT = 13

    // Tandy/EGA/MCGA/VGA modes (EGA)
    p3F0efYSYFf0X1Qhk9n7qBD0NQgkbxVCwiqN4c9412Cp1jv@twl4tb = 2
    Re6rqf709Hf0eJ3so90wVnn1D7Mxn9V#b8aMrnoU5601Rnj1Y9rGhX = 3
    oGL9yfpeQf70O2OH89pKrB71jZ0Sz@XWUGWMPYC7p2ijhKr3@prodb = 5
    1dJumeXGUMr9EjEJ805L@mL1CyiwjxCWt6WEVlnG96ImYw31U@PeJf = 6
    Iyz3#fSDwrb0fkOYM9Fztyb1Q#TAD5rnyFyMlWkVZ224ttH59pWwJb = 7
    01mhifyvwrX0ojxaU96sHqjyfccAfyQd3qaEEcPVt5gAXc@6U6rI9T = 8
    5llgCfS1JY@0JiCLk9JMTan9fnr5nxl7duaMqvGTRyFMB@v17yLBhV = 9
    uW11qfhEtMf05JB5k90Mqmf1fgxe3#iQPDOMOKCTVxX62#3xwkelZc = 12
    vrHNmf5Am#r0X2Vc89zINkD9lgOL3#0jGq#IJ9wcN6LFgL@1Udd6hT = 13

    // EGA mode (VGA)
    4ckzSfJ55CT0Gexmo9DuqGv0p9K6@xja7fKN489yx2nl5xD9Zl1rNb = 2
    8NAR6ff7QS70CtsCA9H9sYLx@6dVzxu@PwuI8f4FN4d6v6P1p8l2RV = 3
    7mh5mfU3lDL01JZR09MaX8X3mAwKz#5fXLaPg59S123N1GD3Lf6LlT = 5
    r3TE6eP9b9f9xxsU07eVtUv1cBM9nxlemxOLkuP1R#CQTQ35lcT4xV = 6
    7DdKuf3Awq@0byN6E9oI5gj1J1eBv58XUhWMLTMLZ#65Wjf5qlK35T = 7
    wNKEmfWIkTz0K#ucE9lrFFL9O2iAfyV0eKiEx5IW55We68r66sN@NT = 8
    1ay8KfnPVTT0x7RHw9iRQuH9aDjTbxHkQo2MYHoYtyIa8ED1SCJmVT = 9
    H0lHSf5bkhL0YNG1g9WZf8j1yv0u72i6RSSM#3NdZ5mIoo3xjJl9tU = 12
    K1DsqfGhkHL0FCI6U9IaonjxOLWN7#K81hmIop5bJ4u9I#T1IT3jtT = 13

    // MCGA/VGA (VGA)
    p3F0efYSYFf0X1Qhk9n7qBD0NQgkbxVCwiqNPsBXx2oecED2GN2exb = 2
    yzU06fpIALf0xPJvs9SpFIX#M#TQP2bHbyKHt6iJZx5UMVn11VVGxc = 3
    a1TOOfpGOM30LwpeM9cYYJ36laRXv2b6MCCDXeYcN2gDopr3BfaJpc = 5
    SvwFOe8otKT#MrsrI3NVsw@1mhNcL0t7PTeBA3neFxR7JV72oI#Upc = 6
    Iyz3#fSDwrb0fkOYM9UwI8@1S6BZb5DyI8KMFtwhlz@@Ywj5Czx5Ne = 7
    YDvnSfc0BPL0W#14c9B1qbH9MmEbn2JF1diENpZ2x5TmoHX6CWn29T = 8
    31AxufIlmjj0JiCLk93K1WD9RgkFr0YmM#eMuvYX9x9K0NX2PGxCRc = 9
    oj5KmfPNFNH0ZhPgw9#fwK31#R#kPwvTTZCM988tt9hNh43xuyiWJQ = 12
    vrHNmfwgElb0rFABU95rlb7@6Ad2L#SpKd#IcluYpxA8CR32gb@g1e = 13
]]]

FACEBOT_MATCH_RGN = Bczcfmamu
FACEBOT_MATCH_FP = [[[,
    // Hercules mode (EGA)
    dx7LOe93HuX1SgR2A8f9a331UsMGX5XI2Z#Mv2UoJ#O894T5Mzf7BT = 1
    bK@Wmf73kmj15Lo9w8Cgi0X1pb9HX5DZfniMeph2h#QjiCT5Ol0RZT = 2
    q1W0afdm1U302#jdY81verr1VZ0qv4wmauGMv2UoJ#gdqPD5Mzf7BT = 6
    PApameDJj6n0MHS1c8NyX071WKnOr4CDrjGMv2UoJ#sTkO35@b5wFT = 7
    5bOY#ehoN0b1reVKc9lJUUz1Q4mfT5@HgYeMv2UoJ#pTa3n5Mzf7BT = 9
    ft252fS43ZT0m@hxY9YKg8z1uVcgP49JM8eMv2UoJ#h3aUr5Mzf7BT = 10
    DgqZueAn0b70v00LE9gnhY@1rcugX5r2maeMv2UoJ##ai7H5Mzf7BT = 11
    KLkoaf@XHKX0elQz09ANLXD0T0xcb5NG4PWMv2UoJ#mKeOn5Mzf7BT = 12
    CH4j#ep#RnX0spbI89ZpHXv19Rhsz5t9O@GMibyD5#PBJnn5TCFz5T = 13

    // CGA mode (EGA)
    7hTeOfEukTD36A@I48#fwtP0luOrP6cRs4CNuqP5J@F@dVz4NvEqBS = 1
    R#6jqd0ZOdv12Pyi0@FwDUL2D#Kl75V56eKMVxDtZ@CaWVn4Cxt7NS = 2
    BD9oaeBWDzP1sEjlg8SXpd@0cizuH6Bq9UqNuqP5J@iOZCP4NvEqBS = 6
    qp4tGe1ClOj1AlAPg8AKfnn1rQ8JL6XgUKaMuqP5J@iOZCP4NvEqBS = 7
    TN5jqezLBGb263y@c8ehNy30dCqQv5jYDK2NuqP5J@a6Kb74QoXcpS = 9
    WrnBaejc@tv195ghE8TM6Db1tm2nP5K26mSMuqP5J@bPs6n4NvEqBS = 10
    mjHsGeCLz5P17yuHc8Uq6Jz0T58hn54nZzONuqP5J@WVlGr4NvEqBS = 11
    @ZPOmeT7UN70hw3X49OK4gb1zdK8D5Fodv#NuqP5J@EFbWf4NvEqBS = 12
    Ia3xueOT#Qn2jZ@hs@3Uf0v16Z@5v5lGZtiMbJbj9@JHKX34nM5w9S = 13

    // Tandy/EGA/MCGA/VGA modes (EGA)
    HkImmfeV4Rb9LBHrE8WT#XL0R7ecz2VKL3WNuqP5J@F@dVz4NvEqBS = 1
    5MKFqS2@A0H1zy@UowM677v5oZB@@9dCubeIo4dUZ@FP0y347WcqBS = 2
    3CAdGYk#mzP1iFir87MdPRD03NNT31Si9OWNuqP5J@iOZCP4NvEqBS = 6
    9rfieebs#ObxEU#RI8QOMLb1NcCcD1rqWqWMuqP5J@iOZCP4NvEqBS = 7
    @HGJqeGBz1b5gKSXo8FOglz0cubxH#6App#NuqP5J@Fxsun4QoXcpS = 9
    HMnRKYQGPbLxtpz888E3cmX1MuzFL51KPrWMuqP5J@sbEgz4NvEqBS = 10
    xz6b2e5EX@PzVtEHg8aM9PX0jH6bP5d4BaGNuqP5J@WVlGr4NvEqBS = 11
    IR5SuZpenf@#58Mu0@NDc4v1sF0l@5Pv71uNuqP5J@7k4Vf4NvEqBS = 12
    fXVUmaMWxA351Bbrgwp7n3v1J@R3j51S4zuK4go45@69N8H44QXZhS = 13

    // EGA mode (VGA)
    cR#9mfoJ8W@9rcBYo82rEqb0Prk7z#Zvd#GN2kujZ@Vs2ST4VhlwRS = 1
    HCb4uSWnu2r1QXLwY6w#hVTxWPLrD@Slxk#IhJVmZ@A1V6j4n#V4RS = 2
    qQXASYw5luv1SdpJg7CFxZr0gNOGX1ZTw4ON2kujZ@6A4Yf4VhlwRS = 6
    Ql1AWeKsTivzhsEbM8jJU7z1@91t71IVHYqM2kujZ@6A4Yf4VhlwRS = 7
    qO0zCe4XTAv5FhdQ88e5#zn0wEfab#lqS@CNGWEGp@uptMj48Kva5S = 9
    #hHliYQNZBbz4ga#Q8iD4Hf1dvZk3@olFpeM2kujZ@a@HHr4VhlwRS = 10
    cp7kaePPiELzuxeEQ8x7RiH0NjzYz5RxjHyN2kujZ@h08Br4VhlwRS = 11
    r@35iZvpxEf#0DIlA@uVyb31SkApP59ilW2N2kujZ@RXneT4VhlwRS = 12
    DRLiOaKcJTX5mBhxs6LJCij1w9st3592dk#MM69VF@CRUhj4dfW4dS = 13

    // MCGA/VGA modes (VGA)
    ANyzmfoO6Z39JzzGg8uWVJv0QXkLn#6w2OWNuqP5J@F@dVz4NvEqBS = 1
    qzfsSROxFGz4Xjfqwx0aPPb7L9FhT2VBGqWDz#mIJ@EW9K34GBxURS = 2
    ezWXSYj@@Yz1FIriQ7MdPRD0pahuX2Si9OWNuqP5J@iOZCP4NvEqBS = 6
    fSZ7yV8s3FX6a8qHM8J13Db#rJslX2XUe1yHuqP5J@iOZCP4NvEqBS = 7
    w2OaieI6R2b5dITfk8TPgEL0tDPoH#eOxDCNmRJUp@8VgXb43fCgJS = 9
    c@hp#YbYWLr4VJ6xg8#xoWf1cSR5f0B1MwiMuqP5J@1BXEr4NvEqBS = 10
    vFN46enIhtD4xElfI8SqsBj0w5PFD5O2sL6NuqP5J@WVlGr4NvEqBS = 11
    XN@VqZPysnz#xcp8g@0IGDj1cFMSD5Z8SZeNuqP5J@7k4Vf4NvEqBS = 12
    2W2kqRfQQjP6NLHmAzhwKfj1cOKA@5vAh7WDwIF89@N@Izf493Vz1S = 13
]]]

// values from the wheel
CPVALS = [[[|
    =
    ANT0=1694|ANT1=1632|ANT2=1668|ANT3=1703|ANT4=1726|ANT5=1564|ANT6=1615|ANT7=1599
        ANT8=1669|ANT9=1660|ANT10=1687|ANT11=1710|ANT12=1651|ANT13=1679|ANT14=1719
    BAR0=1614|BAR1=1563|BAR2=1649|BAR3=1693|BAR4=1577|BAR5=1678|BAR6=1686|BAR7=1597
        BAR8=1718|BAR9=1658|BAR10=1702|BAR11=1725|BAR12=1630|BAR13=1709|BAR14=1594
    JAM0=1684|JAM1=1628|JAM2=1643|JAM3=1559|JAM4=1573|JAM5=1708|JAM6=1701|JAM7=1724
        JAM8=1667|JAM9=1691|JAM10=1685|JAM11=1613|JAM12=1580|JAM13=1723|JAM14=1717
    MON0=1662|MON1=1655|MON2=1646|MON3=1671|MON4=1611|MON5=1672|MON6=1562|MON7=1721
        MON8=1666|MON9=1673|MON10=1670|MON11=1692|MON12=1656|MON13=1567|MON14=1674
    NEB0=1716|NEB1=1584|NEB2=1551|NEB3=1627|NEB4=1707|NEB5=1688|NEB6=1699|NEB7=1568
        NEB8=1705|NEB9=1579|NEB10=1585|NEB11=1665|NEB12=1706|NEB13=1506|NEB14=1722
    STK0=1664|STK1=1566|STK2=1592|STK3=1654|STK4=1635|STK5=1639|STK6=1695|STK7=1704
        STK8=1711|STK9=1609|STK10=1681|STK11=1712|STK12=1542|STK13=1565|STK14=1720
    TOR0=1682|TOR1=1601|TOR2=1619|TOR3=1680|TOR4=1621|TOR5=1652|TOR6=1689|TOR7=1713
        TOR8=1697|TOR9=1696|TOR10=1624|TOR11=1604|TOR12=1653|TOR13=1641|TOR14=1690
]]]

$(include font-somi.inc)
$(include font-somi-herc.inc)

script[cp]:
    condition = is_game() && is_dos() && !$(UTALKIE) && !$(CD)
    code = [[[$(CRLF)
        cpactive = "";
        last_string = "";

        // Hercules/EGA256 need the half-width transform to filter out dither patterns
        transform = ("$(CPID)" == "HRC16" || "$(CPID)" == "EGA256") ? 1 : 0;

        // Hercules needs a different font
        font = ("$(CPID)" == "HRC16") ? "somiherc" : "sominew";

        func update()
        {
            // activate the protection?
            match = scraper_match("$(SCREEN_MATCH_RGN)", "$(SCREEN_MATCH_FP)", 1);
            if (match)
            {
                // get top/bottom images
                top = int(scraper_match("$(FACETOP_MATCH_RGN)", "$(FACETOP_MATCH_FP)", 1));
                bot = int(scraper_match("$(FACEBOT_MATCH_RGN)", "$(FACEBOT_MATCH_FP)", 1));

                // identify the port
                str = scraper_string("$(STRING_RGN)", font, $(STRING_COLOR), transform);
                port = (strstr(str, "Antigua")    != -1) ? "ANT" :
                       (strstr(str, "Barbados")   != -1) ? "BAR" :
                       (strstr(str, "Jamaica")    != -1) ? "JAM" :
                       (strstr(str, "Montserrat") != -1) ? "MON" :
                       (strstr(str, "Nebraska")   != -1) ? "NEB" :
                       (strstr(str, "St.Kitts")   != -1) ? "STK" :
                       (strstr(str, "Tortuga")    != -1) ? "TOR" : "";
                if (str != last_string)
                {
                    last_string = str;
                    echo("String = " + str + "; port = " + port);
                    echo("Top = " + scraper_fingerprint("$(FACETOP_MATCH_RGN)", 1) + " = " + top);
                    echo("Bot = " + scraper_fingerprint("$(FACEBOT_MATCH_RGN)", 1) + " = " + bot);
                }

                // if we got legit values, go into the active state
                if (top && bot && port)
                {
                    // get final values
                    index = (15 + top - bot) % 15,
                    value = strmap(port + index, "$(CPVALS)");

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: top ", top, " bot ", bot, " port ", port);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "Yar! Any pirate knows the correct answer be " + value);
                    }
                }
            }

            // deactivate the protection?
            if (cpactive != "" && !script_running(cpscript) && !match)
            {
                overlay_hide("cpoverlay");
                cpactive = "";
                echo("Deactivating copy protection");
            }
        }

        func cpauto(value)
        {
            input_lockout(true);
            sleep(1000);
            keyboard_type(value);
            sleep(500);
            input_lockout(false);
        }
    ]]]
end
