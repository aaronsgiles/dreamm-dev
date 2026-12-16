//
// copy protection script for X-Wing/TIE Fighter
//

// identification text
ID_STRING_RGN = BVmThqaWF
ID_STRING_COLOR = 15

// manual page text
PAGE_STRING_RGN = BWAfDqAhm
PAGE_STRING_COLOR = 15

// 3-character ID code
CODE_STRING_RGN = BWaY9pzb2
CODE_STRING_COLOR = [ 0xff, 0x33 ] // differs between xwing (51) and tie (255) so allow either

$(include font-xwing-text.inc)
$(include font-xwing-sym.inc)

// different languages have different titles; match against any of them
IDNAMES = [[[|
    =
    CopyProtection=1
    Kopierschutz=1
    Protection=1
    Handbuchabfrage=1
]]]

script[cp]:
    condition = $(ENABLE_CPSCRIPT)
    code = [[[$(CRLF)
        cpactive = "";

        func update()
        {
if (++count == 100)
{
    count = 0;
    echo(scraper_read(scraper_region([160, 0, 161, 200])));
}

            // activate the protection?
            id = scraper_string("$(ID_STRING_RGN)", "xwingtext", $(ID_STRING_COLOR));
            match = strmap(id, "$(IDNAMES)");
            if (match)
            {
                // see if the page number has been shown yet
                page = scraper_string("$(PAGE_STRING_RGN)", "xwingtext", $(PAGE_STRING_COLOR));
                if (page != "")
                {
                    // extract the code and look it up
                    code = scraper_string("$(CODE_STRING_RGN)", "xwingsym", $(CODE_STRING_COLOR));
                    value = strmap(code, "$(CPANSWERS)");

                    // if matches existing value, ignore
                    if (value && value != cpactive)
                    {
                        echo("Activating copy protection: value=" + value + " (text='" + text + "')");
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "The password is: " + value);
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
            mouse_move_abs(240, 130);
            mouse_click(0);
            input_lockout(false);
        }
    ]]]
end
