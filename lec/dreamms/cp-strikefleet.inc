//
// copy protection script for Strike Fleet
//

// second line of text tells us which statistic to report
STAT_STRING_RGN = $(STAT_STRING_RGN_$(CPID))
STAT_STRING_RGN_HERC = Blmeu6agM
STAT_STRING_RGN_4COL = Blmdx9mgU
STAT_STRING_RGN_16COL = Blmdx9mgU
STAT_STRING_COLOR = $(STAT_STRING_COLOR_$(CPID))
STAT_STRING_COLOR_HERC = 4
STAT_STRING_COLOR_4COL = 2
STAT_STRING_COLOR_16COL = 14

// bottom line of text gives a manual reference page
REF_STRING_RGN = $(REF_STRING_RGN_$(CPID))
REF_STRING_RGN_HERC = BkLra5Ks4
REF_STRING_RGN_4COL = BkNz29z2a
REF_STRING_RGN_16COL = BkNz29z2a
REF_STRING_COLOR = $(REF_STRING_COLOR_$(CPID))
REF_STRING_COLOR_HERC = 0
REF_STRING_COLOR_4COL = 0
REF_STRING_COLOR_16COL = 12

// map the statistic text into a mnemonic
STATMAP = [[[|
    =
    displacement=DISP
    lengthinfeet=LENFT
    lengthinmeters=LENM
    beaminfeet=BEAMFT
    beaminmeters=BEAMM
    maximumspeed=MAX
]]]

// answers
CPANSWERS = [[[|
    =
    DISP6.2.1=8300|LENFT6.2.1=466.25|LENM6.2.1=142.11|BEAMFT6.2.1=59|BEAMM6.2.1=17.98|MAX6.2.1=33
    DISP6.2.2=8200|LENFT6.2.2=547|LENM6.2.2=166.73|BEAMFT6.2.2=54.8|BEAMM6.2.2=16.70|MAX6.2.2=32
    DISP6.2.3=4400|LENFT6.2.3=430|LENM6.2.3=131.06|BEAMFT6.2.3=48.5|BEAMM6.2.3=14.78|MAX6.2.3=32
    DISP6.2.4=7810|LENFT6.2.4=563|LENM6.2.4=171.60|BEAMFT6.2.4=55|BEAMM6.2.4=16.76|MAX6.2.4=33
    DISP6.2.5=3606|LENFT6.2.5=446|LENM6.2.5=136|BEAMFT6.2.5=46|BEAMM6.2.5=14|MAX6.2.5=29
    DISP6.2.6=239|LENFT6.2.6=132|LENM6.2.6=40.23|BEAMFT6.2.6=29.2|BEAMM6.2.6=8.90|MAX6.2.6=48
    DISP6.2.7=4800|LENFT6.2.7=485.8|LENM6.2.7=148.07|BEAMFT6.2.7=48.5|BEAMM6.2.7=14.78|MAX6.2.7=32
    DISP6.2.8=7811|LENFT6.2.8=563.2|LENM6.2.8=171.66|BEAMFT6.2.8=55|BEAMM6.2.8=16.76|MAX6.2.8=33
    DISP6.2.9=9600|LENFT6.2.9=565.8|LENM6.2.9=172.45|BEAMFT6.2.9=55|BEAMM6.2.9=16.76|MAX6.2.9=33
    DISP6.2.10=9600|LENFT6.2.10=565.8|LENM6.2.10=172.45|BEAMFT6.2.10=55|BEAMM6.2.10=16.76|MAX6.2.10=33
    DISP8.1.1=3700|LENFT8.1.1=267|LENM8.1.1=81.38|BEAMFT8.1.1=32.8|BEAMM8.1.1=10|MAX8.1.1=45
    DISP8.1.2=2420|LENFT8.1.2=307.41|LENM8.1.2=93.7|BEAMFT8.1.2=18.04|BEAMM8.1.2=5.5|MAX8.1.2=15
    DISP8.1.3=4500|LENFT8.1.3=472.4|LENM8.1.3=143.99|BEAMFT8.1.3=51.8|BEAMM8.1.3=15.79|MAX8.1.3=37
    DISP8.1.4=28000|LENFT8.1.4=813.6|LENM8.1.4=247.99|BEAMFT8.1.4=93.5|BEAMM8.1.4=28.50|MAX8.1.4=33
    DISP8.1.5=3900|LENFT8.1.5=405.2|LENM8.1.5=123.50|BEAMFT8.1.5=45.9|BEAMM8.1.5=123|MAX8.1.5=32
    DISP8.1.6=5500|LENFT8.1.6=465.8|LENM8.1.6=141.98|BEAMFT8.1.6=51.8|BEAMM8.1.6=15.79|MAX8.1.6=36
    DISP8.1.7=varies|LENFT8.1.7=varies|LENM8.1.7=varies|BEAMFT8.1.7=varies|BEAMM8.1.7=varies|MAX8.1.7=48
    DISP8.1.8=5000|LENFT8.1.8=359.8|LENM8.1.8=109.67|BEAMFT8.1.8=29.8|BEAMM8.1.8=9.08|MAX8.1.8=30
    DISP8.1.9=800|LENFT8.1.9=249.3|LENM8.1.9=75.99|BEAMFT8.1.9=27.9|BEAMM8.1.9=8.50|MAX8.1.9=16
    DISP8.1.10=3800|LENFT8.1.10=370.7|LENM8.1.10=112.99|BEAMFT8.1.10=47.6|BEAMM8.1.10=14.51|MAX8.1.10=16
    DISP8.1.11=1540|LENFT8.1.11=309.71|LENM8.1.11=94.4|BEAMFT8.1.11=14.11|BEAMM8.1.11=4.3|MAX8.1.11=39
    DISP8.1.12=1185|LENFT8.1.12=183.4|LENM8.1.12=55.9|BEAMFT8.1.12=20.5|BEAMM8.1.12=6.25|MAX8.1.12=23
    DISP8.1.13=12500|LENFT8.1.13=613.4|LENM8.1.13=186.9|BEAMFT8.1.13=65.6|BEAMM8.1.13=19.99|MAX8.1.13=32
    DISP8.1.14=1170|LENFT8.1.14=262.5|LENM8.1.14=80|BEAMFT8.1.14=33.8|BEAMM8.1.14=10.30|MAX8.1.14=24
    DISP8.1.15=6300|LENFT8.1.15=341.1|LENM8.1.15=103.97|BEAMFT8.1.15=32.8|BEAMM8.1.15=10|MAX8.1.15=32
]]]

