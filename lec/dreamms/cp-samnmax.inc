//
// copy protection script for Sam & Max Hit the Road
//

// main screen match
ID_MATCH_RGN = GezVckNcfAA6P@@@@4mAA@@GaAAAAHaGaAAR7HmXX4aSP@@Xs
ID_MATCH_FP = [[[,
    7Q47EhSMcQn1t6KT2DhE@w6jvRPyJS5PsrradsoaEoOm7LtSNqnIMF = S // main page, Sam arrow
    c0mw0hSMcQn1hT5KSDhE@w6jvRPyJS5PsrradsoaEoOm7LtSNqnIMF = M // main page, Max arrow
]]]

// first and second max pages
ID_M1_MATCH_RGN = JqadcvagUpNAAumHDAAXDFadxAAKPEAPXWAnXZzw9uNnsyAtI8N72@@@@ZNMKdARmGNwUMayk
ID_M1_MATCH_FP = xzi7k1h0VhheELTkqXnVDQReQrqP5SPRL#8nn0VqfVXa8GZSFP0Uj4
ID_M2_MATCH_RGN = JJzAAPaIU5my4@@@X4NAA@@K4#AK4@@y4ZAAArzC4ezoplNw9JzeFQAhmNmoURztcpmZ7tzea
ID_M2_MATCH_FP = bplh01qFeNJeKO1naX7GbJ1exwslhSV0GWYnNuZT@VmoHxZS2aIoP4

// first and second sam pages
ID_S1_MATCH_RGN = JCz2aHa@@maAprNHDhN8KtA@@oacKuNgALND2ONHD8AI9@@R7TNdIVzgUxzop5auFNAtcPm4A
ID_S1_MATCH_FP = 9UHi01ZBkWBeMEKGSXjCycpeYzBAdSyKG8YnOhPL@Vxe8u1STI7EH4
ID_S2_MATCH_RGN = KiNAAsAIUMm72XN@@AAgAGalcbaYUgzczlalIrapmvNgp0zlIyNMf0mVxJmsfSNxmRaQAWzT27Acf@@fD
ID_S2_MATCH_FP = GS0RQ1FqMjRePWJFiXualL5e6U8@lShAvD0nJco7bVTmyLlS05FpxT

// where to read the page string
PAGE_STRING_RGN = BAAIA@@LN
PAGE_STRING_COLOR = 9

// answer key
CPANSWERS = [[[|
    =
    S1=TXE|M1=NQI*   // V|V
    S2=VDG|M2=CDL    // V|V
    S3=2NJ|M3=HPW    // V|V
    S4=YZO|M4=SJF    // V|V
    S5=1PB|M5=OGT    // V|V
    S6=30I|M6=BKR    // V|V
    S7=SUH|M7=EYZ    // V|V
    S8=WCA|M8=MUV    // V|V
    S9=FKL|M9=AEG    // V|V
    S10=QRM|M10=WXZ  // V|V
]]]

// map of where objects are
OBJMAP = [[[|
    =
    // leftmost Sam page
    SA=2 94  44
    SB=2 258 19
    SC=2 490 17
    SD=2 610 42
    SE=2 270 55
    SF=2 404 74
    SG=2 530 87
    SH=2 44  139
    SI=2 126 119
    SJ=2 294 159
    SK=2 322 117
    SL=2 432 141
    SM=2 600 139
    SN=2 62  182
    SO=2 168 168
    SP=2 478 166
    // middle Sam page
    SQ=1 74  10
    SR=1 178 20
    SS=1 306 51
    ST=1 542 17
    SU=1 66  41
    SV=1 188 72
    SW=1 434 48
    SX=1 530 77
    SY=1 80  110
    SZ=1 94  165
    S0=1 234 147
    S1=1 406 147
    S2=1 530 164
    S3=1 606 168
    // middle Max page
    MA=1 70  18
    MB=1 242 23
    MC=1 522 21
    MD=1 626 33
    ME=1 86  61
    MF=1 200 72
    MG=1 380 55
    MH=1 534 74
    MI=1 106 106
    MJ=1 214 113
    MK=1 300 104
    ML=1 400 120
    MM=1 320 143
    MN=1 560 147
    MO=1 40  171
    MP=1 130 171
    MQ=1 280 179
    MR=1 430 165
    MS=1 610 176
    // rightmost Max page
    MT=2 340 80
    MU=2 500 16
    MV=2 430 72
    MW=2 530 78
    MX=2 430 118
    MY=2 550 141
    MZ=2 430 157
]]]

$(include font-samnmax.inc)

