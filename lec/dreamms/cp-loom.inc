//
// copy protection script
//

// screen identification
ID_MATCH_RGN = BMNb20AvD
ID_MATCH_FP = [[[,
    es1DWd#Hn@j1MSlJ88FlxgH2FLJvD5wTCjSMZqii1#ZsW2@5vwUJ5T // CGA
    bwKDqXVJKMj1P8s4w82iHp7851jP75cRETuMWuoZF#hZPe35dJ7VlT // Tandy/EGA/MCGA/VGA
]]]

// image matching
IMAGE_MATCH_RGN = BbNKPkmWu
IMAGE_MATCH_FP = [[[,
    // CGA images
    BfTWuewB91L1bbt1Q8R2jiX322Erb523bL2Oc0Hp9#X5HFX56jTWlT = 1
    bnmWKeLALa@0GDaT48YZz5j1gf9vv6KCtMqPjKxBx#HFqpj752nN1T = 2
    2pN5qexG41r2scmrA8cFvKL1zFhSb5ur36eMeP@9V#oSGSb62sk99T = 3
    KhMWGeyRR#H2tZJtc8bYY#z1Y1aY@5PXQC2PMKsTd##cWpX5f0quZT = 4
    bnmWKeaxHtL0TiFho9@fXPf19@x#L4wyiNWM@sxqF#iuVq342umcZS = 5
    ezWEOeuGyG32jIihk8ATeGP0#O3on4YgPXiMkPNbx#pK4uX6Wb#edT = 6

    // Tandy/EGA/MCGA/VGA images
    zi1cOesfTxv9z9MU88BZ5qfxXGqhT5f3YVmIJP4dd#ljRpT5R9SfhT = 1
    iwswOeDR5E@3CL4iI8Zqecv3nNaFr2gtISiD09QWV#@EfP7@yGbL9T = 2
    I5lXmeo7UKHyjCpmM8fRB#v1UCycv#wVi1CLb91kF#wwgKz#C4os5T = 3
    aF7M6ed1MYr5H2Los8j5bPT1wod2P5L6ZN6AyzFlB#krMd@5k1bDJT = 4
    iwswOewQjrX3MZK#Q#Zdrxj3zU8UH3CkQA6OKOp@V#7xsu37VGheVR = 5
    ELV4ie#McRH8wB2WM8kURln88KCajwTil8qMJJe1F#nANb@w68AKFT = 6
]]]

// text strings
TEXT_STRING_RGN = BNAYUzAa4
TEXT_STRING_COLOR = 0 // background

// map string to index
STRINGMAP = [[[|
    =
    // English
    Throw=1
    Beat=2
    Treadle=3
    Rest=4
    // German
    Wurf=1
    Schlag=2
    Tritt=3
    Ruhe=4
    // French
    Reflet=1
    Temps=2
    P*dale=3
    Pause=4
    // Italian
    Tira=1
    Golpea=2
    Pedalea=3
    Descansa=4
    // Hebrew
    18339=1
    802=2
    12334=3
    567=4
]]]

$(include font-loom.inc)

script[cp]:
    condition = is_game() && is_dos() && !$(VGACD)
    code = [[[$(CRLF)
        cpactive = "";
        last_image = "";

        func update()
        {
            // activate the protection?
            match = scraper_match("$(ID_MATCH_RGN)", "$(ID_MATCH_FP)", MF_COLLAPSE16 + MF_MOUSE);
            if (match)
            {
                // determine image and string
                image = scraper_match("$(IMAGE_MATCH_RGN)", "$(IMAGE_MATCH_FP)", MF_COLLAPSE16 + MF_MOUSE);
                textstr = scraper_string("$(TEXT_STRING_RGN)", "loom", $(TEXT_STRING_COLOR), SF_BGCOLOR);
                textval = int(strmap(textstr, "$(STRINGMAP)"));
                if (image != last_image)
                {
                    echo("Image: " + scraper_fingerprint("$(IMAGE_MATCH_RGN)", MF_COLLAPSE16) + " = " + image + " vs. " + imagenew);
                    last_image = image;
                    echo(" Text: " + textval + " (" + textstr + ")");
                }

                // if we got legit values, go into the active state
                if (image && textval)
                {
                    // compute codes (logic derived from original script)
                    temp = 29 + textval + 3 * image - 2 * (textval >= 3) + 3 * (image < 5);
                    code3 = temp = (temp >= 12) ? 3 + (temp - 3) % 9 : temp;
                    temp += 26 + textval + image - 5 * (image > 7);
                    temp = (temp >= 8) ? 1 + (temp - 1) % 7 : temp;
                    code4 = temp = (temp + 19) % 12;
                    temp += 14 + 3 * textval + image + image * (image < 10);
                    temp = (temp >= 10) ? 5 + (temp - 5) % 5 : temp;
                    temp += (temp != code4) ? code3 : 0;
                    code2 = temp = (temp + 23) % 12;
                    temp += 13 + 3 * textval + image + 6 * (textval > 7);
                    temp = (temp >= 17) ? 9 + (temp - 9) % 8 : temp;
                    temp += (temp > code2) ? code4 : 0;
                    code1 = (temp + 14) % 12;
//                    echo("Codes = ", code1, " - ", code2, " - ", code3, " - ", code4);

                    // compute string value
                    prefix = "!!lec/loom";
                    suffix = ".png@200!!";
                    value = prefix + str(code1) + suffix + "  " +
                            prefix + str(code2) + suffix + "  " +
                            prefix + str(code3) + suffix + "  " +
                            prefix + str(code4) + suffix;

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: page ", page, " column ", column, " row ", row);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", code1, code2, code3, code4);

                        // show the overlay image
                        prefix = "!!lec/loom";
                        suffix = ".png@200!!";
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", -1, "The Book of Patterns says:  " + value);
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

        func cpauto(code1, code2, code3, code4)
        {
            input_lockout(true);
            sleep(1000);
            x1 = 160 + 64 * (code1 % 6);
            y1 = 100 + 24 * (code1 / 6);
            mouse_move_abs(x1, y1); mouse_click(0); sleep(500);
            x2 = 160 + 64 * (code2 % 6);
            y2 = 100 + 24 * (code2 / 6);
            mouse_move_abs(x2, y2); mouse_click(0); sleep(500);
            x3 = 160 + 64 * (code3 % 6);
            y3 = 100 + 24 * (code3 / 6);
            mouse_move_abs(x3, y3); mouse_click(0); sleep(500);
            x4 = 160 + 64 * (code4 % 6);
            y4 = 100 + 24 * (code4 / 6);
            mouse_move_abs(x4, y4); mouse_click(0);
            input_lockout(false);
        }
    ]]]
end
