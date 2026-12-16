//
// copy protection script for Maniac Mansion/Zak McKracken
//

$(include font-maniac.inc)
$(include font-maniaclo.inc)

// failure? Accesskeyis:section3(A2) [  141909] Codes = 7 - 7 - 7 - 8

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";

        // Hercules needs transform on text; all modes need the background transform
        transform = (substr("$(CPID)", -4) == "HERC") ? 3 : 2;

        // Hercules string region differs
        stringrgn = (substr("$(CPID)", -4) == "HERC") ? "BAAAA@@Be" : "BAAAA@@Ck";

        // font is different for old Tandy
        font = ("$(machine)" == "tandy" && substr("$(CPID)", 0, 3) == "ORG") ? "maniaclo" : "maniac";

        func update()
        {
            // activate the protection?
            match = scraper_match("$(KEYPAD_MATCH_RGN)", "$(KEYPAD_MATCH_FP)", MF_COLLAPSE16 + MF_MOUSE);
            if (match)
            {
                // extract page/column/row from the scraped string
                rawstr = scraper_string(stringrgn, font, 0, transform);
                parenpos = strstr(rawstr, "(");
                page = int(substr(rawstr, parenpos - 1, 1));
                column = ord(substr(rawstr, parenpos + 1, 1)) - 0x40;
                row = int(substr(rawstr, parenpos + 2));

                // if we got legit values, go into the active state
                if (page >= 1 && page <= 7 && column >= 1 && column <= 9 && row >= 1 && row <= 37)
                {
                    // compute codes (logic derived from original script)
                    temp = 12 + column + $(CPMAGIC1) * page + 3 * row - 2 * (column >= 3) + 3 * (row < 5);
                    code3 = temp = (temp >= 12) ? 3 + (temp - 3) % 9 : temp;
                    temp += 26 + column + row - 3 * (row > 7);
                    temp = (temp >= 8) ? 1 + (temp - 1) % 7 : temp;
                    code4 = temp = (temp + 19) % 12;
                    temp += 14 + 2 * column + row + row * (row < 10);
                    temp = (temp >= 10) ? 5 + (temp - 5) % 5 : temp;
                    temp += (temp != code4) ? code3 : 0;
                    code2 = temp = (temp + 23) % 12;
                    temp += $(CPMAGIC2) + 3 * column + row + 6 * (column > 7);
                    temp = (temp >= 17) ? 9 + (temp - 9) % 8 : temp;
                    temp += (temp > code2) ? code4 : 0;
                    code1 = (temp + 14) % 12;
                    echo("Codes = ", code1, " - ", code2, " - ", code3, " - ", code4);

                    // determine value of string
                    prefix = "!!lec/maniac";
                    suffix = $(CPINVERT) ? "inv.png@200!!" : ".png@200!!";
                    value = prefix + str(code1) + suffix + "   " +
                            prefix + str(code2) + suffix + "   " +
                            prefix + str(code3) + suffix + "   " +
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
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "The codebook says:   " + value);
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

        // this macro must define code_to_pos(code), returning x + 1024 * y
        $(CPPOSFUNC)

        func cpauto(code1, code2, code3, code4)
        {
            input_lockout(true);
            sleep(1000);
            pos = code_to_pos(code1); mouse_move_abs(pos % 1024, pos / 1024); mouse_click(0); sleep(500);
            pos = code_to_pos(code2); mouse_move_abs(pos % 1024, pos / 1024); mouse_click(0); sleep(500);
            pos = code_to_pos(code3); mouse_move_abs(pos % 1024, pos / 1024); mouse_click(0); sleep(500);
            pos = code_to_pos(code4); mouse_move_abs(pos % 1024, pos / 1024); mouse_click(0); sleep(500);
            input_lockout(false);
        }
    ]]]
end