$(include font-strikefleet.inc)

script[cp]:
    condition = is_game()
    code = [[[$(CRLF)
        cpactive = "";
        last_ref = "";
        last_stat = "";

        // Hercules needs the half-width transform to filter out dither patterns
        transform = ("$(CPID)" == "HERC") ? 1 : 0;

        func update()
        {
            // activate the protection?
            refstr = scraper_string("$(REF_STRING_RGN)", "strikefleet", $(REF_STRING_COLOR), transform);
            if (refstr != last_ref)
            {
                echo("refstr = " + refstr);
                last_ref = refstr;
            }
            match = (substr(refstr, 0, 7) == "section");
            if (match)
            {
                // extract the desired stat and ship
                statstr = scraper_string("$(STAT_STRING_RGN)", "strikefleet", $(STAT_STRING_COLOR), transform);
                if (statstr != last_stat)
                {
                    echo("statstr = " + statstr);
                    last_stat = statstr;
                }
                stat = strmap(statstr, "$(STATMAP)");

                // if we got legit values, go into the active state
                if (stat && int(substr(refstr, 11) > 0))
                {
                    // look up the answer
                    ref = substr(refstr, 7);
                    value = strmap(stat + ref, "$(CPANSWERS)");

                    // if matches existing value, ignore
                    if (value != cpactive)
                    {
                        echo("Activating copy protection: stat=" + stat + " (str=" + statstr + ") ref=" + ref + " (str=" + refstr + ")");
                        cpactive = value;

                        // launch the script now that we have set the code values
                        if (!prop("noautocp"))
                            cpscript = script_run_async("cpauto", value);

                        // show the overlay image
                        if (!prop("notextcp"))
                            overlay_show("cpoverlay", 1, "The answer is: " + value);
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
