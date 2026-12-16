//
// copy protection script
//

// screen identification match
ID_MATCH_RGN = CJaDhZzopmNDh2mop
ID_MATCH_FP = [[[,
    NGxjuXSpkQ3wvyZDU13lQKPw5GU8j9JuqouJx2YPt6T9Ypn945EidS // EGA
    bhm#yX8Kklz2eB26k1xLtrL2fG2Vn7eGGUOPCyCVZ8Gi8Nn7t8JfdS // MCGA/VGA
]]]

// outer character
OUTER_STRING_RGN = BezFxgzIU
INNER_STRING_RGN = BezK4gzNc
HOLE_STRING_RGN = BbzYUfNa4
CURVAL_STRING_RGN = BgaYUiaa4
STRING_COLOR = [ 0xc0, 0x0c ]

// data from wheel
CPVALUEMAP = [[[|
    =
     0=NUNGEN  // A
     1=RGIELO  // B
     2=TAMDLP  // C
     3=ESMGRQ  // D
     4=SAOXHR  // E
     5=SERYIS  // F
     6=CEIWYT  // G
     7=EOIINU  // H
     8=DEGSAV  // I
     9=CGRIEW  // J
    10=SHROOX  // K
    11=HIICOY  // L
    12=SSCRIZ  // M
    13=IEPAT1  // N
    14=SLTRO2  // O
    15=EIILU3  // P
    16=RIIRE4  // Q
    17=RTUAL5  // R
    18=REEBR6  // S
    19=NSLRR7  // T
    20=SOIHE8  // U
    21=HIMOR9  // V
    22=SOLIE0  // W
    23=SLHZUA  // X
    24=TAMOIB  // Y
    25=SAILMC  // Z
    26=SSXIAD  // 1
    27=NRAODE  // 2
    28=NDCHPF  // 3
    29=HAGEPG  // 4
    30=SIRUFH  // 5
    31=HIIVAI  // 6
    32=NLLNBJ  // 7
    33=CILOAK  // 8
    34=WDRDML  // 9
    35=LSUSTM  // 0
]]]

$(include font-indy4-action.inc)

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";

        func update()
        {
            // activate the protection?
            match = scraper_match("$(ID_MATCH_RGN)", "$(ID_MATCH_FP)");
            if (match)
            {
                // extract outer/inner values and determine which hole to peek in
                outer = strstr("ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890", scraper_string("$(OUTER_STRING_RGN)", "indy4-action", $(STRING_COLOR)));
                inner = strstr("ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890", scraper_string("$(INNER_STRING_RGN)", "indy4-action", $(STRING_COLOR)));
                hole = int(scraper_string("$(HOLE_STRING_RGN)", "indy4-action", $(STRING_COLOR)));

                // if we got legit values, go into the active state
                if (outer >= 0 && inner >= 0 && hole >= 1 && hole <= 18)
                {
                    // convert hole ID to an offset in the wheel
                    holedelta = int(substr("151012070505030134323028262423211917", (hole - 1) * 2, 2));
                    row = int(substr("023051323032105323", hole - 1, 1));
                    column = (36 + outer - inner + holedelta) % 36;
                    value = substr(strmap(column, "$(CPVALUEMAP)"), row, 1);

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: outer ", outer, " inner ", inner, " hole ", hole);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "The key is:   " + value);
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

            count = strstr("ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890", value);
            while (1)
            {
                curch = scraper_string("$(CURVAL_STRING_RGN)", "indy4-action", $(STRING_COLOR));
                if (!curch) { sleep(100); continue; }
                curval = strstr("ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890", curch);
                //echo("curch = " + curch + "; curval = " + curval + "; count = " + count);
                delta = curval - count;
                if (delta == 0)
                    break;
                if (delta < 0)
                    delta += 36;
                keyboard_type((delta <= 18) ? "`48" : "`50", 150, 100);
            }
            sleep(500);
            keyboard_type("\r", 0, 100);
            input_lockout(false);
        }
    ]]]
end