script[cp]:
    condition = is_game() && file_size("$$(rootpath)\\MONSTER.SOU") < 100000000
    code = [[[$(CRLF)
        cpactive = "";

        func update()
        {
            // activate the protection?
            sm = scraper_match("$(ID_MATCH_RGN)", "$(ID_MATCH_FP)", MF_MOUSE);
            if (sm)
            {
                // get the page number
                str = scraper_string("$(PAGE_STRING_RGN)", "samnmax", $(PAGE_STRING_COLOR));
                len = strlen(str);
                page = 0;
                for (i = 0; i < len; i++)
                {
                    ch = ord(substr(str, i, 1));
                    if (ch >= 0x30 && ch <= 0x39)
                    {
                        page = int(substr(str, i, 2));
                        break;
                    }
                }

                // if we got legit values, go into the active state
                if (page)
                {
                    nomatch = 0;

                    // get final values
                    items = strmap(sm + page, "$(CPANSWERS)");
                    item1 = sm + substr(items, 0, 1);
                    item2 = sm + substr(items, 1, 1);
                    item3 = sm + substr(items, 2, 1);

                    // compute value
                    prefix = "!!lec\\snm-";
                    suffix = ".png@200!!";
                    value = prefix + item1 + suffix + "   " +
                            prefix + item2 + suffix + "   " +
                            prefix + item3 + suffix;

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: page " + page);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            script_run_async("cpauto", sm, item1, item2, item3);

                        // show the overlay image
                        prefix = "!!lec\\snm-";
                        suffix = ".png@200!!";
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", (substr(items, -1) == "*") ? -1 : 1, "Select :   " + value);
                    }
                }
            }

            // deactivate the protection?
            if (cpactive != "")
            {
                matchm1 = scraper_match("$(ID_M1_MATCH_RGN)", "$(ID_M1_MATCH_FP)", MF_MOUSE);
                matchm2 = scraper_match("$(ID_M2_MATCH_RGN)", "$(ID_M2_MATCH_FP)", MF_MOUSE);
                matchs1 = scraper_match("$(ID_S1_MATCH_RGN)", "$(ID_S1_MATCH_FP)", MF_MOUSE);
                matchs2 = scraper_match("$(ID_S2_MATCH_RGN)", "$(ID_S2_MATCH_FP)", MF_MOUSE);

                // allow for a frame or two of transition between pages, so track 'nomatch' failures
                nomatch = (sm || matchm1 || matchm2 || matchs1 || matchs2) ? 0 : nomatch + 1;
                if (nomatch > 2)
                {
                    overlay_hide("cpoverlay");
                    cpactive = "";
                    echo("Deactivating copy protection");
                }
            }
        }

        func cpauto(sm, item1, item2, item3)
        {
            input_lockout(true);
            sleep(1000);

            // look up object positions
            objmap = "$(OBJMAP)";
            item1pos = strmap(item1, objmap);
            item2pos = strmap(item2, objmap);
            item3pos = strmap(item3, objmap);

            // click to first page
            if (sm == "S")
                mouse_move_abs(52, 10);
            else
                mouse_move_abs(582, 11);
            mouse_click(0);
            sleep(250);

            // click first page items
            if (int(item1pos) == 1) { mouse_move_abs(substr(item1pos, 2), substr(item1pos, 6)); mouse_click(0); sleep(250); }
            if (int(item2pos) == 1) { mouse_move_abs(substr(item2pos, 2), substr(item2pos, 6)); mouse_click(0); sleep(250); }
            if (int(item3pos) == 1) { mouse_move_abs(substr(item3pos, 2), substr(item3pos, 6)); mouse_click(0); sleep(250); }

            // handle second page if we need to
            if (int(item3pos) == 2)
            {
                // click to second page
                if (sm == "S")
                    mouse_move_abs(40, 180);
                else
                    mouse_move_abs(444, 10);
                mouse_click(0);
                sleep(250);

                // click second page items
                if (int(item1pos) == 2) { mouse_move_abs(substr(item1pos, 2), substr(item1pos, 6)); mouse_click(0); sleep(250); }
                if (int(item2pos) == 2) { mouse_move_abs(substr(item2pos, 2), substr(item2pos, 6)); mouse_click(0); sleep(250); }
                if (int(item3pos) == 2) { mouse_move_abs(substr(item3pos, 2), substr(item3pos, 6)); mouse_click(0); sleep(250); }

                // click back to first page
                if (sm == "S")
                    mouse_move_abs(380, 10);
                else
                    mouse_move_abs(110, 10);
                mouse_click(0);
                sleep(250);
            }

            // click back to main page
            if (sm == "S")
                mouse_move_abs(416, 13);
            else
                mouse_move_abs(26, 83);
            mouse_click(0);
            sleep(250);

            // final push
            mouse_move_abs(336, 73);
            mouse_click(0);
            sleep(500);
            input_lockout(false);
        }
    ]]]
end
