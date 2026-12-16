//
// copy protection script for Indiana Jones and the Temple of Doom
//

// region to scrape the top 3 lines of text
STRING_RGN = DAAAA@@CkAACk@@FIAAFI@@Hs
STRING_COLOR = 7

// answer key
CPANSWERS = [[[|
    =
    P1L1=indiana jones and the temple of doom
    P1L2=getting started
    P1L4=commodore 64 or 128 atari 520st 1040st or mega amiga 500
    P1L8=single disk drive
    P1L11=loading instructions
    P1L16=attached the program should load normally
    P2L1=apple
    P2L8=ibm
    P2L11=computer
    P3L4=and the temple of doom is located
    P3L6=the program either c d e or f
    P3L9=the name you have selected
    P4L3=medium route and straight ahead is the hard route each route goes in the same
    P4L7=play
    P4L11=while on an archaeological expedition, indiana jones stumbles across the remote
    P5L2=as indy races down the tracks he must fight off thuggee guards while watching out for
    P5L5=joystick to slow down the mine car don't make any wrong turns or indy will never
    P5L9=statue of kali the four-armed goddess of death the status is on a small island
]]]

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";

        func update()
        {
            // activate the protection?
            if (video_text())
            {
                string = scraper_string("$(STRING_RGN)", "system", $(STRING_COLOR));

                // extract page/line/word
                page = line = word = 0;
                pagepos = strstr(string, "pagenumber");
                if (pagepos != -1)
                    page = int(substr(string, pagepos + 10));
                linepos = strstr(string, "Findthe", pagepos + 10);
                if (linepos != -1)
                    line = int(substr(string, linepos + 7));
                wordpos = strstr(string, "Findthe", linepos + 7);
                if (wordpos != -1)
                    word = int(substr(string, wordpos + 7));

                // if we got legit values, go into the active state
                if (page && line && word)
                {
                    // get final values
                    text = strmap("P" + page + "L" + line, "$(CPANSWERS)");
                    value = strword(word - 1, text);

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: page ", page, " line ", line, " word ", word);
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1,  "The answer is:   " + value);
                    }
                }
            }

            // deactivate the protection?
            if (cpactive != "" && !script_running(cpscript) && !video_text())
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
