//
// copy protection script for Day of the Tentacle
//

// match for the patent screen
ID_MATCH_RGN = DAmuuzz4AAmnsfNuufNopmmuu
ID_MATCH_FP = 7t3v2OPY5znho6DWwsm6l2vlcID13p0mRcScGCzoVu2#GKjp2nNiND

// match for the bottom of the screen when no text is present
NOTEXT_MATCH_RGN = BAz0K4m@@
NOTEXT_MATCH_FP = RJFhqOPGZd@lmPthgsCVL4nllwkPHhJp5fqcat@VVqbEEASXZgZi49

// patent number string
PAT_STRING_RGN = BpzCP#zEz
PAT_STRING_COLOR = 140

// lookup with answers
CP_ANSWERS = [[[|
    =
    10765761=614 // 914
    13988284=124 // 424
    24315792=e22 // b22
    27318976=842 // 242
    31714260=f13 // f13
    36403693=933 // 633
    41526781=a32 // a32
    49389025=b11 // e11
    50174762=c21 // 321
    52314938=323 // c23
    62814670=243 // 843
    66763141=d24 // 724
    71718229=f41 // f41
    78206146=312 // c12
    80046215=634 // 934
    86539614=a13 // a13
]]]

$(include font-dott.inc)

script[cp]:
    condition = is_game() && is_dos() && (file_size("$$(rootpath)\\MONSTER.SOU") < 100000000)
    code = [[[$(CRLF)
        cpactive = "";

        func update()
        {
            // activate the protection?
            match = scraper_match("$(ID_MATCH_RGN)", "$(ID_MATCH_FP)", MF_MOUSE) &&
                   !scraper_match("$(NOTEXT_MATCH_RGN)", "$(NOTEXT_MATCH_FP)", MF_MOUSE);
            if (match && !notext)
            {
                // extract string containing the patent number
                patent = substr(scraper_string("$(PAT_STRING_RGN)", "dott", $(PAT_STRING_COLOR)), -8);
                value = strmap(patent, "$(CP_ANSWERS)");

                // if we got legit values, go into the active state
                if (value)
                {
                    // get raw values for script
                    croutons = int("0x" + substr(value, 0, 1));
                    oil = int(substr(value, 1, 1));
                    vinegar = int(substr(value, 2, 1));

                    // create the string
                    prefix = "!!lec\\dott";
                    suffix = ".png@200!!";
                    value = "According to the patent...    " +
                            "Croutons:  " + prefix + "c" + substr(value, 0, 1) + suffix + "    " +
                            "Oil & Vinegar:  " + prefix + "ov" + substr(value, 1, 2) + suffix;

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: patent ", page, " value ", value);
                        cpactive = value;
                        cpdismiss = 0;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", croutons, oil, vinegar);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", -1, value);
                    }
                }
            }

            // deactivate the protection?
            if (cpactive != "" && !script_running(cpscript))
            {
                // de-glitch by requiring 3 consecutive frames
                cpdismiss = !match ? cpdismiss + 1 : 0;
                if (cpdismiss >= 3)
                {
                    overlay_hide("cpoverlay");
                    cpactive = "";
                    echo("Deactivating copy protection");
                }
            }
        }

        func cpauto(croutons, oil, vinegar)
        {
            input_lockout(true);
            sleep(1000);
            if ((croutons & 1) == 0) { mouse_move_abs(140, 41); mouse_click(0); sleep(250); }
            if ((croutons & 2) == 0) { mouse_move_abs(38, 59);  mouse_click(0); sleep(250); }
            if ((croutons & 4) == 0) { mouse_move_abs(188, 75); mouse_click(0); sleep(250); }
            if ((croutons & 8) == 0) { mouse_move_abs(84, 99);  mouse_click(0); sleep(250); }
            if (oil != 1) { mouse_move_abs(402, 126 - oil * 11); mouse_click(0); sleep(500); }
            if (vinegar != 1) { mouse_move_abs(474, 126 - vinegar * 11); mouse_click(0); sleep(500); }
            mouse_move_abs(620, 190); mouse_click(0); sleep(1000);
            input_lockout(false);
        }
    ]]]
end
