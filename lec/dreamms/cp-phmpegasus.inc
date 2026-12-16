//
// copy protection script for PHM Pegasus
//

ID_STRING_RGN = $(ID_STRING_RGN_$(CPID))
ID_STRING_RGN_HERC = BRyI1uOKT
ID_STRING_RGN_4COL = BQAAAwACk
ID_STRING_COLOR = 0 // background

STAT_STRING_RGN = $(STAT_STRING_RGN_$(CPID))
STAT_STRING_RGN_HERC = BAASB@@Tg
STAT_STRING_RGN_4COL = BAAQA@@Sk
STAT_STRING_COLOR = 0 // background

SHIP_MATCH_RGN = $(SHIP_MATCH_RGN_$(CPID))
SHIP_MATCH_RGN_HERC = BY5LOneP0
SHIP_MATCH_RGN_4COL = BTaD2smMK
SHIP_MATCH_FP = [[[,
    // Hercules images
    LogUmff0ITn0LGEJo8XVckT1AsSDz5ubARuMeI4oR@hafIH4lbwclT = 3
    LogUmfYp6R70ISkT08Tq0aj1JBeMb58UGXyMeI4oR@pqCX74Xy5rtT = 6
    LogUmfnwWnr0GYqeY8M0OqT1l2G8D5fYawKMdemD5@xYszT4yzmlBT = 7
    LogUmfwmp170GYqeY8k0PLv0fmhNn5S4XR2MGUC95@A8WX34GJNs5T = 9

    // 4-color images
    EORbefLvOdr06MEOk9w5b5f1i0#Wj7FthNmNqJvMt@qwEhT4@XWiBS = 3
    EORbefE9tn306MEOk9HrLYL10shMD5uzV0qM3v8h1@cRyHr4EfsGdS = 6
    EORbefhLFI@06MEOk954EyD0P3jBT57yJ0CNMzbQl@QnRLf4wtswdS = 7
    EORbefJoDWn06MEOk9Xf6lr0OPO@b7KZnWaNpPOpB@L80zr4g6pKRS = 9
]]]

STRINGMAP = [[[|
    =
    Whatisthelength=LENGTH
    HowmanyTonsDisplacement=TONS
    Whatisthecruisingspeed=CRUISE
    Whatisthemaximumspeed=MAXIMUM
]]]

// answer key
CPANSWERS = [[[|
    =
    LENGTH1=200|TONS1=500|CRUISE1=8|MAXIMUM1=15
    LENGTH2=250|TONS2=2000|CRUISE2=20|MAXIMUM2=33
    LENGTH3=198|TONS3=900|CRUISE3=15|MAXIMUM3=34
    LENGTH4=88|TONS4=85|CRUISE4=30|MAXIMUM4=40
    LENGTH5=128|TONS5=210|CRUISE5=30|MAXIMUM5=38
    LENGTH6=202|TONS6=670|CRUISE6=14|MAXIMUM6=32
    LENGTH7=75|TONS7=50|CRUISE7=16|MAXIMUM7=30
    LENGTH8=121|TONS8=170|CRUISE8=16|MAXIMUM8=41
    LENGTH9=125|TONS9=90|CRUISE9=15|MAXIMUM9=27
]]]

$(include font-phmpegasus.inc)

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";
        last_ship = "";

        // Hercules needs the half-width transform to filter out dither patterns
        // all modes need the background flag since we specify the background color
        transform = ("$(CPID)" == "HERC") ? 3 : 2;

        func update()
        {
            // activate the protection?
            idstr = scraper_string("$(ID_STRING_RGN)", "phmpegasus", $(ID_STRING_COLOR), transform);
            match = (idstr == "RecognitionDrill");
            if (match)
            {
                // get the ship ID and desired statistic
                ship = scraper_match("$(SHIP_MATCH_RGN)", "$(SHIP_MATCH_FP)");
                statstr = scraper_string("$(STAT_STRING_RGN)", "phmpegasus", $(STAT_STRING_COLOR), transform);
                stat = strmap(statstr, "$(STRINGMAP)");
                if (ship != last_ship)
                {
                    echo("Ship: " + scraper_fingerprint("$(SHIP_MATCH_RGN)") + " = " + ship);
                    last_ship = ship;
                }

                // if we got legit values, go into the active state
                if (ship && stat)
                {
                    // look up the answer
                    value = strmap(stat + ship, "$(CPANSWERS)");

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: ship = " + ship + " stat = " + stat);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "The answer is:   " + value);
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
            keyboard_type(value + "\r");
            input_lockout(false);
        }
    ]]]
end
