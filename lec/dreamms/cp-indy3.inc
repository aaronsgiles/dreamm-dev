//
// copy protection script
//
ID_MATCH_RGN = CKaCk0z@@OzKPzN9I
ID_MATCH_FP = [[[,
    Dh61KdjkBOb26kuU8#QH29z2CITcX5oAeLKPdd82Z#1bbzX6umkWRQ // CGA
    #GTL#RayJVX6fX#@A1AtL9vyCITcX5b3QvaLlBClN2el38j2AQmElU // Tandy/EGA/MCGA/VGA
]]]

LOC_STRING_RGN = BOmkKzNmu
LOC_STRING_COLOR = 0

$(include font-indy3.inc)

script[cp]:
    condition = is_game() && is_dos() && !$(VGA)
    code = [[[$(CRLF)
        cpactive = "";

        func update()
        {
            // activate the protection?
            match = scraper_match("$(ID_MATCH_RGN)", "$(ID_MATCH_FP)", MF_COLLAPSE16 + MF_MOUSE);
            if (match)
            {
                // extract page/column/row from the scraped string
                rawstr = scraper_string("$(LOC_STRING_RGN)", "indy3", $(LOC_STRING_COLOR));
                if (substr(rawstr, -1) == ".") rawstr = substr(rawstr, 0, strlen(rawstr) - 1);
                column = int(substr(rawstr, -1));
                row = ord(substr(rawstr, strrstr(rawstr, ",") - 1, 1)) - 0x40;
                page = int(substr(rawstr, strstr(rawstr, ",") - 1, 1));
                // if we got legit values, go into the active state
                if (page >= 1 && page <= 4 && column >= 1 && column <= 7 && row >= 1 && row <= 26)
                {
                    // compute codes (logic derived from original script)
                    temp = 12 + column + 17 * page + 3 * row - 2 * (column >= 3) + 3 * (row < 5);
                    code3 = temp = (temp >= 12) ? 3 + (temp - 3) % 9 : temp;
                    temp += 26 + column + row - 5 * (row > 7);
                    temp = (temp >= 8) ? 1 + (temp - 1) % 7 : temp;
                    code4 = temp = (temp + 19) % 12;
                    temp += 14 + 3 * column + row + row * (row < 10);
                    temp = (temp >= 10) ? 5 + (temp - 5) % 5 : temp;
                    temp += (temp != code4) ? code3 : 0;
                    code2 = temp = (temp + 23) % 12;
                    temp += 13 + 3 * column + row + 6 * (column > 7);
                    temp = (temp >= 17) ? 9 + (temp - 9) % 8 : temp;
                    temp += (temp > code2) ? code4 : 0;
                    code1 = (temp + 14) % 12;
                    echo("Codes = ", code1, " - ", code2, " - ", code3, " - ", code4);

                    prefix = ((page & 1) == 0) ? "!!lec/indy3a" : "!!lec/indy3b";
                    suffix = ".png@200!!";
                    value = prefix + code1 + suffix + "   " +
                            prefix + code2 + suffix + "   " +
                            prefix + code3 + suffix + "   " +
                            prefix + code4 + suffix;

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
                            overlay_show("cpoverlay", -1, "The translation table says:   " + value);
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
            x1 = 208 + 48 * (code1 % 6);
            y1 = 158 + 24 * (code1 / 6);
            mouse_move_abs(x1, y1); mouse_click(0); sleep(500);
            x2 = 208 + 48 * (code2 % 6);
            y2 = 158 + 24 * (code2 / 6);
            mouse_move_abs(x2, y2); mouse_click(0); sleep(500);
            x3 = 208 + 48 * (code3 % 6);
            y3 = 158 + 24 * (code3 / 6);
            mouse_move_abs(x3, y3); mouse_click(0); sleep(500);
            x4 = 208 + 48 * (code4 % 6);
            y4 = 158 + 24 * (code4 / 6);
            mouse_move_abs(x4, y4); mouse_click(0);
            input_lockout(false);
        }
    ]]]
end
